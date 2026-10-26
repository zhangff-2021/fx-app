
#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventCOIN.h"

int CCMSWorkProcessEventCOIN_SL_IN(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLIN_QUERY);   
}

int CCMSWorkProcessEventCOIN_SM_RP(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl);
    CCMSChannelUa *called = CCMSCommonCalleeGet(pCCMSControl);

    if(FX_RESPONSE_CODE_NO_ERROR == pTaskData->msg->data.msg_body.data.callinAccountRspData.rsp_code )
    {
        snprintf(called->channelUaNumber,sizeof(called->channelUaNumber),"%s@%s", 
                 called->channelNumber,pTaskData->msg->data.msg_body.data.callinAccountRspData.client_addr);
        snprintf(called->invite_contact,sizeof(called->invite_contact),"sip:%s@%s", 
                 called->ACMSMsgKey,pTaskData->msg->data.msg_body.data.callinAccountRspData.regs_route_uri+4);
        snprintf(called->invite_from_uri,sizeof(called->invite_from_uri),"sip:%s@%s", 
                 caller->channelNumber,pTaskData->msg->data.msg_body.data.callinAccountRspData.regs_route_uri+4);
        snprintf(called->invite_from_display,sizeof(called->invite_from_display),"%s", 
                 caller->channelNumber);
        snprintf(called->invite_route_uri,sizeof(called->invite_route_uri),"%s", 
                 pTaskData->msg->data.msg_body.data.callinAccountRspData.regs_route_uri);

        CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SM_RX, NULL);
        CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SM_AW, NULL);
    }
    else
    {
        switch(pTaskData->msg->data.msg_body.data.callinAccountRspData.rsp_code)
        {
            case FX_RESPONSE_CODE_CALLEE_OFFLINE:
            {
                CCMSSetUaCallReason(called, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_OFFLINE);
                break;
            }
            case FX_RESPONSE_CODE_CALLEE_BUSY:
            case FX_RESPONSE_CODE_CALLEE_INCALL:
            case FX_RESPONSE_CODE_CALLEE_INEVAL:
            {
                CCMSSetUaCallReason(called, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_BUSY);
                break;
            }
            default:
            {
                CCMSSetUaCallReason(called, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_BUSY);
                break;
            }
        }
        CCMSSetAccountState(pCCMSControl, called, CCMS_CHANNEL_UA_STATE_CALLED);
    }
    return 0;
}

int CCMSWorkProcessEventCOIN_SM_RX(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{ 
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLIN_QRING);
}

int CCMSWorkProcessEventCOIN_SM_RF(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{ 
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLIN_REFUSE);
}

int CCMSWorkProcessEventCOIN_SM_CT(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLIN_REFUSE);
}

int CCMSWorkProcessEventCOIN_SM_AW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{ 
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLING);
}

int CCMSWorkProcessEventCOIN_SD_RX(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{ 
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    CCMSChannelUa *ua = CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId);
    CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl);

    CCMSSetAccountState(pCCMSControl, ua, CCMS_CHANNEL_UA_STATE_RING);
    if(ua != caller && ACCOUNT_MODE_SIP == CCMSCommonUaModeGet(caller))
    {
        // 被叫振铃
        CCMSSendMsg(pCCMSControl, caller, FX_MSG_TYPE_TO_FS_call_control, "pre_answer");
    }
    
    return 0;
}

int CCMSWorkProcessEventCOIN_SD_MC(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_media_codec_t *pFsMediaCodecData = &pTaskData->msg->data.msg_body.data.fsMediaCodecData;
    CCMSChannelUa *ua = CCMSCommonCalleeGetByUuid(pCCMSControl, pFsMediaCodecData->msgChannelId);
    CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl);

    if(ua != caller)
    {
        // 被叫媒体协商成功
        
        // 将被叫的媒体连接给主叫
        FX_MSG_TYPE_TO_FS_media_control_t mediaControlData;   
        memset(&mediaControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_media_control_t));
        FX_strncpy(mediaControlData.controlAct, "MixConnect", sizeof(mediaControlData.controlAct));
        FX_strncpy(mediaControlData.mixUuid, caller->channelId, sizeof(mediaControlData.mixUuid));
        CCMSSendMsg(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), FX_MSG_TYPE_TO_FS_media_control, &mediaControlData);        
    }
    
    return 0;
}

int CCMSWorkProcessEventCOIN_SD_CM(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    CCMSSetUaCallReason(CCMSCommonCalleeGet(pCCMSControl), CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_MISSED);  
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CCMS_CHANNEL_UA_STATE_CALLED);
}

int CCMSWorkProcessEventCOIN_SD_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{  
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    CCMSSetUaCallReason(CCMSCommonCalleeGet(pCCMSControl), CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_REFUSED);  
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventCOIN_SD_AW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    CCMSChannelUa *ua = CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId);
    CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl);
    int sessionScene = CCMSCommonGetSessionScene(pCCMSControl);
    
    CCMSSetAccountState(pCCMSControl, ua, CCMS_CHANNEL_UA_STATE_CONFIRM); 

    if(ua != caller && ACCOUNT_MODE_SIP == CCMSCommonUaModeGet(caller) && CCMS_CHANNEL_UA_TYPE_Account_Robot != caller->uaType)
    {
        // 被叫振铃
        return CCMSSendMsg(pCCMSControl, caller, FX_MSG_TYPE_TO_FS_call_control, "answer");
    }

    switch(sessionScene)
    {
        case CCMS_SESSION_SCENCE_CALLOUT:        
        case CCMS_SESSION_SCENCE_CALLINTER:
        {
            if(CCMS_CHANNEL_UA_TYPE_Account_Caller == caller->uaType)
            {
                // 将被叫的媒体连接给主叫
                FX_MSG_TYPE_TO_FS_media_control_t mediaControlData;                 
                CCMSChannelUa *callee = CCMSCommonCalleeGet(pCCMSControl);

                memset(&mediaControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_media_control_t));
                FX_strncpy(mediaControlData.controlAct, "MixConnect", sizeof(mediaControlData.controlAct));
                FX_strncpy(mediaControlData.mixUuid, callee->channelId, sizeof(mediaControlData.mixUuid));
                CCMSSendMsg(pCCMSControl, caller, FX_MSG_TYPE_TO_FS_media_control, &mediaControlData);
            
                // 坐席外呼
                CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_INCH);      
                return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IC, NULL);
            }
            else if(CCMS_CHANNEL_UA_TYPE_Account_Robot == caller->uaType)
            {
                // 机器人外呼
                CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_ISWH);      
                return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_CL_IW, NULL);
            }
        }
        
    }
    
    CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_INCH);      
    return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IC, NULL);
}


