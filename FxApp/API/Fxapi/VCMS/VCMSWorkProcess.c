
#include "VCMSCore.h"
#include "VCMSHashTable.h"
#include "VCMSTimerProcess.h"
#include "VCMSCommon.h"

#define VCMSRediscacheChannelTimeout       3600*12

static int VCMSDataInitProcess(VCMSControl *pVCMSControl, fx_task_data_t *pTaskData)
{
    VCMSCoreData    *gCoreData =VCMSCoreDataGet();
  
    pVCMSControl->seid = pTaskData->msg->seid;
    pVCMSControl->eid  = pTaskData->msg->eid;
    FX_strncpy(pVCMSControl->ivrFlowId,pTaskData->msg->msgKey,sizeof(pVCMSControl->ivrFlowId));
    VCMSCallListInit(&pVCMSControl->callList);

    // 9999 加载ivr流程
    VCMSCommonIvrFlowParse(pVCMSControl);

    // insert into redis  redis exprise > hash exprise  > regs exprise / Api exprise  ( 600-3600 )
    if( fxRedisCacheChannelDataAdd(REDIS_DB_VCMS_MQ, 
                                     pVCMSControl->ivrFlowId, 
                                     gCoreData->func_array[1].channel_name, 
                                     VCMSRediscacheChannelTimeout))
    {
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_VCMS_MQ, pVCMSControl->ivrFlowId, specIntId);
        if( 0 == strcmp(specIntId, gCoreData->func_array[1].channel_name))
        {
            fxRedisCacheChannelDataExpireTime(REDIS_DB_VCMS_MQ, pVCMSControl->ivrFlowId, VCMSRediscacheChannelTimeout);
            goto on_success;
        }
        FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %s %s.", 
               specIntId, gCoreData->func_array[3].channel_name);
        return -1;
    }

on_success:
    pVCMSControl->useful = TRUE;
    VCMS_hash_update_KA_TimerInterval(pTaskData->msg->msgKey);
    FxLog( LOG_LEVEL_DEBUG, pTaskData->msg->msgKey, "init process success.");
    
    //9999 启动刷新redis数据的定时器

    return 0;
}

int VCMSWorkInit(VCMSControl *pVCMSControl, fx_task_data_t *pTaskData)
{   
    FxLog(LOG_LEVEL_INFO, pTaskData->msg->msgKey, 
          "WorkInit: useful:%d msgType:%d taskType:%d event:%d.", 
          pVCMSControl->useful, 
          pTaskData->msg->msgType,
          pTaskData->taskType,
          pTaskData->event);

    int ret = -1;
    if( VCMS_EVENT_ENTER_IVR == pTaskData->event )
    {        
        ret = VCMSDataInitProcess(pVCMSControl, pTaskData);
    }
    return ret;
}

static int VCMSWorkProcessEventEnterIvr(VCMSControl *pVCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_VCMS_enter_ivr_t *pEnterIvrData = &(pTaskData->msg->data.msg_body.data.enterIvrData);  
    VCMSCallNode *pCallNode = VCMSCallNodeGet(&pVCMSControl->callList, pEnterIvrData->session_id);

    // 通过消息中session_id检查是否存在队列中，如果存在则需要释放
    if(pCallNode)
    {
        // 找到node，并释放
        VCMSCallNodeRelease(&pVCMSControl->callList,pCallNode);      
    }
    
    pCallNode = VCMSCallNodeInit(pEnterIvrData->session_id, 
                                 pVCMSControl->ivrFlowId, 
                                 pTaskData->msg->msgAddr,
                                 &pVCMSControl->pFlowData->pNode[0]);

    VCMSCallListAdd(&pVCMSControl->callList,pCallNode);
    return VCMSCommonIvrNodeEvent(pVCMSControl, pCallNode, VCMS_IVR_EVENT_IVR_STARTED, NULL);
}

static int VCMSWorkProcessEventOutIvr(VCMSControl *pVCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_VCMS_out_ivr_t *pOutIvrData = &(pTaskData->msg->data.msg_body.data.outIvrData);        
    VCMSCallNode *pCallNode = VCMSCallNodeGet(&pVCMSControl->callList, pOutIvrData->session_id);

    // 找到node，并释放
    VCMSCallNodeRelease(&pVCMSControl->callList,pCallNode);

    return 0;
}

static int VCMSWorkProcessEventDtmfData(VCMSControl *pVCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_VCMS_dtmf_data_t *pDtmfData = &(pTaskData->msg->data.msg_body.data.dtmfData);
    VCMSCallNode *pCallNode = VCMSCallNodeGet(&pVCMSControl->callList, pDtmfData->session_id);

    return VCMSCommonIvrNodeEvent(pVCMSControl, pCallNode, VCMS_IVR_EVENT_DTMF_DATA, pDtmfData);
}

static int VCMSWorkProcessEventSpeechData(VCMSControl *pVCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_VCMS_speech_data_t *pSpeechData = &(pTaskData->msg->data.msg_body.data.speechData);
    VCMSCallNode *pCallNode = VCMSCallNodeGet(&pVCMSControl->callList, pSpeechData->session_id);

    return VCMSCommonIvrNodeEvent(pVCMSControl, pCallNode, VCMS_IVR_EVENT_SAY_DATA, pSpeechData);
}

static int VCMSWorkProcessEventIvrEnterNode(VCMSControl *pVCMSControl, fx_task_data_t *pTaskData)
{
    VCMSCallNode *pCallNode = (VCMSCallNode *)pTaskData->msg;

    return VCMSCommonIvrNodeEvent(pVCMSControl, pCallNode, VCMS_IVR_EVENT_IN_NODE, NULL);
}

static int VCMSWorkProcessEventHashTimeout(VCMSControl *pVCMSControl, fx_task_data_t *pTaskData)
{
    VCMS_hash_delete(pVCMSControl->ivrFlowId);
    return 0;
}

static int VCMSWorkProcessEventIvrState(VCMSControl *pVCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_VCMS_state_data_t *pStateData = &(pTaskData->msg->data.msg_body.data.stateData);        
    VCMSCallNode *pCallNode = VCMSCallNodeGet(&pVCMSControl->callList, pStateData->session_id);
    VCMSIvrEvent ivrEvent = -1;

    if( 0 == strcmp(pStateData->state_data, "PlayOver"))
    {
        ivrEvent = VCMS_IVR_EVENT_PLAY_FINISHED;
    }
    else if( 0 == strcmp(pStateData->state_data, "SpeechTimeout"))
    {
        ivrEvent = VCMS_IVR_EVENT_LISTEN_TIMEOUT;
    }
    else if( 0 == strcmp(pStateData->state_data, "DtmfTimeout"))
    {
        ivrEvent = VCMS_IVR_EVENT_DIGIT_TIMEOUT;
    }
    else if(0 == strcmp(pStateData->state_data, "NoFreeSeat"))
    {
        ivrEvent = VCMS_IVR_EVENT_AllBusySeat;
    }
    else if( 0 == strcmp(pStateData->state_data, "QueueTimeout"))
    {
        ivrEvent = VCMS_IVR_EVENT_QueueTimeOut;
    }
    else if( 0 == strcmp(pStateData->state_data, "LockTimeout"))
    {
        ivrEvent = VCMS_IVR_EVENT_NoAnswerSeat;
    }
    else
    {
        ivrEvent = VCMS_IVR_EVENT_AllBusySeat;
    }

    return VCMSCommonIvrNodeEvent(pVCMSControl, pCallNode, ivrEvent, NULL);
}


int VCMSWorkProcess(VCMSControl *pVCMSControl, fx_task_data_t *pTaskData)
{
    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, 
          "WorkProcess: taskType:%d event:%d ...", 
          pTaskData->taskType,pTaskData->event);
    
    switch(pTaskData->event)
    {
        case VCMS_EVENT_ENTER_IVR:
            return VCMSWorkProcessEventEnterIvr(pVCMSControl, pTaskData);
        case VCMS_EVENT_OUT_IVR:
            return VCMSWorkProcessEventOutIvr(pVCMSControl, pTaskData);
        case VCMS_EVENT_DTMF_DATA:
            return VCMSWorkProcessEventDtmfData(pVCMSControl, pTaskData);
        case VCMS_EVENT_SPEECH_DATA:
            return VCMSWorkProcessEventSpeechData(pVCMSControl, pTaskData);
        case VCMS_EVENT_IVR_ENTER_NODE:
            return VCMSWorkProcessEventIvrEnterNode(pVCMSControl, pTaskData);

        case VCMS_EVENT_HASH_TIMEOUT:
            return VCMSWorkProcessEventHashTimeout(pVCMSControl, pTaskData);

        case VCMS_EVENT_STATE_DATA:   
            return VCMSWorkProcessEventIvrState(pVCMSControl, pTaskData);      
    }
    return 0;
}
