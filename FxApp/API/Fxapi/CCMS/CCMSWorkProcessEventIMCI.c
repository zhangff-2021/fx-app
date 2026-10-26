
#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventIMCI.h"

int CCMSWorkProcessEventIMCI_SL_IN(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    return CCMSSetAccountState(pCCMSControl, CCMSCommonLastUaGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLIN_QUERY);
}

int CCMSWorkProcessEventIMCI_SM_RP(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl);
    CCMSChannelUa *called = CCMSCommonLastUaGet(pCCMSControl);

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
    return 0;
}

int CCMSWorkProcessEventIMCI_SM_RX(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{ 
    return CCMSSetAccountState(pCCMSControl, CCMSCommonLastUaGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLIN_QRING);
}

int CCMSWorkProcessEventIMCI_SM_RF(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{ 
    CCMSCommonUaTransGroupDataRefuse(pCCMSControl, CCMSCommonLastUaGet(pCCMSControl));
    return CCMSSetAccountState(pCCMSControl, CCMSCommonLastUaGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLIN_REFUSE);
}

int CCMSWorkProcessEventIMCI_SM_CT(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    CCMSCommonUaTransGroupDataRefuse(pCCMSControl, CCMSCommonLastUaGet(pCCMSControl));
    return CCMSSetAccountState(pCCMSControl, CCMSCommonLastUaGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLIN_REFUSE);
}

int CCMSWorkProcessEventIMCI_SM_AW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{ 
    return CCMSSetAccountState(pCCMSControl, CCMSCommonLastUaGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLING);
}

int CCMSWorkProcessEventIMCI_SD_RX(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{ 
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    CCMSChannelUa *ua = CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId);

    CCMSSetAccountState(pCCMSControl, ua, CCMS_CHANNEL_UA_STATE_RING);

    return 0;
}

int CCMSWorkProcessEventIMCI_SD_MC(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    return 0;
}

int CCMSWorkProcessEventIMCI_SD_CM(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{     
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    CCMSChannelUa *ua = CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId);

    CCMSSetUaCallReason(ua, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_MISSED);     

    CCMSCommonUaTransGroupDataRefuse(pCCMSControl, ua);
    return CCMSSetAccountState(pCCMSControl, ua, CCMS_CHANNEL_UA_STATE_CALLED);
}

int CCMSWorkProcessEventIMCI_SD_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    CCMSChannelUa *ua = CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId);

    CCMSSetUaCallReason(ua, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_REFUSED);      

    CCMSCommonUaTransGroupDataRefuse(pCCMSControl, ua);
    return CCMSSetAccountState(pCCMSControl, ua, CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventIMCI_CL_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    CCMSCommonUaTransGroupDataCustomerHangup(pCCMSControl, CCMSCommonLastUaGet(pCCMSControl));
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventIMCI_SD_AW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    CCMSChannelUa *ua = CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId);
    CCMSChannelUa *pCustomer = CCMSCommonCallerGet(pCCMSControl);
    
    CCMSSetAccountState(pCCMSControl, ua, CCMS_CHANNEL_UA_STATE_CONFIRM); 

    CCMSCommonUaTransGroupDataSeatAnswer(pCCMSControl, ua);
    
    int sessionScene = CCMSCommonGetSessionScene(pCCMSControl);    

    switch(sessionScene)
    {
        case CCMS_SESSION_SCENCE_CALLIN:        
        case CCMS_SESSION_SCENCE_PREDICTIVE_CALLOUT:
        {
            // 将被叫的媒体连接给主叫
            FX_MSG_TYPE_TO_FS_media_control_t mediaControlData;                 

            memset(&mediaControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_media_control_t));
            FX_strncpy(mediaControlData.controlAct, "MixConnect", sizeof(mediaControlData.controlAct));
            FX_strncpy(mediaControlData.mixUuid, pCustomer->channelId, sizeof(mediaControlData.mixUuid));
            CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_FS_media_control, &mediaControlData);
        }    
    }
    
    CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_INCH);      
    return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IC, NULL);
}

