#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventCIPH.h"


int CCMSWorkProcessEventCIPH_CI_IP(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    if(CCMS_SESSION_SCENCE_CALLIN == CCMSCommonGetSessionScene(pCCMSControl)) // 客户呼入
    {
        //1. 呼入预处理


        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_CIAH);
        CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_CI_IA, NULL);  
    }
    else                                                                      
    {

    }

    return 0;
}


