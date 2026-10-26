
#include "ECMSCore.h"
#include "ECMSHashTable.h"
#include "ECMSWorkProcess.h"
#include "ECMSThreadPool.h"
#include "redis_api.h"

static int ECMSMsgJsonEventGet(int msgType, fx_msg_body_t *msg_body, int *event)
{
    switch ( msgType )
    {
        case FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus:
        {
            FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus_t     *pUpdSuperEnterpriseStatusData = &msg_body->data.updSuperEnterpriseStatusData;

            if(pUpdSuperEnterpriseStatusData->status == 1)
            {
                *event = ECMS_EVENT_SUPER_ENTERPRISE_START;
            }
            else
            {
                *event = ECMS_EVENT_SUPER_ENTERPRISE_STOP;
            }
            break;
        }
        case FX_MSG_TYPE_FS_SD_gateway_state:
        {
            *event = ECMS_EVENT_GATEWAY_STATE;
            break;
        } 
    	default:
    	    return -1;
    }   

    return 0;
}

static int ECMSThreadRuningExternalProcess(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{
    fx_msg_t     *msg = pTaskData->msg;
    fx_msg_body_t msg_body;
    int           event = 0;

    if( FALSE == pECMSControl->useful )
    {            
        ECMSCoreData    *gCoreData =ECMSCoreDataGet();
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_ECMS_MQ, msg->msgKey, specIntId);

        if( specIntId[0] != '\0' &&
            0 != strcmp(specIntId, gCoreData->func_array[1].channel_name) )
        {
            // 9999 转发处理
            FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "transfer handle...");
            
            goto on_error;
        }
    }
    
    memset(&msg_body, 0x0, sizeof(fx_msg_body_t));

    // paser json 
    if(0 != ECMSPaserRecvExternalData(msg->msgType, msg->data.msg_buf, &msg->seid, &msg->eid, &msg_body))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "Parse json failed");
    	goto on_error;
    }

    // get event
    if(0 != ECMSMsgJsonEventGet(msg->msgType, &msg_body, &event))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "GetJsonEvent failed.");
    	goto on_error;
    }

    memcpy(&msg->data.msg_body, &msg_body, sizeof(fx_msg_body_t));
    
    // add task  
    return ECMSDistributeThreadWithLock(TASK_TYPE_ParseMsg,msg->msgKey,event,msg);

 on_error:
    FX_FREE(msg);
    return -1;
}

static int ECMSThreadRuningProcess(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{    
    if( TASK_TYPE_OutMsg == pTaskData->taskType )
    {
        return ECMSThreadRuningExternalProcess(pECMSControl,pTaskData);
    }
    else if( TASK_TYPE_ParseMsg == pTaskData->taskType )
    { 
        int ret = 0;
        
        if( FALSE == pECMSControl->useful )
        {
            if( 0 != ECMSWorkInit(pECMSControl, pTaskData))
            {
                return -1;     
            }
        }

        ret = ECMSWorkProcess(pECMSControl, pTaskData);
        FX_FREE(pTaskData->msg);
        return ret;
    }
    else // TASK_TYPE_InternalEvent TASK_TYPE_TimerEvent
    {
        return ECMSWorkProcess(pECMSControl, pTaskData);
    }
}

int ECMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data)
{    
    ECMSThreadPoolPara *p_data = (ECMSThreadPoolPara *)thread_data;
    fx_task_data_t *pTaskData = (fx_task_data_t *)data;
    ECMSThreadInfoStoreData storeData;
    int i = 0;
    
    /* 判断并保存msgKey */
    memset(&storeData,0x0,sizeof(ECMSThreadInfoStoreData));
    ECMS_hash_get_data(pTaskData->msgKey, &storeData);
    if(storeData.pECMSControl == NULL)
    {
        FxLog( LOG_LEVEL_ERROR, pTaskData->msgKey, "ECMS_hash_get_data not failed.");
        return -1;
    }

    //FxLog( LOG_LEVEL_INFO, "MAIN", "thread_data=%p.",p_data);
   
    for(;i<p_data->count;i++)
    {
        if( 0 == strcmp(p_data->node[i]->msgKey, pTaskData->msgKey) )
        {
            break;
        }
    }
    
    if(i == p_data->count)
    {
        p_data->node[i] = (ECMSThreadPoolParaNode *)malloc(sizeof(ECMSThreadPoolParaNode));
        strcpy(p_data->node[i]->msgKey, pTaskData->msgKey);
        p_data->count++;        
        //FxLog( LOG_LEVEL_INFO, pTaskData->msgKey, "save to p_data count=%d, i=%d, msgKey=%s success.", p_data->count, i, p_data->node[i]->msgKey);
    }
 
    return ECMSThreadRuningProcess(storeData.pECMSControl, (fx_task_data_t *)pTaskData);
}

int ECMSThreadRuningFree(int thread_index, char *thread_data)
{
    ECMSThreadPoolPara *p_data = (ECMSThreadPoolPara *)thread_data;
    int ret = 0, i = 0;

    //FxLog( LOG_LEVEL_INFO, "Debug", "thread_data=%p.",p_data);

    for(;i<p_data->count;i++)
    {      
        /* 更新刚处理完毕的企业的t_index */
        ret = ECMS_hash_reset_t_index(p_data->node[i]->msgKey, thread_index);
        if(ret != HashTableNoError)
        {
            FxLog(LOG_LEVEL_ERROR, p_data->node[i]->msgKey, "ECMS_reset_t_index, ret:%d", ret);
        }
        free(p_data->node[i]);
    }
    p_data->count = 0;
    return 0;
}
