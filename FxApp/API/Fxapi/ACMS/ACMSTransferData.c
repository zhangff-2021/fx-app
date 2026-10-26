
#include "ACMSCore.h"
#include "ACMSTransferData.h"

int ACMSSendToRAMS(ACMSControl *pACMSControl, char *request_uuid, char *toMqAddr,char *buff)
{
    int  ServerId = FxGetMqServerId();
    ACMSCoreData *pCoreData = ACMSCoreDataGet();

    FxLog(LOG_LEVEL_INFO, pACMSControl->accNumber, 
            ">>> RAMS to %s request_uuid:%s \n"\
            "========================================\n%s\n\n\n--end msg--\n",
            toMqAddr, request_uuid, buff);

    return CallCenterMQPush(0, request_uuid, (const void *)buff, pCoreData->func_array[3].channel_name,
                            toMqAddr, ServerId);
}


static int ACMSSendToCCMS(ACMSControl *pACMSControl, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatACMSJsonData(pMsgData, buff);

    if( '\0' == pACMSControl->callData->CCMSMqAddr[0])
    {  
        ACMSCoreData *pCoreData = ACMSCoreDataGet();
        CCMSGlobalChannelGet(pCoreData->bootcfg->areaId, pACMSControl->callData->CCMSMqAddr);
    }
    
    FxLog(LOG_LEVEL_INFO, pACMSControl->accNumber, 
            "msgtype:%d msg_key:%s \n >>> CCMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pACMSControl->callData->CCMSMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pACMSControl->callData->CCMSMqAddr, ServerId);
}

static int ACMSSendToCIMS(ACMSControl *pACMSControl, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatACMSJsonData(pMsgData, buff);
    
    FxLog(LOG_LEVEL_INFO, pACMSControl->accNumber, 
            "msgtype:%d msg_key:%s \n >>> CIMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pACMSControl->callData->data.sipCalloutData.calloutCallinCIMSMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pACMSControl->callData->data.sipCalloutData.calloutCallinCIMSMqAddr, ServerId);
}


static int ACMSSendToRCMS(ACMSControl *pACMSControl, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatACMSJsonData(pMsgData, buff);
    
    FxLog(LOG_LEVEL_INFO, pACMSControl->accNumber, 
            "msgtype:%d msg_key:%s \n >>> RCMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pACMSControl->regsData->RMSMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pACMSControl->regsData->RMSMqAddr, ServerId);
}

static int ACMSSendToGCMS(ACMSControl *pACMSControl, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatACMSJsonData(pMsgData, buff);
    
    FxLog(LOG_LEVEL_INFO, pACMSControl->accNumber, 
            "msgtype:%d msg_key:%s \n >>> GCMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pMsgData->msgRecvAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pMsgData->msgRecvAddr, ServerId);
}


static int ACMSMsgIdInit(char *msgId, int len)
{
    struct timeval tv;
    char randstr[16] = {0};
    gettimeofday(&tv,NULL);

    FX_random_string(&tv, randstr, 8);
    snprintf(msgId, len, "%s_%ld", randstr, tv.tv_sec);
    return 0;
}

static void ACMSMsgInit(
    ACMSControl         *pACMSControl,
    int                  msgType, 
    fx_msg_t            *data,
    void                *userData)
{
    ACMSCoreData *pCoreData = ACMSCoreDataGet();

    memset(data, 0, sizeof(fx_msg_t));
    FX_strncpy(data->msgName, g_msg_data[msgType].msg_name, sizeof(data->msgName));
    FX_strncpy(data->msgAddr, pCoreData->func_array[3].channel_name, sizeof(data->msgAddr));
    data->seid = pACMSControl->seid;
    data->eid = pACMSControl->eid;    
    data->msgType = msgType;
    if( msgType == FX_MSG_TYPE_TO_CCMS_callout ||
        msgType == FX_MSG_TYPE_TO_CCMS_call_control ||
        msgType == FX_MSG_TYPE_TO_CCMS_callin_account_rsp )
    {
        snprintf(data->msgKey, sizeof(data->msgKey), "%s", pACMSControl->callData->sessionId);
    }
    else if(msgType == FX_MSG_TYPE_TO_CIMS_callout_callin_rsp)
    {
        snprintf(data->msgKey, sizeof(data->msgKey), "%s", pACMSControl->callData->data.sipCalloutData.calloutCallinSessionId);
    }
    else if(msgType == FX_MSG_TYPE_TO_RCMS_GMQ_RSP)
    { 
        snprintf(data->msgKey, sizeof(data->msgKey), "%s", pACMSControl->accNumber); 
    }
    
    switch(msgType)
    {
        case FX_MSG_TYPE_TO_CCMS_callout:
        {
            FX_MSG_TYPE_TO_CCMS_callout_t *pCalloutData = &(data->data.msg_body.data.calloutData);
            pCalloutData->acc_index = pACMSControl->callData->accIndex;
            FX_strncpy(pCalloutData->acc_number, pACMSControl->accNumber, sizeof(pCalloutData->acc_number));

            if(ACCOUNT_ATTRIBUTE_ROBOT == pACMSControl->attribute )
            {
                pCalloutData->isRobotCallout = TRUE;
            }
            else
            {
                FX_strncpy(pCalloutData->client_addr, pACMSControl->regsData->contact, sizeof(pCalloutData->client_addr));
                FX_strncpy(pCalloutData->regs_route_uri, pACMSControl->regsData->regsAddr, sizeof(pCalloutData->regs_route_uri)); 
            }
            FX_strncpy(pCalloutData->calloutNumber, pACMSControl->callData->data.sipCalloutData.called, sizeof(pCalloutData->calloutNumber));        
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_call_control:
        {
            FX_MSG_TYPE_TO_CCMS_call_control_t *pCcmsCallControlData = &(data->data.msg_body.data.ccmsCallControlData);
            pCcmsCallControlData->acc_index = pACMSControl->callData->accIndex;
            FX_strncpy(pCcmsCallControlData->acc_number, pACMSControl->accNumber, sizeof(pCcmsCallControlData->acc_number));

            FX_strncpy(pCcmsCallControlData->call_control, (char *)userData, sizeof(pCcmsCallControlData->call_control));
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_callin_account_rsp:
        {
            FX_MSG_TYPE_TO_CCMS_callin_account_rsp_t *pCallinAccountRspData = &(data->data.msg_body.data.callinAccountRspData);
            pCallinAccountRspData->acc_index = pACMSControl->callData->accIndex;
            FX_strncpy(pCallinAccountRspData->acc_number, pACMSControl->accNumber, sizeof(pCallinAccountRspData->acc_number));

            pCallinAccountRspData->rsp_code = *(int *)userData;
            if(!pCallinAccountRspData->rsp_code)
            {
                FX_strncpy(pCallinAccountRspData->client_addr, pACMSControl->regsData->contact, sizeof(pCallinAccountRspData->client_addr));
                FX_strncpy(pCallinAccountRspData->regs_route_uri, pACMSControl->regsData->regsAddr, sizeof(pCallinAccountRspData->regs_route_uri));
            }
            break;
        }
        case FX_MSG_TYPE_TO_CIMS_callout_callin_rsp:
        {
            FX_MSG_TYPE_TO_CIMS_callout_callin_rsp_t *pCalloutCallinRspData = &(data->data.msg_body.data.calloutCallinRspData);
            pCalloutCallinRspData->rsp_code = *(int *)userData;
            FX_strncpy(pCalloutCallinRspData->new_session_id, pACMSControl->callData->sessionId, sizeof(pCalloutCallinRspData->new_session_id));
            FX_strncpy(pCalloutCallinRspData->new_ccms_addr, pACMSControl->callData->CCMSMqAddr, sizeof(pCalloutCallinRspData->new_ccms_addr));
            break;
        }
        case FX_MSG_TYPE_TO_RCMS_GMQ_RSP:
        {
            FX_MSG_TYPE_TO_RCMS_GMQ_RSP_t *pGmqRspData = &(data->data.msg_body.data.gmqRspData);
            FX_strncpy(pGmqRspData->msgChannelId, (char *)userData, sizeof(pGmqRspData->msgChannelId));
            break;
        }
        case FX_MSG_TYPE_ACMS_TO_GCMS_acc_state:
        {
            FX_MSG_TYPE_ACMS_TO_GCMS_acc_state_t *pAccStateData = &(data->data.msg_body.data.accStateData);
            ACMSGroupIdData *pGroupIdData = (ACMSGroupIdData *)userData;

            FX_strncpy(pAccStateData->number, pACMSControl->number, sizeof(pAccStateData->number));
            pAccStateData->state = pACMSControl->state;
            if(pACMSControl->state >= ACC_STATE_CallLock && pACMSControl->state <= ACC_STATE_InCall && NULL != pACMSControl->callData )
            {
                FX_strncpy(pAccStateData->sessionId, pACMSControl->callData->sessionId, sizeof(pAccStateData->sessionId));
            }

            snprintf(data->msgKey, sizeof(data->msgKey), "%s", pGroupIdData->groupId); 
            snprintf(data->msgRecvAddr, sizeof(data->msgRecvAddr), "%s", pGroupIdData->GCMSMqAddr); 
            break;
        }
        case FX_MSG_TYPE_ACMS_TO_GCMS_lock_result:
        {
            memcpy(&data->data.msg_body.data.lockResultData, userData, sizeof(data->data.msg_body.data.lockResultData));  

            snprintf(data->msgKey,      sizeof(data->msgKey), "%s", data->data.msg_body.data.lockResultData.groupId);              
            snprintf(data->msgRecvAddr, sizeof(data->msgRecvAddr), "%s", data->data.msg_body.data.lockResultData.GCMSMqAddr); 
            break;
        }
    }
}

int ACMSSendMsg(ACMSControl *pACMSControl, int msgType, void *userData)
{
    fx_msg_t msgData;
    
    ACMSMsgInit(pACMSControl, msgType, &msgData, userData);

    if( msgType == FX_MSG_TYPE_TO_CCMS_callout ||
        msgType == FX_MSG_TYPE_TO_CCMS_call_control ||
        msgType == FX_MSG_TYPE_TO_CCMS_callin_account_rsp )
    {
        return ACMSSendToCCMS(pACMSControl, &msgData);
    }
    else if(msgType == FX_MSG_TYPE_TO_CIMS_callout_callin_rsp)
    {
        return ACMSSendToCIMS(pACMSControl, &msgData);
    }
    else if( msgType == FX_MSG_TYPE_TO_RCMS_GMQ_RSP)
    {
        return ACMSSendToRCMS(pACMSControl, &msgData);
    }
    else if( msgType == FX_MSG_TYPE_ACMS_TO_GCMS_acc_state ||
             msgType == FX_MSG_TYPE_ACMS_TO_GCMS_lock_result )
    {
        return ACMSSendToGCMS(pACMSControl, &msgData);
    }
    
    return 0;  
}

