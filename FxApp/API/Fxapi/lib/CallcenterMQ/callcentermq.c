#include "callcentermq.h"
#include "LogApi.h"
#include <pthread.h>
#include <assert.h>
#include <strings.h>

static pthread_once_t once_control = PTHREAD_ONCE_INIT;
static thread_para_recv_t *g_recv_thr = NULL;

static mq_servers_t g_mq_servers = {initialize:FALSE};
static emic_mq_pool_s g_mq_pool;


typedef void *(*thread_func) (void *arg);

/* Note, get string depend on length, since the string don't use '\0' as ending */
int recv_callback(void *arg, void *user_ptr, void *arg3,char *data, int len, const char *mes_key, int mes_len,
    const char *peer_identify, int peer_len, const char *type, int type_len)
{
    callcenter_cb_t user_func = (callcenter_cb_t )arg;
    char *key = NULL, *mes = NULL, *from = NULL, *mes_type = NULL;
    channel_func_t *pch = (channel_func_t *)arg3;

    if (user_func)
    {

        key = cstring_dup(mes_key, mes_len);
        mes = cstring_dup(data, len);
        from = cstring_dup(peer_identify, peer_len);
        mes_type = cstring_dup(type, type_len);
        
        /* check needed, if key, mes, from is NULL */
        
        user_func(atoi(mes_type), key, mes, from, pch->channel_name, user_ptr);

        cstring_free(key);
        cstring_free(mes);
        cstring_free(from);
        cstring_free(mes_type);
    }

    return 0;
}

/*单线程操作接口*/
int callcenter_mq_init(mq_server_info_t rmq_array[], int server_num)
{
    mq_servers_t *ps = &g_mq_servers;

    if(rmq_array == NULL || server_num <= 0)
        return -1;
    if(ps->initialize)
        return 0;

    memset(ps, 0, sizeof(*ps));
    ps->server_num = server_num;
    if((ps->servers = MQ_MALLOC(sizeof(mq_server_info_t) * server_num)) == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Malloc RMQ server info error");
        return -1;
    }

    memcpy(ps->servers, rmq_array, sizeof(mq_server_info_t) * server_num);
    ps->server_num = server_num;
    ps->initialize = TRUE;
    return 0;
}

int callcenter_mq_release(void)
{
    mq_servers_t *ps = &g_mq_servers;
    ps->server_num = 0;
    MQ_FREE(ps->servers);
    return 0;
}

static void init_bindinfo(mq_binding_info_t *pb, const char *ex_name, const char *qname)
{
    memset(pb, 0, sizeof(*pb));

    strncpy(pb->ext.name, ex_name, MQ_SMALL_STRING_LENGTH);
    strcpy(pb->ext.type, "direct");
    pb->ext.durable = 0;
    pb->ext.auto_delete = 1;
    pb->ext.passive = 0;
    pb->ext.internal = 0;

    strncpy(pb->queue.name, qname, MQ_SMALL_STRING_LENGTH);
    pb->queue.durable = 0;
    pb->queue.auto_delete = 1;
    pb->queue.exclusive = 0;
    pb->queue.passive = 0;

    strncpy(pb->binding_key, qname, MQ_SMALL_STRING_LENGTH);
    return;
}

static mq_server_info_t *match_mq_server(int server_id)
{
    mq_servers_t *all_servers = &g_mq_servers;
    mq_server_info_t *ptr = NULL;
    int i = 0;

    for (i = 0, ptr = all_servers->servers; i < all_servers->server_num; i++, ptr++)
    {
        if (ptr->server_id == server_id)
            return ptr;
    }
    return NULL;
}

static int start_consumer(mq_handler_t *mq, thread_para_recv_t *pthr, mq_consumer_t **clist)
{
    int i = 0, ret = 0;
    mq_callback_t cb;
    channel_func_t *pch = NULL;
    mq_binding_info_t bind_info;
    char *pexchange = NULL, *binding_key = NULL;
    char channel_name[CALLCENTER_MQ_CANNEL_NAME_MAX];

    if(mq == NULL || pthr == NULL || clist == NULL)
        return -1;

    for(i = 0, pch = pthr->channels; i < pthr->n_ch; i++, pch++)
    {
        strncpy(channel_name, pch->channel_name, CALLCENTER_MQ_CANNEL_NAME_MAX);
        pexchange = channel_name;
        if((binding_key = index(channel_name, ':')) == NULL)
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Invalid RMQ channel:%s", channel_name);
            break;
        }

        *binding_key++ = '\0';
        init_bindinfo(&bind_info, pexchange, binding_key);
        cb.func = recv_callback;
        cb.arg  = (void *)pch->func;
        cb.arg2 = (void *)pch->user_ptr;
        cb.arg3 = (void *)pthr->channels;

        /*
         * if one rmq connection has multiple consumer then every consumber tag must be different
         * So we shouldn't use channel_name as consumer tag but it should be produced by RMQ server
         */
        ret = mq_create_consumer(mq, &bind_info, NULL, &cb, clist);
        if(ret)
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to create consumer, queue:%s exchange:%s binding:%s",
                bind_info.queue.name, bind_info.ext.name, bind_info.binding_key);
            break;
        }
    }

    return (i < pthr->n_ch ? -1 : 0);
}

static void get_connction_info(mq_server_info_t *server, mq_conn_info_t *pc)
{
    memset(pc, 0, sizeof(*pc));
    strncpy(pc->host_name, server->host, MQ_HOST_NAME_LENGTH);
    strncpy(pc->user_name, server->username, MQ_SMALL_STRING_LENGTH);
    strncpy(pc->passwd, server->password, MQ_SMALL_STRING_LENGTH);
    pc->port = server->port;
    pc->auth_method = server->auth_mode;
}

static int try_open_mq(
    const mq_conn_info_t *conn_info,
    const mq_exchange_t  *ex,
    int                   confirm_flag,
    mq_handler_t        **handle)
{
    int i = 0, ret = 0;

    do
    {
        ret = mq_open(conn_info, ex, confirm_flag, handle);
        if(ret != MQ_NO_ERROR)
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to open rmq, host:%s port:%u username:%s passwd:%s",
                conn_info->host_name, conn_info->port, conn_info->user_name, conn_info->passwd);
            i++;
            sleep(1);
        }
        else
            break;
    } while(i < CONNECT_TRY_COUNT);

    return ret;
}

void *thr_consumer_func(void *arg)
{
    thread_para_recv_t *pthr = (thread_para_recv_t *)arg;
    channel_func_t *channels = pthr->channels;
    mq_handler_t *mq = NULL;
    mq_conn_info_t conn_info;
    mq_consumer_t *clist = NULL;
    int ret = MQ_NO_ERROR, i = 0;

    get_connction_info(pthr->server, &conn_info);

    ret = try_open_mq(&conn_info, NULL, CONSUME_CONFIRM, &mq);
    if(ret == 0)
    {
        while(1)
        {
            ret = start_consumer(mq, pthr, &clist);
            if(ret != 0)
                goto __exit_entry;

            FxDev_sys_log(LOG_LEVEL_DEBUG, __FUNCTION__, "Consumer created - Channel:%s Consumer tag:%s",
                pthr->channels->channel_name, clist->consumer_tag);

            ret = mq_consume_message(mq, clist, &(channels->stateMutex), &(channels->running_state));
            if(ret != MQ_ECOUSUME_MSG)
            {
                goto __exit_entry;
            }
            else
            {
                FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Consume message exception - consumer tag:%s - Reconnect",
                    clist->consumer_tag);
                mq_destroy(mq); list_destroy(clist);
                i = 0; mq = NULL; clist = NULL;

                ret = try_open_mq(&conn_info, NULL, CONSUME_CONFIRM, &mq);
                if(ret != 0)
                    goto __exit_entry;
            }
        }
    }

__exit_entry:
    list_destroy(clist);
    mq_destroy(mq);
    /* change state to stop */
    pthread_mutex_lock(&channels->stateMutex);
    channels->running_state = CHANNEL_STATE_STOP;
    pthread_mutex_unlock(&channels->stateMutex);
    pthread_exit(NULL);
    return NULL;
}


void *thr_producer_func(void *arg)
{
    thread_para_send_t *pthr = (thread_para_send_t *)arg;
    send_thread_pool_t *pool = pthr->thr_pool;
    mq_server_info_t *server = pool->server;
    int ret, deque_timeout_count = 0;
    msg_t *msg = NULL;
    mq_handler_t *mq = NULL;
    mq_conn_info_t conn_info;

    char type_str[MQ_SMALL_STRING_LENGTH];
    char *prouting_key = NULL;

    get_connction_info(server, &conn_info);

    ret = try_open_mq(&conn_info, NULL, PUBLISH_CONFIRM, &mq);
    if(ret != 0)
        goto __exit_err;

    while(1)
    {
        ret = msg_queue_deque(pthr->task_queue, &msg);
        if(ret == MSG_SUCCESS)
        {
            prouting_key = index(msg->msg_to, ':');
            if(prouting_key == NULL)
            {
                FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Invalid rmq messge-to:%s", msg->msg_to);
                continue;
            }

            *prouting_key++ = '\0';
            sprintf(type_str, "%d", msg->type);

            ret = mq_write(mq, msg->msg_to, prouting_key, type_str, msg->msg_key, msg->msg_from, msg->msg_buf);
            if(ret != MQ_SUCCESS)
            {
                if(ret == MQ_ERETURN_METHOD)
                {
                    FxDev_sys_log(LOG_LEVEL_DEBUG, __FUNCTION__, "The message:%s can't be routed to queue:%s",
                        msg->msg_buf, prouting_key);
                    continue;
                }
                else
                {
                    mq_destroy(mq);
                    ret = try_open_mq(&conn_info, NULL, PUBLISH_CONFIRM, &mq);
                    if(ret != 0)
                        goto __exit_err;
                }
            }
            free(msg);
            msg = NULL;
        }
        else if (ret == MSG_TIMEOUT)
        {
            if(deque_timeout_count < HEARTBEAT_TRIGGER_COUNT)
            {
                deque_timeout_count++;
                continue;
            }
            else
            {
                deque_timeout_count = 0;
                if(mq_send_heatbeat(mq) != 0)
                {
                    mq_destroy(mq);
                    ret = try_open_mq(&conn_info, NULL, PUBLISH_CONFIRM, &mq);
                    if(ret != 0)
                        goto __exit_err;
                }
                /* 接受服务器端发送的心跳包 */
                mq_receive_heartbeat(mq);
            }
        }
    }

    mq_destroy(mq);
__exit_err:
    pthread_exit(NULL);
}


static int start_recv_thread(thread_para_recv_t pthr[], int thread_num, thread_func func,
    int server_id)
{
    int i = 0, j = 0;
    thread_para_recv_t *ptr = pthr;
    void *retval = NULL;

    if(ptr == NULL)
        return -1;

    mq_server_info_t *rmq_server = match_mq_server(server_id);
    if(rmq_server == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Can't find rmq server:%d", server_id);
        return -1;
    }


    for(i = 0; i < thread_num; i++)
    {
        ptr->server = rmq_server;

        ptr->index = i;
        if(pthread_create(&ptr->thread, NULL, func, ptr))
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to create rmq consumer thread:%d", i);
            break;
        }
        ptr++;
    }

    if(i < thread_num)
    {
        for(j = 0; j <= i; j++)
        {
            if(pthr[j].thread != (pthread_t)0)
            {
                pthread_cancel(pthr[j].thread);
                pthread_join(pthr[j].thread, &retval);
                FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Clean up rmq consumer thread:%d", j);
            }
        }

        return -1;
    }

    return 0;
}

static int start_send_thread(thread_para_send_t pthr[], int send_thread_num, thread_func func)
{
    int i = 0, j = 0;
    thread_para_send_t *ptr = pthr;
    void *retval = NULL;
    msg_queue_t *tq = NULL;

    if(ptr == NULL)
        return -1;

    for(i = 0; i < send_thread_num; i++)
    {

        if((tq = MQ_MALLOC(sizeof(*tq))) == NULL)
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to malloc msg queue");
            break;
        }

        if(msg_queue_init(tq))
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to init msg queue");
            MQ_FREE(tq);
            break;
        }

        ptr->task_queue = tq;
        ptr->index = i;
        if(pthread_create(&ptr->thread, NULL, func, ptr))
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to create producer thread:%d", i);
            break;
        }
        else
        {
            FxDev_sys_log(LOG_LEVEL_DEBUG, __FUNCTION__, "Producer thread:%d %p created", i, ptr->thread);
        }
        ptr++;
    }

    if(i < send_thread_num)
    {
        for(j = 0; j <= i; j++)
        {
            pthread_cancel(pthr[j].thread);
            pthread_join(pthr[j].thread, &retval);
            msg_queue_destroy(pthr[j].task_queue);
            MQ_FREE(pthr[j].task_queue);
        }
        return -1;
    }

    return 0;
}


int CallCenterCallbackRegister(
    int             thread_num,
    channel_func_t *consumer_func,
    int             consumer_num,
    int             rmq_server_id)
{
    int i = 0, ret = 0;
    thread_para_recv_t *pthr = NULL, *ptr = NULL;

    if((pthr = malloc(sizeof(*pthr) * thread_num)) == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Malloc RMQ consumer thread para error");
        return -1;
    }
    g_recv_thr = pthr;

    memset(pthr, 0, sizeof(*pthr) * thread_num);
    for(i = 0, ptr = pthr; i < thread_num; i++, ptr++)
    {
        ptr->channels = consumer_func;
        ptr->n_ch = consumer_num;
    }

    ret = start_recv_thread(pthr, thread_num, thr_consumer_func, rmq_server_id);
    if(ret != 0)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to start rmq recv thread, channel:%s server_id:%d",
            consumer_func->channel_name, rmq_server_id);
        free(pthr);
    }

    return ret;
}

int add_pool(emic_mq_pool_s *pools, send_thread_pool_t *pool)
{
    void *new = NULL;
    int len = sizeof(*pools->pool_list) * (pools->send_pool_cnt + 1);
    if ((new = realloc(pools->pool_list, len)) == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to realloc send pool");
        return -1;
    }
    
    pools->pool_list = (send_thread_pool_t **)new;
    pools->pool_list[pools->send_pool_cnt++] = pool;
    return 0;
}

static int create_pool(emic_mq_pool_s *pools, int server_id)
{
    int i = 0;
    send_thread_pool_t *thr_pool = NULL;
    thread_para_send_t *pthr = NULL, *ptr = NULL;

    if((thr_pool = MQ_MALLOC(sizeof(*thr_pool))) == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to malloc rmq send pool");
        return -1;
    }

    memset(thr_pool, 0, sizeof(*thr_pool));
    thr_pool->n_running = CALLCENTER_MAX_SEND_THREAD;
    thr_pool->worker_num = CALLCENTER_MAX_SEND_THREAD;
    thr_pool->server_id = server_id;

    if((pthr = MQ_MALLOC(sizeof(*pthr) * thr_pool->n_running)) == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_DEBUG, __FUNCTION__, "Fail to malloc rmq send para");
        goto __exit_err1;
    }

    thr_pool->threads = pthr;
    pthread_mutex_init(&thr_pool->thread_mutex, NULL);
    if((thr_pool->server = match_mq_server(server_id)) == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Can't find rmq server:%d", server_id);
        goto __exit_err2;
    }

    for (i = 0, ptr = pthr; i < thr_pool->n_running; i++, ptr++)
        ptr->thr_pool = thr_pool;

    if(start_send_thread(pthr, CALLCENTER_MAX_SEND_THREAD, thr_producer_func))
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to start send thread");
        thr_pool->n_running = 0;
        goto __exit_err2;
    }

    add_pool(pools, thr_pool);
    return 0;

__exit_err2:
    MQ_FREE(thr_pool->threads);
__exit_err1:
    MQ_FREE(thr_pool);
    return -1;
}

static void init_pools(void)
{
    g_mq_pool.send_pool_cnt = 0;
    g_mq_pool.pool_list = NULL;
}

static int append_message(emic_mq_pool_s *pools, msg_t *msg, int dest_sid)
{
    send_thread_pool_t *pool = NULL;
    int i = 0;
    int right_thread = 0;

    for (i = 0; i < pools->send_pool_cnt; i++)
    {
        pool = pools->pool_list[i];
        if (pool->server_id == dest_sid)
            break;
    }

    if (i == pools->send_pool_cnt)
        return -1;

    right_thread = MQHashString(msg->msg_key) % pool->worker_num;
    msg_queue_enque(pool->threads[right_thread].task_queue, msg);
    return 0;
}

int CallCenterMQPush(int mes_type, const void *mes_key, const void *mes,
    const char *from, const char *to, int server_id)
{
    if( NULL == to || NULL == from || NULL == mes_key || NULL == mes)
    {
        return -1;
    }

    msg_t *msg = NULL;
    emic_mq_pool_s *pools = &g_mq_pool;
    int ret = 0;

    pthread_once(&once_control, init_pools);
    if (conn_not_exist(pools, server_id))
        create_pool(pools, server_id);

    msg = calloc(1, sizeof(msg_t));
    if(msg != NULL)
    {
        msg->type = mes_type;
        strcpy(msg->msg_buf, mes);
        strcpy(msg->msg_key, mes_key);
        strcpy(msg->msg_to, to);
        strcpy(msg->msg_from, from);
    }
    else
    {
        return -1;
    }

    if((ret = append_message(pools, msg, server_id)) == -1)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__, "Fail to append message, server_id=%d", server_id);
        free(msg);
    }

    return ret;
}
