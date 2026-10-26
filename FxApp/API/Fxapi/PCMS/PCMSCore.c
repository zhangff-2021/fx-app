#include "PCMSCore.h"
#include "PCMSHashTable.h"
#include "BaseDefinition.h"
#include "PCMSWorkProcess.h"
#include "thread_pool.h"
#include "PCMSTimerProcess.h"
#include "hash_list.h"
#include "PCMSThreadRunning.h"

//#include <uuid/uuid.h>

PCMSCoreData *gPCMSCoreData;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
typedef struct __PCMS_node_list__
{
    struct list_head node;
    int              taskType;
    char             msgKey[MAX_BUF_LENGTH_64];
    int              event;
    fx_msg_t         *msg;
}PCMSNodeList;
static struct list_head head_msg_notify = {
    &(head_msg_notify), &(head_msg_notify)
};

PCMSCoreData    * PCMSCoreDataGet()
{
    return gPCMSCoreData;
}

static void PCMSCoreDataPoolInit(Fxboot *bootcfg)
{
    int i = 0;
    gPCMSCoreData = NULL;
    gPCMSCoreData = (PCMSCoreData *)malloc(sizeof(PCMSCoreData));
    memset(gPCMSCoreData, 0, sizeof(PCMSCoreData));
    gPCMSCoreData->bootcfg = bootcfg;
}

static void PCMSCoreMqInit(Fxboot *bootcfg)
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

static int PCMSMqCallbackFunc(int type, const void *mes_key, const void *mes, const char *from, const char *to, const void *user_data)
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

    return PCMSDistributeThreadWithLock(TASK_TYPE_OutMsg,msgKey,0,msg);
}


static int PCMSMqCallbackRegister(Fxboot *bootcfg)
{
    int array_num = 0, ret = 0, area_id = 0;
    long i = 0;

    area_id = bootcfg->areaId;

    array_num = sizeof(gPCMSCoreData->func_array) / sizeof(channel_func_t);

    for (i = 0; i < array_num; ++i)
    {
        if (0 == i)
        {
            PCMSGlobalChannelGet(area_id, gPCMSCoreData->func_array[i].channel_name);
            gPCMSCoreData->isMsgFromGlobal[i] = TRUE;
            gPCMSCoreData->func_array[i].user_ptr = (void *)&gPCMSCoreData->isMsgFromGlobal[i];
            gPCMSCoreData->func_array[i].running_state = TRUE;       
            pthread_mutex_init(&gPCMSCoreData->func_array[i].stateMutex, NULL);
        }
        else if (1 == i)
        {
            PCMSSpecChannelGet(area_id, gPCMSCoreData->func_array[i].channel_name,bootcfg->pIndex);       
            gPCMSCoreData->isMsgFromGlobal[i] = FALSE;
            gPCMSCoreData->func_array[i].user_ptr = (void *)&gPCMSCoreData->isMsgFromGlobal[i];
            gPCMSCoreData->func_array[i].running_state = TRUE;            
            pthread_mutex_init(&gPCMSCoreData->func_array[i].stateMutex, NULL);
        }

        gPCMSCoreData->func_array[i].func = &PCMSMqCallbackFunc;

        FxLog( LOG_LEVEL_INFO, "",
               "PCMSManager register %s running_state= %d.",
               gPCMSCoreData->func_array[i].channel_name, gPCMSCoreData->func_array[i].running_state);

        ret = CallCenterCallbackRegister(1, &gPCMSCoreData->func_array[i], 1, FxGetMqServerId());
    }

    return ret;
}

static int PCMSDistributeThreadEnqueue(int taskType,char *msgKey, int event,fx_msg_t *msg)
{
    PCMSNodeList *p = (PCMSNodeList *)malloc(sizeof(PCMSNodeList));
    INIT_LIST_HEAD(&(p->node));
    p->msg = msg;
    p->taskType = taskType;
    FX_strncpy(p->msgKey, msgKey, sizeof(p->msgKey));
    p->event = event;
    list_add_tail(&(p->node), &head_msg_notify);
    return 0;
}

static void* PCMSDistributeThreadDequeue()
{
    struct list_head *p = head_msg_notify.next;
    void *ret = NULL;
    if (list_empty(&head_msg_notify)){
        return NULL;
    }
    list_del(p);
    return p;
}

int PCMSDistributeThreadWithLock(int taskType,char *msgKey, int event, fx_msg_t *msg)
{
    pthread_mutex_lock(&mutex);   
    PCMSDistributeThreadEnqueue(taskType,msgKey,event,msg);
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex); 
    return 0;
}

static void *PCMSDistributeThreadShedule(void *para)
{
    PCMSNodeList *node = NULL;
    int ret = 0;
    int t_index;
    int count, taskType, event;
    char msgKey[MAX_BUF_LENGTH_64] ={0};
    fx_msg_t *msg = NULL;
    
    pthread_detach(pthread_self());
    while(TRUE)
    {   
        node = NULL;
        pthread_mutex_lock(&mutex);
        while ((node = PCMSDistributeThreadDequeue()) == NULL){
            pthread_cond_wait(&cond, &mutex);
        }
        pthread_mutex_unlock(&mutex);
        taskType = node->taskType;
        event    = node->event;
        msg      = node->msg;
        FX_strncpy(msgKey, node->msgKey, sizeof(msgKey));
        free(node);

        FxLog( LOG_LEVEL_INFO, msgKey,
               "PCMS_shedule --- taskType:%d.",taskType);
        
        t_index = -1;
        
        ret = PCMS_hash_get_t_index(msgKey, &t_index);
        if(ret == HashTableEntryNotExisted)
        {
            ret = PCMS_hash_insert(msgKey, -1);
            if(ret == HashTableDuplicateEntry)
            {
                ret = PCMS_hash_get_t_index(msgKey, &t_index);
            }
        }
        if(ret != HashTableNoError)
        {
            FxLog( LOG_LEVEL_INFO, msgKey, "PCMS_hash_get_t_index ret:%d", ret);
            continue;
        }

        count = 0;
        do
        {
            if(t_index < 0)
            {
                ret = PCMS_get_new_thread(&t_index);
                if(ret != THREAD_POOL_NO_ERROR)
                {
                    ret = PCMS_get_thread_by_rand(&t_index);
                    if(ret != THREAD_POOL_NO_ERROR)
                    {
                        FxLog( LOG_LEVEL_INFO, msgKey, "PCMS_get_thread_by_rand ret:%d", ret);
                        break;
                    }
                }
            }
            
            ret = PCMS_add_new_task(t_index, taskType, msgKey, event, msg);
            if(ret == THREAD_POOL_NO_ERROR)
            {
                ret = PCMS_hash_update_t_index(msgKey, t_index);
                if(ret != HashTableNoError)
                {
                    FxLog( LOG_LEVEL_INFO, msgKey, "PCMS_hash_update_t_index ret:%d", ret);
                }
                break;
            }

            FxLog( LOG_LEVEL_INFO, msgKey, "PCMS_add_new_task ret:%d", ret);
            if(ret != THREAD_POOL_THREAD_IS_FREE)
                break;
            count ++;
            t_index = -1;
        } while(count < 3);
    }
}


int PCMSCoreInit(Fxboot *bootcfg, long index)
{
    int ret = 0;

    FxLog( LOG_LEVEL_INFO, PCMS_MODULE_NAME,
           "PCMSManager started, index:[%ld], LogLevel:[%d]",
           index, (int)bootcfg->LogLevel);
  
    // init cfg
    Fx_gethostname(bootcfg->hostname,BOOT_DB_HOST_SIZE);
    bootcfg->pIndex = index;

    /* Timer init */
    ret = BaseTimerinit(100);
    if (0 != ret)
    {
        FxLog(LOG_LEVEL_ERROR, PCMS_MODULE_NAME, "Timerinit failed, ret=%d.",ret);
        exit(-1);
    }

    /* Redis init */
    fxRedisInit(bootcfg->redis_host,bootcfg->redis_user, bootcfg->redis_pass, bootcfg->redis_port);

    // init hash table
    InitPCMSThreadInfoHashTable();

    // int pool
    PCMSCoreDataPoolInit(bootcfg);

    // start thread shedule
    ret = pthread_create(&gPCMSCoreData->distributeSheduleThreadId, NULL, &PCMSDistributeThreadShedule, NULL);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, PCMS_MODULE_NAME, "pthread_create PCMSDistributeThreadShedule error!");
        exit(-1);
    }
    
    // int thread pool
    ret = PCMS_thread_pool_init((void *)&PCMSThreadRuningMain, (void *)&PCMSThreadRuningFree);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, PCMS_MODULE_NAME, "call_record_upload_thread_pool_init error!");
        exit(-1);
    }   

    // init mq
    PCMSCoreMqInit(bootcfg);

    // mq callback register
    PCMSMqCallbackRegister(bootcfg);

    return 0;
}

