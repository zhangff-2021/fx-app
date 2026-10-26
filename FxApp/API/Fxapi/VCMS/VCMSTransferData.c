
#include "VCMSCore.h"
#include "VCMSTransferData.h"
#include "VCMSCommon.h"

static int VCMSSendToCCMS(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, fx_msg_t *pMsgData)
{
    int  ServerId = FxGetMqServerId();
    char buff[MAX_BUF_LENGTH_4096] = {0};

    CreatVCMSJsonData(pMsgData, buff);

    if( '\0' == pCallNode->specMqId[0])
    {  
        VCMSCoreData *pCoreData = VCMSCoreDataGet();
        CCMSGlobalChannelGet(pCoreData->bootcfg->areaId, pCallNode->specMqId);
    }
    
    FxLog(LOG_LEVEL_INFO, pVCMSControl->ivrFlowId, 
            "msgtype:%d msg_key:%s \n >>> CCMS to %s\n"\
            "========================================\n%s\n\n\n--end msg--\n",
            pMsgData->msgType,pMsgData->msgKey, 
            pCallNode->specMqId,buff);

    return CallCenterMQPush(pMsgData->msgType, pMsgData->msgKey, (const void *)buff, pMsgData->msgAddr,
                            pCallNode->specMqId, ServerId);
}


static int VCMSMsgIdInit(char *msgId, int len)
{
    struct timeval tv;
    char randstr[16] = {0};
    gettimeofday(&tv,NULL);

    FX_random_string(&tv, randstr, 8);
    snprintf(msgId, len, "%s_%ld", randstr, tv.tv_sec);
    return 0;
}

static void VCMSMsgInit(
    VCMSControl         *pVCMSControl,
    VCMSCallNode        *pCallNode,
    int                  msgType, 
    fx_msg_t            *data,
    void                *userData)
{
    VCMSCoreData *pCoreData = VCMSCoreDataGet();

    memset(data, 0, sizeof(fx_msg_t));
    FX_strncpy(data->msgName, g_msg_data[msgType].msg_name, sizeof(data->msgName));
    FX_strncpy(data->msgAddr, pCoreData->func_array[1].channel_name, sizeof(data->msgAddr));
    data->seid = pVCMSControl->seid;
    data->eid = pVCMSControl->eid;    
    data->msgType = msgType;
    FX_strncpy(data->msgKey, pCallNode->sessionId, sizeof(data->msgKey));
    
    switch(msgType)
    {
        case FX_MSG_TYPE_TO_CCMS_start_play:
        {        
            FX_MSG_TYPE_TO_CCMS_start_play_t *pStartPlayData = &(data->data.msg_body.data.startPlayData);
            ivr_node_data_play *pData = (ivr_node_data_play *)userData;
            ivr_flow_voice *pVoice =NULL;

            if(pData->param_VoiceId[0] == '[')
            {
                char *voiceId = VCMSCommonVariableGet(pCallNode, pData->param_VoiceId);
                if( NULL != voiceId && '\0' != voiceId[0])
                {
                    pVoice = VCMSCommonIvrVoiceGet(pVCMSControl, voiceId);
                }
            }
            else
            {
                pVoice = VCMSCommonIvrVoiceGet(pVCMSControl, pData->param_VoiceId);
            }
            FX_strncpy(pStartPlayData->file_name, pVoice->file_name, sizeof(pStartPlayData->file_name));
            pStartPlayData->is_allow_say = pData->param_AllowSayTerminated;
            pStartPlayData->is_allow_digit  = pData->param_AllowDigitTerminated;
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_start_digit:
        {
            FX_MSG_TYPE_TO_CCMS_start_digit_t *pStartDigitData = &(data->data.msg_body.data.startDigitData);
            ivr_node_data_digit *pData = (ivr_node_data_digit *)userData;

            pStartDigitData->time_duration = pData->param_TimeDuration;            
            pStartDigitData->digit_num  = pData->param_DigitNum;            
            pStartDigitData->is_end_key  = pData->param_IsEndKey;
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_start_say:
        {
            FX_MSG_TYPE_TO_CCMS_start_say_t *pStartSayData = &(data->data.msg_body.data.startSayData);
            ivr_node_data_listen *pData = (ivr_node_data_listen *)userData;

            pStartSayData->time_duration = pData->param_TimeDuration;
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_trans_seat:
        {
            FX_MSG_TYPE_TO_CCMS_trans_seat_t *pTransSeatData = &(data->data.msg_body.data.transSeatData);
            ivr_node_data_to_seat *pData = (ivr_node_data_to_seat *)userData;
            
            pTransSeatData->uid = pData->param_Uid;
            pTransSeatData->queueTime = pData->param_QueueTime;
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_trans_group:
        {
            FX_MSG_TYPE_TO_CCMS_trans_group_t *pTransGroupData = &(data->data.msg_body.data.transGroupData);
            ivr_node_data_to_group *pData = (ivr_node_data_to_group *)userData;
            
            pTransGroupData->gid        = pData->param_Gid;            
            pTransGroupData->queueTime  = pData->param_QueueTime;
            pTransGroupData->refuseNum  = pData->param_RefuseNum;
            pTransGroupData->refuseTime = pData->param_RefuseTime;
            break;
        }
    }
}

int VCMSSendMsg(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int msgType, void *userData)
{
    fx_msg_t msgData;
    
    VCMSMsgInit(pVCMSControl, pCallNode, msgType, &msgData, userData);

    if( msgType >= FX_MSG_TYPE_TO_CCMS_start_play &&
        msgType <= FX_MSG_TYPE_TO_CCMS_ivr_over )
    {
        return VCMSSendToCCMS(pVCMSControl, pCallNode, &msgData);
    }
    return 0;  
}

