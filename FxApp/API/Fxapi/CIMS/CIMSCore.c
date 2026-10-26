#include "CIMSCore.h"
#include "CIMSHashTable.h"
#include "BaseDefinition.h"
#include "CIMSWorkProcess.h"
#include "thread_pool.h"
#include "CIMSTimerProcess.h"
#include "hash_list.h"
#include "CIMSThreadRunning.h"

//#include <uuid/uuid.h>

CIMSCoreData *gCIMSCoreData;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
typedef struct __CIMS_node_list__
{
    struct list_head node;
    int              taskType;
    char             msgKey[MAX_BUF_LENGTH_64];
    int              event;
    fx_msg_t         *msg;
}CIMSNodeList;
static struct list_head head_msg_notify = {
    &(head_msg_notify), &(head_msg_notify)
};

CIMSCoreData    * CIMSCoreDataGet()
{
    return gCIMSCoreData;
}

static void CIMSCoreDataPoolInit(Fxboot *bootcfg)
{
    int i = 0;
    gCIMSCoreData = NULL;
    gCIMSCoreData = (CIMSCoreData *)malloc(sizeof(CIMSCoreData));
    memset(gCIMSCoreData, 0, sizeof(CIMSCoreData));
    gCIMSCoreData->bootcfg = bootcfg;
}

static void CIMSCoreMqInit(Fxboot *bootcfg)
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

static int CIMSMqCallbackFunc(int type, const void *mes_key, const void *mes, const char *from, const char *to, const void *user_data)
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

    return CIMSDistributeThreadWithLock(TASK_TYPE_OutMsg,msgKey,0,msg);
}


static int CIMSMqCallbackRegister(Fxboot *bootcfg)
{
    int array_num = 0, ret = 0, area_id = 0;
    long i = 0;

    area_id = bootcfg->areaId;

    array_num = sizeof(gCIMSCoreData->func_array) / sizeof(channel_func_t);

    for (i = 0; i < array_num; ++i)
    {
        if (0 == i)
        {
            CIMSGlobalChannelGet(area_id, gCIMSCoreData->func_array[i].channel_name);       
            gCIMSCoreData->isMsgFromGlobal[i] = TRUE;
            gCIMSCoreData->func_array[i].user_ptr = (void *)&gCIMSCoreData->isMsgFromGlobal[i];
            gCIMSCoreData->func_array[i].running_state = TRUE;            
            pthread_mutex_init(&gCIMSCoreData->func_array[i].stateMutex, NULL);
        }
        else if (1 == i)
        {
            CIMSSpecChannelGet(area_id, gCIMSCoreData->func_array[i].channel_name, bootcfg->pIndex);    
            gCIMSCoreData->isMsgFromGlobal[i] = FALSE;
            gCIMSCoreData->func_array[i].user_ptr = (void *)&gCIMSCoreData->isMsgFromGlobal[i];
            gCIMSCoreData->func_array[i].running_state = TRUE;            
            pthread_mutex_init(&gCIMSCoreData->func_array[i].stateMutex, NULL);
        }

        gCIMSCoreData->func_array[i].func = &CIMSMqCallbackFunc;

        FxLog( LOG_LEVEL_INFO, "",
               "CIMSManager register %s running_state= %d.",
               gCIMSCoreData->func_array[i].channel_name, gCIMSCoreData->func_array[i].running_state);

        ret = CallCenterCallbackRegister(1, &gCIMSCoreData->func_array[i], 1, FxGetMqServerId());
    }

    return ret;
}

static int CIMSDistributeThreadEnqueue(int taskType,char *msgKey, int event,fx_msg_t *msg)
{
    CIMSNodeList *p = (CIMSNodeList *)malloc(sizeof(CIMSNodeList));
    INIT_LIST_HEAD(&(p->node));
    p->msg = msg;
    p->taskType = taskType;
    FX_strncpy(p->msgKey, msgKey, sizeof(p->msgKey));
    p->event = event;
    list_add_tail(&(p->node), &head_msg_notify);
    return 0;
}

static void* CIMSDistributeThreadDequeue()
{
    struct list_head *p = head_msg_notify.next;
    void *ret = NULL;
    if (list_empty(&head_msg_notify)){
        return NULL;
    }
    list_del(p);
    return p;
}

int CIMSDistributeThreadWithLock(int taskType,char *msgKey, int event, fx_msg_t *msg)
{
    pthread_mutex_lock(&mutex);   
    CIMSDistributeThreadEnqueue(taskType,msgKey,event,msg);
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex); 
    return 0;
}

static void *CIMSDistributeThreadShedule(void *para)
{
    CIMSNodeList *node = NULL;
    int ret = 0;
    int t_index;
    int count, taskType, event;
    char msgKey[MAX_BUF_LENGTH_64] ={0};
    fx_msg_t *msg = NULL;
    
    /*
    *(1)¶ÁÈ¡Í¨Öª¶ÓÁĞ»ñÈ¡ÉÏ´«ÏûÏ¢
    *(2)µ÷ÓÃhash¶ÔÓ¦µÄ²Ù×÷
    *(3)¸ù¾İ(2)ÅĞ¶ÏÊÇ·ñĞèÒªnewÉÏ´«Ïß³Ì
    */
    pthread_detach(pthread_self());
    while(TRUE)
    {   
        node = NULL;
        pthread_mutex_lock(&mutex);
        while ((node = CIMSDistributeThreadDequeue()) == NULL){
            pthread_cond_wait(&cond, &mutex);
        }
        pthread_mutex_unlock(&mutex);
        taskType = node->taskType;
        event    = node->event;
        msg      = node->msg;
        FX_strncpy(msgKey, node->msgKey, sizeof(msgKey));
        free(node);

        FxLog( LOG_LEVEL_INFO, msgKey,
               "CIMS_shedule --- taskType:%d.",taskType);
        
        t_index = -1;
        
        /* ´Óhash±í»ñÈ¡Ïß³Ìt_indexÖµ */
        ret = CIMS_hash_get_t_index(msgKey, &t_index);
        if(ret == HashTableEntryNotExisted)
        {
            /* Èç¹û²»´æÔÚHash±íÏî£¬Ôò²åÈë1¸öĞÂµÄHash±íÏî */
            ret = CIMS_hash_insert(msgKey, -1);
            if(ret == HashTableDuplicateEntry)
            {
                /* ÓĞÖØ¸´±íÏî£¬¿ÉÄÜ´Ó±ğµÄÍ¾¾¶²åÈë£¬ÖØĞÂ»ñÈ¡ */
                ret = CIMS_hash_get_t_index(msgKey, &t_index);
            }
        }
        if(ret != HashTableNoError)
        {
            FxLog( LOG_LEVEL_INFO, msgKey, "CIMS_hash_get_t_index ret:%d", ret);
            continue;
        }

        count = 0;
        do
        {
            if(t_index < 0)
            {
                /* Èç¹ûÎ´ÕÒµ½Ïß³Ì£¬ÔòÊÔÍ¼»ñÈ¡1¸öĞÂÏß³Ì */
                ret = CIMS_get_new_thread(&t_index);
                if(ret != THREAD_POOL_NO_ERROR)
                {
                    ret = CIMS_get_thread_by_rand(&t_index);
                    if(ret != THREAD_POOL_NO_ERROR)
                    {
                        FxLog( LOG_LEVEL_INFO, msgKey, "CIMS_get_thread_by_rand ret:%d", ret);
                        break;
                    }
                }
            }
            
            ret = CIMS_add_new_task(t_index, taskType, msgKey, event, msg);
            if(ret == THREAD_POOL_NO_ERROR)
            {
                /* ½«t_index¸üĞÂµ½hash±íÖĞ */
                ret = CIMS_hash_update_t_index(msgKey, t_index);
                if(ret != HashTableNoError)
                {
                    FxLog( LOG_LEVEL_INFO, msgKey, "CIMS_hash_update_t_index ret:%d", ret);
                }
                break;
            }

            FxLog( LOG_LEVEL_INFO, msgKey, "CIMS_add_new_task ret:%d", ret);
            if(ret != THREAD_POOL_THREAD_IS_FREE)
                break;

            /* Èç¹ûÊ§°ÜÔ­ÒòÊÇ±¾Ïß³Ì¿ÕÏĞ£¬Ôò·µ»ØÖØĞÂ»ñÈ¡Ïß³Ì */
            count ++;
            t_index = -1;

            /*
             *  ×î¶àÑ­»·3´Î¡£µ«ÊÇÊÂÊµÉÏ£¬Èç¹ûÊÇĞÂ»ñÈ¡µÄÏß³Ì£¬¿Ï¶¨²»»áÊÇfree×´Ì¬£¬
             *  Òò´ËÕı³£Çé¿öÏÂ×î¶àĞÂ»ñÈ¡1´Î£¬¶ÔÓÚÀÏµÄÏß³Ì£¬ÊÇÓĞ¿ÉÄÜ´¦ÓÚfree×´Ì¬µÄ
             */
        } while(count < 3);
    }
}


int CIMSCoreInit(Fxboot *bootcfg, long index)
{
    int ret = 0;

    FxLog( LOG_LEVEL_INFO, CIMS_MODULE_NAME,
           "CIMSManager started, index:[%ld], LogLevel:[%d]",
           index, (int)bootcfg->LogLevel);
  
    // init cfg
    Fx_gethostname(bootcfg->hostname,BOOT_DB_HOST_SIZE);
    bootcfg->pIndex = index;

    /* Timer init */
    ret = BaseTimerinit(100);
    if (0 != ret)
    {
        FxLog(LOG_LEVEL_ERROR, CIMS_MODULE_NAME, "Timerinit failed, ret=%d.",ret);
        exit(-1);
    }

    /* Redis init */
    fxRedisInit(bootcfg->redis_host,bootcfg->redis_user, bootcfg->redis_pass, bootcfg->redis_port);

    // init hash table
    InitCIMSThreadInfoHashTable();

    // int pool
    CIMSCoreDataPoolInit(bootcfg);

    // start thread shedule
    ret = pthread_create(&gCIMSCoreData->distributeSheduleThreadId, NULL, &CIMSDistributeThreadShedule, NULL);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, CIMS_MODULE_NAME, "pthread_create CIMSDistributeThreadShedule error!");
        exit(-1);
    }
    
    // int thread pool
    ret = CIMS_thread_pool_init((void *)&CIMSThreadRuningMain, (void *)&CIMSThreadRuningFree);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, CIMS_MODULE_NAME, "call_record_upload_thread_pool_init error!");
        exit(-1);
    }   

    // init mq
    CIMSCoreMqInit(bootcfg);

    // mq callback register
    CIMSMqCallbackRegister(bootcfg);

    // 9999 è·å–æ“ä½œè¶…çº§ä¼ä¸šè¡¨å¯ç”¨åˆ—è¡¨ï¼Œ å¤šè¿›ç¨‹  CIMSï¼Œè€ƒè™‘è·å–è¿›ç¨‹å·indexè·å–å¯¹åº”å¯ç”¨åˆ—è¡¨æ•°ç»„ä¸‹æ ‡

    return 0;
}

