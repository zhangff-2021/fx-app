
#include "PCMSCore.h"
#include "PCMSDbAccess.h"
#include "DbAccessEncapsulation.h"

/*========================================================================================================================*/
/*========================================================================================================================*/
/*========================================================================================================================*/

int PCMSDbAccessSipPhoneUpdateRegsData(PCMSControl *pPCMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set regs_state=1,regs_state_time=%ld,regs_expire_time=%ld,regs_contact='%s',regs_addr='%s' "\
             "where seid=%lu and eid=%lu and number='%s'",DB_DATABASE_NAME, DB_TABLE_NAME_FX_SIP_PHONE,
             time(NULL),(time(NULL)+pPCMSControl->regsData->expires),
             pPCMSControl->regsData->contact, pPCMSControl->regsData->regsAddr,
             pPCMSControl->seid, pPCMSControl->eid, pPCMSControl->number);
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

int PCMSDbAccessSipPhoneDelRegsData(PCMSControl *pPCMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set regs_state=0,regs_state_time=%ld,regs_expire_time=0,regs_contact='',regs_addr='' "\
             "where seid=%lu and eid=%lu and number='%s'",DB_DATABASE_NAME, DB_TABLE_NAME_FX_SIP_PHONE,
             time(NULL),pPCMSControl->seid, pPCMSControl->eid, pPCMSControl->number);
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

int PCMSDbAccessSipPhoneReadBindUid(PCMSControl *pPCMSControl)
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
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select bind_uid from %s.%s "\
             "where seid=%lu and eid=%lu and number='%s'", DB_DATABASE_NAME, DB_TABLE_NAME_FX_SIP_PHONE, 
             pPCMSControl->seid, pPCMSControl->eid, pPCMSControl->number);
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
    if( '\0' != tmp[0])
    {
        pPCMSControl->bind_uid = atol(tmp);
    }
    else
    {
        pPCMSControl->bind_uid = 0;
    }
    return 0;
}

int PCMSDbAccessSipPhoneDelBindUid(PCMSControl *pPCMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set bind_uid=0 where seid=%lu and eid=%lu and number='%s'",DB_DATABASE_NAME, DB_TABLE_NAME_FX_SIP_PHONE,
             pPCMSControl->seid, pPCMSControl->eid, pPCMSControl->number);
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


int PCMSDbAccessAccountRead(PCMSControl *pPCMSControl)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 4;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select number,mode,device_type,disabled from %s.%s "\
             "where seid=%lu and eid=%lu and id=%lu", DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT, 
             pPCMSControl->seid, pPCMSControl->eid, pPCMSControl->bind_uid);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }

    snprintf(pPCMSControl->bindNumber, sizeof(pPCMSControl->bindNumber), "%.*s", 
             (int)rspData.rowLen[0], rspData.result_buf);
    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[1], rspData.result_buf+rspData.rowLen[0]);
    if( '\0' != tmp[0])
        pPCMSControl->mode = atoi(tmp);
    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[2], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]);
    if( '\0' != tmp[0])
        pPCMSControl->deviceType = atoi(tmp);
    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[3], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]);
    if( '\0' != tmp[0])
        pPCMSControl->disabled = atoi(tmp);

    snprintf(pPCMSControl->bindAccNumber, sizeof(pPCMSControl->bindAccNumber), "%lu_%s", pPCMSControl->eid, pPCMSControl->bindNumber);

    return 0;
}

