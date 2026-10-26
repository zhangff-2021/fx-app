
#include "CCMSCore.h"
#include "CCMSTransferData.h"

static int CCMSSendToFS(CCMSControl *pCCMSControl, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatCCMSJsonData(pMsgData, buff);

    if( '\0' == pCCMSControl->MccpMqAddr[0])
    {  
        CCMSCoreData *pCoreData = CCMSCoreDataGet();
        //MPGlobalChannelGet(pCoreData->bootcfg->areaId, pCCMSControl->MccpMqAddr);
        FSGlobalChannelGet(pCoreData->bootcfg->areaId, pCCMSControl->MccpMqAddr);
    }
    
    FxDevLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, 
            "msgtype:%d msg_key:%s \n >>> FS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pCCMSControl->MccpMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pCCMSControl->MccpMqAddr, ServerId);
}

static int CCMSSendToACMS(CCMSControl *pCCMSControl, CCMSChannelUa *ua, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatCCMSJsonData(pMsgData, buff);

    if( '\0' == ua->data.accountData.ACMSMqAddr[0])
    {  
        CCMSCoreData *pCoreData = CCMSCoreDataGet();
        ACMSGlobalInsideChannelGet(pCoreData->bootcfg->areaId, ua->data.accountData.ACMSMqAddr);
    }
    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, 
            "msgtype:%d msg_key:%s \n >>> ACMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            ua->data.accountData.ACMSMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            ua->data.accountData.ACMSMqAddr, ServerId);
}


static int CCMSSendToVCMS(CCMSControl *pCCMSControl, CCMSChannelUa *ua, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatCCMSJsonData(pMsgData, buff);

    if( '\0' == ua->VCMSMqAddr[0])
    {  
        CCMSCoreData *pCoreData = CCMSCoreDataGet();
        VCMSGlobalInsideChannelGet(pCoreData->bootcfg->areaId, ua->VCMSMqAddr);
    }
    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, 
            "msgtype:%d msg_key:%s \n >>> VCMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            ua->VCMSMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            ua->VCMSMqAddr, ServerId);
}

static int CCMSSendToGCMS(CCMSControl *pCCMSControl, CCMSChannelUa *ua, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatCCMSJsonData(pMsgData, buff);

    if( '\0' == ua->GCMSMqAddr[0])
    {  
        CCMSCoreData *pCoreData = CCMSCoreDataGet();
        GCMSGlobalInsideChannelGet(pCoreData->bootcfg->areaId, ua->GCMSMqAddr);
    }
    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, 
            "msgtype:%d msg_key:%s \n >>> GCMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            ua->GCMSMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            ua->GCMSMqAddr, ServerId);
}


static int CCMSMsgIdInit(char *msgId, int len)
{
    struct timeval tv;
    char randstr[16] = {0};
    gettimeofday(&tv,NULL);

    FX_random_string(&tv, randstr, 8);
    snprintf(msgId, len, "%s_%ld", randstr, tv.tv_sec);
    return 0;
}

static void CCMSMsgInit(
    CCMSControl         *pCCMSControl,
    CCMSChannelUa       *ua,
    int                  msgType, 
    fx_msg_t            *data,
    void                *userData)
{
    CCMSCoreData *pCoreData = CCMSCoreDataGet();

    memset(data, 0, sizeof(fx_msg_t));
    FX_strncpy(data->msgName, g_msg_data[msgType].msg_name, sizeof(data->msgName));
    FX_strncpy(data->msgAddr, pCoreData->func_array[3].channel_name, sizeof(data->msgAddr));
    data->seid = pCCMSControl->seid;
    data->eid = pCCMSControl->eid;    
    data->msgType = msgType;
    if( msgType == FX_MSG_TYPE_TO_FS_call ||
        msgType == FX_MSG_TYPE_TO_FS_call_control ||
        msgType == FX_MSG_TYPE_TO_FS_play_control ||
        msgType == FX_MSG_TYPE_TO_FS_media_control ||
        msgType == FX_MSG_TYPE_TO_FS_dtmf_control ||
        msgType == FX_MSG_TYPE_TO_FS_asr_control ||
        msgType == FX_MSG_TYPE_TO_FS_record_control)
    {
        FX_strncpy(data->msgKey, pCCMSControl->sessionId, sizeof(data->msgKey));
    }
    else if( msgType == FX_MSG_TYPE_TO_ACMS_callout_rsp ||
             msgType == FX_MSG_TYPE_TO_ACMS_call_control_rsp ||
             msgType == FX_MSG_TYPE_TO_ACMS_state_notify ||
             msgType == FX_MSG_TYPE_TO_ACMS_called_state_notify ||
             msgType == FX_MSG_TYPE_TO_ACMS_callin_account ||
             msgType == FX_MSG_TYPE_TO_ACMS_callin_account_cancel)
    {
        snprintf(data->msgKey, sizeof(data->msgKey), "%lu_%s", pCCMSControl->eid, ua->channelNumber);
    }
    else if( msgType >= FX_MSG_TYPE_TO_VCMS_enter_ivr &&
             msgType <= FX_MSG_TYPE_TO_VCMS_speech_data)
    {
        snprintf(data->msgKey, sizeof(data->msgKey), "f_%lu_%lu", pCCMSControl->eid, ua->flow_id);
    }
    else if( msgType == FX_MSG_TYPE_CCMS_TO_GCMS_trans_group ||
             msgType == FX_MSG_TYPE_CCMS_TO_GCMS_trans_over)
    {
        snprintf(data->msgKey, sizeof(data->msgKey), "g_%lu_%lu", pCCMSControl->eid, ua->data.accountData.group_id);
    }
    
    switch(msgType)
    {
        case FX_MSG_TYPE_TO_FS_call:
        {
            FX_strncpy(data->data.msg_body.data.callData.msgChannelName, ua->channelUaNumber, sizeof(data->data.msg_body.data.callData.msgChannelName));
            FX_strncpy(data->data.msg_body.data.callData.msgChannelId, ua->channelId, sizeof(data->data.msg_body.data.callData.msgChannelId));
      
            FX_strncpy(data->data.msg_body.data.callData.inviteContact, 
                       ua->invite_contact, 
                       sizeof(data->data.msg_body.data.callData.inviteContact));
            FX_strncpy(data->data.msg_body.data.callData.inviteFromUri, 
                       ua->invite_from_uri, 
                       sizeof(data->data.msg_body.data.callData.inviteFromUri));
            FX_strncpy(data->data.msg_body.data.callData.inviteFromDisplay, 
                       ua->invite_from_display, 
                       sizeof(data->data.msg_body.data.callData.inviteFromDisplay));
            FX_strncpy(data->data.msg_body.data.callData.inviteRouteUri, 
                       ua->invite_route_uri, 
                       sizeof(data->data.msg_body.data.callData.inviteRouteUri));
            break;
        }
        case FX_MSG_TYPE_TO_FS_call_control:
        {   
            FX_strncpy(data->data.msg_body.data.callControlData.controlAct, (char *)userData, 
                       sizeof(data->data.msg_body.data.callControlData.controlAct));
            FX_strncpy(data->data.msg_body.data.callControlData.msgChannelName, ua->channelUaNumber, sizeof(data->data.msg_body.data.callControlData.msgChannelName));
            FX_strncpy(data->data.msg_body.data.callControlData.msgChannelId, ua->channelId, sizeof(data->data.msg_body.data.callControlData.msgChannelId));
            break;
        }
        case FX_MSG_TYPE_TO_FS_media_control:
        {
            memcpy(&data->data.msg_body.data.mediaControlData, userData, 
                   sizeof(data->data.msg_body.data.mediaControlData));
            FX_strncpy(data->data.msg_body.data.mediaControlData.msgChannelName, ua->channelUaNumber, sizeof(data->data.msg_body.data.mediaControlData.msgChannelName));
            FX_strncpy(data->data.msg_body.data.mediaControlData.msgChannelId, ua->channelId, sizeof(data->data.msg_body.data.mediaControlData.msgChannelId));
            break;
        }
        case FX_MSG_TYPE_TO_FS_play_control:
        {
            memcpy(&data->data.msg_body.data.playControlData, userData, 
                   sizeof(data->data.msg_body.data.playControlData));
            FX_strncpy(data->data.msg_body.data.playControlData.msgChannelName, ua->channelUaNumber, sizeof(data->data.msg_body.data.playControlData.msgChannelName));
            FX_strncpy(data->data.msg_body.data.playControlData.msgChannelId, ua->channelId, sizeof(data->data.msg_body.data.playControlData.msgChannelId));
            break;
        }
        case FX_MSG_TYPE_TO_FS_asr_control:
        {            
            memcpy(&data->data.msg_body.data.asrControlData, userData, 
                   sizeof(data->data.msg_body.data.asrControlData));
            FX_strncpy(data->data.msg_body.data.asrControlData.msgChannelName, ua->channelUaNumber, sizeof(data->data.msg_body.data.asrControlData.msgChannelName));
            FX_strncpy(data->data.msg_body.data.asrControlData.msgChannelId, ua->channelId, sizeof(data->data.msg_body.data.asrControlData.msgChannelId));
            break;
        }
        case FX_MSG_TYPE_TO_FS_record_control:
        {
            memcpy(&data->data.msg_body.data.recordControlData, userData, 
                   sizeof(data->data.msg_body.data.recordControlData));
            FX_strncpy(data->data.msg_body.data.recordControlData.msgChannelName, ua->channelUaNumber, sizeof(data->data.msg_body.data.recordControlData.msgChannelName));
            FX_strncpy(data->data.msg_body.data.recordControlData.msgChannelId, ua->channelId, sizeof(data->data.msg_body.data.recordControlData.msgChannelId));
            break;
        }
        case FX_MSG_TYPE_TO_FS_dtmf_control:
        {
            memcpy(&data->data.msg_body.data.dtmfControlData, userData, 
                   sizeof(data->data.msg_body.data.dtmfControlData));
            FX_strncpy(data->data.msg_body.data.dtmfControlData.msgChannelName, ua->channelUaNumber, sizeof(data->data.msg_body.data.dtmfControlData.msgChannelName));
            FX_strncpy(data->data.msg_body.data.dtmfControlData.msgChannelId, ua->channelId, sizeof(data->data.msg_body.data.dtmfControlData.msgChannelId));
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_callout_rsp:
        {
            FX_MSG_TYPE_TO_ACMS_callout_rsp_t *pCalloutRspData = &(data->data.msg_body.data.calloutRspData);
            pCalloutRspData->acc_index = ua->uaIndex;
            FX_strncpy(pCalloutRspData->session_id, pCCMSControl->sessionId, sizeof(pCalloutRspData->session_id));
            if(userData == NULL)
            {
                pCalloutRspData->rsp_code = 0; // 成功
            }
            else
            {
                pCalloutRspData->rsp_code = *(int *)userData;
            }
        }
        case FX_MSG_TYPE_TO_ACMS_call_control_rsp:
        {
            FX_MSG_TYPE_TO_ACMS_callcontrol_rsp_t *pCallControlRspData = &(data->data.msg_body.data.callControlRspData);
            pCallControlRspData->acc_index = ua->uaIndex;
            FX_strncpy(pCallControlRspData->session_id, pCCMSControl->sessionId, sizeof(pCallControlRspData->session_id));
            if(userData == NULL)
            {
                pCallControlRspData->rsp_code = 0; // 成功
            }
            else
            {
                pCallControlRspData->rsp_code = *(int *)userData;
            }
        }
        case FX_MSG_TYPE_TO_ACMS_state_notify:
        {
            FX_MSG_TYPE_TO_ACMS_state_notify_t *pStateNotifyData = &(data->data.msg_body.data.stateNotifyData);
            pStateNotifyData->acc_index = ua->uaIndex;
            FX_strncpy(pStateNotifyData->callState, (char *)userData, sizeof(pStateNotifyData->callState));
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_called_state_notify:
        {
            FX_MSG_TYPE_TO_ACMS_called_state_notify_t *pCalledStateNotifyData = &(data->data.msg_body.data.calledStateNotifyData);
            pCalledStateNotifyData->acc_index = ua->uaIndex;
            FX_strncpy(pCalledStateNotifyData->callState, (char *)userData, sizeof(pCalledStateNotifyData->callState));
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_callin_account:
        {
            FX_MSG_TYPE_TO_ACMS_callin_account_t *pCallinAccountData = &(data->data.msg_body.data.callinAccountData);
            pCallinAccountData->acc_index = ua->uaIndex; 
            FX_strncpy(pCallinAccountData->session_id, pCCMSControl->sessionId, sizeof(pCallinAccountData->session_id));
            FX_strncpy(pCallinAccountData->customer_number, (char *)userData, sizeof(pCallinAccountData->customer_number));
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_callin_account_cancel:
        {
            FX_MSG_TYPE_TO_ACMS_callin_account_cancel_t *pCallinAccountCancelData = &(data->data.msg_body.data.callinAccountCancelData);
            pCallinAccountCancelData->acc_index = ua->uaIndex;
            break;
        }
        case FX_MSG_TYPE_TO_VCMS_enter_ivr:
        {
            FX_MSG_TYPE_TO_VCMS_enter_ivr_t *pEnterIvrData = &(data->data.msg_body.data.enterIvrData);
            FX_strncpy(pEnterIvrData->session_id, pCCMSControl->sessionId, sizeof(pEnterIvrData->session_id));
            break;
        }
        case FX_MSG_TYPE_TO_VCMS_out_ivr:
        {
            FX_MSG_TYPE_TO_VCMS_out_ivr_t *pOutIvrData = &(data->data.msg_body.data.outIvrData);
            FX_strncpy(pOutIvrData->session_id, pCCMSControl->sessionId, sizeof(pOutIvrData->session_id));
            break;
        }
        case FX_MSG_TYPE_TO_VCMS_state_data:
        {
            FX_MSG_TYPE_TO_VCMS_state_data_t *pStateData = &(data->data.msg_body.data.stateData);
            FX_strncpy(pStateData->session_id, pCCMSControl->sessionId, sizeof(pStateData->session_id));
            FX_strncpy(pStateData->state_data, (char *)userData, sizeof(pStateData->state_data));
            break;
        }
        case FX_MSG_TYPE_TO_VCMS_dtmf_data:
        {
            FX_MSG_TYPE_TO_VCMS_dtmf_data_t *pDtmfData = &(data->data.msg_body.data.dtmfData);
            FX_strncpy(pDtmfData->session_id, pCCMSControl->sessionId, sizeof(pDtmfData->session_id));           
            FX_strncpy(pDtmfData->dtmf_data, (char *)userData, sizeof(pDtmfData->dtmf_data));
            break;
        }
        case FX_MSG_TYPE_TO_VCMS_speech_data:
        {
            FX_MSG_TYPE_TO_VCMS_speech_data_t *pSpeechData = &(data->data.msg_body.data.speechData);
            FX_strncpy(pSpeechData->session_id, pCCMSControl->sessionId, sizeof(pSpeechData->session_id));           
            FX_strncpy(pSpeechData->speech_data, (char *)userData, sizeof(pSpeechData->speech_data));
            break;
        }
        case FX_MSG_TYPE_CCMS_TO_GCMS_trans_group:
        {
            memcpy(&data->data.msg_body.data.tsGroupData, userData, sizeof(data->data.msg_body.data.tsGroupData));
            break;
        }
        case FX_MSG_TYPE_CCMS_TO_GCMS_trans_over:
        {
            memcpy(&data->data.msg_body.data.tsOverData, userData, sizeof(data->data.msg_body.data.tsOverData));
            break;
        }
    }
}

int CCMSSendMsg(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int msgType, void *userData)
{
    fx_msg_t msgData;
    
    CCMSMsgInit(pCCMSControl, ua, msgType, &msgData, userData);

    if( msgType == FX_MSG_TYPE_TO_FS_call ||
        msgType == FX_MSG_TYPE_TO_FS_call_control ||
        msgType == FX_MSG_TYPE_TO_FS_play_control ||
        msgType == FX_MSG_TYPE_TO_FS_media_control ||
        msgType == FX_MSG_TYPE_TO_FS_dtmf_control ||
        msgType == FX_MSG_TYPE_TO_FS_asr_control ||
        msgType == FX_MSG_TYPE_TO_FS_record_control)
    {
        return CCMSSendToFS(pCCMSControl, &msgData);
    }
    else if( msgType == FX_MSG_TYPE_TO_ACMS_callout_rsp ||
             msgType == FX_MSG_TYPE_TO_ACMS_call_control_rsp ||
             msgType == FX_MSG_TYPE_TO_ACMS_state_notify ||
             msgType == FX_MSG_TYPE_TO_ACMS_called_state_notify ||
             msgType == FX_MSG_TYPE_TO_ACMS_callin_account ||
             msgType == FX_MSG_TYPE_TO_ACMS_callin_account_cancel)
    {
        return CCMSSendToACMS(pCCMSControl, ua, &msgData);
    }
    else if( msgType >= FX_MSG_TYPE_TO_VCMS_enter_ivr &&
             msgType <= FX_MSG_TYPE_TO_VCMS_speech_data)
    {
        return CCMSSendToVCMS(pCCMSControl, ua, &msgData);
    }
    else if( msgType == FX_MSG_TYPE_CCMS_TO_GCMS_trans_group ||
             msgType == FX_MSG_TYPE_CCMS_TO_GCMS_trans_over)
    {
        return CCMSSendToGCMS(pCCMSControl, ua, &msgData);
    }
    return 0;  
}

