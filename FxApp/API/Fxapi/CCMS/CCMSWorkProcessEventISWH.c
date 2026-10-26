
#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventISWH.h"

int CCMSWorkProcessEventISWH_CL_IW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSChannelUa *callee =CCMSCommonCalleeGet(pCCMSControl);
    FX_MSG_TYPE_TO_FS_record_control_t recordControlData;

    memset(&recordControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_record_control_t));
    FX_strncpy(recordControlData.controlAct, "StartRecord", sizeof(recordControlData.controlAct));
    FX_strncpy(recordControlData.readFilename,  "read.raw", sizeof(recordControlData.readFilename));
    FX_strncpy(recordControlData.writeFilename, "write.raw", sizeof(recordControlData.writeFilename));
    CCMSSendMsg(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), FX_MSG_TYPE_TO_FS_record_control, &recordControlData);

    callee->isIvrFlow = TRUE;
    callee->flow_id = 10;
    return CCMSSendMsg(pCCMSControl, callee, FX_MSG_TYPE_TO_VCMS_enter_ivr, NULL);
}

int CCMSWorkProcessEventISWH_CL_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventISWH_SD_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventISWH_SM_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_CCMS_call_control_t *pCcmsCallControlData = &(pTaskData->msg->data.msg_body.data.ccmsCallControlData);

    // 响应操作请求 （成功响应）
    CCMSSendMsg(pCCMSControl, CCMSCommonUaGetByIndex(pCCMSControl, pCcmsCallControlData->acc_index), FX_MSG_TYPE_TO_ACMS_call_control_rsp, NULL);

    return CCMSSetAccountState(pCCMSControl, CCMSCommonUaGetByIndex(pCCMSControl, pCcmsCallControlData->acc_index), CCMS_CHANNEL_UA_STATE_CALLED);
}

int CCMSWorkProcessEventISWH_DF(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    switch(pTaskData->event) 
    {
        case CCMS_EVENT_FS_IS:
        {        
            FX_MSG_TYPE_FS_SD_state_data_t *pFsStateData = &(pTaskData->msg->data.msg_body.data.fsStateData);
            return CCMSSendMsg(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), FX_MSG_TYPE_TO_VCMS_state_data, 
            pFsStateData->stateData);
        }
        case CCMS_EVENT_FS_SY:
        {        
            FX_MSG_TYPE_FS_SD_speech_data_t *pFsSpeechData = &(pTaskData->msg->data.msg_body.data.fsSpeechData);
            return CCMSSendMsg(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), FX_MSG_TYPE_TO_VCMS_speech_data, 
                               pFsSpeechData->speechData);
        }
        case CCMS_EVENT_FS_SD:
        {
            break;
        }
        case CCMS_EVENT_VC_PY:
        {
            FX_MSG_TYPE_TO_CCMS_start_play_t *pStartPlayData = &(pTaskData->msg->data.msg_body.data.startPlayData);

            if(1 == pStartPlayData->is_allow_say )
            {
                FX_MSG_TYPE_TO_FS_asr_control_t  asrControlData;

                memset(&asrControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_asr_control_t));
                
                FX_strncpy(asrControlData.controlAct, "StartAsrPlay", sizeof(asrControlData.controlAct));
                FX_strncpy(asrControlData.fileName, pStartPlayData->file_name, sizeof(asrControlData.fileName));
                return CCMSSendMsg(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), FX_MSG_TYPE_TO_FS_asr_control, &asrControlData);
            }
            else
            {
                FX_MSG_TYPE_TO_FS_play_control_t  playControlData;
                
                memset(&playControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_play_control_t));
                
                FX_strncpy(playControlData.controlAct, "StartPlay", sizeof(playControlData.controlAct));
                FX_strncpy(playControlData.fileName, pStartPlayData->file_name, sizeof(playControlData.fileName));
                return CCMSSendMsg(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), FX_MSG_TYPE_TO_FS_play_control, &playControlData);
            }
        }
        case CCMS_EVENT_VC_SY:
        {
            FX_MSG_TYPE_TO_CCMS_start_say_t *pStartSayData = &(pTaskData->msg->data.msg_body.data.startSayData);
            FX_MSG_TYPE_TO_FS_asr_control_t  asrControlData;
            
            memset(&asrControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_asr_control_t));

            FX_strncpy(asrControlData.controlAct, "StartAsr", sizeof(asrControlData.controlAct));
            snprintf(asrControlData.time_duration, sizeof(asrControlData.time_duration), "%d", pStartSayData->time_duration);
            return CCMSSendMsg(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), FX_MSG_TYPE_TO_FS_asr_control, &asrControlData);
        }
        case CCMS_EVENT_VC_OV:
        {
            return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLED);
        }
    }
}

