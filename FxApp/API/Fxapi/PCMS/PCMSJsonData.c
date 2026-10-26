#include <string.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "BaseDefinition.h"
#include "PCMSCore.h"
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

int GetPCMS_FX_MSG_TYPE_TO_PCMS_REGS_SUCCESS(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_RCMS_TO_PCMS_REGS_SUCCESS_t     *pRegsData = &msg_body->data.RCMSToPCMSRegsData;
	char expires[MAX_BUF_LENGTH_64] = {0};	

    JsonObjectGetValue(obj, FX_JSON_CALL_ID, FX_JSONSTR, (void *)pRegsData->callid);
    JsonObjectGetValue(obj, FX_JSON_MSG_CONTACT, FX_JSONSTR, (void *)pRegsData->contact);
    JsonObjectGetValue(obj, FX_JSON_MSG_EXPIRES, FX_JSONSTR, (void *)expires);
    pRegsData->expires = atoi(expires);
    JsonObjectGetValue(obj, FX_JSON_MSG_USER_AGENT, FX_JSONSTR, (void *)pRegsData->userAgent);
    JsonObjectGetValue(obj, FX_JSON_MSG_REGS_ADDR, FX_JSONSTR, (void *)pRegsData->regsAddr);

    return 0;
}

int GetPCMS_FX_MSG_TYPE_TO_PCMS_UNREGS_SUCCESS(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }

    return 0;
}

int PCMSPaserRecvExternalData(int msgType,char *msg_buf,unsigned long *seid,unsigned long *eid,fx_msg_body_t *msg_body)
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
        case FX_MSG_TYPE_RCMS_TO_PCMS_REGS_SUCCESS:
            ret = GetPCMS_FX_MSG_TYPE_TO_PCMS_REGS_SUCCESS(obj, msg_body);
            break;
        case FX_MSG_TYPE_RCMS_TO_PCMS_UNREGS_SUCCESS:
            ret = GetPCMS_FX_MSG_TYPE_TO_PCMS_UNREGS_SUCCESS(obj, msg_body);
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

int CreatPCMSJsonData(fx_msg_t *pMsgData, char *buff)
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
    
    switch (pMsgData->msgType)
    {
        case FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS:
        {
            FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS_t *pPCMSToACMSRegsData = &(pMsgData->data.msg_body.data.PCMSToACMSRegsData);
            JsonObjectAddValue(obj, FX_JSON_CALL_ID, FX_JSONSTR, (void *)pPCMSToACMSRegsData->callid);
            JsonObjectAddValue(obj, FX_JSON_MSG_CONTACT, FX_JSONSTR, (void *)pPCMSToACMSRegsData->contact);
            JsonObjectAddValue(obj, FX_JSON_MSG_EXPIRES, FX_JSONINT, (void *)(&(pPCMSToACMSRegsData->expires)));
            JsonObjectAddValue(obj, FX_JSON_MSG_USER_AGENT, FX_JSONSTR, (void *)pPCMSToACMSRegsData->userAgent);
            JsonObjectAddValue(obj, FX_JSON_MSG_REGS_ADDR, FX_JSONSTR, (void *)pPCMSToACMSRegsData->regsAddr);
            break;
        }
        case FX_MSG_TYPE_PCMS_TO_ACMS_UNREGS_SUCCESS:
        {
            break;
        }
        case FX_MSG_TYPE_TO_RCMS_GMQ_RSP:
        {        
            FX_MSG_TYPE_TO_RCMS_GMQ_RSP_t *pGmqRspData = &(pMsgData->data.msg_body.data.gmqRspData);       
            JsonObjectAddValue(obj, FX_JSON_MSG_CALL_CONF, FX_JSONSTR, (void *)pMsgData->msgKey);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pGmqRspData->msgChannelId);
            break;
        }
        default:
            break;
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

int PCMSJsonResponseWithoutBody(int rsp_code, char *description, char **data)
{
    const char *content = NULL;
    char *rspContent = NULL;
    char resp_description[256];
    json_object *response_obj = NULL;
    int len  = 0;

    response_obj = json_object_new_object();
    if(response_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    json_object_object_add(response_obj, FX_JSON_CODE,
                           json_object_new_int(rsp_code));
    
    /*if(NULL != description && description[0] != '\0')
    {
        snprintf(resp_description, 256, "%s", description);
        json_object_object_add(response_obj, HTTP_API_BODY_DESCRIPTION,
                               json_object_new_string(resp_description));
    }*/

    content = json_object_to_json_string(response_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    json_object_put(response_obj);
    return 0;
}

int PCMSJsonResponseWithSessionId(int rsp_code, char *session_id, char **data)
{
    const char *content = NULL;
    char *rspContent = NULL;
    char resp_description[256];
    json_object *response_obj = NULL;
    int len  = 0;

    response_obj = json_object_new_object();
    if(response_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    json_object_object_add(response_obj, FX_JSON_CODE,
                           json_object_new_int(rsp_code));
    
    json_object_object_add(response_obj, FX_JSON_SESSION_ID,
                            json_object_new_string(session_id));

    content = json_object_to_json_string(response_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    json_object_put(response_obj);
    return 0;
}

