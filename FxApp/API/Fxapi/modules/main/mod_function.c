/*
 *  mod_function.c
 */
#include "mod_function.h"
#include "Fxapi_respCode.h"
#include "fxRedisCommon.h"
#include "BaseDefinition.h"
#include "mod_base_api.h"
#include "DbAccessBaseAccountEncapsulation.h"

/*
*  通用接口发送接口， ACMS
*/
static unsigned long HandleCommonSendACMS(
int mes_type, HTTP_API_REQUEST *pHttp, 
char *accNumber, char *sessionId)
{
    char *data = NULL;
    http_api_request_body *body = GenResponseBodyCreate(MAX_BUF_LENGTH_16);

    
    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonSendACMS enter1 body=%p mes_type=%d %s.", body, mes_type, g_msg_data[mes_type].msg_name);
    
    GenResponseBodyAddKeyValuePair(body, FX_JSON_MSG_NAME, g_msg_data[mes_type].msg_name);
    
    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonSendACMS enter1-1");
    
    GenResponseBodyAddKeyValuePair(body, FX_JSON_ACC_NUMBER, accNumber);
    
    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonSendACMS enter1-2");
    
    if(sessionId)
    {
        GenResponseBodyAddKeyValuePair(body, FX_JSON_SESSION_ID, sessionId);
    }

    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonSendACMS enter2");

    switch(mes_type)
    {
        case FX_MSG_TYPE_TO_ACMS_LOGIN:
        {
            char *state = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_STATE);
            if( NULL != state)
            {
                GenResponseBodyAddKeyValuePair(body, FX_JSON_STATE, state);
            }    
        }
        case FX_MSG_TYPE_TO_ACMS_CALLOUT:
        {
            char *callout_number = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_CALLOUT_NUMBER);
            if( NULL != callout_number)
            {
                GenResponseBodyAddKeyValuePair(body, FX_JSON_CALLOUT_NUMBER, callout_number);
            }
        }
        case FX_MSG_TYPE_TO_ACMS_ANSWER:
        case FX_MSG_TYPE_TO_ACMS_HANGUP:
            break;
    }

    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonSendACMS enter3");
    
    GenApiDataWithResuestBody(body, &data, "", 0, 0);    
    GenResponseBodyDestory(body);
    return ModSendToRAMS(mes_type, data, strlen(data));
}


/*
*  通用接口获取企业表的eid
*/
static unsigned long HandleCommonEidGet(http_api_request_body *body)
{
    char *enterprise_name = NULL;
    unsigned long eid = 0;

    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonEidGet enter1 %p %ld", body, body->count);

    enterprise_name = GetValueByKeyFromBody(body, HTTP_API_BODY_ENTERPRISE_NAME);
    if( NULL == enterprise_name)
    {
        FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonEidGet enter1-1");
        goto on_return;
    }

    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonEidGet enter2 %s", enterprise_name);

    ApiDbAccessEnterpriseRead(enterprise_name, &eid);

    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonEidGet enter3");

on_return:
    return eid;
}

/*
*  通用接口获取坐席的分机号
*/
static int HandleCommonNumberGet(http_api_request_body *body, unsigned long eid, char *out_number)
{
    char *number = NULL, *work_number = NULL;

    number = GetValueByKeyFromBody(body, HTTP_API_BODY_NUMBER);
    if( NULL != number)
    {
        strcpy(out_number, number);
        return 0;
    }

    work_number = GetValueByKeyFromBody(body, HTTP_API_BODY_WORK_NUMBER);
    if( NULL == work_number)
    {
        return -1;
    }

    return 0;
}

static int HandleCommonOperation(int db_index, void *data, char **rsp_content)
{
    char *body = NULL;
    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    char *rsp_buf = NULL, *rsp_log = NULL;
    int ret =-1, rsp_len = 0;

    GenApiDataWithResuestBody(pHttp->body, &body, pHttp->path->operationInfo->operationName, 0, 0);

    ret = ApiChannelConnectToServer(ApiGetIndexQuick(), body, strlen(body), &rsp_buf, &rsp_len, &rsp_log);
    if(ret == 0)
    {
            FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonOperation enter 0:%c1:%c2:%c3:%c", 
            rsp_buf[rsp_len],rsp_buf[rsp_len-1],rsp_buf[rsp_len-2],rsp_buf[rsp_len-3]);
            if( rsp_buf[rsp_len] != '}')
            {
                rsp_buf[rsp_len] = '\0';
            }
        *rsp_content = rsp_buf;
        FREE_IF_NOT_NULL(body);
        return 0;
    }    
    FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "HandleCommonOperation ret[%d], error[%s].", ret,rsp_log);
    FREE_IF_NOT_NULL(body);
    return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_FAIL, rsp_content);
}

static int HandleOperationNameAdmin(int db_index, void *data, char **rsp_content, char *operationName)
{
    char *body = NULL;
    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    GenResponseWithoutBody(pHttp->header->content_type, 200, rsp_content);

    GenApiDataWithResuestBody(pHttp->body, &body, operationName, 0, 0);

    return ModSendToRAMS(0, body, strlen(body));
}


static int HandleOperationNameGetAppToken(int db_index, void *data, char **rsp_content, char *operationName)
{
    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    GenResponseWithoutBody(pHttp->header->content_type, 200, rsp_content);
    return 0;
}

static int GetEnterpriseKeyRandomString(char *random_string, int len)
{
    struct timeval tv;

    gettimeofday(&tv,NULL);

    FX_random_string(&tv, random_string, len);

    return 0;
}

static int HandleOperationNameEnterpriseControl(int db_index, void *data, char **rsp_content, char *operationName)
{
    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    char *action = NULL;

    action = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_ACTION);
    if( NULL == action )
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_NO_ACTION, rsp_content);
    }

    if( 0 == strcmp(action, HTTP_API_ACTION_UPD_SUPER_ENTERPRISE_STATUS))
    {
        return HandleCommonOperation(db_index, data, rsp_content);
    }
    else if( 0 == strcmp(action, HTTP_API_ACTION_ADD_ENTERPRISE))
    {
        char *name = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_NAME);
        char key[17] = {0};

        GetEnterpriseKeyRandomString(key,16);  
        if( 0 == ApiDbAccessEnterpriseInsert(name, key))
        {
            http_api_request_body *body = GenResponseBodyCreate(1);
            GenResponseBodyAddKeyValuePair(body, HTTP_API_RESPONSE_ENTERPRISE_KEY, key);
            return GenResponseWithBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_ERROR, body, rsp_content);
        }
        else
        {
            return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_ADD_ENTERPRISE_FAIL, rsp_content);
        }
    }
    else if( 0 == strcmp(action, HTTP_API_ACTION_DEL_ENTERPRISE))
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_ERROR, rsp_content);
    }
    else if( 0 == strcmp(action, HTTP_API_ACTION_UPD_ENTERPRISE_STATUS))
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_ERROR, rsp_content);
    }
    else
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_ACTION_FAIL, rsp_content);
    }
}


static mod_operation_info mod_application_operations[] =
{
    { "Admin",       api_operation_application_Admin,       &HandleOperationNameAdmin},
    { "GetAppToken", api_operation_application_GetAppToken, &HandleOperationNameGetAppToken},

    /*
     * 1. 增加企业； 2. 删除企业； 3. 启停企业；
    */
    { "EnterpriseControl", api_operation_application_EnterpriseControl, &HandleOperationNameEnterpriseControl},
    
};

static int GetApplicationOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_application_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_application_operations[i].operationName))
        {
            *operation_info = &mod_application_operations[i];
            return 0;
        }
    }

    return -1;    
}

static int HandleClientOperationNameGetInfo(int db_index, void *data, char **rsp_content)
{
    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    GenApiDataWithClientGetInfoBody(0, rsp_content);
    return 0;
}

static mod_operation_info mod_client_operations[] =
{
    { "GetInfo", api_operation_client_GetInfo, &HandleClientOperationNameGetInfo},    
};

static int GetClientOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_client_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_client_operations[i].operationName))
        {
            *operation_info = &mod_client_operations[i];
            return 0;
        }
    }

    return -1;    
}


static mod_operation_info mod_enterprise_operations[] =
{
    { "UpdWorkTime", api_operation_enterprise_UpdWorkTime, NULL},
};

static mod_operation_info *GetEnterpriseOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_enterprise_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_enterprise_operations[i].operationName))
        {
            *operation_info = &mod_enterprise_operations[i];
            return 0;
        }
    }

    return -1;    
}

static mod_operation_info mod_gateway_operations[] =
{
    { "AddGateway", api_operation_enterprise_UpdWorkTime, NULL},
    { "DelGateway", api_operation_enterprise_UpdWorkTime, NULL},
    { "UpdGateway", api_operation_enterprise_UpdWorkTime, NULL},

};

static mod_operation_info *GetGatewayOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_gateway_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_gateway_operations[i].operationName))
        {
            *operation_info = &mod_gateway_operations[i];
            return 0;
        }
    }

    return -1;    
}

static mod_operation_info mod_account_operations[] =
{
    { "AddAccount",      api_operation_account_AddAccount,      NULL},
    { "DelAccount",      api_operation_account_DelAccount,      NULL},
    { "UpdAccount",      api_operation_account_UpdAccount,      NULL},
    { "UpdAccountState", api_operation_account_UpdAccountState, NULL},
};

static mod_operation_info *GetAccountOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_account_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_account_operations[i].operationName))
        {
            *operation_info = &mod_account_operations[i];
            return 0;
        }
    }

    return -1;    
}

#if 0
static int HandleSeatOperationNameLoginSeat(int db_index, void *data, char **rsp_content)
{
    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleSeatOperationNameLoginSeat enter1");

    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    unsigned long eid = HandleCommonEidGet(pHttp->body);
    char number[MAX_BUF_LENGTH] = {0};
    RedisSeatData seatData;
    int ret =-1;

    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleSeatOperationNameLoginSeat enter2");

    if(eid <= 0)
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_ENTERPRISE_NAME_FAIL, rsp_content);
    }

    if( 0 != HandleCommonNumberGet(pHttp->body, eid, number))
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_NUMBER_OR_WORK_NUMBER_FAIL, rsp_content);
    }

    memset(&seatData, 0x0, sizeof(RedisSeatData));
    snprintf(seatData.accNumber, sizeof(seatData.accNumber), "%lu_%s", eid, number);
    ret =fxRedisSeatDataGet(&seatData);


    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "%s %d %s %d %lu, ret=%d.",
     seatData.accNumber,seatData.exist, seatData.regs_contact, 
     seatData.regs_expires, seatData.regs_time, ret );

    if( 0 == seatData.exist ||
        '\0' == seatData.regs_contact[0] ||
        (seatData.regs_expires + seatData.regs_time) < time(NULL))
    {
        // 不存在 redis
        char *state_string = NULL;
        int state = 0;

        FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleSeatOperationNameLoginSeat enter3");

        state_string = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_STATE);
        if( NULL == state_string )
        {
            // 9999 直接更新数据库
            
            return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_ERROR, rsp_content);
        }

        state = atoi(state_string);
        if( 0 == state )
        {
            return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_ERROR, rsp_content);
        }
        else
        {
            if( 0/*ACMS_ANSWERTYPE_VOIP*/ == seatData.answer_type )
            {
                return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_SEAT_REGS_FAIL, rsp_content);
            }
            else
            {
                GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_ERROR, rsp_content);

                // 通知给ACMS
                goto on_return;
            }
        }
    }

    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleSeatOperationNameLoginSeat enter4");

    // voip 注册存在    
    GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_ERROR, rsp_content);

    FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleSeatOperationNameLoginSeat enter5");

    // 通知给ACMS
on_return:
    return HandleCommonSendACMS(FX_MSG_TYPE_TO_ACMS_LOGIN, pHttp, seatData.accNumber, NULL);
}
#endif

static int HandleSeatOperationNameGetSeatDetail(int db_index, void *data, char **rsp_content, char *operationName)
{
    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    char *enterprise_number = NULL;
    char *work_number = NULL;
    unsigned long eid = 0, seid = 0;
    char enterprise_name[MAX_BUF_LENGTH_64] = {0};
    int status = 0;
    char number[MAX_BUF_LENGTH_64] = {0};
    char diaplayname[MAX_BUF_LENGTH_64] = {0};
    char mobile[MAX_BUF_LENGTH_64] = {0};
    int answer_type = 0, disabled = 0;

    enterprise_number = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_ENTERPRISE_NUMBER);
    if( NULL == enterprise_number )
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_FORMAT_ERR, rsp_content);
    }

    work_number = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_WORK_NUMBER);
    if( NULL == work_number )
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_FORMAT_ERR, rsp_content);
    }

    if(0 != ApiDbAccessEnterpriseReadByNumber(enterprise_number, &eid, &seid, enterprise_name, sizeof(enterprise_name), 
    &status))
    {
        // 企业号不存在
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_ENTERPRISE_NO_EXIST, rsp_content);
    }

    if( 1 != status)
    {
        // 企业停用    
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_ENTERPRISE_STATUS_STOP, rsp_content);
    }
    
    if(0 != ApiDbAccessAccountReadByWorkNumber(eid, work_number, number, sizeof(number), diaplayname, 
    sizeof(diaplayname),mobile,sizeof(mobile),&answer_type,&disabled))
    {
        // 坐席不存在
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_WORK_NUMBER_NO_EXIST, rsp_content);
    }

    if( 0 != disabled )    
    {
        // 坐席禁用
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_SEAT_DISABLED, rsp_content);        
    }

    //9999 进行验证
    
    GenApiDataWithGetSeatDetailBody(0, seid, eid, enterprise_name, number, diaplayname, mobile, answer_type, rsp_content);
    return 0;
}


static mod_operation_info mod_seat_operations[] =
{
    { "LoginSeat",     api_operation_Seat,          &HandleCommonOperation},
    { "GetSeatDetail", api_operation_GetSeatDetail, &HandleSeatOperationNameGetSeatDetail},
};

static mod_operation_info *GetSeatOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_seat_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_seat_operations[i].operationName))
        {
            *operation_info = &mod_seat_operations[i];
            return 0;
        }
    }

    return -1;    
}

#if 0
static int HandleCallOperationNameCallControl(int db_index, void *data, char **rsp_content)
{
    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    unsigned long eid = HandleCommonEidGet(pHttp->body);
    char number[MAX_BUF_LENGTH] = {0};
    char *action = NULL;

    action = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_ACTION);
    if( NULL == action )
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_NO_ACTION, rsp_content);
    }

    if(eid <= 0)
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_ENTERPRISE_NAME_FAIL, rsp_content);
    }

    if( 0 != HandleCommonNumberGet(pHttp->body, eid, number))
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_NUMBER_OR_WORK_NUMBER_FAIL, rsp_content);
    }

    if( 0 == strcmp(action, HTTP_API_ACTION_CALLOUT))
    {
        RedisSeatData seatData;

        memset(&seatData, 0x0, sizeof(RedisSeatData));
        snprintf(seatData.accNumber, sizeof(seatData.accNumber), "%lu_%s", eid, number);
        fxRedisSeatDataGet(&seatData);

        if(seatData.state != ACC_STATE_Free)
        {
            return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_NUMBER_OR_WORK_NUMBER_FAIL, rsp_content);    
        }
        else
        {
            char session_id[64] = {0};   
            http_api_request_body *body = GenResponseBodyCreate(1);
            
            FX_create_session_id(CCMS_SESSION_SCENCE_CALLOUT, eid, session_id, sizeof(session_id));

            GenResponseBodyAddKeyValuePair(body, HTTP_API_RESPONSE_SESSION_ID, session_id);
            GenResponseWithBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_ERROR, body, rsp_content);

            // 通知给ACMS
            return HandleCommonSendACMS(FX_MSG_TYPE_TO_ACMS_CALLOUT, pHttp, seatData.accNumber, session_id);
        }
    }
    else if( 0 == strcmp(action, HTTP_API_ACTION_ANSWER))
    {
        RedisSeatData seatData;
        char *session_id = NULL;
        
        session_id = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_SESSION_ID);
        if( NULL == session_id )
        {
            return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_NO_SESSION_ID, rsp_content);
        }

        memset(&seatData, 0x0, sizeof(RedisSeatData));
        snprintf(seatData.accNumber, sizeof(seatData.accNumber), "%lu_%s", eid, number);
        fxRedisSeatDataGet(&seatData);

        if( seatData.state == ACC_STATE_CallinQuery && 
             0 == strcmp(seatData.session_id, session_id))
        {
            // 通知给ACMS
            HandleCommonSendACMS(FX_MSG_TYPE_TO_ACMS_ANSWER, pHttp, seatData.accNumber, session_id);            
        }
 
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_ERROR, rsp_content);
    }
    else if( 0 == strcmp(action, HTTP_API_ACTION_HANGUP))
    {
        RedisSeatData seatData;
        char *session_id = NULL;
        
        session_id = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_SESSION_ID);
        if( NULL == session_id )
        {
            return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_NO_SESSION_ID, rsp_content);
        }

        memset(&seatData, 0x0, sizeof(RedisSeatData));
        snprintf(seatData.accNumber, sizeof(seatData.accNumber), "%lu_%s", eid, number);
        fxRedisSeatDataGet(&seatData);

        if( (seatData.state>=ACC_STATE_CallLock && seatData.state<=ACC_STATE_InCall) && 
             0 == strcmp(seatData.session_id, session_id))
        {
            // 通知给ACMS
            HandleCommonSendACMS(FX_MSG_TYPE_TO_ACMS_HANGUP, pHttp, seatData.accNumber, session_id);            
        }
 
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_ERROR, rsp_content);
    }
    else
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_ACTION_FAIL, rsp_content);
    }
}
#endif

static mod_operation_info mod_call_operations[] =
{
    { "CallControl",     api_operation_Call,   &HandleCommonOperation},
};

static mod_operation_info *GetCallOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_call_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_call_operations[i].operationName))
        {
            *operation_info = &mod_call_operations[i];
            return 0;
        }
    }

    return -1;    
}

static mod_operation_info mod_robot_operations[] =
{
    { "RobotCall",     api_operation_Robot,   &HandleCommonOperation},
};

static mod_operation_info *GetRobotOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_robot_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_robot_operations[i].operationName))
        {
            *operation_info = &mod_robot_operations[i];
            return 0;
        }
    }

    return -1;    
}

static int HandleOperationNameGetCallControl(int db_index, void *data, char **rsp_content, char *operationName)
{
    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    char *enterprise_id = NULL, *session_id = NULL;

    enterprise_id = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_ENTERPRISE_ID);
    if( NULL == enterprise_id )
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_FORMAT_ERR, rsp_content);
    }

    session_id = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_SESSION_ID);
    if( NULL == session_id )
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_FORMAT_ERR, rsp_content);
    }

    DB_SESSION_RECORD dbRecord;
    DB_SESSION_DETAIL_RECORD *pDbDetailRecord = NULL;
    int               count = 0;

    memset(&dbRecord, 0x0, sizeof(DB_SESSION_RECORD));
    dbRecord.eid = atol(enterprise_id);
    strncpy(dbRecord.session_id, session_id, sizeof(dbRecord.session_id));
    if(0 != DbAccessSessionRecordGet(&dbRecord))
    {
        return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_BODY_FORMAT_ERR, rsp_content);
    }

    DbAccessSessionDetailRecordGet(dbRecord.eid, dbRecord.session_id, &pDbDetailRecord, &count);

    GenCallRecordGetInfoBody(0, &dbRecord, pDbDetailRecord, count, rsp_content);
    FREE_IF_NOT_NULL(pDbDetailRecord);
    return 0;
}


static mod_operation_info mod_call_record_operations[] =
{
    { "GetCallRecord",     api_operation_GetCallRecord,   &HandleOperationNameGetCallControl},
};

static mod_operation_info *GetCallRecordOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_call_record_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_call_record_operations[i].operationName))
        {
            *operation_info = &mod_call_record_operations[i];
            return 0;
        }
    }

    return -1;    
}

/*http://47.100.101.128:80/Api1.0/EmicTest/IVRQuery?sig=88F8B6750C66E8EEC535DD6B5AC5852E*/
static int HandleOperationNameIVRQuery(int db_index, void *data, char **rsp_content, char *operationName)
{
    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    char *type_str = NULL;
    int   type = 0;

    type_str = GetValueByKeyFromBody(pHttp->body, HTTP_API_BODY_TYPE);
    if( NULL != type_str )
    {
        type = atol(type_str);
    }

    if(type == 95)
    {
        GenJsonResponseHandleType95(0, "1", rsp_content);
    }
    else if(type == 97)
    {
        char *userQueryId_str = NULL;
        int   action = 7;
        
        userQueryId_str = GetValueByKeyFromBody(pHttp->body, "usrQueryId");
        if( NULL != userQueryId_str )
        {
            action = atoi(userQueryId_str);
        }

        GenJsonResponseHandleType97(0, action, rsp_content);
    }
    else
    {
        GenJsonResponseWithoutBody2(0, "success", rsp_content);
    }
    return 0;
}

static mod_operation_info mod_emic_test_operations[] =
{
    { "IVRQuery",     api_operation_EmicIVRQuery,   &HandleOperationNameIVRQuery},
};

static mod_operation_info *GetEmicTestOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_emic_test_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_emic_test_operations[i].operationName))
        {
            *operation_info = &mod_emic_test_operations[i];
            return 0;
        }
    }

    return -1;    
}

static int HandleCommonOperationApi(int db_index, void *data, char **rsp_content)
{
    char *body = NULL;
    HTTP_API_REQUEST *pHttp = (HTTP_API_REQUEST *)data;
    char *rsp_buf = NULL, *rsp_log = NULL;
    int ret =-1, rsp_len = 0;

    GenApiDataWithResuestBody(pHttp->body, &body, 
                              pHttp->path->operationInfo->operationName, 
                              pHttp->path->seid, pHttp->path->eid);

    ret = ApiChannelConnectToServer(ApiGetIndexQuick(), body, strlen(body), &rsp_buf, &rsp_len, &rsp_log);
    if(ret == 0)
    {
            FxDev_sys_log(LOG_LEVEL_DEBUG, "sys", "HandleCommonOperation enter 0:%c1:%c2:%c3:%c", 
            rsp_buf[rsp_len],rsp_buf[rsp_len-1],rsp_buf[rsp_len-2],rsp_buf[rsp_len-3]);
            if( rsp_buf[rsp_len] != '}')
            {
                rsp_buf[rsp_len] = '\0';
            }
        *rsp_content = rsp_buf;
        FREE_IF_NOT_NULL(body);
        return 0;
    }    
    FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "HandleCommonOperation ret[%d], error[%s].", ret,rsp_log);
    FREE_IF_NOT_NULL(body);
    return GenResponseWithoutBody(pHttp->header->content_type, HTTP_API_RESPONSE_CODE_NO_FAIL, rsp_content);
}


static mod_operation_info mod_api_operations[] =
{
    { "createStaff",       api_operation_api_createStaff,        &HandleCommonOperationApi},
    { "deleteStaff",       api_operation_api_deleteStaff,        &HandleCommonOperationApi},
    { "createSipPhone",    api_operation_api_createSipPhone,     &HandleCommonOperationApi},  
    { "deleteSipPhone",    api_operation_api_deleteSipPhone,     &HandleCommonOperationApi},
    { "staffControl",      api_operation_api_staffControl,       &HandleCommonOperationApi},
    { "staffCallout",      api_operation_api_staffCallout,       &HandleCommonOperationApi},
    { "staffAnswer",       api_operation_api_staffAnswer,        &HandleCommonOperationApi},    
    { "staffRefuse",       api_operation_api_staffRefuse,        &HandleCommonOperationApi},  
    { "staffHangup",       api_operation_api_staffHangup,        &HandleCommonOperationApi},  
    { "getRecordUrl",      api_operation_api_getRecordUrl,       &HandleCommonOperationApi},

};

static int GetApiOperation(char *Name, mod_operation_info **operation_info)
{
    int i;
    int size = sizeof(mod_api_operations)/sizeof(mod_operation_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(Name, mod_api_operations[i].operationName))
        {
            *operation_info = &mod_api_operations[i];
            return 0;
        }
    }

    return -1;    
}


static mod_function_info mod_functions[] =
{
    { "api",         api_function_application,  &GetApiOperation   },
    { "Application", api_function_application,  &GetApplicationOperation   },    
    { "Client",      api_function_client,       &GetClientOperation        },
    { "Enterprise",  api_function_enterprise,   &GetEnterpriseOperation    },
    { "Gateway",     api_function_gateway,      &GetGatewayOperation       },
    { "Account",     api_function_account,      &GetAccountOperation       },  
    { "Seat",        api_function_seat,         &GetSeatOperation          },    
    { "Call",        api_function_call,         &GetCallOperation          },
    { "Robot",       api_function_robot,        &GetRobotOperation         },
    { "CallRecord",  api_function_call_record,  &GetCallRecordOperation    },
    { "EmicTest",    api_function_emic_test,    &GetEmicTestOperation      },
};

mod_function_info *GetModuleApiFunctionInfo(char *funcName)
{
    int i;
    int size = sizeof(mod_functions)/sizeof(mod_function_info);
    for(i=0; i<size; i++)
    {
        if(0 == strcmp(funcName, mod_functions[i].funcName))
        {
            return &mod_functions[i];
        }
    }

    return NULL;
}

