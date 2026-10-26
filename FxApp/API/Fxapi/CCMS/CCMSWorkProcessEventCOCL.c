
#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventCOCL.h"

int CCMSWorkProcessEventCOCL_SL_IL(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLING);
}

int CCMSWorkProcessEventCOCL_CL_RX(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSChannelUa *pCustomer = CCMSCommonCalleeGet(pCCMSControl);

    if( CCMS_CHANNEL_UA_STATE_RING != CCMSCommonGetAccountState(pCustomer))
    {
        CCMSSetAccountState(pCCMSControl, pCustomer, CCMS_CHANNEL_UA_STATE_RING);

        CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_FS_call_control, "pre_answer");
    }
    return 0;
}

int CCMSWorkProcessEventCOCL_CL_MC(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    return 0;
}

int CCMSWorkProcessEventCOCL_CL_AW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl);

    CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CONFIRM); 

    if(CCMS_CHANNEL_UA_TYPE_Account_Robot == caller->uaType)
    {
        // 机器人外呼
        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_ISWH);      
        return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_CL_IW, NULL);
    }

    return CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_FS_call_control, "answer");
}

int CCMSWorkProcessEventCOCL_CL_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSSetUaCallReason(CCMSCommonCalleeGet(pCCMSControl), CALL_REASON_CUSTOMER_MISSED, 0);  
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_DISCONNECT);  
}

int CCMSWorkProcessEventCOCL_CL_CF(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_DISCONNECT);   
}


int CCMSWorkProcessEventCOCL_SD_RX(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{  
    CCMSChannelUa *pCaller = CCMSCommonCallerGet(pCCMSControl);

    if( CCMS_CHANNEL_UA_STATE_RING != CCMSCommonGetAccountState(pCaller))
    {
        CCMSSetAccountState(pCCMSControl, pCaller, CCMS_CHANNEL_UA_STATE_RING);

        // 将被叫的媒体连接给主叫
        FX_MSG_TYPE_TO_FS_media_control_t mediaControlData;   
        memset(&mediaControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_media_control_t));
        FX_strncpy(mediaControlData.controlAct, "MixConnect", sizeof(mediaControlData.controlAct));
        FX_strncpy(mediaControlData.mixUuid, pCaller->channelId, sizeof(mediaControlData.mixUuid));
        CCMSSendMsg(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), FX_MSG_TYPE_TO_FS_media_control, &mediaControlData);
    }

    return 0;
}

int CCMSWorkProcessEventCOCL_SD_MC(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{  
    return 0;
}

int CCMSWorkProcessEventCOCL_SD_AW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{  
    CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CONFIRM);

#if 1
    // 将被叫的媒体连接给主叫
    FX_MSG_TYPE_TO_FS_media_control_t mediaControlData;                 
    CCMSChannelUa *callee = CCMSCommonCalleeGet(pCCMSControl);

    memset(&mediaControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_media_control_t));
    FX_strncpy(mediaControlData.controlAct, "MixConnect", sizeof(mediaControlData.controlAct));
    FX_strncpy(mediaControlData.mixUuid, callee->channelId, sizeof(mediaControlData.mixUuid));
    CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_FS_media_control, &mediaControlData);
#endif

    // 坐席外呼
    CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_INCH);      
    return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IC, NULL);
}

int CCMSWorkProcessEventCOCL_SD_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{  
    CCMSSetUaCallReason(CCMSCommonCallerGet(pCCMSControl), CALL_REASON_ACCOUNT_BEFORE_CALL_ESTABLISHED, 0);  
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

