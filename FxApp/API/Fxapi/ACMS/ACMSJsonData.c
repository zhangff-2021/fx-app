#include <string.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "BaseDefinition.h"
#include "ACMSCore.h"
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

int GetACMS_FX_MSG_TYPE_TO_ACMS_REGS_SUCCESS(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_regs_t     *pRegsData = &msg_body->data.regsData;
	char expires[MAX_BUF_LENGTH_64] = {0};	

    JsonObjectGetValue(obj, FX_JSON_CALL_ID, FX_JSONSTR, (void *)pRegsData->callid);
    JsonObjectGetValue(obj, FX_JSON_MSG_CONTACT, FX_JSONSTR, (void *)pRegsData->contact);
    JsonObjectGetValue(obj, FX_JSON_MSG_EXPIRES, FX_JSONSTR, (void *)expires);
    pRegsData->expires = atoi(expires);
    JsonObjectGetValue(obj, FX_JSON_MSG_USER_AGENT, FX_JSONSTR, (void *)pRegsData->userAgent);
    JsonObjectGetValue(obj, FX_JSON_MSG_REGS_ADDR, FX_JSONSTR, (void *)pRegsData->regsAddr);

    return 0;
}

int GetFX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS_t     *pPCMSToACMSRegsData = &msg_body->data.PCMSToACMSRegsData;
	char expires[MAX_BUF_LENGTH_64] = {0};	

    JsonObjectGetValue(obj, FX_JSON_CALL_ID, FX_JSONSTR, (void *)pPCMSToACMSRegsData->callid);
    JsonObjectGetValue(obj, FX_JSON_MSG_CONTACT, FX_JSONSTR, (void *)pPCMSToACMSRegsData->contact);
    JsonObjectGetValue(obj, FX_JSON_MSG_EXPIRES, FX_JSONINT, (void *)&(pPCMSToACMSRegsData->expires));
    JsonObjectGetValue(obj, FX_JSON_MSG_USER_AGENT, FX_JSONSTR, (void *)pPCMSToACMSRegsData->userAgent);
    JsonObjectGetValue(obj, FX_JSON_MSG_REGS_ADDR, FX_JSONSTR, (void *)pPCMSToACMSRegsData->regsAddr);

    return 0;
}


int GetACMS_FX_MSG_TYPE_TO_ACMS_LOGIN(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_login_seat_t *pLoginSeatData = &msg_body->data.loginSeatData;
    char tmp[16] = {0};
    int ret = 0;

    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pLoginSeatData->request_uuid);

    ret = JsonObjectGetValue(obj, FX_JSON_STATE, FX_JSONINT, (void *)&(pLoginSeatData->state));
    if(ret != 0)
    {
        pLoginSeatData->state = -1;
    }

    ret = JsonObjectGetValue(obj, FX_JSON_ANSWER_TYPE, FX_JSONINT, (void *)&(pLoginSeatData->answer_type));
    if(ret != 0)
    {
        pLoginSeatData->answer_type = -1;
    }

    ret = JsonObjectGetValue(obj, FX_JSON_DEVICE_NUMBER, FX_JSONSTR, (void *)pLoginSeatData->device_number);
    if(ret == 0)
    {
        pLoginSeatData->is_device_number = 1;
    }

    ret = JsonObjectGetValue(obj, FX_JSON_CALLOUT_GROUP, FX_JSONSTR, (void *)pLoginSeatData->callout_group);
    if(ret == 0)
    {
        pLoginSeatData->is_callout_group = 1;
    }

    ret = JsonObjectGetValue(obj, FX_JSON_CALLIN_GROUP, FX_JSONSTR, (void *)pLoginSeatData->callin_group);
    if(ret == 0)
    {
        pLoginSeatData->is_callin_group = 1;
    }

    return 0;
}

int GetACMS_FX_MSG_TYPE_TO_ACMS_CALLOUT(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_seat_callout_t *pSeatCalloutData = &msg_body->data.seatCalloutData;

    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pSeatCalloutData->request_uuid);
    
    JsonObjectGetValue(obj, FX_JSON_CALLOUT_NUMBER, FX_JSONSTR, (void *)pSeatCalloutData->callout_number);

    return 0;
}

int GetACMS_FX_MSG_TYPE_TO_ACMS_ROBOT_CALLOUT(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_robot_callout_t *pRobotCalloutData = &msg_body->data.robotCalloutData;

    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pRobotCalloutData->request_uuid);
    
    JsonObjectGetValue(obj, FX_JSON_CALLOUT_NUMBER, FX_JSONSTR, (void *)pRobotCalloutData->callout_number);

    return 0;
}


int GetACMS_FX_MSG_TYPE_TO_ACMS_ANSWER(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_seat_answer_t *pSeatAnswerData = &msg_body->data.seatAnswerData;

    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pSeatAnswerData->request_uuid);

    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pSeatAnswerData->session_id);

    return 0;
}

int GetACMS_FX_MSG_TYPE_TO_ACMS_HANGUP(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_seat_hangup_t *pSeatHangupData = &msg_body->data.seatHangupData;
    
    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pSeatHangupData->request_uuid);

    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pSeatHangupData->session_id);

    return 0;
}

int GetACMS_FX_MSG_TYPE_TO_ACMS_INVITE_CALL(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_invite_call_t     *pInviteCallData= &msg_body->data.inviteCallData;

    JsonObjectGetValue(obj, FX_JSON_CALL_ID, FX_JSONSTR, (void *)pInviteCallData->callid);
    JsonObjectGetValue(obj, FX_JSON_DESTINATION_NUMBER, FX_JSONSTR, (void *)pInviteCallData->destinationNumber);

    return 0;
}

int GetACMS_FX_MSG_TYPE_TO_ACMS_state_notify(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_state_notify_t     *pStateNotifyData= &msg_body->data.stateNotifyData;

    JsonObjectGetValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)&(pStateNotifyData->acc_index));
    JsonObjectGetValue(obj, FX_JSON_CALL_STATE, FX_JSONSTR, (void *)pStateNotifyData->callState);

    return 0;
}

int GetACMS_FX_MSG_TYPE_TO_ACMS_called_state_notify(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_called_state_notify_t     *pStateNotifyData= &msg_body->data.calledStateNotifyData;

    JsonObjectGetValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)&(pStateNotifyData->acc_index));
    JsonObjectGetValue(obj, FX_JSON_CALL_STATE, FX_JSONSTR, (void *)pStateNotifyData->callState);

    return 0;
}

int GetACMS_FX_MSG_TYPE_TO_ACMS_callin_account(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_callin_account_t *pCallinAccountData= &msg_body->data.callinAccountData;

    JsonObjectGetValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)&(pCallinAccountData->acc_index));
    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pCallinAccountData->session_id);
    JsonObjectGetValue(obj, FX_JSON_DESTINATION_NUMBER, FX_JSONSTR, (void *)pCallinAccountData->customer_number);

    return 0;
}

int GetACMS_FX_MSG_TYPE_TO_ACMS_callout_rsp(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_callout_rsp_t *pCalloutRspData= &msg_body->data.calloutRspData;

    JsonObjectGetValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)&(pCalloutRspData->acc_index));
    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pCalloutRspData->session_id);
    JsonObjectGetValue(obj, FX_JSON_RSP_CODE, FX_JSONINT, (void *)&(pCalloutRspData->rsp_code));

    return 0;
}

int GetACMS_FX_MSG_TYPE_TO_ACMS_callcontrol_rsp(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_callcontrol_rsp_t *pCallControlRspData= &msg_body->data.callControlRspData;

    JsonObjectGetValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)&(pCallControlRspData->acc_index));
    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pCallControlRspData->session_id);
    JsonObjectGetValue(obj, FX_JSON_RSP_CODE, FX_JSONINT, (void *)&(pCallControlRspData->rsp_code));

    return 0;
}

int GetACMS_FX_MSG_TYPE_TO_ACMS_callout_callin(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_ACMS_callout_callin_t *pCalloutCallinData= &msg_body->data.calloutCallinData;

    JsonObjectGetValue(obj, FX_JSON_CALLED, FX_JSONSTR, (void *)pCalloutCallinData->called);
    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pCalloutCallinData->session_id);

    return 0;
}

int GetACMS_FX_MSG_TYPE_GCMS_TO_ACMS_group_load(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_GCMS_TO_ACMS_group_load_t *pGroupLoadData = &msg_body->data.groupLoadData;

    JsonObjectGetValue(obj, FX_JSON_GROUP_ID, FX_JSONSTR, (void *)pGroupLoadData->groupId);

    return 0;
}

int GetACMS_FX_MSG_TYPE_GCMS_TO_ACMS_lock_query(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_GCMS_TO_ACMS_lock_query_t *pLockQueryData = &msg_body->data.lockQueryData;

    JsonObjectGetValue(obj, FX_JSON_GROUP_ID, FX_JSONSTR, (void *)pLockQueryData->groupId);
    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pLockQueryData->sessionId);

    return 0;
}

int GetACMS_FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query_t *pUnlockQueryData= &msg_body->data.unlockQueryData;

    JsonObjectGetValue(obj, FX_JSON_GROUP_ID, FX_JSONSTR, (void *)pUnlockQueryData->groupId);
    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pUnlockQueryData->sessionId);

    return 0;
}

int GetACMS_FX_MSG_TYPE_GCMS_TO_ACMS_group_unload(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_GCMS_TO_ACMS_group_unload_t *pGroupUnloadData = &msg_body->data.groupUnloadData;

    JsonObjectGetValue(obj, FX_JSON_GROUP_ID, FX_JSONSTR, (void *)pGroupUnloadData->groupId);

    return 0;
}

int GetACMS_FX_MSG_TYPE_API_TO_ACMS_staffControl(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_API_TO_ACMS_staffControl_t *pStaffControlData = &msg_body->data.staffControlData;
    int ret = 0;

    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pStaffControlData->request_uuid);

    ret = JsonObjectGetValue(obj, FX_JSON_STATE, FX_JSONINT, (void *)&(pStaffControlData->state));
    if(ret != 0)
    {
        pStaffControlData->state = -1;
    }

    ret = JsonObjectGetValue(obj, FX_JSON_SUB_STATE, FX_JSONINT64, (void *)&(pStaffControlData->subState));
    if(ret != 0)
    {
        pStaffControlData->subState = -1;
    }

    ret = JsonObjectGetValue(obj, FX_JSON_MODE, FX_JSONINT, (void *)&(pStaffControlData->mode));
    if(ret != 0)
    {
        pStaffControlData->mode = -1;
    }

    ret = JsonObjectGetValue(obj, FX_JSON_DEVICE_TYPE, FX_JSONINT, (void *)&(pStaffControlData->deviceType));
    if(ret != 0)
    {
        pStaffControlData->deviceType = -1;
    }

    JsonObjectGetValue(obj, FX_JSON_DEVICE_NUMBER, FX_JSONSTR, (void *)pStaffControlData->device_number);
    
    return 0;
}

int GetACMS_FX_MSG_TYPE_API_TO_ACMS_staffCallout(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_API_TO_ACMS_staffCallout_t *pStaffCalloutData = &msg_body->data.staffCalloutData;
    int ret = 0;

    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pStaffCalloutData->request_uuid);

    JsonObjectGetValue(obj, FX_JSON_CALLED, FX_JSONSTR, (void *)pStaffCalloutData->called);

    JsonObjectGetValue(obj, FX_JSON_USER_FIELD, FX_JSONSTR, (void *)pStaffCalloutData->userField);

    return 0;
}

int GetACMS_FX_MSG_TYPE_API_TO_ACMS_staffAnswer(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_API_TO_ACMS_staffControl_t *pStaffControlData = &msg_body->data.staffControlData;
    int ret = 0;

    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pStaffControlData->request_uuid);

    return 0;
}

int GetACMS_FX_MSG_TYPE_API_TO_ACMS_staffRefuse(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_API_TO_ACMS_staffControl_t *pStaffControlData = &msg_body->data.staffControlData;
    int ret = 0;

    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pStaffControlData->request_uuid);

    return 0;
}

int GetACMS_FX_MSG_TYPE_API_TO_ACMS_staffHangup(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_API_TO_ACMS_staffHangup_t *pStaffHangupData = &msg_body->data.staffHangupData;
    int ret = 0;

    JsonObjectGetValue(obj, FX_JSON_REQUEST_UUID, FX_JSONSTR, (void *)pStaffHangupData->request_uuid);

    return 0;
}

int ACMSPaserRecvExternalData(int msgType,char *msg_buf,unsigned long *seid,unsigned long *eid,fx_msg_body_t *msg_body)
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
        case FX_MSG_TYPE_TO_ACMS_REGS_SUCCESS:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_REGS_SUCCESS(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_ACMS_UNREGS_SUCCESS:
            break;
        case FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS:
            ret = GetFX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS(obj, msg_body);
            break;
        case FX_MSG_TYPE_PCMS_TO_ACMS_UNREGS_SUCCESS:
            break;
            
        case FX_MSG_TYPE_API_TO_ACMS_staffControl:
            ret = GetACMS_FX_MSG_TYPE_API_TO_ACMS_staffControl(obj, msg_body);
            break;
        case FX_MSG_TYPE_API_TO_ACMS_staffCallout:
            ret = GetACMS_FX_MSG_TYPE_API_TO_ACMS_staffCallout(obj, msg_body);
            break;
        case FX_MSG_TYPE_API_TO_ACMS_staffAnswer:
            break;
        case FX_MSG_TYPE_API_TO_ACMS_staffRefuse:
            break;
        case FX_MSG_TYPE_API_TO_ACMS_staffHangup:        
            ret = GetACMS_FX_MSG_TYPE_API_TO_ACMS_staffHangup(obj, msg_body);
            break;
        
        case FX_MSG_TYPE_TO_ACMS_LOGIN:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_LOGIN(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_ACMS_CALLOUT:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_CALLOUT(obj, msg_body);
            break;            
        case FX_MSG_TYPE_TO_ACMS_ANSWER:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_ANSWER(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_ACMS_HANGUP:            
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_HANGUP(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_ACMS_ROBOT_CALLOUT:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_ROBOT_CALLOUT(obj, msg_body);
            break; 
        case FX_MSG_TYPE_TO_ACMS_INVITE_CALL:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_INVITE_CALL(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_ACMS_state_notify:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_state_notify(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_ACMS_called_state_notify:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_called_state_notify(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_ACMS_callin_account:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_callin_account(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_ACMS_callout_rsp:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_callout_rsp(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_ACMS_call_control_rsp:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_callcontrol_rsp(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_ACMS_callout_callin:
            ret = GetACMS_FX_MSG_TYPE_TO_ACMS_callout_callin(obj, msg_body);
            break;
        case FX_MSG_TYPE_GCMS_TO_ACMS_group_load:
            ret = GetACMS_FX_MSG_TYPE_GCMS_TO_ACMS_group_load(obj, msg_body);
            break;
        case FX_MSG_TYPE_GCMS_TO_ACMS_lock_query:
            ret = GetACMS_FX_MSG_TYPE_GCMS_TO_ACMS_lock_query(obj, msg_body);
            break;
        case FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query:
            ret = GetACMS_FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query(obj, msg_body);
            break;
        case FX_MSG_TYPE_GCMS_TO_ACMS_group_unload:
            ret = GetACMS_FX_MSG_TYPE_GCMS_TO_ACMS_group_unload(obj, msg_body);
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

int CreatACMSJsonData(fx_msg_t *pMsgData, char *buff)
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
        case FX_MSG_TYPE_TO_CCMS_callout:
        {
            FX_MSG_TYPE_TO_CCMS_callout_t *pCalloutData = &(pMsgData->data.msg_body.data.calloutData);
            JsonObjectAddValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)(&(pMsgData->seid)));
            JsonObjectAddValue(obj, FX_JSON_EID, FX_JSONINT64, (void *)(&(pMsgData->eid)));
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
            
            JsonObjectAddValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pCalloutData->acc_number);
            JsonObjectAddValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)(&(pCalloutData->acc_index)));

            JsonObjectAddValue(obj, FX_JSON_CLIENT_ADDR, FX_JSONSTR, (void *)pCalloutData->client_addr);
            JsonObjectAddValue(obj, FX_JSON_REGS_ROUTE_URI, FX_JSONSTR, (void *)pCalloutData->regs_route_uri);

            if(pCalloutData->isRobotCallout)
            {
                JsonObjectAddValue(obj, FX_JSON_IS_ROBOT_CALLOUT, FX_JSONINT, (void *)(&(pCalloutData->isRobotCallout)));
            }

            JsonObjectAddValue(obj, FX_JSON_CALLOUT_NUMBER, FX_JSONSTR, (void *)pCalloutData->calloutNumber);
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_call_control:
        {
            FX_MSG_TYPE_TO_CCMS_call_control_t *pCcmsCallControlData = &(pMsgData->data.msg_body.data.ccmsCallControlData);
            JsonObjectAddValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)(&(pMsgData->seid)));
            JsonObjectAddValue(obj, FX_JSON_EID, FX_JSONINT64, (void *)(&(pMsgData->eid)));
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
            
            JsonObjectAddValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pCcmsCallControlData->acc_number);
            JsonObjectAddValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)(&(pCcmsCallControlData->acc_index)));

            JsonObjectAddValue(obj, FX_JSON_CALL_CONTROL, FX_JSONSTR, (void *)pCcmsCallControlData->call_control);
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_callin_account_rsp:
        {
            FX_MSG_TYPE_TO_CCMS_callin_account_rsp_t *pCallinAccountRspData = &(pMsgData->data.msg_body.data.callinAccountRspData);
            JsonObjectAddValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)(&(pMsgData->seid)));
            JsonObjectAddValue(obj, FX_JSON_EID, FX_JSONINT64, (void *)(&(pMsgData->eid)));
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);

            JsonObjectAddValue(obj, FX_JSON_ACC_NUMBER, FX_JSONSTR, (void *)pCallinAccountRspData->acc_number);
            JsonObjectAddValue(obj, FX_JSON_MSG_ACC_INDEX, FX_JSONINT, (void *)(&(pCallinAccountRspData->acc_index)));

            JsonObjectAddValue(obj, FX_JSON_RSP_CODE, FX_JSONINT, (void *)(&(pCallinAccountRspData->rsp_code)));

            if( !pCallinAccountRspData->rsp_code )
            {
                JsonObjectAddValue(obj, FX_JSON_CLIENT_ADDR, FX_JSONSTR, (void *)(pCallinAccountRspData->client_addr));
                JsonObjectAddValue(obj, FX_JSON_REGS_ROUTE_URI, FX_JSONSTR, (void *)(pCallinAccountRspData->regs_route_uri));
            }            
            break;
        }
        case FX_MSG_TYPE_TO_CIMS_callout_callin_rsp:
        {
            FX_MSG_TYPE_TO_CIMS_callout_callin_rsp_t *pCalloutCallinRspData = &(pMsgData->data.msg_body.data.calloutCallinRspData);
            JsonObjectAddValue(obj, FX_JSON_RSP_CODE, FX_JSONINT, (void *)(&(pCalloutCallinRspData->rsp_code)));
            JsonObjectAddValue(obj, FX_JSON_NEW_SESSION_ID, FX_JSONSTR, (void *)pCalloutCallinRspData->new_session_id);
            JsonObjectAddValue(obj, FX_JSON_NEW_CCMS_ADDR, FX_JSONSTR, (void *)pCalloutCallinRspData->new_ccms_addr);
            break;
        }
        case FX_MSG_TYPE_TO_RCMS_GMQ_RSP:
        {
            FX_MSG_TYPE_TO_RCMS_GMQ_RSP_t *pGmqRspData = &(pMsgData->data.msg_body.data.gmqRspData);       
            JsonObjectAddValue(obj, FX_JSON_MSG_CALL_CONF, FX_JSONSTR, (void *)pMsgData->msgKey);
            JsonObjectAddValue(obj, FX_JSON_CHANNEL_ID, FX_JSONSTR, (void *)pGmqRspData->msgChannelId);
            break;
        }
        case FX_MSG_TYPE_ACMS_TO_GCMS_acc_state:
        {
            FX_MSG_TYPE_ACMS_TO_GCMS_acc_state_t *pAccStateData = &(pMsgData->data.msg_body.data.accStateData);
            JsonObjectAddValue(obj, FX_JSON_NUMBER,     FX_JSONSTR, (void *)pAccStateData->number);
            JsonObjectAddValue(obj, FX_JSON_STATE,      FX_JSONINT, (void *)(&(pAccStateData->state)));
            JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pAccStateData->sessionId);
            break;
        }
        case FX_MSG_TYPE_ACMS_TO_GCMS_lock_result:
        {
            FX_MSG_TYPE_ACMS_TO_GCMS_lock_result_t *pLockResultData = &(pMsgData->data.msg_body.data.lockResultData);
            JsonObjectAddValue(obj, FX_JSON_NUMBER,     FX_JSONSTR, (void *)pLockResultData->number);
            JsonObjectAddValue(obj, FX_JSON_RESULT_CODE,    FX_JSONINT, (void *)(&(pLockResultData->resultCode)));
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

int ACMSJsonResponseWithoutBody(int rsp_code, char *description, char **data)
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

int ACMSJsonResponseWithSessionId(int rsp_code, char *session_id, char **data)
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

