#include <string.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "BaseDefinition.h"
#include "ECMSCore.h"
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

int GetECMS_FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus_t     *pUpdSuperEnterpriseStatusData = &msg_body->data.updSuperEnterpriseStatusData;

    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pUpdSuperEnterpriseStatusData->request_uuid);
    
    JsonObjectGetValue(obj, FX_JSON_STATUS, FX_JSONINT, (void *)&pUpdSuperEnterpriseStatusData->status);

    return 0;
}

int GetECMS_FX_MSG_TYPE_FS_SD_gateway_state(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    
    FX_MSG_TYPE_FS_SD_gateway_state_t     *pFsGatewayStateData = &msg_body->data.fsGatewayStateData;

    JsonObjectGetValue(obj, FX_JSON_EID_STR, FX_JSONSTR, (void *)pFsGatewayStateData->eid);
    JsonObjectGetValue(obj, FX_JSON_GATEWAYNAME, FX_JSONSTR, (void *)pFsGatewayStateData->name);
    JsonObjectGetValue(obj, FX_JSON_STATE_STR, FX_JSONSTR, (void *)pFsGatewayStateData->state);
    JsonObjectGetValue(obj, FX_JSON_EXPIRES_STR, FX_JSONSTR, (void *)pFsGatewayStateData->expires);

    return 0;
}

int ECMSPaserRecvExternalData(int msgType,char *msg_buf,unsigned long *seid,unsigned long *eid,fx_msg_body_t *msg_body)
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
        case FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus:
            ret = GetECMS_FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus(obj, msg_body);
            break;
        case FX_MSG_TYPE_FS_SD_gateway_state:
            ret = GetECMS_FX_MSG_TYPE_FS_SD_gateway_state(obj, msg_body);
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

int CreatECMSJsonData(fx_msg_t *pMsgData, char *buff)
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
        case FX_MSG_TYPE_TO_FS_gateway_control:
        {        
            FX_MSG_TYPE_TO_FS_gateway_control_t *pGatewayControlData = &(pMsgData->data.msg_body.data.gatewayControlData);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
            JsonObjectAddValue(obj, FX_JSON_MSG_CALL_CONF, FX_JSONSTR, (void *)pMsgData->msgKey);

            
            struct json_object *arry_obj = json_object_new_array();
            struct json_object *gateway_control_obj = json_object_new_object();
 
            JsonObjectAddValue(gateway_control_obj, FX_JSON_ACTION, FX_JSONSTR, (void *)pGatewayControlData->action);
            JsonObjectAddValue(gateway_control_obj, FX_JSON_EID,    FX_JSONSTR, (void *)pGatewayControlData->eid);
            JsonObjectAddValue(gateway_control_obj, FX_JSON_NAME,   FX_JSONSTR, (void *)pGatewayControlData->name);
            if(0 == strcmp(pGatewayControlData->action, "AddGateway"))
            {
                JsonObjectAddValue(gateway_control_obj, FX_JSON_USERNAME, FX_JSONSTR, (void *)pGatewayControlData->username);
                JsonObjectAddValue(gateway_control_obj, FX_JSON_PASSWORD, FX_JSONSTR, (void *)pGatewayControlData->password);
                JsonObjectAddValue(gateway_control_obj, FX_JSON_REALM, FX_JSONSTR, (void *)pGatewayControlData->realm);
                JsonObjectAddValue(gateway_control_obj, FX_JSON_FROM_USER, FX_JSONSTR, (void *)pGatewayControlData->from_user);
                JsonObjectAddValue(gateway_control_obj, FX_JSON_FROM_DOMAIN, FX_JSONSTR, (void *)pGatewayControlData->from_domain);
                JsonObjectAddValue(gateway_control_obj, FX_JSON_PROXY, FX_JSONSTR, (void *)pGatewayControlData->proxy);
                JsonObjectAddValue(gateway_control_obj, FX_JSON_REGISTER, FX_JSONSTR, (void *)pGatewayControlData->register1);
                JsonObjectAddValue(gateway_control_obj, FX_JSON_REGISTER_TRANSPORT, FX_JSONSTR, (void *)pGatewayControlData->register_transport);
                JsonObjectAddValue(gateway_control_obj, FX_JSON_EXPIRE_SECONDS, FX_JSONSTR, (void *)pGatewayControlData->expire_seconds);
                JsonObjectAddValue(gateway_control_obj, FX_JSON_RETRY_SECONDS, FX_JSONSTR, (void *)pGatewayControlData->retry_seconds);
                JsonObjectAddValue(gateway_control_obj, FX_JSON_EXTENSION_IN_CONTACT, FX_JSONSTR, (void *)pGatewayControlData->extension_in_contact);
            }
            json_object_array_add(arry_obj, gateway_control_obj);
            JsonObjectAddValue(obj, FX_JSON_DATA_STR, FX_JSONOBJ, (void *)arry_obj);
            break;
        }
        case FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus:
        {
            JsonObjectAddValue(obj, FX_JSON_EC_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
            FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus_t *pUpdSuperEnterpriseStatusData = &(pMsgData->data.msg_body.data.updSuperEnterpriseStatusData);
            JsonObjectAddValue(obj, FX_JSON_STATUS, FX_JSONINT, (void *)&(pUpdSuperEnterpriseStatusData->status));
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

int ECMSJsonResponseWithoutBody(int rsp_code, char *description, char **data)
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

