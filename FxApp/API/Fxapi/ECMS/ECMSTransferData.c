
#include "ECMSCore.h"
#include "ECMSTransferData.h"
#include "ECMSCommon.h"

int ECMSSendToRAMS(ECMSControl *pECMSControl, char *request_uuid, char *toMqAddr,char *buff)
{
    int  ServerId = FxGetMqServerId();
    ECMSCoreData *pCoreData = ECMSCoreDataGet();

    FxLog(LOG_LEVEL_INFO, pECMSControl->ecId, 
            ">>> RAMS to %s request_uuid:%s \n"\
            "========================================\n%s\n\n\n--end msg--\n",
            toMqAddr, request_uuid, buff);

    return CallCenterMQPush(0, request_uuid, (const void *)buff, pCoreData->func_array[1].channel_name,
                            toMqAddr, ServerId);
}

int ECMSSendToECMS(char *msgKey, char *toMqAddr, int status)
{
    int  ServerId = FxGetMqServerId();
    ECMSCoreData *pCoreData = ECMSCoreDataGet();
    char buff[MAX_BUF_LENGTH_4096] = {0};
    fx_msg_t msgData;
    FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus_t *pUpdSuperEnterpriseStatusData = &(msgData.data.msg_body.data.updSuperEnterpriseStatusData);
    int msgType = FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus;

    memset(&msgData, 0, sizeof(fx_msg_t));
    FX_strncpy(msgData.msgName, g_msg_data[msgType].msg_name, sizeof(msgData.msgName));
    FX_strncpy(msgData.msgAddr, pCoreData->func_array[1].channel_name, sizeof(msgData.msgAddr));
    msgData.msgType = msgType;
    FX_strncpy(msgData.msgKey, msgKey, sizeof(msgData.msgKey));
    pUpdSuperEnterpriseStatusData->status = status;

    CreatECMSJsonData(&msgData, buff);

    FxLog(LOG_LEVEL_INFO, msgKey, 
            ">>> ECMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            toMqAddr, buff);

    return CallCenterMQPush(msgData.msgType, msgData.msgKey, (const void *)buff, msgData.msgAddr,
                            toMqAddr, ServerId);
}


static int ECMSSendToMCCP(ECMSControl *pECMSControl, gatewayNode *pGatewayNode, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatECMSJsonData(pMsgData, buff);

    if( '\0' == pGatewayNode->mccpMqId[0])
    {  
        ECMSCoreData *pCoreData = ECMSCoreDataGet();
        FSGlobalChannelGet(pCoreData->bootcfg->areaId, pGatewayNode->mccpMqId);
    }
    
    FxDevLog(LOG_LEVEL_INFO, pECMSControl->ecId, 
            "msgtype:%d msg_key:%s \n >>> MCCP to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pGatewayNode->mccpMqId,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pGatewayNode->mccpMqId, ServerId);
}

static int ECMSMsgIdInit(char *msgId, int len)
{
    struct timeval tv;
    char randstr[16] = {0};
    gettimeofday(&tv,NULL);

    FX_random_string(&tv, randstr, 8);
    snprintf(msgId, len, "%s_%ld", randstr, tv.tv_sec);
    return 0;
}

static void ECMSMsgInit(
    ECMSControl         *pECMSControl,
    void                *pData,
    int                  msgType, 
    fx_msg_t            *data,
    void                *userData)
{
    ECMSCoreData *pCoreData = ECMSCoreDataGet();

    memset(data, 0, sizeof(fx_msg_t));
    FX_strncpy(data->msgName, g_msg_data[msgType].msg_name, sizeof(data->msgName));
    FX_strncpy(data->msgAddr, pCoreData->func_array[1].channel_name, sizeof(data->msgAddr));
    data->seid = pECMSControl->seid;
    data->msgType = msgType;
    
    switch(msgType)
    {
        case FX_MSG_TYPE_TO_FS_gateway_control:
        {  
            FX_MSG_TYPE_TO_FS_gateway_control_t *pGatewayControlData = &(data->data.msg_body.data.gatewayControlData);
            gatewayNode *pGatewayNode = (gatewayNode *)pData;
        
            snprintf(data->msgKey, sizeof(data->msgKey),"ec_%lu",pECMSControl->seid);
            snprintf(pGatewayControlData->eid, sizeof(pGatewayControlData->eid),"%lu",pGatewayNode->eid);
            Fx_strncpy(pGatewayControlData->action, (char *)userData, sizeof(pGatewayControlData->action));
            Fx_strncpy(pGatewayControlData->name, pGatewayNode->dbGatewayData.name, sizeof(pGatewayControlData->name));

            if(0 == strcmp(pGatewayControlData->action, "AddGateway"))
            {
                Fx_strncpy(pGatewayControlData->username, pGatewayNode->dbConfigData.username, sizeof(pGatewayControlData->username));
                Fx_strncpy(pGatewayControlData->password, pGatewayNode->dbConfigData.password, sizeof(pGatewayControlData->password));
                Fx_strncpy(pGatewayControlData->realm, pGatewayNode->dbConfigData.realm, sizeof(pGatewayControlData->realm));
                Fx_strncpy(pGatewayControlData->from_user, pGatewayNode->dbConfigData.from_user, sizeof(pGatewayControlData->from_user));
                Fx_strncpy(pGatewayControlData->from_domain, pGatewayNode->dbConfigData.from_domain, sizeof(pGatewayControlData->from_domain));
                Fx_strncpy(pGatewayControlData->proxy, pGatewayNode->dbConfigData.proxy, sizeof(pGatewayControlData->proxy));
                Fx_strncpy(pGatewayControlData->register1, pGatewayNode->dbConfigData.register1, sizeof(pGatewayControlData->register1));
                Fx_strncpy(pGatewayControlData->register_transport, pGatewayNode->dbConfigData.register_transport, sizeof(pGatewayControlData->register_transport));
                Fx_strncpy(pGatewayControlData->expire_seconds, pGatewayNode->dbConfigData.expire_seconds, sizeof(pGatewayControlData->expire_seconds));
                Fx_strncpy(pGatewayControlData->retry_seconds, pGatewayNode->dbConfigData.retry_seconds, sizeof(pGatewayControlData->retry_seconds)); 
                Fx_strncpy(pGatewayControlData->extension_in_contact, pGatewayNode->dbConfigData.extension_in_contact, sizeof(pGatewayControlData->extension_in_contact));
            }
            break;
        }
    }
}

int ECMSSendMsg(ECMSControl *pECMSControl, void *pData, int msgType, void *userData)
{
    fx_msg_t msgData;
    
    ECMSMsgInit(pECMSControl, pData, msgType, &msgData, userData);

    if( msgType == FX_MSG_TYPE_TO_FS_gateway_control )
    {
        return ECMSSendToMCCP(pECMSControl, pData, &msgData);
    }
    return 0;  
}

