
#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventCEND.h"

int CCMSWorkProcessEventCEND_CL_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{ 
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventCEND_SD_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{   
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventCEND_CC_RS(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    //1. 形成通话记录
    CCMSCommonGenerateCallRecord(pCCMSControl);

    

    // 9999 通知统计模块

    // 检查定时器等


    CCMS_hash_delete(pCCMSControl->sessionId);
    return 0;
}

