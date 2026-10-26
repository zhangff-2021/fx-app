#include <string.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "BaseDefinition.h"
#include "CIMSCore.h"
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

int GetCIMS_FX_MSG_TYPE_FS_SD_call_state(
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

int GetCIMS_FX_MSG_TYPE_TO_CIMS_callout_callin_rsp(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    FX_MSG_TYPE_TO_CIMS_callout_callin_rsp_t *pCalloutCallinRspData = &(msg_body->data.calloutCallinRspData);
    if(0 != JsonObjectGetValue(obj, FX_JSON_RSP_CODE, FX_JSONINT, (void *)(&(pCalloutCallinRspData->rsp_code))))
    {
        pCalloutCallinRspData->rsp_code = -1;
    }
    JsonObjectGetValue(obj, FX_JSON_NEW_SESSION_ID, FX_JSONSTR, (void *)pCalloutCallinRspData->new_session_id);
    JsonObjectGetValue(obj, FX_JSON_NEW_CCMS_ADDR, FX_JSONSTR, (void *)pCalloutCallinRspData->new_ccms_addr);
    
    return 0;
}

int CIMSPaserRecvExternalData(int msgType,char *msg_buf,unsigned long *seid,unsigned long *eid,fx_msg_body_t *msg_body)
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
            ret = GetCIMS_FX_MSG_TYPE_FS_SD_call_state(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_CIMS_callout_callin_rsp:        
            ret = GetCIMS_FX_MSG_TYPE_TO_CIMS_callout_callin_rsp(obj, msg_body);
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
            /* 仅跳过 NULL 指针，empty string 仍然输出为空字符串字段
             * 这样 msgAddr="" 时 MQ 仍能解析到该字段
             */
            if (NULL == strvalue)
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

int CreatCIMSJsonData(fx_msg_t *pMsgData, char *buff)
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
    
    switch (pMsgData->msgType)
    {
        case FX_MSG_TYPE_TO_ACMS_callout_callin:
        case FX_MSG_TYPE_TO_ACMS_callout_callin_cancel:
        {     
            JsonObjectAddValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pMsgData->msgKey);
        
            FX_MSG_TYPE_TO_ACMS_callout_callin_t *pCalloutCallinData = &pMsgData->data.msg_body.data.calloutCallinData;   
            JsonObjectAddValue(obj, FX_JSON_CALLED, FX_JSONSTR, (void *)pCalloutCallinData->called);
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pCalloutCallinData->session_id);
            break;
        }
        case FX_MSG_TYPE_TO_FS_callin_rsp:
        case FX_MSG_TYPE_TO_FS_call_control:
        {
            JsonObjectAddValue(obj, FX_JSON_MSG_CALL_CONF, FX_JSONSTR, (void *)pMsgData->msgKey);      
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
            
            if(FX_MSG_TYPE_TO_FS_callin_rsp == pMsgData->msgType)
            {            
                FX_MSG_TYPE_TO_FS_callin_rsp_t *pFsCallinRspData = &(pMsgData->data.msg_body.data.fsCallinRspData); 
                JsonObjectAddValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pFsCallinRspData->msgChannelName);
                JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pFsCallinRspData->msgChannelId);
                JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pFsCallinRspData->session_id);
            }
            else
            {
                FX_MSG_TYPE_TO_FS_call_control_t *pCallControlData = &(pMsgData->data.msg_body.data.callControlData);
                JsonObjectAddValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pCallControlData->msgChannelName);
                JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pCallControlData->msgChannelId);
                JsonObjectAddValue(obj, FX_JSON_CONTROL_ACT, FX_JSONSTR, (void *)pCallControlData->controlAct);
            }
            break;
        }
        case FX_MSG_TYPE_FS_SD_call_state:
        {
            JsonObjectAddValue(obj, FX_JSON_MSG_CALL_CONF, FX_JSONSTR, (void *)pMsgData->msgKey);      
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);

            FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &(pMsgData->data.msg_body.data.fsCallStateData); 
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_NAME, FX_JSONSTR, (void *)pFsCallStateData->msgChannelName);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pFsCallStateData->msgChannelId);
            JsonObjectAddValue(obj, FX_JSON_CALL_STATE, FX_JSONSTR, (void *)pFsCallStateData->callState);
            JsonObjectAddValue(obj, FX_JSON_DESTINATION_NUMBER, FX_JSONSTR, (void *)pFsCallStateData->destinationNumber);
            JsonObjectAddValue(obj, FX_JSON_CALL_ID, FX_JSONSTR, (void *)pFsCallStateData->callId);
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

