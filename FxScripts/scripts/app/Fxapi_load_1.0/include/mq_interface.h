#ifndef __MQ_INTERFACE_H__
#define __MQ_INTERFACE_H__

#include <stdio.h>
#include <string.h>
#include <amqp_tcp_socket.h>
#include <amqp.h>
#include <amqp_framing.h>
#include <sys/time.h>
#include <stdlib.h>
#include <syslog.h>
#include <time.h>
#include <sys/time.h>

#define MQ_HOST_NAME_LENGTH 256
#define MQ_SMALL_STRING_LENGTH 64
#define MQ_CONSUMER_STRING_LENGTH 128
#define MQ_TIMESTR_LENGTH 128

#define MQ_NULL             NULL
#define MQ_FAILURE          -1
#define MQ_SUCCESS           0

#define MQ_NO_ERROR          0
#define MQ_EINVALID          1
#define MQ_EDECLARE_EXCHANGE 2
#define MQ_EDECLARE_QUEUE    3
#define MQ_EBIND_QUEUE       4
#define MQ_ESTART_CONSUME    5
#define MQ_ECOUSUME_MSG      6
#define MQ_EPUBLISH          7
#define MQ_ENOMEMORY         8
#define MQ_EBASIC_CANCEL     9
#define MQ_ESOCKET_OPEN      10
#define MQ_ELOGIN_AUTH       11
#define MQ_ECHANNEL_OPEN     12
#define MQ_ECONFIRM_SELECT   13
#define MQ_ERETURN_METHOD    14
#define MQ_ECLOSE_CHANNEL    15
#define MQ_ECLOSE_CONNECTION 16


#define CHANNEL     1
#define FRAME_MAX   131072
#define HEARTBEAT   60

#define CONSUME_NO_ACK    1
#define CONSUME_NO_LOCAL  1
#define CONSUME_EXCLUSIVE 0
#define CONSUME_CONFIRM   0
#define PUBLISH_CONFIRM   1
#define MESSAGE_TRANSIENT 1

#define CONNECT_TRY_COUNT 3

#define MQ_FREE(x) if(x) {free(x); x = NULL;}
#define MQ_MALLOC(size) malloc(size)

#define GET_CURRENT_MSECS(x) do { \
    struct timeval tv; \
    gettimeofday(&tv, NULL); \
    x = tv.tv_sec * 1000 + tv.tv_usec / 1000; \
} while (0)

#define CONVERT_TO_MILLISECS(tv, res) do { \
    res = tv.tv_sec * 1000 + tv.tv_usec / 1000; \
} while (0)

#define GET_NOW_TIME(buf, size) do { \
    time_t ctime; \
    struct tm res; \
    time(&ctime); \
    localtime_r(&ctime, &res); \
    sprintf(buf, "%d-%d-%d %d:%d:%d", res.tm_year + 1900, res.tm_mon + 1, res.tm_mday, res.tm_hour, res.tm_min, res.tm_sec); \
} while (0)

typedef int (*callback)(void *arg, void *user_ptr, void *arg3, char *data, int len, const char *mes_key, int mes_len,
    const char *peer_identify, int peer_len, const char *type, int type_len);

typedef struct {
    callback func;
    void *arg;
    void *arg2;//add user_ptr
    void *arg3;//add ptr
} mq_callback_t;

typedef struct mq_handler_s
{
    amqp_connection_state_t conn;
    amqp_socket_t *socket;
    amqp_channel_t channel;
} mq_handler_t;

typedef struct mq_connection_s
{
    char host_name[MQ_HOST_NAME_LENGTH];
    unsigned short port;
    char user_name[MQ_SMALL_STRING_LENGTH];
    char passwd[MQ_SMALL_STRING_LENGTH];
    int auth_method;
} mq_conn_info_t;

typedef struct {
    char name[MQ_SMALL_STRING_LENGTH];
    char type[MQ_SMALL_STRING_LENGTH];
    int durable;
    int auto_delete;
    int passive;
    int internal;
} mq_exchange_t;

typedef struct {
    char name[MQ_SMALL_STRING_LENGTH];
    int durable; //survive a broker restart
    int exclusive;
    int auto_delete;
    int passive;
} mq_queue_t;

typedef struct _mq_binding_list {
    mq_queue_t queue;
    char ext_name[MQ_SMALL_STRING_LENGTH];
    char binding_key[MQ_SMALL_STRING_LENGTH];
    char consumer_tag[MQ_CONSUMER_STRING_LENGTH];
} mq_binding_list_t;

typedef struct {
    mq_queue_t queue;
    mq_exchange_t ext;
    char binding_key[MQ_SMALL_STRING_LENGTH];
} mq_binding_info_t;

typedef struct _mq_consumer {
    char consumer_tag[MQ_CONSUMER_STRING_LENGTH];
    mq_callback_t user_func;
    struct _mq_consumer *next;
} mq_consumer_t;

/* all the consumer in array bind to the same exchange */
typedef struct {
    char bind_exchange[MQ_SMALL_STRING_LENGTH];
    char queue_name[MQ_SMALL_STRING_LENGTH];
    callback user_func;
} mq_consumer_array_t;

typedef struct {
    mq_consumer_t *list;
    mq_handler_t mqhd;
} mq_consumer_list_t;

static inline int mq_is_network_failed(int ret_code) 
{
    switch (ret_code) {
    case AMQP_STATUS_CONNECTION_CLOSED:
    case AMQP_STATUS_SOCKET_ERROR:
    case AMQP_STATUS_HEARTBEAT_TIMEOUT:
    case AMQP_STATUS_SOCKET_CLOSED:
    case AMQP_STATUS_SOCKET_INUSE:
    case AMQP_STATUS_TCP_ERROR:
    case AMQP_STATUS_TCP_SOCKETLIB_INIT_ERROR:
    case AMQP_STATUS_SSL_CONNECTION_FAILED:
        return 1;
    default:
        return 0;
    }
    return 0;
}

static inline int list_append(mq_consumer_t *first, mq_consumer_t *new)
{
    mq_consumer_t *end = NULL, *cur = first;
    if (cur == NULL || new == NULL)
        return -1;
    
    end = cur;
    while (cur)
    {
        end = cur;
        cur = cur->next;
    }
    
    end->next = new;
    new->next = NULL;
    return 0;
}

static inline int list_destroy(mq_consumer_t *first)
{
    mq_consumer_t *cur = NULL, *del = NULL;
    if (first == NULL)
        return -1;
    cur = first;
    while (cur)
    {
        del = cur;
        cur = cur->next;
        MQ_FREE(del);
    }
    return 0;
}

int mq_open(const mq_conn_info_t *conn_info, const mq_exchange_t *ex, int confirm_flag, mq_handler_t **handle);

int mq_create_consumer(mq_handler_t *mq_handler, mq_binding_info_t *binfo,
    const char *consumer_tag, mq_callback_t *func, mq_consumer_t **list);

int mq_consume_message(mq_handler_t *mq_handler, mq_consumer_t *list, pthread_mutex_t *stateMutex, int *running_state);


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
    const char   *msg_buf);

int mq_write_inner(mq_handler_t *mq_handler, const char *exchange, const char *routingkey,
    const char *json, amqp_basic_properties_t *ps);

int mq_send_heatbeat(mq_handler_t *mq_handler);

int mq_receive_heartbeat(mq_handler_t *mq_handler);

int mq_close(mq_handler_t *mq_handler);

int mq_destroy(mq_handler_t *mq_handler);

#endif
