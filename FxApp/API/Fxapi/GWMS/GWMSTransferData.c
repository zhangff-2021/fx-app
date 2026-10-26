
#include "GWMSCore.h"
#include "GWMSTransferData.h"
#include "GWMSCommon.h"

static int GWMSSendToFS(GWMSControl *pGWMSControl, GWMSGatewayNode *pGatewayNode, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatGWMSJsonData(pMsgData, buff);

    if( '\0' == pGatewayNode->mccpMqId[0])
    {  
        GWMSCoreData *pCoreData = GWMSCoreDataGet();
        FSGlobalChannelGet(pCoreData->bootcfg->areaId, pGatewayNode->mccpMqId);
    }
    
    FxDevLog(LOG_LEVEL_INFO, pGWMSControl->gatewayId, 
            "msgtype:%d msg_key:%s \n >>> FS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pGatewayNode->mccpMqId,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pGatewayNode->mccpMqId, ServerId);
}


static int GWMSSendToCCMS(GWMSControl *pGWMSControl, GWMSCallNode *pCallNode, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatGWMSJsonData(pMsgData, buff);

    if( '\0' == pCallNode->ccmsMqId[0])
    {  
        GWMSCoreData *pCoreData = GWMSCoreDataGet();
        CCMSGlobalChannelGet(pCoreData->bootcfg->areaId, pCallNode->ccmsMqId);
    }
    
    FxLog(LOG_LEVEL_INFO, pGWMSControl->gatewayId, 
            "msgtype:%d msg_key:%s \n >>> CCMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pCallNode->ccmsMqId,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pCallNode->ccmsMqId, ServerId);
}


static int GWMSMsgIdInit(char *msgId, int len)
{
    struct timeval tv;
    char randstr[16] = {0};
    gettimeofday(&tv,NULL);

    FX_random_string(&tv, randstr, 8);
    snprintf(msgId, len, "%s_%ld", randstr, tv.tv_sec);
    return 0;
}

static void GWMSMsgInit(
    GWMSControl         *pGWMSControl,
    void                *pNode,
    int                  msgType, 
    fx_msg_t            *data,
    void                *userData)
{
    GWMSCoreData *pCoreData = GWMSCoreDataGet();

    memset(data, 0, sizeof(fx_msg_t));
    FX_strncpy(data->msgName, g_msg_data[msgType].msg_name, sizeof(data->msgName));
    FX_strncpy(data->msgAddr, pCoreData->func_array[1].channel_name, sizeof(data->msgAddr));
    data->seid = pGWMSControl->seid;
    //data->eid = pGWMSControl->eid;    
    data->msgType = msgType;
    
    switch(msgType)
    {
        case FX_MSG_TYPE_TO_FS_gateway_control:
        {        
            FX_MSG_TYPE_TO_FS_gateway_control_t *pGatewayControlData = &(data->data.msg_body.data.gatewayControlData);

            
            break;
        }
        case FX_MSG_TYPE_GWMS_TO_CCMS_query_gateway_rsp:
        {
            GWMSCallNode        *pCallNode = pNode;
        
            FX_strncpy(data->msgKey, pCallNode->sessionId, sizeof(data->msgKey));

        
            break;
        }
    }
}

int GWMSSendMsg(GWMSControl *pGWMSControl, void *pNode, int msgType, void *userData)
{
    fx_msg_t msgData;
    
    GWMSMsgInit(pGWMSControl, pNode, msgType, &msgData, userData);

    if( msgType == FX_MSG_TYPE_TO_FS_gateway_control )
    {
        return GWMSSendToFS(pGWMSControl, pNode, &msgData);
    }
    else if( msgType == FX_MSG_TYPE_GWMS_TO_CCMS_query_gateway_rsp )
    {
        return GWMSSendToCCMS(pGWMSControl, pNode, &msgData);
    }
    return 0;  
}

