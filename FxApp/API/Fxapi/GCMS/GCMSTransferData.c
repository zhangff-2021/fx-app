
#include "GCMSCore.h"
#include "GCMSTransferData.h"
#include "GCMSCommon.h"

static int GCMSSendToCCMS(GCMSControl *pGCMSControl, GCMSCallNode *pCallNode, fx_msg_t *pMsgData)
{
    if( '\0' == pCallNode->ccmsMqId[0])
    {  
        return 0;
    }
    
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatGCMSJsonData(pMsgData, buff);

    FxLog(LOG_LEVEL_INFO, pGCMSControl->groupId, 
            "msgtype:%d msg_key:%s \n >>> CCMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pCallNode->ccmsMqId,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pCallNode->ccmsMqId, ServerId);
}


static int GCMSSendToACMS(GCMSControl *pGCMSControl, GCMSSeatNode *pSeatNode, fx_msg_t *pMsgData)
{
    if( '\0' == pSeatNode->acmsMqId[0])
    {  
        return 0;
    }

    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatGCMSJsonData(pMsgData, buff);
    
    FxLog(LOG_LEVEL_INFO, pGCMSControl->groupId, 
            "msgtype:%d msg_key:%s \n >>> ACMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pSeatNode->acmsMqId,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pSeatNode->acmsMqId, ServerId);
}


static int GCMSMsgIdInit(char *msgId, int len)
{
    struct timeval tv;
    char randstr[16] = {0};
    gettimeofday(&tv,NULL);

    FX_random_string(&tv, randstr, 8);
    snprintf(msgId, len, "%s_%ld", randstr, tv.tv_sec);
    return 0;
}

static void GCMSMsgInit(
    GCMSControl         *pGCMSControl,
    void                *pNode,
    int                  msgType, 
    fx_msg_t            *data,
    void                *userData)
{
    GCMSCoreData *pCoreData = GCMSCoreDataGet();

    memset(data, 0, sizeof(fx_msg_t));
    FX_strncpy(data->msgName, g_msg_data[msgType].msg_name, sizeof(data->msgName));
    FX_strncpy(data->msgAddr, pCoreData->func_array[1].channel_name, sizeof(data->msgAddr));
    data->seid = pGCMSControl->seid;
    data->msgType = msgType;
    
    switch(msgType)
    {
        case FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify:
        {
            GCMSCallNode *pCallNode = (GCMSCallNode *)pNode;
            FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify_t *pQueueNotifyData = &(data->data.msg_body.data.queueNotifyData);	

            FX_strncpy(data->msgKey, pCallNode->sessionId, sizeof(data->msgKey));
        
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_CCMS_trans_result:
        {
            GCMSCallNode *pCallNode = (GCMSCallNode *)pNode;
            FX_MSG_TYPE_GCMS_TO_CCMS_trans_result_t *pTsResultData = &(data->data.msg_body.data.tsResultData);	

            FX_strncpy(data->msgKey, pCallNode->sessionId, sizeof(data->msgKey));
        
            FX_strncpy(pTsResultData->resultData, pCallNode->resultData, sizeof(pTsResultData->resultData));
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat:
        {
            GCMSCallNode *pCallNode = (GCMSCallNode *)pNode;
            FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat_t *pTsSeatData = &(data->data.msg_body.data.tsSeatData);	

            FX_strncpy(data->msgKey, pCallNode->sessionId, sizeof(data->msgKey));

            FX_strncpy(pTsSeatData->number, pCallNode->number, sizeof(pTsSeatData->number));
            pTsSeatData->refuseNum = pCallNode->refuseNum;       
            pTsSeatData->refuseTime = pCallNode->refuseTime;
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_group_load:
        {
            GCMSSeatNode *pSeatNode = (GCMSSeatNode *)pNode;
            FX_MSG_TYPE_GCMS_TO_ACMS_group_load_t *pGroupLoadData = &(data->data.msg_body.data.groupLoadData);	

            FX_strncpy(data->msgKey, pSeatNode->accNumber, sizeof(data->msgKey));
    
            FX_strncpy(pGroupLoadData->groupId, pSeatNode->groupId, sizeof(pGroupLoadData->groupId));
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_lock_query:
        {
            GCMSSeatNode *pSeatNode = (GCMSSeatNode *)pNode;
            FX_MSG_TYPE_GCMS_TO_ACMS_lock_query_t *pLockQueryData = &(data->data.msg_body.data.lockQueryData);	

            FX_strncpy(data->msgKey, pSeatNode->accNumber, sizeof(data->msgKey));
        
            FX_strncpy(pLockQueryData->groupId, pSeatNode->groupId, sizeof(pLockQueryData->groupId));    
            FX_strncpy(pLockQueryData->sessionId, pSeatNode->sessionId, sizeof(pLockQueryData->sessionId));
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query:
        {
            GCMSSeatNode *pSeatNode = (GCMSSeatNode *)pNode;
            FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query_t *pUnlockQueryData = &(data->data.msg_body.data.unlockQueryData);	

            FX_strncpy(data->msgKey, pSeatNode->accNumber, sizeof(data->msgKey));

            FX_strncpy(pUnlockQueryData->groupId, pSeatNode->groupId, sizeof(pUnlockQueryData->groupId));    
            FX_strncpy(pUnlockQueryData->sessionId, pSeatNode->sessionId, sizeof(pUnlockQueryData->sessionId));        
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_group_unload:
        {
            GCMSSeatNode *pSeatNode = (GCMSSeatNode *)pNode;
            FX_MSG_TYPE_GCMS_TO_ACMS_group_unload_t *pGroupUnloadData = &(data->data.msg_body.data.groupUnloadData);	

            FX_strncpy(data->msgKey, pSeatNode->accNumber, sizeof(data->msgKey));
        
            FX_strncpy(pGroupUnloadData->groupId, pSeatNode->groupId, sizeof(pGroupUnloadData->groupId));
            break;
        }
    }
    return ;
}

int GCMSSendMsg(GCMSControl *pGCMSControl, void *pNode, int msgType, void *userData)
{
    fx_msg_t msgData;
    
    GCMSMsgInit(pGCMSControl, pNode, msgType, &msgData, userData);

    if( msgType >= FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify &&
        msgType <= FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat )
    {
        return GCMSSendToCCMS(pGCMSControl, pNode, &msgData);
    }
    else if(msgType >= FX_MSG_TYPE_GCMS_TO_ACMS_group_load &&
            msgType <= FX_MSG_TYPE_GCMS_TO_ACMS_group_unload)
    {
        return GCMSSendToACMS(pGCMSControl, pNode, &msgData);
    }
    return 0;  
}

