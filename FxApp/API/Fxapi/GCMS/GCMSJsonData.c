#include <string.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "BaseDefinition.h"
#include "GCMSCore.h"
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

int GetGCMS_FX_MSG_TYPE_CCMS_TO_GCMS_trans_group(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_t     *pTsGatewayData = &msg_body->data.tsGroupData;

    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pTsGatewayData->sessionId);
    JsonObjectGetValue(obj, FX_JSON_CUSTOMER_NUMBER, FX_JSONSTR, (void *)pTsGatewayData->customerNumber);
    JsonObjectGetValue(obj, FX_JSON_QUEUE_TIME, FX_JSONINT, (void *)&pTsGatewayData->queueTime);
    JsonObjectGetValue(obj, FX_JSON_REFUSE_NUM, FX_JSONINT, (void *)&pTsGatewayData->refuseNum);
    JsonObjectGetValue(obj, FX_JSON_REFUSE_TIME, FX_JSONINT, (void *)&pTsGatewayData->refuseTime);
    JsonObjectGetValue(obj, FX_JSON_REFUSE_CURNUM, FX_JSONINT, (void *)&pTsGatewayData->refuseCurNum);
    JsonObjectGetValue(obj, FX_JSON_REFUSE_ACCLIST, FX_JSONSTR, (void *)pTsGatewayData->refuseAccList);

    return 0;
}

int GetGCMS_FX_MSG_TYPE_CCMS_TO_GCMS_trans_over(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    
    FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t     *pTsOverData = &msg_body->data.tsOverData;

    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pTsOverData->sessionId);
    JsonObjectGetValue(obj, FX_JSON_CUSTOMER_NUMBER, FX_JSONSTR, (void *)pTsOverData->customerNumber);
    JsonObjectGetValue(obj, FX_JSON_REASON_STR, FX_JSONSTR, (void *)pTsOverData->reasonStr);

    return 0;
}

int GetGCMS_FX_MSG_TYPE_ACMS_TO_GCMS_acc_state(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    
    FX_MSG_TYPE_ACMS_TO_GCMS_acc_state_t     *pAccStateData = &msg_body->data.accStateData;

    JsonObjectGetValue(obj, FX_JSON_NUMBER, FX_JSONSTR, (void *)pAccStateData->number);
    JsonObjectGetValue(obj, FX_JSON_STATE, FX_JSONINT, (void *)&pAccStateData->state);
    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pAccStateData->sessionId);

    return 0;
}

int GetGCMS_FX_MSG_TYPE_ACMS_TO_GCMS_lock_result(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    
    FX_MSG_TYPE_ACMS_TO_GCMS_lock_result_t     *pLockResultData = &msg_body->data.lockResultData;

    JsonObjectGetValue(obj, FX_JSON_NUMBER, FX_JSONSTR, (void *)pLockResultData->number);
    JsonObjectGetValue(obj, FX_JSON_RESULT_CODE, FX_JSONINT, (void *)&pLockResultData->resultCode);

    return 0;
}

int GCMSPaserRecvExternalData(int msgType,char *msg_buf,unsigned long *seid,unsigned long *eid,fx_msg_body_t *msg_body)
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
        case FX_MSG_TYPE_CCMS_TO_GCMS_trans_group:
            ret = GetGCMS_FX_MSG_TYPE_CCMS_TO_GCMS_trans_group(obj, msg_body);
            break;
        case FX_MSG_TYPE_CCMS_TO_GCMS_trans_over:
            ret = GetGCMS_FX_MSG_TYPE_CCMS_TO_GCMS_trans_over(obj, msg_body);
            break;
        case FX_MSG_TYPE_ACMS_TO_GCMS_acc_state:
            ret = GetGCMS_FX_MSG_TYPE_ACMS_TO_GCMS_acc_state(obj, msg_body);
            break;
        case FX_MSG_TYPE_ACMS_TO_GCMS_lock_result:
            ret = GetGCMS_FX_MSG_TYPE_ACMS_TO_GCMS_lock_result(obj, msg_body);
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

int CreatGCMSJsonData(fx_msg_t *pMsgData, char *buff)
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
        case FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify:
        {
            FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify_t *pQueueNotifyData = &(pMsgData->data.msg_body.data.queueNotifyData);

            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_CCMS_trans_result:
        {        
            FX_MSG_TYPE_GCMS_TO_CCMS_trans_result_t *pTsResultData = &(pMsgData->data.msg_body.data.tsResultData);

            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
            JsonObjectAddValue(obj, FX_JSON_REASON_STR, FX_JSONSTR, (void *)pTsResultData->resultData);
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat:
        {
            FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat_t *pTsSeatData = &(pMsgData->data.msg_body.data.tsSeatData);

            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
            JsonObjectAddValue(obj, FX_JSON_NUMBER, FX_JSONSTR, (void *)pTsSeatData->number);
            JsonObjectAddValue(obj, FX_JSON_REFUSE_NUM, FX_JSONINT, (void *)&pTsSeatData->refuseNum);
            JsonObjectAddValue(obj, FX_JSON_REFUSE_TIME, FX_JSONINT, (void *)&pTsSeatData->refuseTime);
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_group_load:
        {
            FX_MSG_TYPE_GCMS_TO_ACMS_group_load_t *pGroupLoadData = &(pMsgData->data.msg_body.data.groupLoadData);

            JsonObjectAddValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pMsgData->msgKey);
            JsonObjectAddValue(obj, FX_JSON_GROUP_ID, FX_JSONSTR, (void *)pGroupLoadData->groupId);
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_lock_query:
        {
            FX_MSG_TYPE_GCMS_TO_ACMS_lock_query_t *pLockQueryData = &(pMsgData->data.msg_body.data.lockQueryData);

            JsonObjectAddValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pMsgData->msgKey);
            JsonObjectAddValue(obj, FX_JSON_GROUP_ID, FX_JSONSTR, (void *)pLockQueryData->groupId);
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pLockQueryData->sessionId);
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query:
        {
            FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query_t *pUnlockQueryData = &(pMsgData->data.msg_body.data.unlockQueryData);

            JsonObjectAddValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pMsgData->msgKey);
            JsonObjectAddValue(obj, FX_JSON_GROUP_ID, FX_JSONSTR, (void *)pUnlockQueryData->groupId);
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pUnlockQueryData->sessionId);
            break;
        }
        case FX_MSG_TYPE_GCMS_TO_ACMS_group_unload:
        {
            FX_MSG_TYPE_GCMS_TO_ACMS_group_unload_t *pGroupUnloadData = &(pMsgData->data.msg_body.data.groupUnloadData);

            JsonObjectAddValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pMsgData->msgKey);
            JsonObjectAddValue(obj, FX_JSON_GROUP_ID, FX_JSONSTR, (void *)pGroupUnloadData->groupId);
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

