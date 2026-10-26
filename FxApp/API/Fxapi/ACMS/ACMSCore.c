#include "ACMSCore.h"
#include "ACMSHashTable.h"
#include "BaseDefinition.h"
#include "ACMSWorkProcess.h"
#include "thread_pool.h"
#include "ACMSTimerProcess.h"
#include "hash_list.h"
#include "ACMSThreadRunning.h"

//#include <uuid/uuid.h>

ACMSCoreData *gACMSCoreData;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
typedef struct __ACMS_node_list__
{
    struct list_head node;
    int              taskType;
    char             msgKey[MAX_BUF_LENGTH_64];
    int              event;
    fx_msg_t         *msg;
}ACMSNodeList;
static struct list_head head_msg_notify = {
    &(head_msg_notify), &(head_msg_notify)
};

ACMSCoreData    * ACMSCoreDataGet()
{
    return gACMSCoreData;
}

static void ACMSCoreDataPoolInit(Fxboot *bootcfg)
{
    int i = 0;
    gACMSCoreData = NULL;
    gACMSCoreData = (ACMSCoreData *)malloc(sizeof(ACMSCoreData));
    memset(gACMSCoreData, 0, sizeof(ACMSCoreData));
    gACMSCoreData->bootcfg = bootcfg;
}

static void ACMSCoreMqInit(Fxboot *bootcfg)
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

static int ACMSMqCallbackFunc(int type, const void *mes_key, const void *mes, const char *from, const char *to, const void *user_data)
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

    return ACMSDistributeThreadWithLock(TASK_TYPE_OutMsg,msgKey,0,msg);
}


static int ACMSMqCallbackRegister(Fxboot *bootcfg)
{
    int array_num = 0, ret = 0, area_id = 0;
    long i = 0;

    area_id = bootcfg->areaId;

    array_num = sizeof(gACMSCoreData->func_array) / sizeof(channel_func_t);

    for (i = 0; i < array_num; ++i)
    {
        if (0 == i)
        {
            ACMSGlobalChannelGet(area_id, gACMSCoreData->func_array[i].channel_name);
            gACMSCoreData->isMsgFromGlobal[i] = TRUE;
            gACMSCoreData->func_array[i].user_ptr = (void *)&gACMSCoreData->isMsgFromGlobal[i];
            gACMSCoreData->func_array[i].running_state = TRUE;       
            pthread_mutex_init(&gACMSCoreData->func_array[i].stateMutex, NULL);
        }
        else if (2 == i)
        {
            ACMSSpecChannelGet(area_id, gACMSCoreData->func_array[i].channel_name,bootcfg->pIndex);       
            gACMSCoreData->isMsgFromGlobal[i] = FALSE;
            gACMSCoreData->func_array[i].user_ptr = (void *)&gACMSCoreData->isMsgFromGlobal[i];
            gACMSCoreData->func_array[i].running_state = TRUE;            
            pthread_mutex_init(&gACMSCoreData->func_array[i].stateMutex, NULL);
        }
        else if (1 == i)
        {
            ACMSGlobalInsideChannelGet(area_id, gACMSCoreData->func_array[i].channel_name);       
            gACMSCoreData->isMsgFromGlobal[i] = TRUE;
            gACMSCoreData->func_array[i].user_ptr = (void *)&gACMSCoreData->isMsgFromGlobal[i];
            gACMSCoreData->func_array[i].running_state = TRUE;            
            pthread_mutex_init(&gACMSCoreData->func_array[i].stateMutex, NULL);
        }
        else if (3 == i)
        {
            ACMSSpecInsideChannelGet(area_id, gACMSCoreData->func_array[i].channel_name, bootcfg->pIndex);    
            gACMSCoreData->isMsgFromGlobal[i] = FALSE;
            gACMSCoreData->func_array[i].user_ptr = (void *)&gACMSCoreData->isMsgFromGlobal[i];
            gACMSCoreData->func_array[i].running_state = TRUE;            
            pthread_mutex_init(&gACMSCoreData->func_array[i].stateMutex, NULL);
        }

        gACMSCoreData->func_array[i].func = &ACMSMqCallbackFunc;

        FxLog( LOG_LEVEL_INFO, "",
               "ACMSManager register %s running_state= %d.",
               gACMSCoreData->func_array[i].channel_name, gACMSCoreData->func_array[i].running_state);

        ret = CallCenterCallbackRegister(1, &gACMSCoreData->func_array[i], 1, FxGetMqServerId());
    }

    return ret;
}

static int ACMSDistributeThreadEnqueue(int taskType,char *msgKey, int event,fx_msg_t *msg)
{
    ACMSNodeList *p = (ACMSNodeList *)malloc(sizeof(ACMSNodeList));
    INIT_LIST_HEAD(&(p->node));
    p->msg = msg;
    p->taskType = taskType;
    FX_strncpy(p->msgKey, msgKey, sizeof(p->msgKey));
    p->event = event;
    list_add_tail(&(p->node), &head_msg_notify);
    return 0;
}

static void* ACMSDistributeThreadDequeue()
{
    struct list_head *p = head_msg_notify.next;
    void *ret = NULL;
    if (list_empty(&head_msg_notify)){
        return NULL;
    }
    list_del(p);
    return p;
}

int ACMSDistributeThreadWithLock(int taskType,char *msgKey, int event, fx_msg_t *msg)
{
    pthread_mutex_lock(&mutex);   
    ACMSDistributeThreadEnqueue(taskType,msgKey,event,msg);
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex); 
    return 0;
}

static void *ACMSDistributeThreadShedule(void *para)
{
    ACMSNodeList *node = NULL;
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
        while ((node = ACMSDistributeThreadDequeue()) == NULL){
            pthread_cond_wait(&cond, &mutex);
        }
        pthread_mutex_unlock(&mutex);
        taskType = node->taskType;
        event    = node->event;
        msg      = node->msg;
        FX_strncpy(msgKey, node->msgKey, sizeof(msgKey));
        free(node);

        FxLog( LOG_LEVEL_INFO, msgKey,
               "ACMS_shedule --- taskType:%d.",taskType);
        
        t_index = -1;
        
        /* 从hash表获取线程t_index值 */
        ret = ACMS_hash_get_t_index(msgKey, &t_index);
        if(ret == HashTableEntryNotExisted)
        {
            /* 如果不存在Hash表项，则插入1个新的Hash表项 */
            ret = ACMS_hash_insert(msgKey, -1);
            if(ret == HashTableDuplicateEntry)
            {
                /* 有重复表项，可能从别的途径插入，重新获取 */
                ret = ACMS_hash_get_t_index(msgKey, &t_index);
            }
        }
        if(ret != HashTableNoError)
        {
            FxLog( LOG_LEVEL_INFO, msgKey, "ACMS_hash_get_t_index ret:%d", ret);
            continue;
        }

        count = 0;
        do
        {
            if(t_index < 0)
            {
                /* 如果未找到线程，则试图获取1个新线程 */
                ret = ACMS_get_new_thread(&t_index);
                if(ret != THREAD_POOL_NO_ERROR)
                {
                    ret = ACMS_get_thread_by_rand(&t_index);
                    if(ret != THREAD_POOL_NO_ERROR)
                    {
                        FxLog( LOG_LEVEL_INFO, msgKey, "ACMS_get_thread_by_rand ret:%d", ret);
                        break;
                    }
                }
            }
            
            ret = ACMS_add_new_task(t_index, taskType, msgKey, event, msg);
            if(ret == THREAD_POOL_NO_ERROR)
            {
                /* 将t_index更新到hash表中 */
                ret = ACMS_hash_update_t_index(msgKey, t_index);
                if(ret != HashTableNoError)
                {
                    FxLog( LOG_LEVEL_INFO, msgKey, "ACMS_hash_update_t_index ret:%d", ret);
                }
                break;
            }

            FxLog( LOG_LEVEL_INFO, msgKey, "ACMS_add_new_task ret:%d", ret);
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


int ACMSCoreInit(Fxboot *bootcfg, long index)
{
    int ret = 0;

    FxLog( LOG_LEVEL_INFO, ACMS_MODULE_NAME,
           "ACMSManager started, index:[%ld], LogLevel:[%d], areaId:%d, redis:[%s %s %s %d]",
           index, (int)bootcfg->LogLevel,bootcfg->areaId,
           bootcfg->redis_host,bootcfg->redis_user, bootcfg->redis_pass, bootcfg->redis_port);
  
    // init cfg
    Fx_gethostname(bootcfg->hostname,BOOT_DB_HOST_SIZE);
    bootcfg->pIndex = index;

    /* Timer init */
    ret = BaseTimerinit(100);
    if (0 != ret)
    {
        FxLog(LOG_LEVEL_ERROR, ACMS_MODULE_NAME, "Timerinit failed, ret=%d.",ret);
        exit(-1);
    }

    /* Redis init */
    fxRedisInit(bootcfg->redis_host,bootcfg->redis_user, bootcfg->redis_pass, bootcfg->redis_port);

    // init hash table
    InitACMSThreadInfoHashTable();

    // int pool
    ACMSCoreDataPoolInit(bootcfg);

    // start thread shedule
    ret = pthread_create(&gACMSCoreData->distributeSheduleThreadId, NULL, &ACMSDistributeThreadShedule, NULL);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, ACMS_MODULE_NAME, "pthread_create ACMSDistributeThreadShedule error!");
        exit(-1);
    }
    
    // int thread pool
    ret = ACMS_thread_pool_init((void *)&ACMSThreadRuningMain, (void *)&ACMSThreadRuningFree);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, ACMS_MODULE_NAME, "call_record_upload_thread_pool_init error!");
        exit(-1);
    }   

    // init mq
    ACMSCoreMqInit(bootcfg);

    // mq callback register
    ACMSMqCallbackRegister(bootcfg);

    return 0;
}

