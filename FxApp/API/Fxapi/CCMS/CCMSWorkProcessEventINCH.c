
#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventINCH.h"

int CCMSWorkProcessEventINCH_SL_IC(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_FS_record_control_t recordControlData;

#if 0    
    //9999 后期将消息合并发送
    memset(&recordControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_record_control_t));
    FX_strncpy(recordControlData.controlAct, "StartRecord", sizeof(recordControlData.controlAct));
    FX_strncpy(recordControlData.readFilename,  "callee_read.raw", sizeof(recordControlData.readFilename));
    FX_strncpy(recordControlData.writeFilename, "callee_write.raw", sizeof(recordControlData.writeFilename));
    CCMSSendMsg(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), FX_MSG_TYPE_TO_FS_record_control, &recordControlData);
#endif



#if 0
    memset(&recordControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_record_control_t));
    FX_strncpy(recordControlData.controlAct, "StartRecord", sizeof(recordControlData.controlAct));
    FX_strncpy(recordControlData.readFilename,  "caller_read.raw", sizeof(recordControlData.readFilename));
    FX_strncpy(recordControlData.writeFilename, "caller_write.raw", sizeof(recordControlData.writeFilename));
    CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_FS_record_control, &recordControlData);
 #endif

#if 0
    FX_MSG_TYPE_TO_FS_asr_control_t  asrControlData;
    CCMSChannelUa                    *pCalleeUa   = CCMSCommonCalleeGet(pCCMSControl);
    char                              metaJson[1024];
    const char                       *pSessionId  = (pTaskData && pTaskData->msgKey[0]) ? pTaskData->msgKey : "";
    const char                       *pChannelNum = (pCalleeUa && pCalleeUa->channelNumber[0]) ? pCalleeUa->channelNumber : "";

    memset(&asrControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_asr_control_t));

    FX_strncpy(asrControlData.controlAct,   "ai_stream", sizeof(asrControlData.controlAct));
    FX_strncpy(asrControlData.streamUrl,    "ws://127.0.0.1:8765/stream", sizeof(asrControlData.streamUrl));
    FX_strncpy(asrControlData.streamAction, "start", sizeof(asrControlData.streamAction));

    /* 2026-09-03: 透传 sessionId / channelNumber 到 bot metadata
     *   sessionId     -> pTaskData->msgKey       (CCMS 任务 key = msgKey)
     *   channelNumber -> pCalleeUa->channelNumber (被叫号码 / 坐席分机号)
     * bot 通过首帧 metadata JSON 拿到，便于关联 CRM/工单/坐席
     */
    snprintf(metaJson, sizeof(metaJson),
        "{\"sessionId\":\"%s\",\"channelNumber\":\"%s\"}",
        pSessionId, pChannelNum);
    FX_strncpy(asrControlData.metadata, metaJson, sizeof(asrControlData.metadata));

    CCMSSendMsg(pCCMSControl, pCalleeUa, FX_MSG_TYPE_TO_FS_asr_control, &asrControlData);
#endif

#if 1
    FX_MSG_TYPE_TO_FS_asr_control_t  asrControlData;
    CCMSChannelUa                    *pCalleeUa   = CCMSCommonCalleeGet(pCCMSControl);
    char                              metaJson[1024];
    const char                       *pSessionId  = pCCMSControl->sessionId;

    memset(&asrControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_asr_control_t));

    FX_strncpy(asrControlData.controlAct,   "ai_stream", sizeof(asrControlData.controlAct));
    FX_strncpy(asrControlData.streamUrl,    "ws://127.0.0.1:8000/ws/funasr/customer", sizeof(asrControlData.streamUrl));
    FX_strncpy(asrControlData.streamAction, "start", sizeof(asrControlData.streamAction));

    snprintf(metaJson, sizeof(metaJson),
        "{\"sessionId\":\"call-20260904-001\",\"channelNumber\":\"%s\"}",
        pCalleeUa->channelNumber);
    FX_strncpy(asrControlData.metadata, metaJson, sizeof(asrControlData.metadata));

    CCMSSendMsg(pCCMSControl, pCalleeUa, FX_MSG_TYPE_TO_FS_asr_control, &asrControlData);


    CCMSChannelUa                  *pCallerUa   = CCMSCommonCallerGet(pCCMSControl);

    memset(&asrControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_asr_control_t));

    FX_strncpy(asrControlData.controlAct,   "ai_stream", sizeof(asrControlData.controlAct));
    FX_strncpy(asrControlData.streamUrl,    "ws://127.0.0.1:8000/ws/funasr/agent", sizeof(asrControlData.streamUrl));
    FX_strncpy(asrControlData.streamAction, "start", sizeof(asrControlData.streamAction));

    snprintf(metaJson, sizeof(metaJson),
            "{\"sessionId\":\"call-20260904-001\",\"channelNumber\":\"%s\"}",
             pCallerUa->channelNumber);
    FX_strncpy(asrControlData.metadata, metaJson, sizeof(asrControlData.metadata));

    CCMSSendMsg(pCCMSControl, pCallerUa, FX_MSG_TYPE_TO_FS_asr_control, &asrControlData);
#endif

    return 0;
}

int CCMSWorkProcessEventINCH_CL_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventINCH_SD_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    CCMSSetUaCallReason(CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CALL_REASON_ACCOUNT_IN_CALL, 0);
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventINCH_SM_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_CCMS_call_control_t *pCcmsCallControlData = &(pTaskData->msg->data.msg_body.data.ccmsCallControlData);

    // 响应操作请求 （成功响应）
    CCMSSendMsg(pCCMSControl, CCMSCommonUaGetByIndex(pCCMSControl, pCcmsCallControlData->acc_index), FX_MSG_TYPE_TO_ACMS_call_control_rsp, NULL);

    return CCMSSetAccountState(pCCMSControl, CCMSCommonUaGetByIndex(pCCMSControl, pCcmsCallControlData->acc_index), CCMS_CHANNEL_UA_STATE_CALLED);
}

