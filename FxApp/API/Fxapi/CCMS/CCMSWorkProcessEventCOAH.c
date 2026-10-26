
#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventCOAH.h"

int CCMSWorkProcessEventCOAH_SL_IA(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    return CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_FS_call_control, "answer");
}

int CCMSWorkProcessEventCOAH_SD_RX(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_RING);
}

int CCMSWorkProcessEventCOAH_SD_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventCOAH_SD_AW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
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

