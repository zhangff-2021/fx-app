
#include "ACMSCore.h"
#include "ACMSHashTable.h"
#include "ACMSWorkProcess.h"
#include "ACMSThreadPool.h"
#include "redis_api.h"

static int ACMSMsgJsonEventGet(int msgType, fx_msg_body_t *msg_body, int *event)
{
    switch ( msgType )
    {
        case FX_MSG_TYPE_TO_ACMS_REGS_SUCCESS:
        {
            *event = ACMS_EVENT_ACCOUNT_REGS;
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_UNREGS_SUCCESS:
        {
            *event = ACMS_EVENT_ACCOUNT_UNREGS;
            break;
        }
        case FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS:
        {
            *event = ACMS_EVENT_SIPPHONE_REGS;
            break;
        }
        case FX_MSG_TYPE_PCMS_TO_ACMS_UNREGS_SUCCESS:
        {
            *event = ACMS_EVENT_SIPPHONE_UNREGS;
            break;
        }
        
        case FX_MSG_TYPE_API_TO_ACMS_staffControl:
        {
            *event = ACMS_EVENT_API_staffControl;
            break;
        }
        case FX_MSG_TYPE_API_TO_ACMS_staffCallout:
        case FX_MSG_TYPE_TO_ACMS_ROBOT_CALLOUT:
        {
            *event = ACMS_EVENT_API_staffCallout;
            break;
        }
        case FX_MSG_TYPE_API_TO_ACMS_staffAnswer:
        {
            *event = ACMS_EVENT_API_staffAnswer;
            break;
        }
        case FX_MSG_TYPE_API_TO_ACMS_staffRefuse:
        {
            *event = ACMS_EVENT_API_staffRefuse;
            break;
        }
        case FX_MSG_TYPE_API_TO_ACMS_staffHangup:
        {
            *event = ACMS_EVENT_API_staffHangup;
            break;
        }
    
        case FX_MSG_TYPE_TO_ACMS_ANSWER:
        {
            *event = ACMS_EVENT_SEAT_ANSWER;
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_HANGUP:
        {
            *event = ACMS_EVENT_SEAT_HANGUP;
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_callout_callin:
        {
            *event = ACMS_EVENT_SEAT_CALLOUT_CALLIN;
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_callout_rsp:
        {
            *event = ACMS_EVENT_SEAT_CALLOUT_RSP;
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_call_control_rsp:
        {
            *event = ACMS_EVENT_SEAT_CALLCONTROL_RSP;
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_state_notify:
        {
            *event = ACMS_EVENT_STATE_NOTIFY;
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_called_state_notify:
        {
            *event = ACMS_EVENT_CALLED_STATE_NOTIFY;
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_callin_account:
        {
            *event = ACMS_EVENT_CALLIN_ACCOUNT;
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_callin_account_cancel:
        {
            *event = ACMS_EVENT_CALLIN_ACCOUNT_CANCEL;
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_group_load:
        {
            *event = ACMS_EVENT_GROUP_LOAD;
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_lock_query:
        {
            *event = ACMS_EVENT_LOCK_QUERY;
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query:
        {
            *event = ACMS_EVENT_UNLOCK_QUERY;
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_group_unload:
        {
            *event = ACMS_EVENT_GROUP_UNLOAD;
            break;
        }
    	default:
    	    return -1;
    }   

    return 0;
}

static int ACMSThreadRuningExternalProcess(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    fx_msg_t     *msg = pTaskData->msg;
    fx_msg_body_t msg_body;
    int           event = 0;

    if( FALSE == pACMSControl->useful )
    {            
        ACMSCoreData    *gCoreData = ACMSCoreDataGet();
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_ACMS_MQ, msg->msgKey, specIntId);

        if( specIntId[0] != '\0' &&
            0 != strcmp(specIntId, gCoreData->func_array[3].channel_name) )
        {
            // 9999 转发处理
            
            goto on_error;
        }
    }
    
    memset(&msg_body, 0x0, sizeof(fx_msg_body_t));

    // paser json 
    if(0 != ACMSPaserRecvExternalData(msg->msgType, msg->data.msg_buf, &msg->seid, &msg->eid, &msg_body))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "Parse json failed");
    	goto on_error;
    }

    // get event
    if(0 != ACMSMsgJsonEventGet(msg->msgType, &msg_body, &event))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "GetJsonEvent failed.");
    	goto on_error;
    }

    memcpy(&msg->data.msg_body, &msg_body, sizeof(fx_msg_body_t));
    
    // add task  
    return ACMSDistributeThreadWithLock(TASK_TYPE_ParseMsg,msg->msgKey,event,msg);

 on_error:
    FX_FREE(msg);
    return -1;
}

static int ACMSThreadRuningProcess(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{    
    if( TASK_TYPE_OutMsg == pTaskData->taskType )
    {
        return ACMSThreadRuningExternalProcess(pACMSControl,pTaskData);
    }
    else if( TASK_TYPE_ParseMsg == pTaskData->taskType )
    { 
        int ret = 0;
        
        if( FALSE == pACMSControl->useful )
        {
            if( 0 != ACMSWorkInit(pACMSControl, pTaskData))
            {
                return -1;     
            }
        }

        ret = ACMSWorkProcess(pACMSControl, pTaskData);
        FX_FREE(pTaskData->msg);
        return ret;
    }
    else // TASK_TYPE_InternalEvent TASK_TYPE_TimerEvent
    {
        return ACMSWorkProcess(pACMSControl, pTaskData);
    }
}

int ACMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data)
{    
    ACMSThreadPoolPara *p_data = (ACMSThreadPoolPara *)thread_data;
    fx_task_data_t *pTaskData = (fx_task_data_t *)data;
    ACMSThreadInfoStoreData storeData;
    int i = 0;
    
    /* 判断并保存msgKey */
    memset(&storeData,0x0,sizeof(ACMSThreadInfoStoreData));
    ACMS_hash_get_data(pTaskData->msgKey, &storeData);
    if(storeData.pACMSControl == NULL)
    {
        FxLog( LOG_LEVEL_ERROR, pTaskData->msgKey, "ACMS_hash_get_data not failed.");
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
        p_data->node[i] = (ACMSThreadPoolParaNode *)malloc(sizeof(ACMSThreadPoolParaNode));
        strcpy(p_data->node[i]->msgKey, pTaskData->msgKey);
        p_data->count++;        
        //FxLog( LOG_LEVEL_INFO, pTaskData->msgKey, "save to p_data count=%d, i=%d, msgKey=%s success.", p_data->count, i, p_data->node[i]->msgKey);
    }
 
    return ACMSThreadRuningProcess(storeData.pACMSControl, (fx_task_data_t *)pTaskData);
}

int ACMSThreadRuningFree(int thread_index, char *thread_data)
{
    ACMSThreadPoolPara *p_data = (ACMSThreadPoolPara *)thread_data;
    int ret = 0, i = 0;

    //FxLog( LOG_LEVEL_INFO, "Debug", "thread_data=%p.",p_data);

    for(;i<p_data->count;i++)
    {      
        /* 更新刚处理完毕的企业的t_index */
        ret = ACMS_hash_reset_t_index(p_data->node[i]->msgKey, thread_index);
        if(ret != HashTableNoError)
        {
            FxLog(LOG_LEVEL_ERROR, p_data->node[i]->msgKey, "ACMS_reset_t_index, ret:%d", ret);
        }
        free(p_data->node[i]);
    }
    p_data->count = 0;
    return 0;
}
