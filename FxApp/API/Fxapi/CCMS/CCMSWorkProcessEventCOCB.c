#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventCOCB.h"

int CCMSWorkProcessEventCOCB_SL_IB(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLING);
}

int CCMSWorkProcessEventCOCB_SD_RX(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSChannelUa *callee = CCMSCommonCalleeGet(pCCMSControl);
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &(pTaskData->msg->data.msg_body.data.fsCallStateData);
    if (callee && pFsCallStateData && pFsCallStateData->msgChannelId[0]) {
        FX_strncpy(callee->channelId, pFsCallStateData->msgChannelId, sizeof(callee->channelId));
    }
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_RING);
}

int CCMSWorkProcessEventCOCB_SD_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSChannelUa *callee = CCMSCommonCalleeGet(pCCMSControl);
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &(pTaskData->msg->data.msg_body.data.fsCallStateData);
    if (callee && pFsCallStateData && pFsCallStateData->msgChannelId[0]) {
        FX_strncpy(callee->channelId, pFsCallStateData->msgChannelId, sizeof(callee->channelId));
    }
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventCOCB_SD_AW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSChannelUa *callee = CCMSCommonCalleeGet(pCCMSControl);
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &(pTaskData->msg->data.msg_body.data.fsCallStateData);
    if (callee && pFsCallStateData && pFsCallStateData->msgChannelId[0]) {
        FX_strncpy(callee->channelId, pFsCallStateData->msgChannelId, sizeof(callee->channelId));
    }
    CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CONFIRM);

    if( CCMS_SESSION_SCENCE_CALLOUT == pCCMSControl->sessionScene )
    {
        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COCL);
        return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IL, NULL);    
    }
    else
    {
        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COIN);      
        return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IN, NULL);        
    }
}

