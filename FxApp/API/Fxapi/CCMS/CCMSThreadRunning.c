
#include "CCMSCore.h"
#include "CCMSHashTable.h"
#include "CCMSWorkProcess.h"
#include "CCMSThreadPool.h"
#include "redis_api.h"
#include "CCMSCommon.h"

static int CCMSMsgJsonEventGet(CCMSControl *pCCMSControl, int msgType, fx_msg_body_t *msg_body, int *event)
{
    switch ( msgType )
    {
        case FX_MSG_TYPE_FS_SD_call_state:
        {
            FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &msg_body->data.fsCallStateData;
            
            if( !strcmp(pFsCallStateData->callState, "ringing"))
            {
                if('\0' != pFsCallStateData->destinationNumber[0])
                {
                    /* sofia/external/1000@106.15.183.72 */
                    char channelUaNumber[64] = {0};
                    char *pa = strstr(pFsCallStateData->msgChannelName, "@");
                    snprintf(channelUaNumber,sizeof(channelUaNumber),"%.*s",(int)(pa-pFsCallStateData->msgChannelName-15),pFsCallStateData->msgChannelName+15);

                    // 9999 澧炲姞浜嬩欢鍒ゆ柇澶勭悊
                    if( NULL != strstr(channelUaNumber, "_"))
                    {
						*event = CCMS_EVENT_SD_CO;		
                    }
                    else
                    {
                        *event = CCMS_EVENT_SD_CO;
                        //*event = CCMS_EVENT_CL_CI;
                    }
                }
                else
                {
                    *event = CCMS_EVENT_SD_RX;
                }
            }
            else if( !strcmp(pFsCallStateData->callState, "answered"))
            {
                *event = CCMS_EVENT_SD_AW;
            }
            else if(!strcmp(pFsCallStateData->callState, "hangup"))
            {
                *event = CCMS_EVENT_SD_HU;
            }
            else if(!strcmp(pFsCallStateData->callState, "early"))
            {
                *event = CCMS_EVENT_SD_RX;
            }
            
            CCMSChannelUa *ua = CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId);
            if( NULL != ua && TRUE == CCMSCommonIsUaCustomer(ua))
            {
                switch(*event)
                {
                    case CCMS_EVENT_SD_RX:
                    {
                        *event = CCMS_EVENT_CL_RX;
                        break;
                    }
                    case CCMS_EVENT_SD_HU:
                    {
                        *event = CCMS_EVENT_CL_HU;
                        break;
                    }
                    case CCMS_EVENT_SD_AW:
                    {
                        *event = CCMS_EVENT_CL_AW;
                        break;
                    }
                }
            }
            break;
        }
        case FX_MSG_TYPE_FS_SD_media_codec:
        {        
            FX_MSG_TYPE_FS_SD_media_codec_t *pFsMediaCodecData = &msg_body->data.fsMediaCodecData;
            CCMSChannelUa *ua = CCMSCommonCalleeGetByUuid(pCCMSControl, pFsMediaCodecData->msgChannelId);
            if( NULL != ua && TRUE == CCMSCommonIsUaCustomer(ua))
            {
                *event = CCMS_EVENT_CL_MC;
            }
            else
            {
                *event = CCMS_EVENT_SD_MC;
            }
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_callout:
        {        
            FX_MSG_TYPE_TO_CCMS_callout_t *pCalloutData = &msg_body->data.calloutData;
            if(TRUE == pCalloutData->isRobotCallout)
            {
                *event = CCMS_EVENT_AI_CO;
            }
            else
            {
                *event = CCMS_EVENT_SM_CO;
            }
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_call_control:
        {
            FX_MSG_TYPE_TO_CCMS_call_control_t *pCcmsCallControlData = &msg_body->data.ccmsCallControlData;
            
            if( !strcmp(pCcmsCallControlData->call_control, "hangup"))
            { 
                *event = CCMS_EVENT_SM_HU;
            }
            else if( !strcmp(pCcmsCallControlData->call_control, "answer"))
            {
                *event = CCMS_EVENT_SM_AW;
            }
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_callin_account_rsp:
        {
            *event = CCMS_EVENT_SM_RP;
            break;
        }
        case FX_MSG_TYPE_FS_SD_state_data:
        {
            *event = CCMS_EVENT_FS_IS;
            break;
        }
        case FX_MSG_TYPE_FS_SD_dtmf_data:
        {
            *event = CCMS_EVENT_FS_SD;
            break;
        }
        case FX_MSG_TYPE_FS_SD_speech_data:
        {
             *event = CCMS_EVENT_FS_SY;
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_start_play:
        {
            *event = CCMS_EVENT_VC_PY;
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_start_digit:
        {
            *event = CCMS_EVENT_VC_SD;
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_start_say:
        {
            *event = CCMS_EVENT_VC_SY;
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_trans_seat:
        {        
            *event = CCMS_EVENT_VC_TS;
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_trans_group:
        {
            *event = CCMS_EVENT_VC_TG;
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_ivr_over:
        {
            *event = CCMS_EVENT_VC_OV;
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify:
        {      
            *event = CCMS_EVENT_GC_QN;
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_CCMS_trans_result:
        {
            *event = CCMS_EVENT_GC_TR;
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat:
        {
            *event = CCMS_EVENT_GC_TS;
            break;
        }
    	default:
    	    return -1;
    }   

    return 0;
}

static int CCMSThreadRuningExternalProcess(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    fx_msg_t     *msg = pTaskData->msg;
    fx_msg_body_t msg_body;
    int           event = 0;

    if( FALSE == pCCMSControl->useful )
    {            
        CCMSCoreData    *gCoreData =CCMSCoreDataGet();
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_CCMS_MQ, msg->msgKey, specIntId);

        if( specIntId[0] != '\0' &&
            0 != strcmp(specIntId, gCoreData->func_array[3].channel_name) )
        {
            // 9999 转发处理
            
            goto on_error;
        }
    }

    memset(&msg_body, 0x0, sizeof(fx_msg_body_t));
    // paser json 
    if(0 != CCMSPaserRecvExternalData(msg->msgType, msg->data.msg_buf, &msg->seid, &msg->eid, &msg_body))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "Parse json failed");
    	goto on_error;
    }

    // get event
    if(0 != CCMSMsgJsonEventGet(pCCMSControl, msg->msgType, &msg_body, &event))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "GetJsonEvent failed.");
    	goto on_error;
    }

    memcpy(&msg->data.msg_body, &msg_body, sizeof(fx_msg_body_t));
    
    // add task  
    return CCMSDistributeThreadWithLock(TASK_TYPE_ParseMsg,msg->msgKey,event,msg);

 on_error:
    FX_FREE(msg);
    return -1;
}

static int CCMSThreadRuningProcess(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    if( TASK_TYPE_OutMsg == pTaskData->taskType )
    {
        return CCMSThreadRuningExternalProcess(pCCMSControl,pTaskData);
    }
    else if( TASK_TYPE_ParseMsg == pTaskData->taskType )
    { 
        int ret = 0;
        
        if( FALSE == pCCMSControl->useful )
        {
            if( 0 != CCMSWorkInit(pCCMSControl, pTaskData))
            {            
                CCMS_hash_delete(pTaskData->msgKey);
				FX_FREE(pTaskData->msg);
                return -1;     
            }
        }

        ret = CCMSWorkProcess(pCCMSControl, pTaskData);
        FX_FREE(pTaskData->msg);
        return ret;
    }
    else if( TASK_TYPE_TimerEvent == pTaskData->taskType)
    {
        CCMSChannelUa *ua = (CCMSChannelUa *)pTaskData->msg;

        if( CCMS_EVENT_UA_STATE_TIMEOUT == pTaskData->event)
        {
            fx_msg_t       msg;
            int            ret = 0;
            int state = CCMSCommonGetAccountState(ua);
            
            memset(&msg, 0x0, sizeof(fx_msg_t));
            FX_strncpy(msg.data.msg_body.data.fsCallStateData.msgChannelName, ua->channelUaNumber, sizeof(msg.data.msg_body.data.fsCallStateData.msgChannelName));
            FX_strncpy(msg.data.msg_body.data.fsCallStateData.msgChannelId, ua->channelId, sizeof(msg.data.msg_body.data.fsCallStateData.msgChannelId));
            pTaskData->msg = &msg;
            switch(state)
            {
                case CCMS_CHANNEL_UA_STATE_CALLIN_QUERY:
                case CCMS_CHANNEL_UA_STATE_CALLIN_ANSWER:               
                case CCMS_CHANNEL_UA_STATE_CALLIN_QRING:
                {
                    pTaskData->event = CCMS_EVENT_SM_CT;
                    break;
                }
                case CCMS_CHANNEL_UA_STATE_CALLING:
                case CCMS_CHANNEL_UA_STATE_INCOMING:
                {
                    pTaskData->event = CCMS_EVENT_SD_CF;
                    break;
                }
                case CCMS_CHANNEL_UA_STATE_RING:
                {
                    pTaskData->event = CCMS_EVENT_SD_CM;
                    break;                    
                }
                case CCMS_CHANNEL_UA_STATE_CALLED:
                {
                    pTaskData->event = CCMS_EVENT_SD_HU;
                    break;
                }
                case CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY_RSP:
                {
                    pTaskData->event = CCMS_EVENT_SD_CT;
                    break;
                }
                case CCMS_CHANNEL_UA_STATE_CONFIRM:
                case CCMS_CHANNEL_UA_STATE_DISCONNECT:
                case CCMS_CHANNEL_UA_STATE_CALLIN_REFUSE:
                default:
                    FxLog(LOG_LEVEL_ERROR, pTaskData->msgKey, "ua:%s state:%d is not need do, return.", ua->channelNumber, state);
                    return 0;
            }
            
            ret = CCMSWorkProcess(pCCMSControl, pTaskData);
            return ret;
        }
        else if(CCMS_EVENT_UA_STATE_CALLED == pTaskData->event)
        {
            return CCMSSetAccountState(pCCMSControl, ua, CCMS_CHANNEL_UA_STATE_CALLED);
        }
        else if(CCMS_EVENT_UA_STATE_DISCONNECT == pTaskData->event)
        {
            return CCMSSetAccountState(pCCMSControl, ua, CCMS_CHANNEL_UA_STATE_DISCONNECT);
        }
        else if(CCMS_EVENT_UA_GW_CONCURRENCY_TIMEOUT == pTaskData->event)
        {
            return CCMSCommonUaGwConcurrencyTimerRestart(pCCMSControl, ua);
        }
    }
    else // TASK_TYPE_InternalEvent
    {
        return CCMSWorkProcess(pCCMSControl, pTaskData);
    }
}

int CCMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data)
{    
    CCMSThreadPoolPara *p_data = (CCMSThreadPoolPara *)thread_data;
    fx_task_data_t *pTaskData = (fx_task_data_t *)data;
    CCMSThreadInfoStoreData storeData;
    int i = 0;
    
    /* 判断并保存msgKey */
    memset(&storeData,0x0,sizeof(CCMSThreadInfoStoreData));
    CCMS_hash_get_data(pTaskData->msgKey, &storeData);
    if(storeData.pCCMSControl == NULL)
    {
        FxLog( LOG_LEVEL_ERROR, pTaskData->msgKey, "CCMS_hash_get_data not failed.");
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
        p_data->node[i] = (CCMSThreadPoolParaNode *)malloc(sizeof(CCMSThreadPoolParaNode));
        strcpy(p_data->node[i]->msgKey, pTaskData->msgKey);
        p_data->count++;        
        //FxLog( LOG_LEVEL_INFO, pTaskData->msgKey, "save to p_data count=%d, i=%d, msgKey=%s success.", p_data->count, i, p_data->node[i]->msgKey);
    }
 
    return CCMSThreadRuningProcess(storeData.pCCMSControl, (fx_task_data_t *)pTaskData);
}

int CCMSThreadRuningFree(int thread_index, char *thread_data)
{
    CCMSThreadPoolPara *p_data = (CCMSThreadPoolPara *)thread_data;
    int ret = 0, i = 0;

    //FxLog( LOG_LEVEL_INFO, "Debug", "thread_data=%p.",p_data);

    for(;i<p_data->count;i++)
    {      
        /* 更新刚处理完毕的企业的t_index */
        ret = CCMS_hash_reset_t_index(p_data->node[i]->msgKey, thread_index);
        if(ret != HashTableNoError)
        {
            FxLog(LOG_LEVEL_ERROR, p_data->node[i]->msgKey, "CCMS_reset_t_index, ret:%d", ret);
        }
        free(p_data->node[i]);
    }
    p_data->count = 0;
    return 0;
}
