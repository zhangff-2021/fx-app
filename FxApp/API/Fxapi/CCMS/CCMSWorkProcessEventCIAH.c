#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventCIAH.h"


int CCMSWorkProcessEventCIAH_CI_IA(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    if(CCMS_SESSION_SCENCE_CALLIN == CCMSCommonGetSessionScene(pCCMSControl)) // 客户呼入
    {      
        CCMSChannelUa *pCustomer = CCMSCommonCallerGet(pCCMSControl);

        // 被叫振铃
        return CCMSSendMsg(pCCMSControl, pCustomer, FX_MSG_TYPE_TO_FS_call_control, "answer");
    }
    else                                                                      
    {

    }

    return 0;
}

int CCMSWorkProcessEventCIAH_CL_RX(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSChannelUa *pCustomer = CCMSCommonCallerGet(pCCMSControl);

    return CCMSSetAccountState(pCCMSControl, pCustomer, CCMS_CHANNEL_UA_STATE_RING);
}

int CCMSWorkProcessEventCIAH_CL_AW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSChannelUa *pCustomer = CCMSCommonCallerGet(pCCMSControl);

    CCMSSetAccountState(pCCMSControl, pCustomer, CCMS_CHANNEL_UA_STATE_CONFIRM);

    CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_PNMU);
    return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_CI_IN, NULL); 
}

