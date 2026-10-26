#include "mq_interface.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/inotify.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/syscall.h>
#include <amqp_socket.h>
#include <dirent.h>
#include <errno.h>
#include <ctype.h>


int mq_open(const mq_conn_info_t *conn_info, const mq_exchange_t *ex, int confirm_flag, mq_handler_t **handle)
{
    int ret = MQ_NO_ERROR;
    amqp_rpc_reply_t reply;
    mq_handler_t *mq_handler = NULL;

    if(conn_info == NULL || handle == NULL)
        return MQ_EINVALID;

    if((mq_handler = (mq_handler_t *)malloc(sizeof(mq_handler_t))) == NULL)
        return MQ_ENOMEMORY;

    memset(mq_handler, 0, sizeof(*mq_handler));
    mq_handler->channel = CHANNEL;

    if((mq_handler->conn = amqp_new_connection()) == NULL)
    {
        ret = MQ_ENOMEMORY;
        goto __error_1;
    }

    if((mq_handler->socket = amqp_tcp_socket_new(mq_handler->conn)) == NULL)
    {
        ret = MQ_ENOMEMORY;
        goto __error_2;
    }

    if(amqp_socket_open(mq_handler->socket, conn_info->host_name, conn_info->port) != 0)
    {
        ret = MQ_ESOCKET_OPEN;
        goto __error_2;
    }

    reply = amqp_login(mq_handler->conn, "/", 0, FRAME_MAX, HEARTBEAT, conn_info->auth_method,
        conn_info->user_name, conn_info->passwd);
    if(reply.reply_type != AMQP_RESPONSE_NORMAL)
    {
        ret = MQ_ELOGIN_AUTH;
        goto __error_3;
    }

    if(amqp_channel_open(mq_handler->conn, mq_handler->channel) == NULL)
    {
        ret = MQ_ECHANNEL_OPEN;
        goto __error_3;
    }

    if(confirm_flag == 1)
    {
        if(amqp_confirm_select(mq_handler->conn, mq_handler->channel) == NULL)
        {
            ret = MQ_ECONFIRM_SELECT;
            goto __error_3;
        }
    }

    if(ex == NULL)
        goto next_step;

    if(amqp_exchange_declare(mq_handler->conn, mq_handler->channel, amqp_cstring_bytes(ex->name),
        amqp_cstring_bytes(ex->type), ex->passive, ex->durable, ex->auto_delete, ex->internal, amqp_empty_table) == NULL)
    {
        ret = MQ_EDECLARE_EXCHANGE;
        goto __error_3;
    }

next_step:
    *handle = mq_handler;
     return ret;
__error_3:
    amqp_connection_close(mq_handler->conn, AMQP_REPLY_SUCCESS);
__error_2:
    amqp_destroy_connection(mq_handler->conn);
__error_1:
    MQ_FREE(mq_handler);
    return ret;
}

int mq_create_consumer(mq_handler_t *mq_handler, mq_binding_info_t *binfo,
    const char *consumer_tag, mq_callback_t *func, mq_consumer_t **list)
{
    mq_consumer_t *pc = NULL;
    amqp_basic_consume_ok_t *consume_ok = NULL;

    if (mq_handler == NULL || binfo == NULL || func == NULL)
        return MQ_EINVALID;

    if(amqp_queue_declare(mq_handler->conn, mq_handler->channel, amqp_cstring_bytes(binfo->queue.name),
        binfo->queue.passive, binfo->queue.durable, binfo->queue.exclusive,
        binfo->queue.auto_delete, amqp_empty_table) == NULL)
        return MQ_EDECLARE_QUEUE;

    /* declare exchange, it may be have been done at mq_open, but it does't matter, redeclare is legal */
    if(amqp_exchange_declare(mq_handler->conn, mq_handler->channel, amqp_cstring_bytes(binfo->ext.name),
        amqp_cstring_bytes(binfo->ext.type), binfo->ext.passive, binfo->ext.durable, binfo->ext.auto_delete,
        binfo->ext.internal, amqp_empty_table) == NULL)
        return MQ_EDECLARE_EXCHANGE;

    if(amqp_queue_bind(mq_handler->conn, mq_handler->channel, amqp_cstring_bytes(binfo->queue.name),
        amqp_cstring_bytes(binfo->ext.name), amqp_cstring_bytes(binfo->binding_key), amqp_empty_table) == NULL)
        return MQ_EBIND_QUEUE;

    if(consumer_tag == NULL)
    {
        consume_ok = amqp_basic_consume(mq_handler->conn, mq_handler->channel,
            amqp_cstring_bytes(binfo->queue.name), amqp_cstring_bytes(""),
            CONSUME_NO_LOCAL, CONSUME_NO_ACK, CONSUME_EXCLUSIVE, amqp_empty_table);
    }
    else
    {
        consume_ok = amqp_basic_consume(mq_handler->conn, mq_handler->channel,
            amqp_cstring_bytes(binfo->queue.name), amqp_cstring_bytes(consumer_tag),
            CONSUME_NO_LOCAL, CONSUME_NO_ACK, CONSUME_EXCLUSIVE, amqp_empty_table);
    }

    if(consume_ok == NULL)
        return MQ_ESTART_CONSUME;

    if((pc = MQ_MALLOC(sizeof(*pc))) == NULL)
        return MQ_ENOMEMORY;

    memset(pc, 0, sizeof(*pc));
    strncpy(pc->consumer_tag, consume_ok->consumer_tag.bytes, consume_ok->consumer_tag.len);
    pc->consumer_tag[consume_ok->consumer_tag.len] = '\0';
    pc->user_func = *func;

    if(*list == NULL)
        *list = pc;
    else
        list_append(*list, pc);

    return MQ_SUCCESS;
}

int mq_consume_message(mq_handler_t *mq_handler, mq_consumer_t *list, pthread_mutex_t *stateMutex, int *running_state)
{
    mq_consumer_t *pc = NULL;
    amqp_rpc_reply_t res;
    amqp_envelope_t envelope;

    while(1)
    {
        if(*running_state != 2)
        {
            pthread_mutex_lock(stateMutex);
            switch(*running_state)
            {
                case 1:
                    *running_state = 2;
                    break;
                default:
                {
                    for(pc = list; pc != NULL; pc = pc->next)
                        amqp_basic_cancel(mq_handler->conn, CHANNEL, amqp_cstring_bytes(pc->consumer_tag));
                    pthread_mutex_unlock(stateMutex);
                    return MQ_EBASIC_CANCEL;
                }
            }
            pthread_mutex_unlock(stateMutex);
        }

        amqp_maybe_release_buffers(mq_handler->conn);

        res = amqp_consume_message(mq_handler->conn, &envelope, NULL, 0);
        if(res.reply_type != AMQP_RESPONSE_NORMAL)
            break;

        /*
         * choose correct consumer when there are more than one consumer between one rmq connection
         */
        for(pc = list; pc != NULL; pc = pc->next)
        {
            if(!strncmp(pc->consumer_tag, (char *)envelope.consumer_tag.bytes, envelope.consumer_tag.len) &&
                pc->user_func.func)
            {
                pc->user_func.func(pc->user_func.arg, pc->user_func.arg2, pc->user_func.arg3, envelope.message.body.bytes, envelope.message.body.len,
                    envelope.message.properties.message_id.bytes, envelope.message.properties.message_id.len,
                    envelope.message.properties.reply_to.bytes, envelope.message.properties.reply_to.len,
                    envelope.message.properties.type.bytes, envelope.message.properties.type.len);
                break;
            }
        }

        amqp_destroy_envelope(&envelope);
    }

    return MQ_ECOUSUME_MSG;
}

/*
 * @mq_handler: indicate a mq connection
 * @exchange: "exchange:routing_key" indicates a destination message queue
 * @routing_key: "exchange:routing_key" indicates a destination message queue
 * @msg_type: type field in (amqp_basic_properties_t)
 * @msg_key: message_id field in (amqp_basic_properties_t)
 * @msg_rep: reply_to field in (amqp_basic_properties_t)
 * @msg_buf: message body
 */
int mq_write(
    mq_handler_t *mq_handler,
    const char   *exchange,
    const char   *routing_key,
    const char   *msg_type,
    const char   *msg_key,
    const char   *msg_rep,
    const char   *msg_buf)
{
    amqp_basic_properties_t props;

    memset(&props, 0, sizeof(props));
    props._flags = AMQP_BASIC_CONTENT_TYPE_FLAG | AMQP_BASIC_DELIVERY_MODE_FLAG |
        AMQP_BASIC_MESSAGE_ID_FLAG | AMQP_BASIC_REPLY_TO_FLAG | AMQP_BASIC_TYPE_FLAG;

    props.content_type = amqp_cstring_bytes("text/plain");
    props.delivery_mode = MESSAGE_TRANSIENT; /* No need for persistent mode */
    props.message_id = amqp_cstring_bytes(msg_key);
    props.reply_to = amqp_cstring_bytes(msg_rep);
    props.type = amqp_cstring_bytes(msg_type);

    return mq_write_inner(mq_handler, exchange, routing_key, msg_buf, &props);
}

static int mq_publish_confirm(mq_handler_t *mq_handler)
{
    amqp_frame_t frame;
    amqp_simple_wait_frame(mq_handler->conn, &frame);

    if(frame.payload.method.id == AMQP_BASIC_ACK_METHOD)
        return MQ_SUCCESS;
    else if(frame.payload.method.id == AMQP_BASIC_RETURN_METHOD)
        return MQ_ERETURN_METHOD;
    else
        return MQ_FAILURE;
}

int mq_receive_heartbeat(mq_handler_t *mq_handler)
{
    amqp_frame_t frame;
    struct timeval tv;

    tv.tv_sec  = 0;
    tv.tv_usec = 0;

    return amqp_simple_wait_frame_noblock(mq_handler->conn, &frame, &tv);
}

int mq_write_inner(mq_handler_t *mq_handler, const char *exchange, const char *routingkey,
    const char *json, amqp_basic_properties_t *ps)
{
    int mandatory = 1;
    int immediate = 0;
    int ret;

    ret = amqp_basic_publish(mq_handler->conn, mq_handler->channel,
        amqp_cstring_bytes(exchange),
        amqp_cstring_bytes(routingkey),
        mandatory,
        immediate,
        ps,
        amqp_cstring_bytes(json));
    if(ret != AMQP_STATUS_OK)
    {
        return ret;
    }

    return mq_publish_confirm(mq_handler);
}

int mq_send_heatbeat(mq_handler_t *mq_handler)
{
    amqp_frame_t heartbeat;
    heartbeat.channel = 0;
    heartbeat.frame_type = AMQP_FRAME_HEARTBEAT;

    return amqp_send_frame(mq_handler->conn, &heartbeat);
}

int mq_close(mq_handler_t *mq_handler)
{
    if(mq_handler == NULL)
    {
        return MQ_SUCCESS;
    }

    amqp_rpc_reply_t reply;

    reply = amqp_channel_close(mq_handler->conn, mq_handler->channel, AMQP_REPLY_SUCCESS);
    if(reply.reply_type != AMQP_RESPONSE_NORMAL)
        return MQ_ECLOSE_CHANNEL;

    reply = amqp_connection_close(mq_handler->conn, AMQP_REPLY_SUCCESS);
    if(reply.reply_type != AMQP_RESPONSE_NORMAL)
        return MQ_ECLOSE_CONNECTION;

    return MQ_SUCCESS;
}

int mq_destroy(mq_handler_t *mq_handler)
{
    if(mq_handler == NULL)
    {
        return MQ_SUCCESS;
    }

    int ret = mq_close(mq_handler);
    if(ret != MQ_SUCCESS)
    {
        return ret;
    }

    if(amqp_destroy_connection(mq_handler->conn) != AMQP_STATUS_OK)
    {
        return MQ_FAILURE;
    }

    MQ_FREE(mq_handler);
    return MQ_SUCCESS;
}



