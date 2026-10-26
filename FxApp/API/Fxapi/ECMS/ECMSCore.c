#include "ECMSCore.h"
#include "ECMSHashTable.h"
#include "BaseDefinition.h"
#include "ECMSWorkProcess.h"
#include "thread_pool.h"
#include "ECMSTimerProcess.h"
#include "hash_list.h"
#include "ECMSThreadRunning.h"

//#include <uuid/uuid.h>

ECMSCoreData *gECMSCoreData;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
typedef struct __ECMS_node_list__
{
    struct list_head node;
    int              taskType;
    char             msgKey[MAX_BUF_LENGTH_64];
    int              event;
    fx_msg_t         *msg;
}ECMSNodeList;
static struct list_head head_msg_notify = {
    &(head_msg_notify), &(head_msg_notify)
};

ECMSCoreData    * ECMSCoreDataGet()
{
    return gECMSCoreData;
}

static void ECMSCoreDataPoolInit(Fxboot *bootcfg)
{
    int i = 0;
    gECMSCoreData = NULL;
    gECMSCoreData = (ECMSCoreData *)malloc(sizeof(ECMSCoreData));
    memset(gECMSCoreData, 0, sizeof(ECMSCoreData));
    gECMSCoreData->bootcfg = bootcfg;
}

static void ECMSCoreMqInit(Fxboot *bootcfg)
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

static int ECMSMqCallbackFunc(int type, const void *mes_key, const void *mes, const char *from, const char *to, const void *user_data)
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

    return ECMSDistributeThreadWithLock(TASK_TYPE_OutMsg,msgKey,0,msg);
}


static int ECMSMqCallbackRegister(Fxboot *bootcfg)
{
    int array_num = 0, ret = 0, area_id = 0;
    long i = 0;

    area_id = bootcfg->areaId;

    array_num = sizeof(gECMSCoreData->func_array) / sizeof(channel_func_t);

    for (i = 0; i < array_num; ++i)
    {
        if (0 == i)
        {
            ECMSGlobalInsideChannelGet(area_id, gECMSCoreData->func_array[i].channel_name);       
            gECMSCoreData->isMsgFromGlobal[i] = TRUE;
            gECMSCoreData->func_array[i].user_ptr = (void *)&gECMSCoreData->isMsgFromGlobal[i];
            gECMSCoreData->func_array[i].running_state = TRUE;            
            pthread_mutex_init(&gECMSCoreData->func_array[i].stateMutex, NULL);
        }
        else if (1 == i)
        {
            ECMSSpecInsideChannelGet(area_id, gECMSCoreData->func_array[i].channel_name, bootcfg->pIndex);    
            gECMSCoreData->isMsgFromGlobal[i] = FALSE;
            gECMSCoreData->func_array[i].user_ptr = (void *)&gECMSCoreData->isMsgFromGlobal[i];
            gECMSCoreData->func_array[i].running_state = TRUE;            
            pthread_mutex_init(&gECMSCoreData->func_array[i].stateMutex, NULL);
        }

        gECMSCoreData->func_array[i].func = &ECMSMqCallbackFunc;

        FxLog( LOG_LEVEL_INFO, "",
               "ECMSManager register %s running_state= %d.",
               gECMSCoreData->func_array[i].channel_name, gECMSCoreData->func_array[i].running_state);

        ret = CallCenterCallbackRegister(1, &gECMSCoreData->func_array[i], 1, FxGetMqServerId());
    }

    return ret;
}

static int ECMSDistributeThreadEnqueue(int taskType,char *msgKey, int event,fx_msg_t *msg)
{
    ECMSNodeList *p = (ECMSNodeList *)malloc(sizeof(ECMSNodeList));
    INIT_LIST_HEAD(&(p->node));
    p->msg = msg;
    p->taskType = taskType;
    FX_strncpy(p->msgKey, msgKey, sizeof(p->msgKey));
    p->event = event;
    list_add_tail(&(p->node), &head_msg_notify);
    return 0;
}

static void* ECMSDistributeThreadDequeue()
{
    struct list_head *p = head_msg_notify.next;
    void *ret = NULL;
    if (list_empty(&head_msg_notify)){
        return NULL;
    }
    list_del(p);
    return p;
}

int ECMSDistributeThreadWithLock(int taskType,char *msgKey, int event, fx_msg_t *msg)
{
    pthread_mutex_lock(&mutex);   
    ECMSDistributeThreadEnqueue(taskType,msgKey,event,msg);
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex); 
    return 0;
}

static void *ECMSDistributeThreadShedule(void *para)
{
    ECMSNodeList *node = NULL;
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
        while ((node = ECMSDistributeThreadDequeue()) == NULL){
            pthread_cond_wait(&cond, &mutex);
        }
        pthread_mutex_unlock(&mutex);
        taskType = node->taskType;
        event    = node->event;
        msg      = node->msg;
        FX_strncpy(msgKey, node->msgKey, sizeof(msgKey));
        free(node);

        FxLog( LOG_LEVEL_INFO, msgKey,
               "ECMS_shedule --- taskType:%d.",taskType);
        
        t_index = -1;
        
        /* 从hash表获取线程t_index值 */
        ret = ECMS_hash_get_t_index(msgKey, &t_index);
        if(ret == HashTableEntryNotExisted)
        {
            /* 如果不存在Hash表项，则插入1个新的Hash表项 */
            ret = ECMS_hash_insert(msgKey, -1);
            if(ret == HashTableDuplicateEntry)
            {
                /* 有重复表项，可能从别的途径插入，重新获取 */
                ret = ECMS_hash_get_t_index(msgKey, &t_index);
            }
        }
        if(ret != HashTableNoError)
        {
            FxLog( LOG_LEVEL_INFO, msgKey, "ECMS_hash_get_t_index ret:%d", ret);
            continue;
        }

        count = 0;
        do
        {
            if(t_index < 0)
            {
                /* 如果未找到线程，则试图获取1个新线程 */
                ret = ECMS_get_new_thread(&t_index);
                if(ret != THREAD_POOL_NO_ERROR)
                {
                    ret = ECMS_get_thread_by_rand(&t_index);
                    if(ret != THREAD_POOL_NO_ERROR)
                    {
                        FxLog( LOG_LEVEL_INFO, msgKey, "ECMS_get_thread_by_rand ret:%d", ret);
                        break;
                    }
                }
            }
            
            ret = ECMS_add_new_task(t_index, taskType, msgKey, event, msg);
            if(ret == THREAD_POOL_NO_ERROR)
            {
                /* 将t_index更新到hash表中 */
                ret = ECMS_hash_update_t_index(msgKey, t_index);
                if(ret != HashTableNoError)
                {
                    FxLog( LOG_LEVEL_INFO, msgKey, "ECMS_hash_update_t_index ret:%d", ret);
                }
                break;
            }

            FxLog( LOG_LEVEL_INFO, msgKey, "ECMS_add_new_task ret:%d", ret);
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


static void *ECMSSuperEnterpriseCheckThread(void *para)
{
    DB_FX_SUPER_ENTERPRISE *pDbSuperEnterprise = NULL;
    int count = 0, i = 0;
    char ECMSKey[64] = {0};
    char specIntId[MAX_BUF_LENGTH_128] = {0};
    ECMSCoreData    *gCoreData =ECMSCoreDataGet();
    
    fxRedisCacheChannelDataFlushdb(REDIS_DB_ECMS_MQ);

    // 刚启动服务需要延时一段时间
    sleep(30);

    pthread_detach(pthread_self());
    while(TRUE)
    {
        DbAccessSuperEnterpriseGet(&pDbSuperEnterprise, &count);

        for(i = 0;i < count;i++)
        {
            snprintf(ECMSKey, sizeof(ECMSKey),"ec_%lu", pDbSuperEnterprise[i].id);        
            if(pDbSuperEnterprise[i].status)
            {
                // 超级企业状态 启动            
                fxRedisCacheChannelDataGet(REDIS_DB_ECMS_MQ, ECMSKey, specIntId);
                if('\0' == specIntId[0])
                {
                    ECMSGlobalInsideChannelGet(gCoreData->bootcfg->areaId, specIntId);

                    // 通知检查超级企业状态 superEnterprise  KA status=1
                    ECMSSendToECMS(ECMSKey, specIntId, TRUE);
                }
            }
            else
            {
                // 超级企业状态 停止
                fxRedisCacheChannelDataGet(REDIS_DB_ECMS_MQ, ECMSKey, specIntId);
                if('\0' != specIntId[0])
                {
                    // 通知检查超级企业状态 superEnterprise  KA status=0                
                    ECMSSendToECMS(ECMSKey, specIntId, TRUE);
                }
            }        
        }

        specIntId[0] = '\0';
        count = 0;
        FREE_IF_NOT_NULL(pDbSuperEnterprise);
        sleep(300);
    }
}

int ECMSCoreInit(Fxboot *bootcfg, long index)
{
    int ret = 0;

    FxLog( LOG_LEVEL_INFO, ECMS_MODULE_NAME,
           "ECMSManager started, index:[%ld], LogLevel:[%d]",
           index, (int)bootcfg->LogLevel);
  
    // init cfg
    Fx_gethostname(bootcfg->hostname,BOOT_DB_HOST_SIZE);
    bootcfg->pIndex = index;

    /* Timer init */
    ret = BaseTimerinit(100);
    if (0 != ret)
    {
        FxLog(LOG_LEVEL_ERROR, ECMS_MODULE_NAME, "Timerinit failed, ret=%d.",ret);
        exit(-1);
    }

    /* Redis init */
    fxRedisInit(bootcfg->redis_host,bootcfg->redis_user, bootcfg->redis_pass, bootcfg->redis_port);

    // init hash table
    InitECMSThreadInfoHashTable();

    // int pool
    ECMSCoreDataPoolInit(bootcfg);

    // start thread shedule
    ret = pthread_create(&gECMSCoreData->distributeSheduleThreadId, NULL, &ECMSDistributeThreadShedule, NULL);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, ECMS_MODULE_NAME, "pthread_create ECMSDistributeThreadShedule error!");
        exit(-1);
    }
    
    // int thread pool
    ret = ECMS_thread_pool_init((void *)&ECMSThreadRuningMain, (void *)&ECMSThreadRuningFree);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, ECMS_MODULE_NAME, "call_record_upload_thread_pool_init error!");
        exit(-1);
    }   

    // init mq
    ECMSCoreMqInit(bootcfg);

    // mq callback register
    ECMSMqCallbackRegister(bootcfg);

    // 9999 获取操作超级企业表启用列表， 多进程    ECMS，考虑获取进程号index获取对应启用列表数组下标
    pthread_create(&gECMSCoreData->superEnterpriseCheckThreadId, NULL, &ECMSSuperEnterpriseCheckThread, NULL);

    return 0;
}

