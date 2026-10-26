
#include "PCMSCore.h"
#include "PCMSTransferData.h"

static int PCMSSendToACMS(PCMSControl *pPCMSControl, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatPCMSJsonData(pMsgData, buff);

    if( '\0' == pPCMSControl->ACMSMqAddr[0])
    {  
        PCMSCoreData *pCoreData = PCMSCoreDataGet();
        ACMSGlobalChannelGet(pCoreData->bootcfg->areaId, pPCMSControl->ACMSMqAddr);
    }
    
    FxLog(LOG_LEVEL_INFO, pPCMSControl->accNumber, 
            "msgtype:%d msg_key:%s \n >>> ACMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pPCMSControl->ACMSMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pPCMSControl->ACMSMqAddr, ServerId);
}

static int PCMSSendToRCMS(PCMSControl *pPCMSControl, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatPCMSJsonData(pMsgData, buff);
    
    FxLog(LOG_LEVEL_INFO, pPCMSControl->accNumber, 
            "msgtype:%d msg_key:%s \n >>> RCMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pPCMSControl->regsData->RMSMqAddr,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pPCMSControl->regsData->RMSMqAddr, ServerId);
}

static int PCMSMsgIdInit(char *msgId, int len)
{
    struct timeval tv;
    char randstr[16] = {0};
    gettimeofday(&tv,NULL);

    FX_random_string(&tv, randstr, 8);
    snprintf(msgId, len, "%s_%ld", randstr, tv.tv_sec);
    return 0;
}

static void PCMSMsgInit(
    PCMSControl         *pPCMSControl,
    int                  msgType, 
    fx_msg_t            *data,
    void                *userData)
{
    PCMSCoreData *pCoreData = PCMSCoreDataGet();

    memset(data, 0, sizeof(fx_msg_t));
    FX_strncpy(data->msgName, g_msg_data[msgType].msg_name, sizeof(data->msgName));
    FX_strncpy(data->msgAddr, pCoreData->func_array[1].channel_name, sizeof(data->msgAddr));
    data->seid = pPCMSControl->seid;
    data->eid = pPCMSControl->eid;    
    data->msgType = msgType;

    switch(msgType)
    {
        case FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS:
        {
            snprintf(data->msgKey, sizeof(data->msgKey), "%s", pPCMSControl->bindAccNumber); 
        
            FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS_t *pPCMSToACMSRegsData = &(data->data.msg_body.data.PCMSToACMSRegsData);      
            Fx_strncpy(pPCMSToACMSRegsData->contact, pPCMSControl->regsData->contact, sizeof(pPCMSToACMSRegsData->contact)); 
            Fx_strncpy(pPCMSToACMSRegsData->regsAddr, pPCMSControl->regsData->regsAddr, sizeof(pPCMSToACMSRegsData->regsAddr));
            pPCMSToACMSRegsData->expires = pPCMSControl->regsData->expires;
            break;
        }
        case FX_MSG_TYPE_PCMS_TO_ACMS_UNREGS_SUCCESS:
        {
            snprintf(data->msgKey, sizeof(data->msgKey), "%s", pPCMSControl->bindAccNumber); 
            break;
        }
        case FX_MSG_TYPE_TO_RCMS_GMQ_RSP:
        {
            snprintf(data->msgKey, sizeof(data->msgKey), "%s", pPCMSControl->accNumber); 
            FX_MSG_TYPE_TO_RCMS_GMQ_RSP_t *pGmqRspData = &(data->data.msg_body.data.gmqRspData);
            FX_strncpy(pGmqRspData->msgChannelId, (char *)userData, sizeof(pGmqRspData->msgChannelId));
            break;
        }
    }
}

int PCMSSendMsg(PCMSControl *pPCMSControl, int msgType, void *userData)
{
    fx_msg_t msgData;
    
    PCMSMsgInit(pPCMSControl, msgType, &msgData, userData);

    if( msgType == FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS ||
        msgType == FX_MSG_TYPE_PCMS_TO_ACMS_UNREGS_SUCCESS)
    {
        return PCMSSendToACMS(pPCMSControl, &msgData);
    }
    else if(msgType == FX_MSG_TYPE_TO_RCMS_GMQ_RSP)
    {
        return PCMSSendToRCMS(pPCMSControl, &msgData);
    }    
    return 0;  
}

