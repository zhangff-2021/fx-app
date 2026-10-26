#include <string.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "BaseDefinition.h"
#include "CCMSCore.h"
#include "BaseJsonDefinition.h"

static int JsonObjectGetValue(struct json_object *obj, char *key, int type, void *data)
{
    if (NULL == obj || NULL == key)
    {
        return -1;
    }
    struct json_object *objvalue = NULL;
    int intvalue = 0;
    long int64value = 0;
    const char *strvalue = NULL;
    objvalue = json_object_object_get(obj, key);
    if (NULL == objvalue)
    {
       return -1;
    }
    switch (type)
    {
        case FX_JSONINT:
            intvalue = json_object_get_int(objvalue);
            *(int *)data = intvalue;
            break;
        case FX_JSONSTR:
            strvalue = json_object_get_string(objvalue);
            if (strvalue != NULL)
            {
                strcpy(data, strvalue);
            }
            break;
        case FX_JSONINT64:
            int64value = json_object_get_int64(objvalue);
            *(long *)data = int64value;
            break;
    }
    return 0;
}

int GetFX_MSG_TYPE_FS_SD_call_state(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &msg_body->data.fsCallStateData;

    JsonObjectGetValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pFsCallStateData->msgChannelName);
    JsonObjectGetValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pFsCallStateData->msgChannelId);
    JsonObjectGetValue(obj, FX_JSON_CALL_STATE, FX_JSONSTR, (void *)pFsCallStateData->callState);
    JsonObjectGetValue(obj, FX_JSON_DESTINATION_NUMBER, FX_JSONSTR, (void *)pFsCallStateData->destinationNumber);
    JsonObjectGetValue(obj, FX_JSON_CALL_ID, FX_JSONSTR, (void *)pFsCallStateData->callId);

    return 0;
}

int GetFX_MSG_TYPE_FS_SD_state_data(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_FS_SD_state_data_t *pFsStateData = &msg_body->data.fsStateData;

    JsonObjectGetValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pFsStateData->msgChannelName);
    JsonObjectGetValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pFsStateData->msgChannelId);
    JsonObjectGetValue(obj, FX_JSON_STATE_DATA, FX_JSONSTR, (void *)pFsStateData->stateData);

    return 0;
}

int GetFX_MSG_TYPE_FS_SD_dtmf_data(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_FS_SD_dtmf_data_t *pFsDtmfData = &msg_body->data.fsDtmfData;

    JsonObjectGetValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pFsDtmfData->msgChannelName);
    JsonObjectGetValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pFsDtmfData->msgChannelId);
    JsonObjectGetValue(obj, FX_JSON_DTMF_DATA, FX_JSONSTR, (void *)pFsDtmfData->dtmfData);

    return 0;
}


int GetFX_MSG_TYPE_FS_SD_speech_data(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_FS_SD_speech_data_t *pFsSpeechData = &msg_body->data.fsSpeechData;

    JsonObjectGetValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pFsSpeechData->msgChannelName);
    JsonObjectGetValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pFsSpeechData->msgChannelId);
    JsonObjectGetValue(obj, FX_JSON_SPEECH_DATA, FX_JSONSTR, (void *)pFsSpeechData->speechData);

    return 0;
}

int GetFX_MSG_TYPE_FS_SD_media_codec(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_FS_SD_media_codec_t *pFsMediaCodecData = &msg_body->data.fsMediaCodecData;

    JsonObjectGetValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pFsMediaCodecData->msgChannelName);
    JsonObjectGetValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pFsMediaCodecData->msgChannelId);
    JsonObjectGetValue(obj, FX_JSON_CODEC_NAME, FX_JSONSTR, (void *)pFsMediaCodecData->codecName);
    return 0;
}

int GetFX_MSG_TYPE_TO_CCMS_callout(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    
    FX_MSG_TYPE_TO_CCMS_callout_t *pCalloutData = &msg_body->data.calloutData;

    JsonObjectGetValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)&(pCalloutData->acc_index));
    JsonObjectGetValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pCalloutData->acc_number);
    
    JsonObjectGetValue(obj, FX_JSON_CLIENT_ADDR, FX_JSONSTR, (void *)pCalloutData->client_addr);
    JsonObjectGetValue(obj, FX_JSON_REGS_ROUTE_URI, FX_JSONSTR, (void *)pCalloutData->regs_route_uri);

    JsonObjectGetValue(obj, FX_JSON_IS_ROBOT_CALLOUT, FX_JSONINT, (void *)&(pCalloutData->isRobotCallout));
    JsonObjectGetValue(obj, FX_JSON_CALLOUT_NUMBER, FX_JSONSTR, (void *)pCalloutData->calloutNumber);
    return 0;
}

int GetFX_MSG_TYPE_TO_CCMS_call_control(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_TO_CCMS_call_control_t *pCcmsCallControlData = &msg_body->data.ccmsCallControlData;

    JsonObjectGetValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)&(pCcmsCallControlData->acc_index));
    JsonObjectGetValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pCcmsCallControlData->acc_number);

    JsonObjectGetValue(obj, FX_JSON_CALL_CONTROL, FX_JSONSTR, (void *)pCcmsCallControlData->call_control);
    return 0;
}

int GetFX_MSG_TYPE_TO_CCMS_callin_account_rsp(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_TO_CCMS_callin_account_rsp_t *pCallinAccountRspData = &msg_body->data.callinAccountRspData;

    JsonObjectGetValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)&(pCallinAccountRspData->acc_index));
    JsonObjectGetValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pCallinAccountRspData->acc_number);
    
    JsonObjectGetValue(obj, FX_JSON_CLIENT_ADDR, FX_JSONSTR, (void *)pCallinAccountRspData->client_addr);   
    JsonObjectGetValue(obj, FX_JSON_REGS_ROUTE_URI, FX_JSONSTR, (void *)pCallinAccountRspData->regs_route_uri);    
 
    JsonObjectGetValue(obj, FX_JSON_RSP_CODE, FX_JSONINT, (void *)&(pCallinAccountRspData->rsp_code));
    return 0;
}

int GetFX_MSG_TYPE_TO_CCMS_start_play(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_TO_CCMS_start_play_t *pStartPlayData = &msg_body->data.startPlayData;

    JsonObjectGetValue(obj, FX_JSON_FILE_NAME, FX_JSONSTR, (void *)pStartPlayData->file_name);   
    JsonObjectGetValue(obj, FX_JSON_ALLOW_SAY, FX_JSONINT, (void *)&(pStartPlayData->is_allow_say));
    JsonObjectGetValue(obj, FX_JSON_ALLOW_DIGIT, FX_JSONINT, (void *)&(pStartPlayData->is_allow_digit));
    return 0;
}

int GetFX_MSG_TYPE_TO_CCMS_start_say(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_TO_CCMS_start_say_t *pStartSayData = &msg_body->data.startSayData;
    JsonObjectGetValue(obj, FX_JSON_TIME_DURATION, FX_JSONINT, (void *)&(pStartSayData->time_duration));
    return 0;
}

int GetFX_MSG_TYPE_TO_CCMS_start_digit(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_TO_CCMS_start_digit_t *pStartDigitData = &msg_body->data.startDigitData;

    JsonObjectGetValue(obj, FX_JSON_TIME_DURATION, FX_JSONINT, (void *)&(pStartDigitData->time_duration));   
    JsonObjectGetValue(obj, FX_JSON_DIGIT_NUM, FX_JSONINT, (void *)&(pStartDigitData->digit_num));
    JsonObjectGetValue(obj, FX_JSON_IS_END_KEY, FX_JSONINT, (void *)&(pStartDigitData->is_end_key));
    return 0;
}

int GetFX_MSG_TYPE_TO_CCMS_trans_seat(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_TO_CCMS_trans_seat_t *pTransSeatData = &msg_body->data.transSeatData;

    JsonObjectGetValue(obj, FX_JSON_TRANS_UID, FX_JSONINT64, (void *)&(pTransSeatData->uid));   
    JsonObjectGetValue(obj, FX_JSON_QUEUE_TIME, FX_JSONINT, (void *)&(pTransSeatData->queueTime));
    return 0;
}

int GetFX_MSG_TYPE_TO_CCMS_trans_group(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_TO_CCMS_trans_group_t *pTransGroupData = &msg_body->data.transGroupData;

    JsonObjectGetValue(obj, FX_JSON_TRANS_GID, FX_JSONINT64, (void *)&(pTransGroupData->gid));   
    JsonObjectGetValue(obj, FX_JSON_QUEUE_TIME, FX_JSONINT, (void *)&(pTransGroupData->queueTime));
    JsonObjectGetValue(obj, FX_JSON_REFUSE_NUM, FX_JSONINT, (void *)&(pTransGroupData->refuseNum));
    JsonObjectGetValue(obj, FX_JSON_REFUSE_TIME, FX_JSONINT, (void *)&(pTransGroupData->refuseTime));
    return 0;
}

int GetFX_MSG_TYPE_GCMS_TO_CCMS_queue_notify(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify_t *pQueueNotifyData = &msg_body->data.queueNotifyData;

    return 0;
}

int GetFX_MSG_TYPE_GCMS_TO_CCMS_trans_result(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_GCMS_TO_CCMS_trans_result_t *pTsResultData = &msg_body->data.tsResultData;

    JsonObjectGetValue(obj, FX_JSON_REASON_STR, FX_JSONSTR, (void *)pTsResultData->resultData);   

    return 0;
}

int GetFX_MSG_TYPE_GCMS_TO_CCMS_trans_seat(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat_t *pTsSeatData = &msg_body->data.tsSeatData;

    JsonObjectGetValue(obj, FX_JSON_NUMBER, FX_JSONSTR, (void *)pTsSeatData->number);   
    JsonObjectGetValue(obj, FX_JSON_REFUSE_NUM, FX_JSONINT, (void *)&(pTsSeatData->refuseNum));
    JsonObjectGetValue(obj, FX_JSON_REFUSE_TIME, FX_JSONINT, (void *)&(pTsSeatData->refuseTime));
    return 0;
}

int CCMSPaserRecvExternalData(int msgType,char *msg_buf,
    unsigned long *seid,unsigned long *eid,fx_msg_body_t *msg_body)
{
    if(NULL == msg_buf || NULL == msg_body)
    {
        return -1;
    }
    struct json_object *obj = NULL, *objvalue = NULL;
    obj = json_tokener_parse(msg_buf);
    char *value = NULL;
    int ret = -1;
    
    if (NULL == obj)
    {
        return -1;
    }
    
    JsonObjectGetValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)seid);
    JsonObjectGetValue(obj, FX_JSON_EID, FX_JSONINT64, (void *)eid);

    switch (msgType)
    {
        case FX_MSG_TYPE_FS_SD_call_state:
        {
            ret = GetFX_MSG_TYPE_FS_SD_call_state(obj, msg_body);
            break;
        }
        case FX_MSG_TYPE_FS_SD_state_data:
        {
            ret = GetFX_MSG_TYPE_FS_SD_state_data(obj, msg_body);
            break;
        }
        case FX_MSG_TYPE_FS_SD_media_codec:
        {
            ret = GetFX_MSG_TYPE_FS_SD_media_codec(obj, msg_body);
            break;
        }
        case FX_MSG_TYPE_FS_SD_dtmf_data:
        {
            ret = GetFX_MSG_TYPE_FS_SD_dtmf_data(obj, msg_body);
            break;
        }
        case FX_MSG_TYPE_FS_SD_speech_data:
        {
            ret = GetFX_MSG_TYPE_FS_SD_speech_data(obj, msg_body);
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_callout:
            ret = GetFX_MSG_TYPE_TO_CCMS_callout(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_CCMS_call_control:
            ret = GetFX_MSG_TYPE_TO_CCMS_call_control(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_CCMS_callin_account_rsp:
            ret = GetFX_MSG_TYPE_TO_CCMS_callin_account_rsp(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_CCMS_start_play:
            ret = GetFX_MSG_TYPE_TO_CCMS_start_play(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_CCMS_start_digit:
            ret = GetFX_MSG_TYPE_TO_CCMS_start_digit(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_CCMS_start_say:
            ret = GetFX_MSG_TYPE_TO_CCMS_start_say(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_CCMS_trans_seat:
            ret = GetFX_MSG_TYPE_TO_CCMS_trans_seat(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_CCMS_trans_group:
            ret = GetFX_MSG_TYPE_TO_CCMS_trans_group(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_CCMS_ivr_over:
            //ret = GetFX_MSG_TYPE_TO_CCMS_ivr_over(obj, msg_body);
            break;
        case FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify:
        {
            ret = GetFX_MSG_TYPE_GCMS_TO_CCMS_queue_notify(obj, msg_body);
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_CCMS_trans_result:
        {
            ret = GetFX_MSG_TYPE_GCMS_TO_CCMS_trans_result(obj, msg_body);
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat:
        {
            ret = GetFX_MSG_TYPE_GCMS_TO_CCMS_trans_seat(obj, msg_body);
            break;
        }
    }

on_return:
    json_object_put(obj);
    return 0;
}

int JsonObjectAddValue(struct json_object *obj, char *key, int type, void *data)
{
    int intvalue = 0;
    const char *strvalue = NULL;
    long int64 = 0;
    struct json_object *subobj = NULL;

    switch (type)
    {
        case FX_JSONINT:
            intvalue = *((int *)data);
            subobj = json_object_new_int(intvalue);
            break;
        case FX_JSONSTR:
            strvalue = (char *)data;
            if (0 == strlen(strvalue))
            {
                return -1;
            }
            subobj = json_object_new_string(strvalue);
            break;
        case FX_JSONINT64:
            int64 = *((long *)data);
            subobj = json_object_new_int64(int64);
            break;
        case FX_JSONOBJ:
            subobj = (struct json_object *)data;
            break;
    }
    if (NULL == subobj)
    {
        return -1;
    }
    json_object_object_add(obj, key, subobj);
    return 0;
}

int CreatCCMSJsonData(fx_msg_t *pMsgData, char *buff)
{
    struct json_object *obj = NULL;
    char key[32] = {0};
    obj = json_object_new_object();
    const char *strptr = NULL;
    if (NULL == obj)
    {
        return -1;
    }

    JsonObjectAddValue(obj, FX_JSON_MSG_NAME, FX_JSONSTR, (void *)pMsgData->msgName);
    JsonObjectAddValue(obj, FX_JSON_MSG_ADDR, FX_JSONSTR, (void *)pMsgData->msgAddr);

    if( pMsgData->msgType == FX_MSG_TYPE_TO_FS_call ||
        pMsgData->msgType == FX_MSG_TYPE_TO_FS_call_control ||
        pMsgData->msgType == FX_MSG_TYPE_TO_FS_play_control ||
        pMsgData->msgType == FX_MSG_TYPE_TO_FS_media_control ||
        pMsgData->msgType == FX_MSG_TYPE_TO_FS_dtmf_control ||
        pMsgData->msgType == FX_MSG_TYPE_TO_FS_asr_control ||
        pMsgData->msgType == FX_MSG_TYPE_TO_FS_record_control)
    {
        JsonObjectAddValue(obj, FX_JSON_MSG_CALL_CONF, FX_JSONSTR, (void *)pMsgData->msgKey);
        JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
    }
    else if( pMsgData->msgType == FX_MSG_TYPE_TO_ACMS_callout_rsp ||
             pMsgData->msgType == FX_MSG_TYPE_TO_ACMS_call_control_rsp ||
             pMsgData->msgType == FX_MSG_TYPE_TO_ACMS_state_notify ||
             pMsgData->msgType == FX_MSG_TYPE_TO_ACMS_called_state_notify ||
             pMsgData->msgType == FX_MSG_TYPE_TO_ACMS_callin_account ||
             pMsgData->msgType == FX_MSG_TYPE_TO_ACMS_callin_account_cancel)
    {
        JsonObjectAddValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)(&(pMsgData->seid)));
        JsonObjectAddValue(obj, FX_JSON_EID, FX_JSONINT64, (void *)(&(pMsgData->eid)));       
        JsonObjectAddValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pMsgData->msgKey);
    }
    else if( pMsgData->msgType >= FX_MSG_TYPE_TO_VCMS_enter_ivr &&
             pMsgData->msgType <= FX_MSG_TYPE_TO_VCMS_speech_data)
    {
        JsonObjectAddValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)(&(pMsgData->seid)));
        JsonObjectAddValue(obj, FX_JSON_EID, FX_JSONINT64, (void *)(&(pMsgData->eid)));       
        JsonObjectAddValue(obj, FX_JSON_FLOW_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
    }
    else if( pMsgData->msgType == FX_MSG_TYPE_CCMS_TO_GCMS_trans_group ||
             pMsgData->msgType == FX_MSG_TYPE_CCMS_TO_GCMS_trans_over)
    {
        JsonObjectAddValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)(&(pMsgData->seid)));
        JsonObjectAddValue(obj, FX_JSON_EID, FX_JSONINT64, (void *)(&(pMsgData->eid)));       
        JsonObjectAddValue(obj, FX_JSON_GROUP_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
    }
    
    switch (pMsgData->msgType)
    {
        case FX_MSG_TYPE_TO_FS_call:
        {
            FX_MSG_TYPE_TO_FS_call_t *pCallData = &(pMsgData->data.msg_body.data.callData);

            JsonObjectAddValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pCallData->msgChannelName);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pCallData->msgChannelId);
                
            JsonObjectAddValue(obj, FX_JSON_INVITE_CONTACT, FX_JSONSTR, (void *)pCallData->inviteContact);
            JsonObjectAddValue(obj, FX_JSON_INVITE_FROM_URI, FX_JSONSTR, (void *)pCallData->inviteFromUri);
            JsonObjectAddValue(obj, FX_JSON_INVITE_FROM_DISPLAY, FX_JSONSTR, (void *)pCallData->inviteFromDisplay);
            JsonObjectAddValue(obj, FX_JSON_INVITE_ROUTE_URI, FX_JSONSTR, (void *)pCallData->inviteRouteUri);
            break;
        }
        case FX_MSG_TYPE_TO_FS_call_control:
        {
            FX_MSG_TYPE_TO_FS_call_control_t *pCallControlData = &(pMsgData->data.msg_body.data.callControlData);

            JsonObjectAddValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pCallControlData->msgChannelName);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pCallControlData->msgChannelId);
            JsonObjectAddValue(obj, FX_JSON_CONTROL_ACT, FX_JSONSTR, (void *)pCallControlData->controlAct);
            break;
        }
        case FX_MSG_TYPE_TO_FS_media_control:
        {
            FX_MSG_TYPE_TO_FS_media_control_t *pMediaControlData = &(pMsgData->data.msg_body.data.mediaControlData);

            JsonObjectAddValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pMediaControlData->msgChannelName);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pMediaControlData->msgChannelId);

            JsonObjectAddValue(obj, FX_JSON_CONTROL_ACT, FX_JSONSTR, (void *)pMediaControlData->controlAct);

            if( 0 == strcmp(pMediaControlData->controlAct, "MixDoubleConnect") ||
                0 == strcmp(pMediaControlData->controlAct, "MixConnect"))
            {
                JsonObjectAddValue(obj, FX_JSON_MIX_UUID, FX_JSONSTR, (void *)pMediaControlData->mixUuid);
            }
            else if( 0 == strcmp(pMediaControlData->controlAct, "DoubleConnect"))
            {
                if( '\0' != pMediaControlData->mixUuid[0])
                {
                    JsonObjectAddValue(obj, FX_JSON_PEER_UUID, FX_JSONSTR, (void *)pMediaControlData->mixUuid);
                }
            }
            break;
        } 
        case FX_MSG_TYPE_TO_FS_dtmf_control:
        {
            FX_MSG_TYPE_TO_FS_dtmf_control_t *pDtmfControlData = &(pMsgData->data.msg_body.data.dtmfControlData);
            
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pDtmfControlData->msgChannelName);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pDtmfControlData->msgChannelId);
            JsonObjectAddValue(obj, FX_JSON_CONTROL_ACT, FX_JSONSTR, (void *)pDtmfControlData->controlAct);        
            JsonObjectAddValue(obj, FX_JSON_TIME_DURATION, FX_JSONSTR, (void *)pDtmfControlData->time_duration);            
            JsonObjectAddValue(obj, FX_JSON_DIGIT_NUM, FX_JSONSTR, (void *)pDtmfControlData->digit_num);
            JsonObjectAddValue(obj, FX_JSON_DIGIT_TEMINATOR, FX_JSONSTR, (void *)pDtmfControlData->digit_termitator);
            break;
        }
        case FX_MSG_TYPE_TO_FS_play_control:
        {
            FX_MSG_TYPE_TO_FS_play_control_t *pPlayControlData = &(pMsgData->data.msg_body.data.playControlData);

            JsonObjectAddValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pPlayControlData->msgChannelName);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pPlayControlData->msgChannelId);
            JsonObjectAddValue(obj, FX_JSON_CONTROL_ACT, FX_JSONSTR, (void *)pPlayControlData->controlAct);        
            JsonObjectAddValue(obj, FX_JSON_FILE_NAME, FX_JSONSTR, (void *)pPlayControlData->fileName);
            break;
        }
        case FX_MSG_TYPE_TO_FS_asr_control:
        {
            FX_MSG_TYPE_TO_FS_asr_control_t *pAsrControlData = &(pMsgData->data.msg_body.data.asrControlData);

            JsonObjectAddValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pAsrControlData->msgChannelName);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pAsrControlData->msgChannelId);
            JsonObjectAddValue(obj, FX_JSON_CONTROL_ACT, FX_JSONSTR, (void *)pAsrControlData->controlAct);  
            if('\0' != pAsrControlData->fileName[0])
                JsonObjectAddValue(obj, FX_JSON_FILE_NAME, FX_JSONSTR, (void *)pAsrControlData->fileName);
            if('\0' != pAsrControlData->time_duration[0])
                JsonObjectAddValue(obj, FX_JSON_TIME_DURATION, FX_JSONSTR, (void *)pAsrControlData->time_duration);
            if('\0' != pAsrControlData->streamUrl[0])
                JsonObjectAddValue(obj, FX_JSON_STREAM_URL, FX_JSONSTR, (void *)pAsrControlData->streamUrl);
            if('\0' != pAsrControlData->streamAction[0])
                JsonObjectAddValue(obj, FX_JSON_STREAM_ACTION, FX_JSONSTR, (void *)pAsrControlData->streamAction);
            if('\0' != pAsrControlData->metadata[0])
                JsonObjectAddValue(obj, FX_JSON_METADATA, FX_JSONSTR, (void *)pAsrControlData->metadata);
            break;   
        }
        case FX_MSG_TYPE_TO_FS_record_control:
        {
            FX_MSG_TYPE_TO_FS_record_control_t *pRecordControlData = &(pMsgData->data.msg_body.data.recordControlData);

            JsonObjectAddValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pRecordControlData->msgChannelName);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pRecordControlData->msgChannelId);
            JsonObjectAddValue(obj, FX_JSON_CONTROL_ACT, FX_JSONSTR, (void *)pRecordControlData->controlAct);        
            JsonObjectAddValue(obj, FX_JSON_READ_FILENAME, FX_JSONSTR, (void *)pRecordControlData->readFilename);
            JsonObjectAddValue(obj, FX_JSON_WRITE_FILENAME, FX_JSONSTR, (void *)pRecordControlData->writeFilename);
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_callout_rsp:
        {
            FX_MSG_TYPE_TO_ACMS_callout_rsp_t *pCalloutRspData = &(pMsgData->data.msg_body.data.calloutRspData);   
            JsonObjectAddValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)(&(pCalloutRspData->acc_index)));
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pCalloutRspData->session_id);
            JsonObjectAddValue(obj, FX_JSON_RSP_CODE, FX_JSONINT, (void *)(&(pCalloutRspData->rsp_code)));
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_call_control_rsp:
        {
            FX_MSG_TYPE_TO_ACMS_callcontrol_rsp_t *pCallControlRspData = &(pMsgData->data.msg_body.data.callControlRspData);   
            JsonObjectAddValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)(&(pCallControlRspData->acc_index)));
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pCallControlRspData->session_id);
            JsonObjectAddValue(obj, FX_JSON_RSP_CODE, FX_JSONINT, (void *)(&(pCallControlRspData->rsp_code)));
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_state_notify:
        {            
            FX_MSG_TYPE_TO_ACMS_state_notify_t *pStateNotifyData = &(pMsgData->data.msg_body.data.stateNotifyData);
            JsonObjectAddValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)(&(pStateNotifyData->acc_index)));
            JsonObjectAddValue(obj, FX_JSON_CALL_STATE, FX_JSONSTR, (void *)pStateNotifyData->callState);           
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_called_state_notify:
        {            
            FX_MSG_TYPE_TO_ACMS_called_state_notify_t *pCalledStateNotifyData = &(pMsgData->data.msg_body.data.calledStateNotifyData);
            JsonObjectAddValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)(&(pCalledStateNotifyData->acc_index)));
            JsonObjectAddValue(obj, FX_JSON_CALL_STATE, FX_JSONSTR, (void *)pCalledStateNotifyData->callState);  
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_callin_account:
        {            
            FX_MSG_TYPE_TO_ACMS_callin_account_t *pCallinAccountData = &(pMsgData->data.msg_body.data.callinAccountData);
            JsonObjectAddValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)(&(pCallinAccountData->acc_index)));            
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pCallinAccountData->session_id);
            JsonObjectAddValue(obj, FX_JSON_DESTINATION_NUMBER, FX_JSONSTR, (void *)pCallinAccountData->customer_number); 
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_callin_account_cancel:
        {            
            FX_MSG_TYPE_TO_ACMS_callin_account_cancel_t  *pCallinAccountCancelData = &(pMsgData->data.msg_body.data.callinAccountCancelData);
            break;
        }
        case FX_MSG_TYPE_TO_VCMS_enter_ivr:
        {
            FX_MSG_TYPE_TO_VCMS_enter_ivr_t *pEnterIvrData = &(pMsgData->data.msg_body.data.enterIvrData);          
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pEnterIvrData->session_id);
            break;
        }
        case FX_MSG_TYPE_TO_VCMS_out_ivr:
        {
            FX_MSG_TYPE_TO_VCMS_out_ivr_t *pOutIvrData = &(pMsgData->data.msg_body.data.outIvrData);          
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pOutIvrData->session_id);
            break;
        }
        case FX_MSG_TYPE_TO_VCMS_state_data:
        {
            FX_MSG_TYPE_TO_VCMS_state_data_t *pStateData = &(pMsgData->data.msg_body.data.stateData);          
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pStateData->session_id);
            JsonObjectAddValue(obj, FX_JSON_STATE_DATA,     FX_JSONSTR, (void *)pStateData->state_data);
            break;
        }
        case FX_MSG_TYPE_TO_VCMS_dtmf_data:
        {
            FX_MSG_TYPE_TO_VCMS_dtmf_data_t *pDtmfData = &(pMsgData->data.msg_body.data.dtmfData);          
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pDtmfData->session_id);
            JsonObjectAddValue(obj, FX_JSON_DTMF_DATA, FX_JSONSTR, (void *)pDtmfData->dtmf_data);
            break;
        }
        case FX_MSG_TYPE_TO_VCMS_speech_data:
        {
            FX_MSG_TYPE_TO_VCMS_speech_data_t *pSpeechData = &(pMsgData->data.msg_body.data.speechData);          
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pSpeechData->session_id);
            JsonObjectAddValue(obj, FX_JSON_SPEECH_DATA, FX_JSONSTR, (void *)pSpeechData->speech_data);
            break;
        }
        case FX_MSG_TYPE_CCMS_TO_GCMS_trans_group:
        {
            FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_t *pTsGroupData = &(pMsgData->data.msg_body.data.tsGroupData);          
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pTsGroupData->sessionId);
            JsonObjectAddValue(obj, FX_JSON_CUSTOMER_NUMBER, FX_JSONSTR, (void *)pTsGroupData->customerNumber);

            JsonObjectAddValue(obj, FX_JSON_QUEUE_TIME, FX_JSONINT, (void *)&(pTsGroupData->queueTime));
            JsonObjectAddValue(obj, FX_JSON_REFUSE_NUM, FX_JSONINT, (void *)&(pTsGroupData->refuseNum));
            JsonObjectAddValue(obj, FX_JSON_REFUSE_TIME, FX_JSONINT, (void *)&(pTsGroupData->refuseTime));

            if(pTsGroupData->refuseCurNum > 0)
            {
                JsonObjectAddValue(obj, FX_JSON_REFUSE_CURNUM, FX_JSONINT, (void *)&(pTsGroupData->refuseCurNum));  
                JsonObjectAddValue(obj, FX_JSON_REFUSE_ACCLIST, FX_JSONSTR, (void *)pTsGroupData->refuseAccList);
            }
            break;
        }
        case FX_MSG_TYPE_CCMS_TO_GCMS_trans_over:
        {
            FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t *pTsOverData = &(pMsgData->data.msg_body.data.tsOverData);          
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pTsOverData->sessionId);
            JsonObjectAddValue(obj, FX_JSON_CUSTOMER_NUMBER, FX_JSONSTR, (void *)pTsOverData->customerNumber);
            JsonObjectAddValue(obj, FX_JSON_REASON_STR, FX_JSONSTR, (void *)pTsOverData->reasonStr);
            break;
        }
    }

on_return:
    strptr = json_object_to_json_string(obj);
    if (NULL == strptr)
    {
        return -1;
    }
    strcpy(buff, strptr);
    json_object_put(obj);
    return 0;
}

