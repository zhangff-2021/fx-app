#include "RAMSCore.h"
#include "BaseDefinition.h"
#include "thread_pool.h"
#include "hash_list.h"
#include "BaseCommChannel.h"
#include "Fxapi_respCode.h"
#include "RAMSHashTable.h"
//#include <uuid/uuid.h>

RAMSCoreData *gRAMSCoreData;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
typedef struct __RAMS_node_list__
{
    struct list_head node;
    int              taskType;
    char             msgKey[MAX_BUF_LENGTH_64];
    int              event;
    fx_msg_t         *msg;
}RAMSNodeList;
static struct list_head head_msg_notify = {
    &(head_msg_notify), &(head_msg_notify)
};

RAMSCoreData    * RAMSCoreDataGet()
{
    return gRAMSCoreData;
}

static void RAMSCoreDataPoolInit(Fxboot *bootcfg)
{
    int i = 0;
    gRAMSCoreData = NULL;
    gRAMSCoreData = (RAMSCoreData *)malloc(sizeof(RAMSCoreData));
    memset(gRAMSCoreData, 0, sizeof(RAMSCoreData));
    gRAMSCoreData->bootcfg = bootcfg;
}

static void RAMSCoreMqInit(Fxboot *bootcfg)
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

static int ApiAccessReceiveAndResponse(int server_fd, int conn_fd,
                                                     char *request, int req_len,
                                                     char **response, int *resp_len)
{
    char    *rsp_content = NULL;
    fx_msg_t msgBuf;
    fx_msg_t *msg;
 
    if(NULL == request || 0 == req_len ||  NULL == response || NULL == resp_len)
    {
        RAMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_NO_FAIL, NULL, &rsp_content);
        goto on_return;
    }

    FxLog(LOG_LEVEL_INFO, RAMS_MODULE_NAME, 
          "server_fd:%d conn_fd:%d\n <<< RX from API\n"\
          "========================================\n%s\n\n\n--end msg--\n", 
          server_fd, conn_fd, request);

    memset(&msgBuf, 0x0, sizeof(fx_msg_t));
    
    /* 第1步，解析json，判断消息的合法性           */
    if( 0 != RAMSPaserRecvAPIData(request, &msgBuf))
    {
        RAMSJsonResponseWithoutBody(HTTP_API_RESPONSE_BODY_FORMAT_ERR, NULL, &rsp_content);
        goto on_return;     
    }
    msg = &msgBuf;
    strcpy(msg->msgAddr,gRAMSCoreData->func_array[0].channel_name);

    /* 第2步，根据消息类型，进行不同的处理            */
    switch(msg->msgType)
    {
        case FX_MSG_TYPE_API_TO_ACMS_staffControl:   
        case FX_MSG_TYPE_API_TO_ACMS_staffCallout:
        case FX_MSG_TYPE_API_TO_ACMS_staffAnswer:        
        case FX_MSG_TYPE_API_TO_ACMS_staffRefuse:
        case FX_MSG_TYPE_API_TO_ACMS_staffHangup:
        case FX_MSG_TYPE_TO_ACMS_LOGIN:        
        case FX_MSG_TYPE_TO_ACMS_CALLOUT:
        case FX_MSG_TYPE_TO_ACMS_ANSWER: 
        case FX_MSG_TYPE_TO_ACMS_HANGUP:
        case FX_MSG_TYPE_TO_ACMS_ROBOT_CALLOUT:
        {
            char uuid_str[64] = {0};
            
            fxRedisCacheChannelDataGet(REDIS_DB_ACMS_MQ, msg->msgKey, msg->msgRecvAddr);
            if(msg->msgRecvAddr[0] == '\0')
            {
                ACMSGlobalInsideChannelGet(gRAMSCoreData->bootcfg->areaId, msg->msgRecvAddr);
            }

            CreatRAMSJsonData(msg, msg->data.msg_buf, uuid_str);

            FxLog(LOG_LEVEL_INFO, RAMS_MODULE_NAME, 
                    "msgtype:%d msgKey:%s\n >>> %s to %s\n"\
                    "========================================\n%s\n\n\n--end msg--\n",
                    msg->msgType, msg->msgKey,
                    g_msg_data[msg->msgType].recv_name,
                    msg->msgRecvAddr,
                    msg->data.msg_buf);
            
            CallCenterMQPush(msg->msgType, msg->msgKey, 
                             (const void *)msg->data.msg_buf, msg->msgAddr,
                             msg->msgRecvAddr, FxGetMqServerId());

            RAMS_hash_insert(uuid_str, server_fd, conn_fd);  
            return TRUE;
        }        
        case FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus:         
        case FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus: 
        {
            char uuid_str[64] = {0};
            
            fxRedisCacheChannelDataGet(REDIS_DB_ECMS_MQ, msg->msgKey, msg->msgRecvAddr);
            if(msg->msgRecvAddr[0] == '\0')
            {
                ECMSGlobalInsideChannelGet(gRAMSCoreData->bootcfg->areaId, msg->msgRecvAddr);
            }
            
            CreatRAMSJsonData(msg, msg->data.msg_buf, uuid_str);
            
            FxLog(LOG_LEVEL_INFO, RAMS_MODULE_NAME, 
                    "msgtype:%d msgKey:%s\n >>> %s to %s\n"\
                    "========================================\n%s\n\n\n--end msg--\n",
                    msg->msgType, msg->msgKey,
                    g_msg_data[msg->msgType].recv_name,
                    msg->msgRecvAddr,
                    msg->data.msg_buf);
            
            CallCenterMQPush(msg->msgType, msg->msgKey, 
                             (const void *)msg->data.msg_buf, msg->msgAddr,
                             msg->msgRecvAddr, FxGetMqServerId());
            
            RAMS_hash_insert(uuid_str, server_fd, conn_fd);  
            return TRUE;
        }
        default:
        {
            RAMSJsonResponseWithoutBody(HTTP_API_RESPONSE_BODY_ACTION_FAIL, NULL, &rsp_content);
            goto on_return;
        }
    }

on_return:
    *response = rsp_content;
    *resp_len = strlen(rsp_content);
    return 0;
}

static void *RAMSThreadShedule(void *para)
{
    RAMSThreadPara *tPara = (RAMSThreadPara *)para;
    int ApiMqReceiveId = -1, ret = -1, n = -1;    
    BASE_COMMON_MESSAGE_BUF buf = {0};
    char commFile[64] = {0};
    
    ret = pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);
    if(ret != 0)
    {
        FxLog( LOG_LEVEL_ERROR, RAMS_MODULE_NAME,
               "pthread_setcancelstate failed, ret=%d", ret);
    }
    ret = pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);
    if(ret != 0)
    {
        FxLog( LOG_LEVEL_ERROR, RAMS_MODULE_NAME,
               "pthread_setcanceltype failed, ret=%d", ret);
    }

    ApiAccessServerBootAndLoop(tPara->index, &ApiAccessReceiveAndResponse);
    pthread_exit(NULL);
#if 0
    snprintf(commFile, sizeof(commFile), "%s_%d", FX_API_MQ_QUEUE_MESSAGE_FILE,tPara->index);
    ApiMqReceiveId = FxMessageQueueInit(commFile);
    if(ApiMqReceiveId < 0)
    {
        FxLog(LOG_LEVEL_FATAL, RAMS_MODULE_NAME,
              "msgget %s error: %s", commFile, strerror(errno));
        return ;
    }

    pthread_detach(pthread_self());
    while(TRUE)
    {   
        if (tPara->ThreadExit)
        {
            FxLog( LOG_LEVEL_ERROR, RAMS_MODULE_NAME,
                        "ThreadShedule(index %d) exiting ......",
                        tPara->index);
            return;
        }

        n = FxReadFromMessageQueue(ApiMqReceiveId, &buf, FALSE);
        if(n < 0)
        {
            continue;
        }
        
        FxLog( LOG_LEVEL_DEBUG, RAMS_MODULE_NAME, "RX mes_type: %d msg: %s.", buf.mes_type, buf.mdata);
        switch(buf.mes_type)
        {
            case 0:
            {
                int  ServerId = FxGetMqServerId(), msgType = 0,  i = 0;
                char CCMSMqAddr[128] = {0};
   
                FSGlobalChannelGet(gRAMSCoreData->bootcfg->areaId, CCMSMqAddr);

                for(;i<FX_MSG_TYPE_MAX;i++)
                {
                    if( 0 != g_msg_data[i].state && 
                        NULL != strstr(buf.mdata, g_msg_data[i].msg_name))
                    {
                        msgType = g_msg_data[i].state;
                        break;
                    }
                }

                if(i == FX_MSG_TYPE_MAX)
                {
                    FxLog( LOG_LEVEL_DEBUG, RAMS_MODULE_NAME, "find not msg type failed.");          
                    continue;
                }

                FxLog(LOG_LEVEL_INFO, RAMS_MODULE_NAME, 
                        "msgtype:%d\n >>> %s to %s\n"\
                        "========================================\n%s\n\n\n--end msg--\n",
                        msgType, 
                        g_msg_data[i].recv_name,
                        CCMSMqAddr,
                        buf.mdata);
                
                CallCenterMQPush(msgType, "conf_1565664911", 
                                 (const void *)buf.mdata, "G_CCMS_0:G_CCMS_0",
                                 CCMSMqAddr, ServerId);
                break;
            }
            case FX_MSG_TYPE_TO_ACMS_LOGIN:            
            case FX_MSG_TYPE_TO_ACMS_CALLOUT:            
            case FX_MSG_TYPE_TO_ACMS_ANSWER:
            case FX_MSG_TYPE_TO_ACMS_HANGUP:
            {
                int  ServerId = FxGetMqServerId(), msgType = buf.mes_type;
                char ACMSMqAddr[128] = {0};
                char msgKey[64] = {0};
                char *k= strstr(buf.mdata, FX_JSON_ACC_NUMBER), *k1=NULL;

                if(k!=NULL)
                    k1= strstr(k+14, "\"");

                if(k1!=NULL)
                    snprintf(msgKey, sizeof(msgKey), "%.*s", (int)(k1-k-14), k+14);
                    
                fxRedisCacheChannelDataGet(REDIS_DB_ACMS_MQ, msgKey, ACMSMqAddr);
                if(ACMSMqAddr[0] == '\0')
                {
                    ACMSGlobalChannelGet(gRAMSCoreData->bootcfg->areaId, ACMSMqAddr);
                }

                FxLog(LOG_LEVEL_INFO, RAMS_MODULE_NAME, 
                        "msgtype:%d msgKey:%s\n >>> %s to %s\n"\
                        "========================================\n%s\n\n\n--end msg--\n",
                        msgType, msgKey,
                        g_msg_data[msgType].recv_name,
                        ACMSMqAddr,
                        buf.mdata);
                
                CallCenterMQPush(msgType, msgKey, 
                                 (const void *)buf.mdata, "G_ACMS_0:G_ACMS_0",
                                 ACMSMqAddr, ServerId);                
                break;
            }
        }
    }
#endif
}

static int RAMSMqCallbackFunc(int type, const void *mes_key, const void *mes, const char *from, const char *to, const void *user_data)
{    
    char *msg = (char *)mes;
    char *msgKey = (char *)mes_key;

    FxLog(LOG_LEVEL_INFO, msgKey, 
          "mesKey:%s msgType:%d msgRecvAddr:%s\n <<< RX from %s\n"\
          "========================================\n%s\n\n\n--end msg--\n", 
          msgKey, type, to, from,(char *)msg);
    RAMSThreadInfoStoreData storeData;

    if( 0 != RAMS_hash_get_data(msgKey, &storeData))
    {
        FxLog(LOG_LEVEL_ERROR, msgKey, "MQ callback timeout, error!");
        return 0;
    }

    ApiBaseCommChannelAsyncWriteBack(storeData.pRAMSControl->server_fd, storeData.pRAMSControl->conn_fd, 
                                     msg, strlen(msg));
    RAMS_hash_delete(msgKey);
    return 0;
}

static int RAMSMqCallbackRegister(Fxboot *bootcfg)
{
    int array_num = 0, ret = 0, area_id = 0;
    long i = 0;

    area_id = bootcfg->areaId;

    array_num = sizeof(gRAMSCoreData->func_array) / sizeof(channel_func_t);

    for (i = 0; i < array_num; ++i)
    {
        RAMSSpecChannelGet(area_id, gRAMSCoreData->func_array[i].channel_name, bootcfg->pIndex, i); 
        gRAMSCoreData->func_array[i].running_state = TRUE;
        gRAMSCoreData->func_array[i].func = &RAMSMqCallbackFunc;

        FxLog( LOG_LEVEL_INFO, "",
               "RAMSManager register %s running_state= %d.",
               gRAMSCoreData->func_array[i].channel_name, gRAMSCoreData->func_array[i].running_state);

        ret = CallCenterCallbackRegister(1, &gRAMSCoreData->func_array[i], 1, FxGetMqServerId());
    }

    return ret;
}

int RAMSCoreInit(Fxboot *bootcfg, long index)
{
    int ret = 0,i = 0;

    FxLog( LOG_LEVEL_INFO, RAMS_MODULE_NAME,
           "RAMSManager started, index:[%ld], LogLevel:[%d]",
           index, (int)bootcfg->LogLevel);
  
    // init cfg
    Fx_gethostname(bootcfg->hostname,BOOT_DB_HOST_SIZE);
    bootcfg->pIndex = index;

    /* Redis init */
    fxRedisInit(bootcfg->redis_host,bootcfg->redis_user, bootcfg->redis_pass, bootcfg->redis_port);

    /* hash init */
    InitRAMSThreadInfoHashTable();

    // int pool
    RAMSCoreDataPoolInit(bootcfg);

    // init mq
    RAMSCoreMqInit(bootcfg);

    // mq callback register
    RAMSMqCallbackRegister(bootcfg);

    // start thread shedule
    for(;i<64;i++)
    {
        gRAMSCoreData->ThreadPara[i].index = i;
        ret = pthread_create(&gRAMSCoreData->ThreadPara[i].tid, NULL, &RAMSThreadShedule, &gRAMSCoreData->ThreadPara[i]);
        if (ret != 0){
            FxLog(LOG_LEVEL_ERROR, RAMS_MODULE_NAME, "pthread_create RAMSDistributeThreadShedule error!");
            exit(-1);
        }
    }
    
    return 0;
}

