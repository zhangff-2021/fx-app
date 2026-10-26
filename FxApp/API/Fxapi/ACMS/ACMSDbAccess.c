
#include "ACMSCore.h"
#include "ACMSDbAccess.h"
#include "DbAccessEncapsulation.h"
#include "DbAccessBaseAccountEncapsulation.h"

int ACMSDbAccessPubAccountInsert( )
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_INSERT;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"insert into emicall_cc_running.fx_pub_account(pub_number, area_code) values('02566687872','025')");
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }

    return 0;
}

int ACMSDbAccessPubAccountRead( )
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 2;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select pub_number,area_code from emicall_cc_running.fx_pub_account");
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( 0 == rspData.resultCnt)
    {
        return -1;
    }

    return 0;
}


int ACMSDbAccessPubAccountDelete( )
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"delete from emicall_cc_running.fx_pub_account where pub_number='02566687872'");
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }

    return 0;
}


/*========================================================================================================================*/
/*========================================================================================================================*/
/*========================================================================================================================*/

int ACMSDbAccessAccountRead(ACMSControl *pACMSControl)
{
    DB_FX_ACCOUNT dbAccount;

    memset(&dbAccount, 0x0, sizeof(DB_FX_ACCOUNT));
    dbAccount.seid = pACMSControl->seid;
    dbAccount.eid = pACMSControl->eid;
    Fx_strncpy(dbAccount.number, pACMSControl->number, sizeof(dbAccount.number));
    if(0 != DbAccessAccountReadByNumber(&dbAccount))
    {
        return -1;
    }
    
    pACMSControl->uid = dbAccount.id;
    Fx_strncpy(pACMSControl->mobile, dbAccount.mobile, sizeof(pACMSControl->mobile));    
    pACMSControl->attribute = dbAccount.attribute;    
    pACMSControl->mode = dbAccount.mode;    
    pACMSControl->deviceType = dbAccount.device_type;
    Fx_strncpy(pACMSControl->deviceNumber, dbAccount.device_number, sizeof(pACMSControl->deviceNumber));
    pACMSControl->disabled = dbAccount.disabled;
    return 0;
}

int ACMSDbAccessAccountUpdateMode(ACMSControl *pACMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_UPDATE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set mode=%d where seid=%lu and eid=%lu and number='%s'", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT,
             pACMSControl->mode, pACMSControl->seid, pACMSControl->eid, pACMSControl->number);
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }

    return 0;
}

int ACMSDbAccessAccountUpdateDeviceType(ACMSControl *pACMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_UPDATE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set device_type=%d,device_number='%s' where seid=%lu and eid=%lu and number='%s'", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT,
             pACMSControl->deviceType, pACMSControl->deviceNumber,
             pACMSControl->seid, pACMSControl->eid, pACMSControl->number);
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }

    return 0;
}

int ACMSDbAccessAccountUpdateModeAndDeviceType(ACMSControl *pACMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_UPDATE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set mode=%d,device_type=%d,device_number='%s' where seid=%lu and eid=%lu and number='%s'", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT,
             pACMSControl->mode, pACMSControl->deviceType, pACMSControl->deviceNumber,
             pACMSControl->seid, pACMSControl->eid, pACMSControl->number);
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }

    return 0;
}

int ACMSDbAccessAccountRealtimeStateRead(ACMSControl *pACMSControl, long *regs_expire_time, char *contact, char *regs_addr)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 8;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "select state,busy_state_id,state_time,"\
             "regs_state,regs_state_time,regs_expire_time,regs_contact,regs_addr from %s.%s "\
             "where seid=%lu and eid=%lu and uid=%lu",
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT_REALTIME_STATE, 
             pACMSControl->seid, pACMSControl->eid, pACMSControl->uid);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 1 == rspData.resultCnt)
    {
        snprintf(tmp, sizeof(tmp), "%.*s", (int)rspData.rowLen[0], rspData.result_buf);
        if( '\0' != tmp[0])
            pACMSControl->state = atoi(tmp);
        snprintf(tmp, sizeof(tmp), "%.*s", (int)rspData.rowLen[1], rspData.result_buf+rspData.rowLen[0]);
        if( '\0' != tmp[0])
            pACMSControl->subStateId = atol(tmp);
        snprintf(tmp, sizeof(tmp), "%.*s", (int)rspData.rowLen[2], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]);
        if( '\0' != tmp[0])
            pACMSControl->stateTime = atol(tmp);

        snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[3], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]);
        if( '\0' != tmp[0] && 1 == atoi(tmp))
        {

            snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[5], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]+rspData.rowLen[3]+rspData.rowLen[4]);
            if( '\0' != tmp[0] && atol(tmp) > time(NULL))
            {
               *regs_expire_time = atol(tmp) - time(NULL);
                snprintf(contact, MAX_URI_BUF_LENGTH, "%.*s", rspData.rowLen[6], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]+rspData.rowLen[3]+rspData.rowLen[4]+rspData.rowLen[5]);
                snprintf(regs_addr, MAX_URI_BUF_LENGTH, "%.*s",rspData.rowLen[7], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]+rspData.rowLen[3]+rspData.rowLen[4]+rspData.rowLen[5]+rspData.rowLen[6]);
            }
        }
    }
    return 0;
}

int ACMSDbAccessAccountRealtimeStateInsert(ACMSControl *pACMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "insert %s.%s(seid,eid,uid,state,busy_state_id,state_time,regs_state,regs_state_time,regs_expire_time,regs_contact,regs_addr) "\
             "values(%lu,%lu,%lu,%d,%lu,%ld,%d,%ld,%ld,'%s','%s')", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT_REALTIME_STATE,
             pACMSControl->state, pACMSControl->subStateId, pACMSControl->stateTime,
             pACMSControl->seid, pACMSControl->eid, pACMSControl->uid,
             pACMSControl->state, pACMSControl->subStateId, pACMSControl->stateTime,
             pACMSControl->regsData!=NULL?TRUE:FALSE, pACMSControl->regsData!=NULL?time(NULL):0, 
             pACMSControl->regsData!=NULL?(time(NULL)+pACMSControl->regsData->expires):0,
             pACMSControl->regsData!=NULL?pACMSControl->regsData->contact:"",
             pACMSControl->regsData!=NULL?pACMSControl->regsData->regsAddr:"");
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }

    return 0;
}

int ACMSDbAccessAccountRealtimeStateUpdate(ACMSControl *pACMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set state=%d,busy_state_id=%lu,state_time=%ld where seid=%lu and eid=%lu and uid=%lu", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT_REALTIME_STATE,
             pACMSControl->state, pACMSControl->subStateId, pACMSControl->stateTime,
             pACMSControl->seid, pACMSControl->eid, pACMSControl->uid);
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        ACMSDbAccessAccountRealtimeStateInsert(pACMSControl);
        return rspData.result;
    }

    return 0;
}

int ACMSDbAccessAccountRealtimeStateUpdateRegsData(ACMSControl *pACMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set regs_state=%d,regs_state_time=%ld,regs_expire_time=%ld,regs_contact='%s',regs_addr='%s' "\
             "where seid=%lu and eid=%lu and uid=%lu", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT_REALTIME_STATE,
             pACMSControl->regsData!=NULL?TRUE:FALSE, pACMSControl->regsData!=NULL?time(NULL):0, 
             pACMSControl->regsData!=NULL?(time(NULL)+pACMSControl->regsData->expires):0,
             pACMSControl->regsData!=NULL?pACMSControl->regsData->contact:"",
             pACMSControl->regsData!=NULL?pACMSControl->regsData->regsAddr:"",
             pACMSControl->seid, pACMSControl->eid, pACMSControl->uid);
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        ACMSDbAccessAccountRealtimeStateInsert(pACMSControl);
        return rspData.result;
    }

    return 0;
}

int ACMSDbAccessSipPhoneAddBindUid(ACMSControl *pACMSControl, char *deviceNumber)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set bind_uid=%lu where seid=%lu and eid=%lu and number='%s' and bind_uid=0",
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_SIP_PHONE,
             pACMSControl->uid, pACMSControl->seid, pACMSControl->eid, deviceNumber);
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }

    return 0;    
}

int ACMSDbAccessSipPhoneDelBindUid(ACMSControl *pACMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set bind_uid=0 where seid=%lu and eid=%lu and number='%s' and bind_uid=%lu",
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_SIP_PHONE,
             pACMSControl->seid, pACMSControl->eid, pACMSControl->deviceNumber, pACMSControl->uid);
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }

    return 0;
}

int ACMSDbAccessSipPhoneRead(ACMSControl *pACMSControl, long *regs_expire_time, char *contact, char *regs_addr)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 1;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select bind_uid,regs_state,regs_expire_time,regs_contact,regs_addr, from %s.%s "\
             "where seid=%lu and eid=%lu and number='%s'", DB_DATABASE_NAME, DB_TABLE_NAME_FX_SIP_PHONE, 
             pACMSControl->seid, pACMSControl->eid, pACMSControl->number);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }

    snprintf(tmp, sizeof(tmp), "%.*s", (int)rspData.rowLen[0], rspData.result_buf);
    if( '\0' != tmp[0] &&  pACMSControl->uid == atol(tmp) )
    {
        snprintf(tmp, sizeof(tmp), "%.*s", (int)rspData.rowLen[1], rspData.result_buf+rspData.rowLen[0]);
        if( '\0' != tmp[0] && 1 == atoi(tmp) )
        {
            snprintf(tmp, sizeof(tmp), "%.*s", (int)rspData.rowLen[2], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]);
            if( '\0' != tmp[0] &&  atol(tmp) > time(NULL))
            {
                *regs_expire_time = atol(tmp) - time(NULL);
                snprintf(contact, MAX_URI_BUF_LENGTH, "%.*s", rspData.rowLen[3], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]);
                snprintf(regs_addr, MAX_URI_BUF_LENGTH, "%.*s",rspData.rowLen[4], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]+rspData.rowLen[3]);
            }      
        }        
    }
    else
    {
        return -1;
    }
    return 0;
}


int ACMSDbAccessPstnPhoneAddBindUid(ACMSControl *pACMSControl, char *deviceNumber)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set bind_uid=%lu where seid=%lu and eid=%lu and number='%s' and bind_uid=0",
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_PSTN_PHONE,
             pACMSControl->uid, pACMSControl->seid, pACMSControl->eid, deviceNumber);
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }

    return 0;    
}

int ACMSDbAccessPstnPhoneDelBindUid(ACMSControl *pACMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set bind_uid=0 where seid=%lu and eid=%lu and number='%s' and bind_uid=%lu",
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_PSTN_PHONE,
             pACMSControl->seid, pACMSControl->eid, pACMSControl->deviceNumber, pACMSControl->uid);
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }

    return 0;    
}

int ACMSDbAccessTransactionSetDeviceData(ACMSControl *pACMSControl, FX_MSG_TYPE_API_TO_ACMS_staffControl_t *pStaffControlData)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_TRANSACTION;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set bind_uid=%lu where seid=%lu and eid=%lu and number='%s' and bind_uid=0;"\
             "update %s.%s set bind_uid=0 where seid=%lu and eid=%lu and number='%s' and bind_uid=%lu;"\
             "update %s.%s set device_type=%d,device_number='%s' where seid=%lu and eid=%lu and number='%s'",
             DB_DATABASE_NAME, (pStaffControlData->deviceType == ACCOUNT_DEVICETYPE_SIP)?DB_TABLE_NAME_FX_SIP_PHONE:DB_TABLE_NAME_FX_PSTN_PHONE, 
             pACMSControl->uid, pACMSControl->seid, pACMSControl->eid, pStaffControlData->device_number,
             DB_DATABASE_NAME, (pACMSControl->deviceType == ACCOUNT_DEVICETYPE_SIP)?DB_TABLE_NAME_FX_SIP_PHONE:DB_TABLE_NAME_FX_PSTN_PHONE,
             pACMSControl->seid, pACMSControl->eid, pACMSControl->deviceNumber,pACMSControl->uid,
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT, pStaffControlData->deviceType, pStaffControlData->device_number,
             pACMSControl->seid, pACMSControl->eid, pACMSControl->number);
    ret = DbChannelBaseControl(index,  &reqParam, &rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( DB_RET_NO_ERROR != rspData.result)
    {
        return rspData.result;
    }
    
    pACMSControl->deviceType = pStaffControlData->deviceType;
    Fx_strncpy(pACMSControl->deviceNumber, pStaffControlData->device_number, sizeof(pACMSControl->deviceNumber));
    return 0;   
}
