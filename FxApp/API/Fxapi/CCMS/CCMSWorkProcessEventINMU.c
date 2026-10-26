#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventINMU.h"


int CCMSWorkProcessEventINMU_CI_IM(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSChannelUa *pCustomer = CCMSCommonCallerGet(pCCMSControl);

    #if 0
    FX_MSG_TYPE_TO_FS_record_control_t recordControlData;

    memset(&recordControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_record_control_t));
    FX_strncpy(recordControlData.controlAct, "StartRecord", sizeof(recordControlData.controlAct));
    FX_strncpy(recordControlData.readFilename,  "read.raw", sizeof(recordControlData.readFilename));
    FX_strncpy(recordControlData.writeFilename, "write.raw", sizeof(recordControlData.writeFilename));
    CCMSSendMsg(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), FX_MSG_TYPE_TO_FS_record_control, &recordControlData);
    #endif

    pCustomer->isIvrFlow = TRUE;
    return CCMSSendMsg(pCCMSControl, pCustomer, FX_MSG_TYPE_TO_VCMS_enter_ivr, NULL);
}

int CCMSWorkProcessEventINMU_CL_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGetByUuid(pCCMSControl, pFsCallStateData->msgChannelId), CCMS_CHANNEL_UA_STATE_DISCONNECT);
}

int CCMSWorkProcessEventINMU_DF(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    switch(pTaskData->event) 
    {
        case CCMS_EVENT_FS_IS:
        {        
            FX_MSG_TYPE_FS_SD_state_data_t *pFsStateData = &(pTaskData->msg->data.msg_body.data.fsStateData);
            return CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_VCMS_state_data, 
            pFsStateData->stateData);
        }
        case CCMS_EVENT_FS_SD:
        {
            FX_MSG_TYPE_FS_SD_dtmf_data_t *pFsDtmfData = &(pTaskData->msg->data.msg_body.data.fsDtmfData);
            return CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_VCMS_dtmf_data, 
                               pFsDtmfData->dtmfData);
        }
        case CCMS_EVENT_VC_PY:
        {
            FX_MSG_TYPE_TO_CCMS_start_play_t *pStartPlayData = &(pTaskData->msg->data.msg_body.data.startPlayData);

            if(1 == pStartPlayData->is_allow_digit )
            {
                FX_MSG_TYPE_TO_FS_play_control_t  playControlData;
                
                memset(&playControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_play_control_t));
                
                FX_strncpy(playControlData.controlAct, "StartPlayAndDigit", sizeof(playControlData.controlAct));
                FX_strncpy(playControlData.fileName, pStartPlayData->file_name, sizeof(playControlData.fileName));
                return CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_FS_play_control, &playControlData);
            }
            else
            {
                FX_MSG_TYPE_TO_FS_play_control_t  playControlData;
                
                memset(&playControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_play_control_t));
                
                FX_strncpy(playControlData.controlAct, "StartPlay", sizeof(playControlData.controlAct));
                FX_strncpy(playControlData.fileName, pStartPlayData->file_name, sizeof(playControlData.fileName));
                return CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_FS_play_control, &playControlData);
            }
        }
        case CCMS_EVENT_VC_SD:
        {
            FX_MSG_TYPE_TO_FS_dtmf_control_t  dtmfControlData;
            FX_MSG_TYPE_TO_CCMS_start_digit_t *pStartDigitData = &(pTaskData->msg->data.msg_body.data.startDigitData);
            
            memset(&dtmfControlData, 0x0, sizeof(FX_MSG_TYPE_TO_FS_dtmf_control_t));
 
            FX_strncpy(dtmfControlData.controlAct, "StartDigit", sizeof(dtmfControlData.controlAct));
            snprintf(dtmfControlData.time_duration, sizeof(dtmfControlData.time_duration),"%d", pStartDigitData->time_duration);
            snprintf(dtmfControlData.digit_num, sizeof(dtmfControlData.digit_num),"%d", pStartDigitData->digit_num);
            snprintf(dtmfControlData.digit_termitator, sizeof(dtmfControlData.digit_termitator),"%d", pStartDigitData->is_end_key);

            return CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_FS_dtmf_control, &dtmfControlData);
        }
        case CCMS_EVENT_VC_TS:
        {        
            FX_MSG_TYPE_TO_CCMS_trans_seat_t *pTransSeatData = &(pTaskData->msg->data.msg_body.data.transSeatData);
            return 0;
        }
        case CCMS_EVENT_VC_TG:
        {        
            CCMSChannelUa *pCallee = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_Account_Callee, NULL);            
            CCMSCommonUaTransGroupDataAlloc(pCCMSControl, pCallee, &(pTaskData->msg->data.msg_body.data.transGroupData));
            return CCMSSendMsg(pCCMSControl, pCallee, FX_MSG_TYPE_CCMS_TO_GCMS_trans_group, pCallee->data.accountData.pTsGroupData);
        }
        case CCMS_EVENT_VC_OV:
        {
            return CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLED);
        }
        case CCMS_EVENT_GC_QN:
        {
            CCMSChannelUa  *pCallee = CCMSCommonLastUaGet(pCCMSControl);
            pCallee->data.accountData.enqueue_time = time(NULL);
            return 0;
        }
        case CCMS_EVENT_GC_TR:
        {
            FX_MSG_TYPE_GCMS_TO_CCMS_trans_result_t *pTsResultData = &(pTaskData->msg->data.msg_body.data.tsResultData);
            return CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_VCMS_state_data, pTsResultData->resultData);
        }
        case CCMS_EVENT_GC_TS:
        {
            CCMSChannelUa  *pCallee = CCMSCommonLastUaGet(pCCMSControl);
            FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat_t *pTsSeatData = &(pTaskData->msg->data.msg_body.data.tsSeatData);
            DB_FX_ACCOUNT dbAccount;
            
            memset(&dbAccount, 0x0, sizeof(DB_FX_ACCOUNT));
            dbAccount.seid = pCCMSControl->seid;
            dbAccount.eid = pCCMSControl->eid;
            FX_strncpy(dbAccount.number, pTsSeatData->number, sizeof(dbAccount.number));
            if(0 != DbAccessAccountReadByNumber(&dbAccount))
            {
                // 9999 异常处理
                return -1;
            }
        
            CCMSCommonUaInit(pCCMSControl, pCallee, &dbAccount);

            CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_IMCI);      
            return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IN, NULL); 
        }
    }
}

