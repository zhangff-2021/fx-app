#include <string.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "BaseDefinition.h"
#include "RAMSCore.h"
#include "BaseJsonDefinition.h"
#include "uuid.h"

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

int RAMSPaserRecvAPIData(char *msg_buf, fx_msg_t *msg)
{
    if(NULL == msg_buf || NULL == msg)
    {
        return -1;
    }
    struct json_object *obj = NULL, *objvalue = NULL;
    obj = json_tokener_parse(msg_buf);
    char *value = NULL;
    int ret = 0;
    char buf[16] = {0};
    
    if (NULL == obj)
    {
        return -1;
    }
    
    JsonObjectGetValue(obj, FX_JSON_ACTION, FX_JSONSTR, (void *)msg->msgName);
    if( 0 == JsonObjectGetValue(obj, FX_JSON_SEID, FX_JSONSTR, (void *)buf))
    {
        msg->seid = atol(buf);    
    }
    if( 0 == JsonObjectGetValue(obj, FX_JSON_EID, FX_JSONSTR, (void *)buf))
    {
        msg->eid = atol(buf);
    }

    if(0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_ACMS_staffControl].msg_name))
    {
        FX_MSG_TYPE_API_TO_ACMS_staffControl_t *pStaffControlData = &(msg->data.msg_body.data.staffControlData);   
        
        msg->msgType = FX_MSG_TYPE_API_TO_ACMS_staffControl;

        JsonObjectGetValue(obj, FX_JSON_WORK_NUMBER, FX_JSONSTR, (void *)pStaffControlData->workNumber); // 9999 get number by workNumber
        snprintf(msg->msgKey, sizeof(msg->msgKey), "%lu_%s", msg->eid, pStaffControlData->workNumber);
        
        if( 0 == JsonObjectGetValue(obj, FX_JSON_STATE, FX_JSONSTR, (void *)buf))
        {
            pStaffControlData->state = atoi(buf);
        }
        else
        {
            pStaffControlData->state = -1;
        }
        if(0 == JsonObjectGetValue(obj, FX_JSON_MODE, FX_JSONSTR, (void *)buf))
        {
            pStaffControlData->mode = atoi(buf);
        }
        else
        {
            pStaffControlData->mode = -1;
        }
        if(0 == JsonObjectGetValue(obj, FX_JSON_DEVICE_TYPE, FX_JSONSTR, (void *)buf))
        {
            pStaffControlData->deviceType = atoi(buf);
        }
        else
        {
            pStaffControlData->deviceType = -1;
        }
        JsonObjectGetValue(obj, FX_JSON_DEVICE_NUMBER, FX_JSONSTR, (void *)pStaffControlData->device_number);
    }
    else if(0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_ACMS_staffCallout].msg_name))
    {
        FX_MSG_TYPE_API_TO_ACMS_staffCallout_t *pStaffCalloutData = &(msg->data.msg_body.data.staffCalloutData);   
        
        msg->msgType = FX_MSG_TYPE_API_TO_ACMS_staffCallout;
        
        JsonObjectGetValue(obj, FX_JSON_WORK_NUMBER, FX_JSONSTR, (void *)pStaffCalloutData->workNumber); // 9999 get number by workNumber
        snprintf(msg->msgKey, sizeof(msg->msgKey), "%lu_%s", msg->eid, pStaffCalloutData->workNumber);

        JsonObjectGetValue(obj, FX_JSON_CALLED,     FX_JSONSTR, (void *)pStaffCalloutData->called);
        JsonObjectGetValue(obj, FX_JSON_USER_FIELD, FX_JSONSTR, (void *)pStaffCalloutData->userField);
    }
    else if(0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_ACMS_staffAnswer].msg_name))
    {
        FX_MSG_TYPE_API_TO_ACMS_staffAnswer_t *pStaffAnswerData = &(msg->data.msg_body.data.staffAnswerData);   
        
        msg->msgType = FX_MSG_TYPE_API_TO_ACMS_staffAnswer;
        
        JsonObjectGetValue(obj, FX_JSON_WORK_NUMBER, FX_JSONSTR, (void *)pStaffAnswerData->workNumber); // 9999 get number by workNumber
        snprintf(msg->msgKey, sizeof(msg->msgKey), "%lu_%s", msg->eid, pStaffAnswerData->workNumber);
    }
    else if(0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_ACMS_staffRefuse].msg_name))
    {
        FX_MSG_TYPE_API_TO_ACMS_staffRefuse_t *pStaffRefuseData = &(msg->data.msg_body.data.staffRefuseData);   
        
        msg->msgType = FX_MSG_TYPE_API_TO_ACMS_staffRefuse;
        
        JsonObjectGetValue(obj, FX_JSON_WORK_NUMBER, FX_JSONSTR, (void *)pStaffRefuseData->workNumber); // 9999 get number by workNumber
        snprintf(msg->msgKey, sizeof(msg->msgKey), "%lu_%s", msg->eid, pStaffRefuseData->workNumber);
    }
    else if(0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_ACMS_staffHangup].msg_name))
    {
        FX_MSG_TYPE_API_TO_ACMS_staffHangup_t *pStaffHangupData = &(msg->data.msg_body.data.staffHangupData);   
        
        msg->msgType = FX_MSG_TYPE_API_TO_ACMS_staffHangup;
        
        JsonObjectGetValue(obj, FX_JSON_WORK_NUMBER, FX_JSONSTR, (void *)pStaffHangupData->workNumber); // 9999 get number by workNumber
        snprintf(msg->msgKey, sizeof(msg->msgKey), "%lu_%s", msg->eid, pStaffHangupData->workNumber);
    }
    else if(0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_APIM_getRecordUrl].msg_name))
    {

    }
    else if(0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_APIM_createStaff].msg_name))
    {

    }
    else if(0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_APIM_deleteStaff].msg_name))
    {

    }
    else if(0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_APIM_createSipPhone].msg_name))
    {

    }
    else if(0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_APIM_deleteSipPhone].msg_name))
    {

    }    
    else if( 0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_TO_ACMS_LOGIN].msg_name))
    {
        FX_MSG_TYPE_TO_ACMS_login_seat_t *pLoginSeatData = &(msg->data.msg_body.data.loginSeatData);   

        msg->msgType = FX_MSG_TYPE_TO_ACMS_LOGIN;
        JsonObjectGetValue(obj, FX_JSON_NUMBER, FX_JSONSTR, (void *)buf);
        snprintf(msg->msgKey, sizeof(msg->msgKey), "%lu_%s", msg->eid, buf);
        
        if( 0 == JsonObjectGetValue(obj, FX_JSON_STATE, FX_JSONSTR, (void *)buf))
        {
            pLoginSeatData->state = atol(buf);
        }
        else
        {
            pLoginSeatData->state = -1;
        }
        if(0 == JsonObjectGetValue(obj, FX_JSON_ANSWER_TYPE, FX_JSONSTR, (void *)buf))
        {
            pLoginSeatData->answer_type = atol(buf);
        }
        else
        {
            pLoginSeatData->answer_type = -1;
        }
        JsonObjectGetValue(obj, FX_JSON_DEVICE_NUMBER, FX_JSONSTR, (void *)pLoginSeatData->device_number);
        JsonObjectGetValue(obj, FX_JSON_CALLOUT_GROUP, FX_JSONSTR, (void *)pLoginSeatData->callout_group);
        JsonObjectGetValue(obj, FX_JSON_CALLIN_GROUP, FX_JSONSTR, (void *)pLoginSeatData->callin_group);
    }
    else if( 0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_TO_ACMS_CALLOUT].msg_name))
    {
        FX_MSG_TYPE_TO_ACMS_seat_callout_t *pSeatCalloutData = &(msg->data.msg_body.data.seatCalloutData);

        msg->msgType = FX_MSG_TYPE_TO_ACMS_CALLOUT;
        JsonObjectGetValue(obj, FX_JSON_NUMBER, FX_JSONSTR, (void *)buf);
        snprintf(msg->msgKey, sizeof(msg->msgKey), "%lu_%s", msg->eid, buf);

        if( 0 != JsonObjectGetValue(obj, FX_JSON_CALLOUT_NUMBER, FX_JSONSTR, (void *)pSeatCalloutData->callout_number))
        {
            ret = -1;
            goto on_return;
        }
    }
    else if( 0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_TO_ACMS_ANSWER].msg_name))
    {
        FX_MSG_TYPE_TO_ACMS_seat_answer_t *pSeatAnswerData = &(msg->data.msg_body.data.seatAnswerData);

        msg->msgType = FX_MSG_TYPE_TO_ACMS_ANSWER;
        JsonObjectGetValue(obj, FX_JSON_NUMBER, FX_JSONSTR, (void *)buf);
        snprintf(msg->msgKey, sizeof(msg->msgKey), "%lu_%s", msg->eid, buf);

        JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pSeatAnswerData->session_id);
    }
    else if( 0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_TO_ACMS_HANGUP].msg_name))
    {
        FX_MSG_TYPE_TO_ACMS_seat_hangup_t *pSeatHangupData = &(msg->data.msg_body.data.seatHangupData);

        msg->msgType = FX_MSG_TYPE_TO_ACMS_HANGUP;
        JsonObjectGetValue(obj, FX_JSON_NUMBER, FX_JSONSTR, (void *)buf);
        snprintf(msg->msgKey, sizeof(msg->msgKey), "%lu_%s", msg->eid, buf);

        JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pSeatHangupData->session_id);
    }
    else if( 0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_TO_ACMS_ROBOT_CALLOUT].msg_name))
    {
        FX_MSG_TYPE_TO_ACMS_robot_callout_t *pRobotCalloutData = &(msg->data.msg_body.data.robotCalloutData);

        msg->msgType = FX_MSG_TYPE_TO_ACMS_ROBOT_CALLOUT;
        JsonObjectGetValue(obj, FX_JSON_NUMBER, FX_JSONSTR, (void *)buf);
        snprintf(msg->msgKey, sizeof(msg->msgKey), "%lu_%s", msg->eid, buf);

        if( 0 != JsonObjectGetValue(obj, FX_JSON_CALLOUT_NUMBER, FX_JSONSTR, (void *)pRobotCalloutData->callout_number))
        {
            ret = -1;
            goto on_return;
        }
    }
    else if( 0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus].msg_name))
    {
        msg->msgType = FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus;
        snprintf(msg->msgKey, sizeof(msg->msgKey), "ec_%lu", msg->seid);

        FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus_t *pUpdSuperEnterpriseStatus = &(msg->data.msg_body.data.updSuperEnterpriseStatusData);

        if(0 == JsonObjectGetValue(obj, FX_JSON_STATUS, FX_JSONSTR, (void *)buf))
        {
            pUpdSuperEnterpriseStatus->status = atoi(buf);
        }
        else
        {
            ret = -1;
            goto on_return;
        }
    }
    else if( 0 == strcmp(msg->msgName, g_msg_data[FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus].msg_name))
    {
        msg->msgType = FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus;
        snprintf(msg->msgKey, sizeof(msg->msgKey), "ec_%lu", msg->seid);
        
        FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus_t *pUpdEnterpriseStatus = &(msg->data.msg_body.data.updEnterpriseStatusData);
        
        if(0 == JsonObjectGetValue(obj, FX_JSON_STATUS, FX_JSONSTR, (void *)buf))
        {
            pUpdEnterpriseStatus->status = atoi(buf);
        }
        else
        {
            ret = -1;
            goto on_return;
        }
    }

on_return:
    json_object_put(obj);
    return ret;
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

int RAMSJsonResponseWithoutBody(int rsp_code, char *description, char **data)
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

int CreatRAMSJsonData(fx_msg_t *pMsgData, char *buff, char *uuid_str)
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
    if(pMsgData->msgType == FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus ||
       pMsgData->msgType == FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus)
    {
        JsonObjectAddValue(obj, FX_JSON_EC_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
    }
    else
    {
        JsonObjectAddValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pMsgData->msgKey);
    }
    
    JsonObjectAddValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)&(pMsgData->seid));
    JsonObjectAddValue(obj, FX_JSON_EID,  FX_JSONINT64, (void *)&(pMsgData->eid));

    switch (pMsgData->msgType)
    {
        case FX_MSG_TYPE_API_TO_ACMS_staffControl:
        {
            FX_MSG_TYPE_API_TO_ACMS_staffControl_t *pStaffControlData = &(pMsgData->data.msg_body.data.staffControlData);             
            JsonObjectAddValue(obj, FX_JSON_WORK_NUMBER, FX_JSONSTR, (void *)(pStaffControlData->workNumber));
            if(pStaffControlData->state != -1)
            {
                JsonObjectAddValue(obj, FX_JSON_STATE, FX_JSONINT, (void *)(&(pStaffControlData->state)));
            }
            if(pStaffControlData->mode != -1)
            {
                JsonObjectAddValue(obj, FX_JSON_MODE, FX_JSONINT, (void *)(&(pStaffControlData->mode)));
            }
            if(pStaffControlData->deviceType != -1)
            {
                JsonObjectAddValue(obj, FX_JSON_DEVICE_TYPE, FX_JSONINT, (void *)(&(pStaffControlData->deviceType)));
                JsonObjectAddValue(obj, FX_JSON_DEVICE_NUMBER, FX_JSONSTR, (void *)pStaffControlData->device_number);
            }
            break;
        }
        case FX_MSG_TYPE_API_TO_ACMS_staffCallout:
        {
            FX_MSG_TYPE_API_TO_ACMS_staffCallout_t *pStaffCalloutData = &(pMsgData->data.msg_body.data.staffCalloutData);
            JsonObjectAddValue(obj, FX_JSON_WORK_NUMBER, FX_JSONSTR, (void *)(pStaffCalloutData->workNumber));
            JsonObjectAddValue(obj, FX_JSON_CALLED,      FX_JSONSTR, (void *)(pStaffCalloutData->called));
            JsonObjectAddValue(obj, FX_JSON_USER_FIELD,  FX_JSONSTR, (void *)(pStaffCalloutData->userField));
            break;
        }
        case FX_MSG_TYPE_API_TO_ACMS_staffAnswer:
        {
            FX_MSG_TYPE_API_TO_ACMS_staffAnswer_t *pStaffAnswerData = &(pMsgData->data.msg_body.data.staffAnswerData);     
            JsonObjectAddValue(obj, FX_JSON_WORK_NUMBER, FX_JSONSTR, (void *)(pStaffAnswerData->workNumber));
            break;
        }
        case FX_MSG_TYPE_API_TO_ACMS_staffRefuse:
        {
            FX_MSG_TYPE_API_TO_ACMS_staffRefuse_t *pStaffRefuseData = &(pMsgData->data.msg_body.data.staffRefuseData);       
            JsonObjectAddValue(obj, FX_JSON_WORK_NUMBER, FX_JSONSTR, (void *)(pStaffRefuseData->workNumber));
            break;
        }
        case FX_MSG_TYPE_API_TO_ACMS_staffHangup:
        {
            FX_MSG_TYPE_API_TO_ACMS_staffHangup_t *pStaffHangupData = &(pMsgData->data.msg_body.data.staffHangupData); 
            JsonObjectAddValue(obj, FX_JSON_WORK_NUMBER, FX_JSONSTR, (void *)(pStaffHangupData->workNumber));
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_LOGIN:
        {
            FX_MSG_TYPE_TO_ACMS_login_seat_t *pLoginSeatData = &(pMsgData->data.msg_body.data.loginSeatData); 
            if(pLoginSeatData->state != -1)
            {
                JsonObjectAddValue(obj, FX_JSON_STATE, FX_JSONINT, (void *)(&(pLoginSeatData->state)));
            }
            if(pLoginSeatData->answer_type != -1)
            {
                JsonObjectAddValue(obj, FX_JSON_ANSWER_TYPE, FX_JSONINT, (void *)(&(pLoginSeatData->answer_type)));
            }
            if( '\0' != pLoginSeatData->device_number[0])
                JsonObjectAddValue(obj, FX_JSON_DEVICE_NUMBER, FX_JSONSTR, (void *)pLoginSeatData->device_number);
            JsonObjectAddValue(obj, FX_JSON_CALLOUT_GROUP, FX_JSONSTR, (void *)(pLoginSeatData->callout_group));
            JsonObjectAddValue(obj, FX_JSON_CALLIN_GROUP, FX_JSONSTR, (void *)pLoginSeatData->callin_group);
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_CALLOUT:
        {        
            FX_MSG_TYPE_TO_ACMS_seat_callout_t *pSeatCalloutData = &(pMsgData->data.msg_body.data.seatCalloutData); 
            JsonObjectAddValue(obj, FX_JSON_CALLOUT_NUMBER, FX_JSONSTR, (void *)(pSeatCalloutData->callout_number));
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_ANSWER:
        {
            FX_MSG_TYPE_TO_ACMS_seat_answer_t *pSeatAnswerData = &(pMsgData->data.msg_body.data.seatAnswerData); 
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)(pSeatAnswerData->session_id));
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_HANGUP:
        {            
            FX_MSG_TYPE_TO_ACMS_seat_hangup_t *pSeatHangupData = &(pMsgData->data.msg_body.data.seatHangupData); 
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)(pSeatHangupData->session_id));
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_ROBOT_CALLOUT:
        {        
            FX_MSG_TYPE_TO_ACMS_robot_callout_t *pRobotCalloutData = &(pMsgData->data.msg_body.data.robotCalloutData); 
            JsonObjectAddValue(obj, FX_JSON_CALLOUT_NUMBER, FX_JSONSTR, (void *)(pRobotCalloutData->callout_number));
            break;
        }
        case FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus:
        {
            FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus_t *pUpdSuperEnterpriseStatusData = &(pMsgData->data.msg_body.data.updSuperEnterpriseStatusData); 
            JsonObjectAddValue(obj, FX_JSON_STATUS, FX_JSONINT, (void *)(&(pUpdSuperEnterpriseStatusData->status)));
            break;
        }
        case FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus:
        {
            FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus_t *pUpdEnterpriseStatusData = &(pMsgData->data.msg_body.data.updEnterpriseStatusData); 
            JsonObjectAddValue(obj, FX_JSON_STATUS, FX_JSONINT, (void *)(&(pUpdEnterpriseStatusData->status)));
            break;
        }
    }

    // api request id // get uuid
    {
        uuid_t   uuid;
        uuid_generate(uuid);
        uuid_unparse(uuid, uuid_str);
        JsonObjectAddValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)uuid_str);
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

