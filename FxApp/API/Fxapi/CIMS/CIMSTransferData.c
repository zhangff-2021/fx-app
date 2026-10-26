
#include "CIMSCore.h"
#include "CIMSTransferData.h"
#include "CIMSCommon.h"

static int CIMSSendToACMS(CIMSControl *pCIMSControl, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatCIMSJsonData(pMsgData, buff);
    
    FxLog(LOG_LEVEL_INFO, pCIMSControl->sessionId, 
            "msgtype:%d msg_key:%s \n >>> ACMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pCIMSControl->ACMSMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pCIMSControl->ACMSMqAddr, ServerId);
}

static int CIMSSendToCCMS(CIMSControl *pCIMSControl, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatCIMSJsonData(pMsgData, buff);
    
    FxLog(LOG_LEVEL_INFO, pCIMSControl->sessionId, 
            "msgtype:%d msg_key:%s \n >>> CCMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pCIMSControl->CCMSMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pCIMSControl->CCMSMqAddr, ServerId);
}

static int CIMSSendToMCCP(CIMSControl *pCIMSControl, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatCIMSJsonData(pMsgData, buff);
    
    FxLog(LOG_LEVEL_INFO, pCIMSControl->sessionId, 
            "msgtype:%d msg_key:%s \n >>> MCCP to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pCIMSControl->MCCPMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pCIMSControl->MCCPMqAddr, ServerId);
}

static int CIMSMsgIdInit(char *msgId, int len)
{
    struct timeval tv;
    char randstr[16] = {0};
    gettimeofday(&tv,NULL);

    FX_random_string(&tv, randstr, 8);
    snprintf(msgId, len, "%s_%ld", randstr, tv.tv_sec);
    return 0;
}

static void CIMSMsgInit(
    CIMSControl         *pCIMSControl,
    int                  msgType, 
    fx_msg_t            *data,
    void                *userData)
{
    CIMSCoreData *pCoreData = CIMSCoreDataGet();

    memset(data, 0, sizeof(fx_msg_t));
    FX_strncpy(data->msgName, g_msg_data[msgType].msg_name, sizeof(data->msgName));
    FX_strncpy(data->msgAddr, pCoreData->func_array[1].channel_name, sizeof(data->msgAddr));
    data->seid = pCIMSControl->seid;    
    data->eid = pCIMSControl->eid;
    data->msgType = msgType;
    
    switch(msgType)
    {
        case FX_MSG_TYPE_TO_ACMS_callout_callin:
        case FX_MSG_TYPE_TO_ACMS_callout_callin_cancel:
        {
            snprintf(data->msgKey, sizeof(data->msgKey),"%s",pCIMSControl->accNumber);

            FX_MSG_TYPE_TO_ACMS_callout_callin_t *pCalloutCallinData = &data->data.msg_body.data.calloutCallinData;
            FX_strncpy(pCalloutCallinData->called, pCIMSControl->destinationNumber, sizeof(pCalloutCallinData->called));
            FX_strncpy(pCalloutCallinData->session_id, pCIMSControl->sessionId, sizeof(pCalloutCallinData->session_id));
            break;
        }
        case FX_MSG_TYPE_TO_FS_callin_rsp:
        case FX_MSG_TYPE_TO_FS_call_control:
        {
            snprintf(data->msgKey, sizeof(data->msgKey),"%s",pCIMSControl->sessionId);

            if(FX_MSG_TYPE_TO_FS_callin_rsp == msgType)
            {            
                FX_MSG_TYPE_TO_FS_callin_rsp_t *pFsCallinRspData = &data->data.msg_body.data.fsCallinRspData;
                FX_strncpy(data->msgAddr, pCIMSControl->CCMSMqAddr, sizeof(data->msgAddr));
                FX_strncpy(pFsCallinRspData->msgChannelName,pCIMSControl->channelName,sizeof(pFsCallinRspData->msgChannelName));
                FX_strncpy(pFsCallinRspData->msgChannelId,pCIMSControl->channelId,sizeof(pFsCallinRspData->msgChannelId));
                FX_strncpy(pFsCallinRspData->session_id,pCIMSControl->newSessionId,sizeof(pFsCallinRspData->session_id));
            }
            else
            {
                FX_MSG_TYPE_TO_FS_call_control_t *pCallControlData = &data->data.msg_body.data.callControlData;
                FX_strncpy(pCallControlData->msgChannelName,pCIMSControl->channelName,sizeof(pCallControlData->msgChannelName));
                FX_strncpy(pCallControlData->msgChannelId,pCIMSControl->channelId,sizeof(pCallControlData->msgChannelId));
                FX_strncpy(pCallControlData->controlAct,(char *)userData,sizeof(pCallControlData->controlAct));
            }
            break;
        }
        case FX_MSG_TYPE_FS_SD_call_state:
        {       
            snprintf(data->msgKey, sizeof(data->msgKey),"%s",pCIMSControl->newSessionId);

            FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &data->data.msg_body.data.fsCallStateData;
            FX_strncpy(data->msgAddr, pCIMSControl->MCCPMqAddr, sizeof(data->msgAddr));
            FX_strncpy(pFsCallStateData->msgChannelName,pCIMSControl->channelName,sizeof(pFsCallStateData->msgChannelName));
            FX_strncpy(pFsCallStateData->msgChannelId,pCIMSControl->channelId,sizeof(pFsCallStateData->msgChannelId));
            FX_strncpy(pFsCallStateData->callId,pCIMSControl->callId,sizeof(pFsCallStateData->callId));
            FX_strncpy(pFsCallStateData->destinationNumber,pCIMSControl->destinationNumber,sizeof(pCIMSControl->destinationNumber));
            FX_strncpy(pFsCallStateData->callState,pCIMSControl->callState,sizeof(pCIMSControl->callState));
            break;
        }
    }
}

int CIMSSendMsg(CIMSControl *pCIMSControl, int msgType, void *userData)
{
    fx_msg_t msgData;
    
    CIMSMsgInit(pCIMSControl, msgType, &msgData, userData);

    switch(msgType)
    {
        case FX_MSG_TYPE_TO_ACMS_callout_callin:
        case FX_MSG_TYPE_TO_ACMS_callout_callin_cancel:
            return CIMSSendToACMS(pCIMSControl, &msgData);
        case FX_MSG_TYPE_TO_FS_callin_rsp:
        case FX_MSG_TYPE_TO_FS_call_control:
            return CIMSSendToMCCP(pCIMSControl, &msgData);
        case FX_MSG_TYPE_FS_SD_call_state:
            return CIMSSendToCCMS(pCIMSControl, &msgData);
    }
    return 0;  
}

