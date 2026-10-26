#include "GCMSCore.h"
#include "GCMSHashTable.h"
#include "BaseDefinition.h"
#include "GCMSWorkProcess.h"
#include "thread_pool.h"
#include "GCMSTimerProcess.h"
#include "hash_list.h"
#include "GCMSThreadRunning.h"

//#include <uuid/uuid.h>

GCMSCoreData *gGCMSCoreData;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
typedef struct __GCMS_node_list__
{
    struct list_head node;
    int              taskType;
    char             msgKey[MAX_BUF_LENGTH_64];
    int              event;
    fx_msg_t         *msg;
}GCMSNodeList;
static struct list_head head_msg_notify = {
    &(head_msg_notify), &(head_msg_notify)
};

GCMSCoreData    * GCMSCoreDataGet()
{
    return gGCMSCoreData;
}

static void GCMSCoreDataPoolInit(Fxboot *bootcfg)
{
    int i = 0;
    gGCMSCoreData = NULL;
    gGCMSCoreData = (GCMSCoreData *)malloc(sizeof(GCMSCoreData));
    memset(gGCMSCoreData, 0, sizeof(GCMSCoreData));
    gGCMSCoreData->bootcfg = bootcfg;
}

static void GCMSCoreMqInit(Fxboot *bootcfg)
{ 
    int ret = 0;
    mq_server_info_t mq_server_info;

    /* MQ init */
    memset((void *)&mq_server_info, 0, sizeof(mq_server_info_t));
    mq_server_info.server_id = FxGetMqServerId();
    Fx_strncpy(mq_server_info.host, bootcfg->Rb_Mq_host, BOOT_RB_MQ_HOST_SIZE);
    mq_server_info.port = bootcfg->Rb_Mq_port;
    Fx_strncpy(mq_server_info.username, bootcfg->Rb_Mq_user, BOOT_RB_MQ_USER_SIZE);
    Fx_strncpy(mq_server_info.password, bootcfg->Rb_Mq_pass, BOOT_RB_MQ_PASS_SIZE);
    mq_server_info.auth_mode = 0;
    ret = callcenter_mq_init(&mq_server_info, 1);

    return;
}

static int GCMSMqCallbackFunc(int type, const void *mes_key, const void *mes, const char *from, const char *to, const void *user_data)
{    
    fx_msg_t *msg = NULL;
    char *msgKey = (char *)mes_key;

    FxLog(LOG_LEVEL_INFO, msgKey, 
          "mesKey:%s msgType:%d msgRecvAddr:%s\n <<< RX from %s\n"\
          "========================================\n%s\n\n\n--end msg--\n", 
          msgKey, type, to, from,(char *)mes);

    msg = (fx_msg_t *)malloc(sizeof(fx_msg_t));
    memset(msg, 0x0, sizeof(fx_msg_t));
    msg->msgType = type;
    Fx_strncpy(msg->msgAddr, from, sizeof(msg->msgAddr));    
    Fx_strncpy(msg->msgRecvAddr, to, sizeof(msg->msgRecvAddr));
    Fx_strncpy(msg->msgKey, msgKey, sizeof(msg->msgKey));
    Fx_strncpy(msg->data.msg_buf, mes, sizeof(msg->data.msg_buf));

    return GCMSDistributeThreadWithLock(TASK_TYPE_OutMsg,msgKey,0,msg);
}


static int GCMSMqCallbackRegister(Fxboot *bootcfg)
{
    int array_num = 0, ret = 0, area_id = 0;
    long i = 0;

    area_id = bootcfg->areaId;

    array_num = sizeof(gGCMSCoreData->func_array) / sizeof(channel_func_t);

    for (i = 0; i < array_num; ++i)
    {
        if (0 == i)
        {
            GCMSGlobalInsideChannelGet(area_id, gGCMSCoreData->func_array[i].channel_name);       
            gGCMSCoreData->isMsgFromGlobal[i] = TRUE;
            gGCMSCoreData->func_array[i].user_ptr = (void *)&gGCMSCoreData->isMsgFromGlobal[i];
            gGCMSCoreData->func_array[i].running_state = TRUE;            
            pthread_mutex_init(&gGCMSCoreData->func_array[i].stateMutex, NULL);
        }
        else if (1 == i)
        {
            GCMSSpecInsideChannelGet(area_id, gGCMSCoreData->func_array[i].channel_name, bootcfg->pIndex);    
            gGCMSCoreData->isMsgFromGlobal[i] = FALSE;
            gGCMSCoreData->func_array[i].user_ptr = (void *)&gGCMSCoreData->isMsgFromGlobal[i];
            gGCMSCoreData->func_array[i].running_state = TRUE;            
            pthread_mutex_init(&gGCMSCoreData->func_array[i].stateMutex, NULL);
        }

        gGCMSCoreData->func_array[i].func = &GCMSMqCallbackFunc;

        FxLog( LOG_LEVEL_INFO, "",
               "GCMSManager register %s running_state= %d.",
               gGCMSCoreData->func_array[i].channel_name, gGCMSCoreData->func_array[i].running_state);

        ret = CallCenterCallbackRegister(1, &gGCMSCoreData->func_array[i], 1, FxGetMqServerId());
    }

    return ret;
}

static int GCMSDistributeThreadEnqueue(int taskType,char *msgKey, int event,fx_msg_t *msg)
{
    GCMSNodeList *p = (GCMSNodeList *)malloc(sizeof(GCMSNodeList));
    INIT_LIST_HEAD(&(p->node));
    p->msg = msg;
    p->taskType = taskType;
    FX_strncpy(p->msgKey, msgKey, sizeof(p->msgKey));
    p->event = event;
    list_add_tail(&(p->node), &head_msg_notify);
    return 0;
}

static void* GCMSDistributeThreadDequeue()
{
    struct list_head *p = head_msg_notify.next;
    void *ret = NULL;
    if (list_empty(&head_msg_notify)){
        return NULL;
    }
    list_del(p);
    return p;
}

int GCMSDistributeThreadWithLock(int taskType,char *msgKey, int event, fx_msg_t *msg)
{
    pthread_mutex_lock(&mutex);   
    GCMSDistributeThreadEnqueue(taskType,msgKey,event,msg);
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex); 
    return 0;
}

static void *GCMSDistributeThreadShedule(void *para)
{
    GCMSNodeList *node = NULL;
    int ret = 0;
    int t_index;
    int count, taskType, event;
    char msgKey[MAX_BUF_LENGTH_64] ={0};
    fx_msg_t *msg = NULL;
    
    /*
    *(1)读取通知队列获取上传消息
    *(2)调用hash对应的操作
    *(3)根据(2)判断是否需要new上传线程
    */
    pthread_detach(pthread_self());
    while(TRUE)
    {   
        node = NULL;
        pthread_mutex_lock(&mutex);
        while ((node = GCMSDistributeThreadDequeue()) == NULL){
            pthread_cond_wait(&cond, &mutex);
        }
        pthread_mutex_unlock(&mutex);
        taskType = node->taskType;
        event    = node->event;
        msg      = node->msg;
        FX_strncpy(msgKey, node->msgKey, sizeof(msgKey));
        free(node);

        FxLog( LOG_LEVEL_INFO, msgKey,
               "GCMS_shedule --- taskType:%d.",taskType);
        
        t_index = -1;
        
        /* 从hash表获取线程t_index值 */
        ret = GCMS_hash_get_t_index(msgKey, &t_index);
        if(ret == HashTableEntryNotExisted)
        {
            /* 如果不存在Hash表项，则插入1个新的Hash表项 */
            ret = GCMS_hash_insert(msgKey, -1);
            if(ret == HashTableDuplicateEntry)
            {
                /* 有重复表项，可能从别的途径插入，重新获取 */
                ret = GCMS_hash_get_t_index(msgKey, &t_index);
            }
        }
        if(ret != HashTableNoError)
        {
            FxLog( LOG_LEVEL_INFO, msgKey, "GCMS_hash_get_t_index ret:%d", ret);
            continue;
        }

        count = 0;
        do
        {
            if(t_index < 0)
            {
                /* 如果未找到线程，则试图获取1个新线程 */
                ret = GCMS_get_new_thread(&t_index);
                if(ret != THREAD_POOL_NO_ERROR)
                {
                    ret = GCMS_get_thread_by_rand(&t_index);
                    if(ret != THREAD_POOL_NO_ERROR)
                    {
                        FxLog( LOG_LEVEL_INFO, msgKey, "GCMS_get_thread_by_rand ret:%d", ret);
                        break;
                    }
                }
            }
            
            ret = GCMS_add_new_task(t_index, taskType, msgKey, event, msg);
            if(ret == THREAD_POOL_NO_ERROR)
            {
                /* 将t_index更新到hash表中 */
                ret = GCMS_hash_update_t_index(msgKey, t_index);
                if(ret != HashTableNoError)
                {
                    FxLog( LOG_LEVEL_INFO, msgKey, "GCMS_hash_update_t_index ret:%d", ret);
                }
                break;
            }

            FxLog( LOG_LEVEL_INFO, msgKey, "GCMS_add_new_task ret:%d", ret);
            if(ret != THREAD_POOL_THREAD_IS_FREE)
                break;

            /* 如果失败原因是本线程空闲，则返回重新获取线程 */
            count ++;
            t_index = -1;

            /*
             *  最多循环3次。但是事实上，如果是新获取的线程，肯定不会是free状态，
             *  因此正常情况下最多新获取1次，对于老的线程，是有可能处于free状态的
             */
        } while(count < 3);
    }
}


int GCMSCoreInit(Fxboot *bootcfg, long index)
{
    int ret = 0;

    FxLog( LOG_LEVEL_INFO, GCMS_MODULE_NAME,
           "GCMSManager started, index:[%ld], LogLevel:[%d]",
           index, (int)bootcfg->LogLevel);
  
    // init cfg
    Fx_gethostname(bootcfg->hostname,BOOT_DB_HOST_SIZE);
    bootcfg->pIndex = index;

    /* Timer init */
    ret = BaseTimerinit(100);
    if (0 != ret)
    {
        FxLog(LOG_LEVEL_ERROR, GCMS_MODULE_NAME, "Timerinit failed, ret=%d.",ret);
        exit(-1);
    }

    /* Redis init */
    fxRedisInit(bootcfg->redis_host,bootcfg->redis_user, bootcfg->redis_pass, bootcfg->redis_port);

    // init hash table
    InitGCMSThreadInfoHashTable();

    // int pool
    GCMSCoreDataPoolInit(bootcfg);

    // start thread shedule
    ret = pthread_create(&gGCMSCoreData->distributeSheduleThreadId, NULL, &GCMSDistributeThreadShedule, NULL);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, GCMS_MODULE_NAME, "pthread_create GCMSDistributeThreadShedule error!");
        exit(-1);
    }
    
    // int thread pool
    ret = GCMS_thread_pool_init((void *)&GCMSThreadRuningMain, (void *)&GCMSThreadRuningFree);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, GCMS_MODULE_NAME, "call_record_upload_thread_pool_init error!");
        exit(-1);
    }   

    // init mq
    GCMSCoreMqInit(bootcfg);

    // mq callback register
    GCMSMqCallbackRegister(bootcfg);

    return 0;
}

