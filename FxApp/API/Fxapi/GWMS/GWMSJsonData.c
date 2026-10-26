#include <string.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "BaseDefinition.h"
#include "GWMSCore.h"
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

int GetGWMS_FX_MSG_TYPE_ECMS_TO_GWMS_gateway_load(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    return 0;
}

int GetGWMS_FX_MSG_TYPE_ECMS_TO_GWMS_gateway_unload(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    return 0;
}


int GetGWMS_FX_MSG_TYPE_CCMS_TO_GWMS_query_gateway(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_CCMS_TO_GWMS_query_gateway_t     *pQueryGatewayData = &msg_body->data.queryGatewayData;

    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pQueryGatewayData->sessionId);
    JsonObjectGetValue(obj, FX_JSON_INDEX, FX_JSONINT, (void *)&pQueryGatewayData->index);
    JsonObjectGetValue(obj, FX_JSON_NUMBER, FX_JSONSTR, (void *)pQueryGatewayData->number);

    return 0;
}

int GetGWMS_FX_MSG_TYPE_FS_SD_gateway_state(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    
    FX_MSG_TYPE_FS_SD_gateway_state_t     *pFsGatewayStateData = &msg_body->data.fsGatewayStateData;

    JsonObjectGetValue(obj, FX_JSON_GATEWAYNAME, FX_JSONSTR, (void *)pFsGatewayStateData->name);
    JsonObjectGetValue(obj, FX_JSON_STATE, FX_JSONSTR, (void *)pFsGatewayStateData->state);

    return 0;
}

int GWMSPaserRecvExternalData(int msgType,char *msg_buf,unsigned long *seid,unsigned long *eid,fx_msg_body_t *msg_body)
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
        case FX_MSG_TYPE_ECMS_TO_GWMS_gateway_load:
            ret = GetGWMS_FX_MSG_TYPE_ECMS_TO_GWMS_gateway_load(obj, msg_body);
            break;
        case FX_MSG_TYPE_ECMS_TO_GWMS_gateway_unload:
            ret = GetGWMS_FX_MSG_TYPE_ECMS_TO_GWMS_gateway_unload(obj, msg_body);
            break;    
        case FX_MSG_TYPE_CCMS_TO_GWMS_query_gateway:
            ret = GetGWMS_FX_MSG_TYPE_CCMS_TO_GWMS_query_gateway(obj, msg_body);
            break;
        case FX_MSG_TYPE_FS_SD_gateway_state:
            ret = GetGWMS_FX_MSG_TYPE_FS_SD_gateway_state(obj, msg_body);
            break;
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

#if 0
int AddBaseGroupControlJsonData(GroupControlMsgData *MsgData, struct json_object *obj)
{ 
    JsonObjectAddValue(obj, FX_JSON_MSGSRC, FX_JSONSTR, (void *)MsgData->msgSrc);
    if(MsgData->msgType == MSG_TYPE_GBALMQ_RSP)
    {
        return 0;
    }
    JsonObjectAddValue(obj, FX_JSON_SRCMQID, FX_JSONSTR, (void *)MsgData->msgSrcMqId);
    JsonObjectAddValue(obj, FX_JSON_MSGKEY, FX_JSONSTR, (void *)MsgData->msgKey);
    JsonObjectAddValue(obj, FX_JSON_MSGTYPE, FX_JSONINT, (void *)(&(MsgData->msgType)));
    JsonObjectAddValue(obj, FX_JSON_CCGEID, FX_JSONINT64, (void *)(&(MsgData->ccgeid)));
    JsonObjectAddValue(obj, FX_JSON_EID, FX_JSONSTR, (void *)MsgData->eid);
    if (MsgData->msgType != MSG_TYPE_MSG && MsgData->msgType != MSG_TYPE_GBALMQ_RSP)
    {
        JsonObjectAddValue(obj, FX_JSON_UANUMBER, FX_JSONSTR, (void *)MsgData->uaNumber);
    }
    JsonObjectAddValue(obj, FX_JSON_TIMESTAMP, FX_JSONINT64, (void *)(&(MsgData->timestamp)));
    JsonObjectAddValue(obj, FX_JSON_GROUPTYPE, FX_JSONINT, (void *)(&(MsgData->groupType)));
    JsonObjectAddValue(obj, FX_JSON_MSGID, FX_JSONSTR, (void *)MsgData->msgId);
    return 0;
}

int CreateTransferRspJsonData(
    GroupControlMsgData *msgData,
    struct json_object  *dataObj)
{
    if(msgData == NULL || dataObj == NULL)
    {
        return -1;
    }

    GroupControlMsgDataTransferRsp *transferRsp = &(msgData->data.TransferRsp);
    JsonObjectAddValue(dataObj, FX_JSON_ACTION, FX_JSONINT, (void *)(&(transferRsp->action)));
    JsonObjectAddValue(dataObj, FX_JSON_REASON, FX_JSONINT, (void *)(&(transferRsp->reason)));
    return 0;
}

int CreateCallinLockJsonData(
    GroupControlMsgData *msgData,
    struct json_object  *dataObj)
{
    if(msgData == NULL || dataObj == NULL)
    {
        return -1;
    }

    GroupControlMsgDataTransferLock *transferLock = &(msgData->data.TransferLock);
    JsonObjectAddValue(dataObj, FX_JSON_ACTION, FX_JSONINT, (void *)(&(transferLock->action)));
    JsonObjectAddValue(dataObj, FX_JSON_CCNUMBER, FX_JSONSTR, (void *)(transferLock->ccNumber));
    JsonObjectAddValue(dataObj, FX_JSON_GROUP_INDEX_ID, FX_JSONSTR, (void *)(transferLock->groupId));

    return 0;
}

int CreateCallSeatJsonData(
    GroupControlMsgData *msgData,
    struct json_object *dataObj)
{
    if(msgData == NULL || dataObj == NULL)
    {
        return -1;
    }

    GroupControlMsgDataCallSeat *callSeat = &(msgData->data.callSeat);
    JsonObjectAddValue(dataObj, FX_JSON_ACTION, FX_JSONINT, (void *)(&(callSeat->action)));
    JsonObjectAddValue(dataObj, FX_JSON_SEATNUMBER, FX_JSONSTR, (void *)(callSeat->seatNumber));

    return 0;
}

int CreateTransferQueueQuitJsonData(
    GroupControlMsgData *msgData,
    struct json_object  *dataObj)
{
    if(msgData == NULL || dataObj == NULL)
    {
        return -1;
    }

    GroupControlMsgDataTransferLeave *transferLeave = &(msgData->data.TransferLeave);
    JsonObjectAddValue(dataObj, FX_JSON_ACTION, FX_JSONINT, (void *)(&(transferLeave->action)));
    JsonObjectAddValue(dataObj, FX_JSON_REASON, FX_JSONINT, (void *)(&(transferLeave->reason)));

    return 0;
}

#endif

int CreatGWMSJsonData(fx_msg_t *pMsgData, char *buff)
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
    JsonObjectAddValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)(&(pMsgData->seid)));
    JsonObjectAddValue(obj, FX_JSON_EID, FX_JSONINT64, (void *)(&(pMsgData->eid)));
    JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
    
    switch (pMsgData->msgType)
    {
        case FX_MSG_TYPE_TO_CCMS_start_play:
        {
            FX_MSG_TYPE_TO_CCMS_start_play_t *pStartPlayData = &(pMsgData->data.msg_body.data.startPlayData);
            JsonObjectAddValue(obj, FX_JSON_FILE_NAME, FX_JSONSTR, (void *)pStartPlayData->file_name);
            JsonObjectAddValue(obj, FX_JSON_ALLOW_SAY, FX_JSONINT, (void *)(&(pStartPlayData->is_allow_say)));
            JsonObjectAddValue(obj, FX_JSON_ALLOW_DIGIT, FX_JSONINT, (void *)(&(pStartPlayData->is_allow_digit)));
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_start_digit:
        {
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_start_say:
        {
            FX_MSG_TYPE_TO_CCMS_start_say_t *pStartSayData = &(pMsgData->data.msg_body.data.startSayData);
            JsonObjectAddValue(obj, FX_JSON_TIME_DURATION, FX_JSONINT, (void *)(&(pStartSayData->time_duration)));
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

