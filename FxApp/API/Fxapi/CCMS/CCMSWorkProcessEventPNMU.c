#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventPNMU.h"


int CCMSWorkProcessEventPNMU_CI_IN(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    //9999 检查工作时间

    //9999 检查熟客记忆

    //9999 检查呼入直线

    CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_INMU);
    return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_CI_IM, NULL);
}

