#include <string.h>
#include <errno.h>
#include "DbAccessEncapsulation.h"
#include "DbAccessBaseControlEncapsulation.h"
#include "DbAccessBaseAccountEncapsulation.h"

enum
{
    DB_VALUE_INT,
    DB_VALUE_UNSIGNED_LONG,
    DB_VALUE_STRING,
};

static void DbAccessCommonGetValue(BaseControlRead_RESPONSE_DATA *rspData, int index, int *len, 
int valueType, void *value, int valueLen)
{
    switch(valueType)
    {
        case DB_VALUE_INT:
        {
            char tmp[MAX_BUF_LENGTH_16] = {0};
            snprintf(tmp, sizeof(tmp), "%.*s", rspData->rowLen[index], rspData->result_buf+*len);
            if( '\0' != tmp[0])
                *(int *)value = FxAtoi(tmp);
            *len += rspData->rowLen[index];
            break;
        }
        case DB_VALUE_UNSIGNED_LONG:
        {        
            char tmp[MAX_BUF_LENGTH_32] = {0};
            snprintf(tmp, sizeof(tmp), "%.*s", rspData->rowLen[index], rspData->result_buf+*len);
            if( '\0' != tmp[0])
                *(unsigned long *)value = FxAtol(tmp);
            *len += rspData->rowLen[index];
            break;
        }
        case DB_VALUE_STRING:
        {
            snprintf((char *)value, valueLen, "%.*s", 
                     (int)rspData->rowLen[index], rspData->result_buf+*len);  
            *len += rspData->rowLen[index];
            break;
        }
    }
    return ;
}

/*
 * 获取直线gateway方式：
 

 * 获取总机gateway方式：(获取公共号码) seid、eid、 session_id、callindex
 *   start transaction
     // 1. 获取可用网关表
     select id,name,number,max_concurrency from fx_gateway where seid and eid and type=0 and status=0 and disabled=0 and is_allow_outcall=1
                                and gw_state=1 and gw_state_timestamp>unix_timestamp(now())
                                and ((restrict_type=0 and restrict_count<%d and restrict_timestamp=unix_timestamp(date(now()))) ||
                                    (restrict_type=0 and %d>0 and restrict_timestamp<>unix_timestamp(date(now()))) ||
                                    (restrict_type=1 and restrict_count<restrict_number and restrict_timestamp=unix_timestamp(date(now()))) ||
                                    (restrict_type=1 and restrict_number>0 and restrict_timestamp<>unix_timestamp(date(now()))) ||
                                    (restrict_type=2)) ;
                                    
     // 2. 获取网关并发数表 超时时间60s ，刷新时间20s
     select gwid,count(id) from fx_gateway_concurrency where seid and eid and call_timeout_timestamp>unix_timestamp(now()) group by gwid;

     // 3. 排除并发数超过的网关
     for(i= 0, i < gatewatemaxcount;i ++)
     {
       for(j= 0; j <concurrencymaxcount;j++)
     }

     // 4. 随机获取总机号码、顺序获取总机

     // 5. update fx_gateway set restrict_count=restrict_count+1 where seid and eid and name and restrict_timestamp=unix_timestamp(date(now()))
           if(update 不成功)
           {
               update fx_gateway set restrict_count=restrict_count+1,restrict_timestamp=unix_timestamp(date(now())) where seid and eid and name
           }

     // 6. insert into fx_gateway_concurrency(seid, eid, gwid, session_id, call_index, call_timeout_timestamp)
     commint      
*/
int DbAccessTransactionGatewayGet(unsigned long seid,unsigned long eid,int enterprise_restrict_count,char *session_id, int call_index, 
                                                unsigned long *gwid, char *gw_name, char *gw_number)
{
    BaseControl_REQUEST_PARAM      reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_TRANSACTION;
    reqParam.actionSubType = DB_BASE_CONTROL_TRANSATION_TYPE_GATEWAY_GET;
    reqParam.readCnt = 3;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "select id,name,number,max_concurrency from %s.%s where seid=%lu and eid=%lu and type=0 and status=0 and disabled=0 "\
             "and is_allow_outcall=1 and gw_state=1 and gw_state_timestamp>unix_timestamp(now()) "\
             "and ((restrict_type=0 and restrict_count<%d and restrict_timestamp=unix_timestamp(date(now()))) || "\
                  "(restrict_type=0 and %d>0 and restrict_timestamp<>unix_timestamp(date(now()))) || "\
                  "(restrict_type=1 and restrict_count<restrict_number and restrict_timestamp=unix_timestamp(date(now()))) || "\
                  "(restrict_type=1 and restrict_number>0 and restrict_timestamp<>unix_timestamp(date(now()))) || (restrict_type=2));"\
             "select gwid,count(id) from %s.%s where seid=%lu and eid=%lu and call_timeout_timestamp>unix_timestamp(now()) group by gwid;"\
             "update %s.%s set restrict_count=restrict_count+1 where seid=%lu and eid=%lu and id=%%lu and restrict_timestamp=unix_timestamp(date(now()));"\
             "update %s.%s set restrict_count=restrict_count+1,restrict_timestamp=unix_timestamp(date(now())) where seid=%lu and eid=%lu and id=%%lu;"\
             "insert into %s.%s(seid, eid, gwid, session_id, call_index, call_timeout_timestamp) values(%lu, %lu, %%lu, '%s', %d, unix_timestamp(now())+90)",
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY, seid, eid, enterprise_restrict_count, enterprise_restrict_count,
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY_CONCURRENCY, seid, eid,
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY, seid, eid,
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY, seid, eid,
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY_CONCURRENCY, seid, eid, session_id, call_index);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }

    DbAccessCommonGetValue(&rspData, 0,   &len, DB_VALUE_UNSIGNED_LONG, gwid,           0);
    DbAccessCommonGetValue(&rspData, 1,   &len, DB_VALUE_STRING,        gw_name,         128);
    DbAccessCommonGetValue(&rspData, 2,   &len, DB_VALUE_STRING,        gw_number,       128);

    return 0;   
}

int DbAccessTransactionGatewayConfigGet(unsigned long seid,unsigned long eid, unsigned long gwid, 
                                                        DB_COMMON_CONFIG *config, int config_count)
{
    BaseControl_REQUEST_PARAM      reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0, i = 0, j = 0;
    char                       key[MAX_BUF_LENGTH_128] = {0};    
    char                       value[MAX_BUF_LENGTH_4096] = {0};
    char                       config_buf[DB_SQL_BUF_MAX_LEN] = {0};     

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt    = 2;  
    for(i = 0; i < config_count; i++ )
    {
        len += snprintf(config_buf+len, sizeof(config_buf)-len,"'%s',", config[i].key);
    }
    config_buf[len -1] = '\0';

    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select `key`,value from %s.%s where seid=%lu and eid=%lu and gwid=%lu and `key` in (%s)", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY_CONFIG, seid, eid, gwid, config_buf);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    index = 0;
    len = 0;
    for(i = 0; i < rspData.resultCnt; i++)
    {
        DbAccessCommonGetValue(&rspData, index++,    &len, DB_VALUE_STRING, key,   sizeof(key));
        DbAccessCommonGetValue(&rspData, index++,    &len, DB_VALUE_STRING, value, sizeof(value));

        for(j = 0; j < config_count; j++)
        {
            if(0 == strcmp(config[j].key,key))
            {
                strncpy(config[j].value,value,sizeof(config[j].value));
                break;
            }
        }
    }
    return 0;    
}

int DbAccessGateway2Get(unsigned long seid, unsigned long eid, DB_FX_GATEWAY2 **pDbGateway, int *count)
{
    BaseControl_REQUEST_PARAM      reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};
    char                       columns[DB_SQL_BUF_MAX_LEN] = {0};     

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt    = 4;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select id,name,number,gw_type from %s.%s where seid=%lu and eid=%lu and gw_type=0", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY, seid, eid);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 0 >= rspData.resultCnt)
    {
        return DB_ERROR_CODE_MYSQL_NO_ENTRY;
    }

    int i = 0;
    DB_FX_GATEWAY2 *pTmp = NULL;
    
    pTmp = (DB_FX_GATEWAY2 *)malloc(rspData.resultCnt*sizeof(DB_FX_GATEWAY2));
    memset(pTmp, 0x0, rspData.resultCnt*sizeof(DB_FX_GATEWAY2));
    *count           = rspData.resultCnt;
    *pDbGateway = pTmp;

    for(; i < rspData.resultCnt; i++)
    {
        DbAccessCommonGetValue(&rspData, 0+i*reqParam.readCnt,  &len, DB_VALUE_UNSIGNED_LONG, &pTmp->id,           0);
        DbAccessCommonGetValue(&rspData, 1+i*reqParam.readCnt,  &len, DB_VALUE_STRING,         pTmp->name, sizeof(pTmp->name));
        DbAccessCommonGetValue(&rspData, 2+i*reqParam.readCnt,  &len, DB_VALUE_STRING,         pTmp->number, sizeof(pTmp->number));
        DbAccessCommonGetValue(&rspData, 3+i*reqParam.readCnt,  &len, DB_VALUE_INT,           &pTmp->gw_type,          0);
        pTmp++;
    }

    return 0;
}
 
int DbAccessGatewayUpdate(unsigned long seid, unsigned long eid, unsigned long gwid, int gw_state, long gw_state_timestamp)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_UPDATE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set gw_state=%d,gw_state_timestamp=%ld where seid=%lu and eid=%lu and id=%lu", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY,
             gw_state, gw_state_timestamp, seid, eid, gwid);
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

int DbAccessGatewayConfigGetByGwid(unsigned long seid, unsigned long eid, unsigned long gwid, DB_FX_GATEWAY_CONFIG **pDbGatewayConfig, int *count)
{
    BaseControl_REQUEST_PARAM      reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt    = 2;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select `key`,value from %s.%s where seid=%lu and eid=%lu and gwid=%lu", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY_CONFIG, seid, eid, gwid);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 0 >= rspData.resultCnt)
    {
        return DB_ERROR_CODE_MYSQL_NO_ENTRY;
    }

    int i = 0;
    DB_FX_GATEWAY_CONFIG *pTmp = NULL;
    
    pTmp = (DB_FX_GATEWAY_CONFIG *)malloc(rspData.resultCnt*sizeof(DB_FX_GATEWAY_CONFIG));
    memset(pTmp, 0x0, rspData.resultCnt*sizeof(DB_FX_GATEWAY_CONFIG));
    *count           = rspData.resultCnt;
    *pDbGatewayConfig = pTmp;

    for(; i < rspData.resultCnt; i++)
    {
        DbAccessCommonGetValue(&rspData, 0+i*reqParam.readCnt,      &len, DB_VALUE_STRING, pTmp->key,   sizeof(pTmp->key));
        DbAccessCommonGetValue(&rspData, 1+i*reqParam.readCnt,      &len, DB_VALUE_STRING, pTmp->value, sizeof(pTmp->value));
        pTmp++;
    }

    return 0;
}

int DbAccessGatewayConcurrencyUpdate(unsigned long seid, unsigned long eid, unsigned long gwid, char *session_id, int call_index)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_UPDATE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "update %s.%s set call_timeout_timestamp=unix_timestamp(now())+90 where seid=%lu and eid=%lu and gwid=%lu and session_id='%s' and call_index=%d", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY_CONCURRENCY,
             seid, eid, gwid, session_id, call_index);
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

int DbAccessGatewayConcurrencyDelete(unsigned long seid, unsigned long eid, unsigned long gwid, char *session_id, int call_index)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "delete from %s.%s where seid=%lu and eid=%lu and gwid=%lu and session_id='%s' and call_index=%d", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_GATEWAY_CONCURRENCY,
             seid, eid, gwid, session_id, call_index);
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

DATABASE_CLOUMN_NAME DBFxAccountColumns[] =
{
    { DB_FX_ACCOUNT_ID,          "id",   AUTO_DEFAULT_COLUMN },
    { DB_FX_ACCOUNT_SEID,        "seid", 0 },
    { DB_FX_ACCOUNT_EID,         "eid",  0 },
    { DB_FX_ACCOUNT_NAME,        "name", 0 },    
    { DB_FX_ACCOUNT_NUMBER,      "number", 0 },
    { DB_FX_ACCOUNT_PASSWORD,    "password", 0 },
    { DB_FX_ACCOUNT_WORK_NUMBER, "work_number", 0 },
    { DB_FX_ACCOUNT_MOBILE,      "mobile", 0 },
    { DB_FX_ACCOUNT_ATTRIBUTE,   "attribute", 0 },
    { DB_FX_ACCOUNT_MODE,        "mode", 0 },
    { DB_FX_ACCOUNT_DEVICE_TYPE,    "device_type", 0 },
    { DB_FX_ACCOUNT_DEVICE_NUMBER,   "device_number", 0 },
    { DB_FX_ACCOUNT_PID,             "pid", 0 },
    { DB_FX_ACCOUNT_DIRECT_NUMBER,   "direct_number", 0 },
    { DB_FX_ACCOUNT_DISABLED,        "disabled", 0 },
    { DB_FX_ACCOUNT_CREATE_TIME,     "created_at", 0 },
    { DB_FX_ACCOUNT_UPDATE_TIME,     "updated_at", 0 },
};

int DbAccessAccountReadByNumber(DB_FX_ACCOUNT *pDbAccount)
{
    BaseControl_REQUEST_PARAM      reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};
    char                       columns[DB_SQL_BUF_MAX_LEN] = {0};     

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt    = DB_FX_ACCOUNT_COLUMN_NUM;
    DbSqlColumnAssembling(columns,DBFxAccountColumns,DB_FX_ACCOUNT_COLUMN_NUM, TRUE);
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select %s from %s.%s where %s=%lu and %s=%lu and %s='%s'", 
             columns, DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT, 
             DBFxAccountColumns[DB_FX_ACCOUNT_SEID].name, pDbAccount->seid, 
             DBFxAccountColumns[DB_FX_ACCOUNT_EID].name, pDbAccount->eid, 
             DBFxAccountColumns[DB_FX_ACCOUNT_NUMBER].name, pDbAccount->number);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }

    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_ID,   &len, DB_VALUE_UNSIGNED_LONG, &pDbAccount->id,           0);
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_SEID, &len, DB_VALUE_UNSIGNED_LONG, &pDbAccount->seid,         0);
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_EID,  &len, DB_VALUE_UNSIGNED_LONG, &pDbAccount->eid,          0);
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_NAME, &len, DB_VALUE_STRING,        pDbAccount->name, sizeof(pDbAccount->name));
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_NUMBER,      &len, DB_VALUE_STRING, pDbAccount->number, sizeof(pDbAccount->number));
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_PASSWORD,    &len, DB_VALUE_STRING, pDbAccount->password, sizeof(pDbAccount->password));
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_WORK_NUMBER, &len, DB_VALUE_STRING, pDbAccount->work_number, sizeof(pDbAccount->work_number));
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_MOBILE,      &len, DB_VALUE_STRING, pDbAccount->mobile, sizeof(pDbAccount->mobile));    
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_ATTRIBUTE,   &len, DB_VALUE_INT,           &pDbAccount->attribute, 0);
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_MODE,        &len, DB_VALUE_INT,           &pDbAccount->mode, 0);
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_DEVICE_TYPE, &len, DB_VALUE_INT,           &pDbAccount->device_type, 0);
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_DEVICE_NUMBER,  &len, DB_VALUE_STRING, pDbAccount->device_number, sizeof(pDbAccount->device_number));
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_PID,            &len, DB_VALUE_UNSIGNED_LONG, &pDbAccount->pid,          0);
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_DIRECT_NUMBER,  &len, DB_VALUE_STRING, pDbAccount->direct_number, sizeof(pDbAccount->direct_number));
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_DISABLED,       &len, DB_VALUE_INT,           &pDbAccount->disabled,   0);
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_CREATE_TIME,    &len, DB_VALUE_UNSIGNED_LONG, &pDbAccount->createTime, 0);
    DbAccessCommonGetValue(&rspData, DB_FX_ACCOUNT_UPDATE_TIME,    &len, DB_VALUE_UNSIGNED_LONG, &pDbAccount->updateTime, 0);
    return 0;
}

DATABASE_CLOUMN_NAME DBFxAccountRealtimeStateColumns[] =
{
    { DB_FX_ACCOUNT_REALTIME_STATE_ID,          "id",   AUTO_DEFAULT_COLUMN },
    { DB_FX_ACCOUNT_REALTIME_STATE_SEID,        "seid", 0 },
    { DB_FX_ACCOUNT_REALTIME_STATE_EID,         "eid",  0 },
    { DB_FX_ACCOUNT_REALTIME_STATE_UID,         "uid", 0 },    
    { DB_FX_ACCOUNT_REALTIME_STATE_STATE,       "state", 0 },
    { DB_FX_ACCOUNT_REALTIME_STATE_BUSY_STATE_ID,    "busy_state_id", 0 },
    { DB_FX_ACCOUNT_REALTIME_STATE_STATE_TIME, "state_time", 0 },
    { DB_FX_ACCOUNT_CREATE_TIME,               "created_at", 0 },
    { DB_FX_ACCOUNT_UPDATE_TIME,               "updated_at", 0 },
};

int DbAccessAccountRealtimeStateRead(unsigned long seid,unsigned long eid,unsigned long uid,int *state)
{
    BaseControl_REQUEST_PARAM      reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                            ret = -1,  len =0;

    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 1;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),
             "select `%s` from %s.%s where `%s`=%lu and `%s`=%lu and `%s`=%lu",
             DBFxAccountRealtimeStateColumns[DB_FX_ACCOUNT_REALTIME_STATE_STATE].name,
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT_REALTIME_STATE, 
             DBFxAccountRealtimeStateColumns[DB_FX_ACCOUNT_REALTIME_STATE_SEID].name, seid, 
             DBFxAccountRealtimeStateColumns[DB_FX_ACCOUNT_REALTIME_STATE_EID].name, eid, 
             DBFxAccountRealtimeStateColumns[DB_FX_ACCOUNT_REALTIME_STATE_UID].name, uid);
    ret = DbChannelBaseControl(Get_DB_Index_Quick(),  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }

    DbAccessCommonGetValue(&rspData, 0, &len, DB_VALUE_INT, state, 0);
    return 0;
}

int DbAccessSessionRecordGet(DB_SESSION_RECORD *pDbRecord)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 32;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select id,seid,session_type,"
             "customer_id,customer_name,customer_number,"\
             "customer_hide_number,customer_encrypte_number,customer_gw_number,"\
             "customer_initiate_time,customer_ring_time,customer_answer_time,customer_disconnect_time,"\
             "account_uid,account_number,account_name,"
             "account_work_number,account_gw_number,"\
             "account_initiate_time,account_ring_time,account_answer_time,account_disconnect_time,"\
             "account_hold_duration,account_call_duration,"\
             "group_id,group_name,enqueue_time,enqueue_times,"\
             "total_enqueue_time,total_call_duration,call_reason,call_detail_reason"\
             " from %s.fx_session_record where eid=%lu and session_id='%s'", 
             DB_DATABASE_NAME, pDbRecord->eid, pDbRecord->session_id);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }

    DbAccessCommonGetValue(&rspData, 0, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->id,           0);
    DbAccessCommonGetValue(&rspData, 1, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->seid,         0);
    DbAccessCommonGetValue(&rspData, 2, &len, DB_VALUE_INT,           &pDbRecord->session_type, 0);

    DbAccessCommonGetValue(&rspData, 3, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->customer_id,  0);
    DbAccessCommonGetValue(&rspData, 4, &len, DB_VALUE_STRING,        pDbRecord->customer_name, sizeof(pDbRecord->customer_name));
    DbAccessCommonGetValue(&rspData, 5, &len, DB_VALUE_STRING,        pDbRecord->customer_number, sizeof(pDbRecord->customer_number));
    DbAccessCommonGetValue(&rspData, 6, &len, DB_VALUE_STRING,        pDbRecord->customer_hide_number, sizeof(pDbRecord->customer_hide_number));
    DbAccessCommonGetValue(&rspData, 7, &len, DB_VALUE_STRING,        pDbRecord->customer_encrypte_number, sizeof(pDbRecord->customer_encrypte_number));
    DbAccessCommonGetValue(&rspData, 8, &len, DB_VALUE_STRING,        pDbRecord->customer_gw_number, sizeof(pDbRecord->customer_gw_number));
    DbAccessCommonGetValue(&rspData, 9, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->customer_initiate_time,  0);
    DbAccessCommonGetValue(&rspData,10, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->customer_ring_time,  0);
    DbAccessCommonGetValue(&rspData,11, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->customer_answer_time,  0);
    DbAccessCommonGetValue(&rspData,12, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->customer_disconnect_time,  0);

    DbAccessCommonGetValue(&rspData,13, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->account_uid,  0);
    DbAccessCommonGetValue(&rspData,14, &len, DB_VALUE_STRING,        pDbRecord->account_number, sizeof(pDbRecord->account_number));
    DbAccessCommonGetValue(&rspData,15, &len, DB_VALUE_STRING,        pDbRecord->account_name, sizeof(pDbRecord->account_name));
    DbAccessCommonGetValue(&rspData,16, &len, DB_VALUE_STRING,        pDbRecord->account_work_number, sizeof(pDbRecord->account_work_number));
    DbAccessCommonGetValue(&rspData,17, &len, DB_VALUE_STRING,        pDbRecord->account_gw_number, sizeof(pDbRecord->account_gw_number));
    DbAccessCommonGetValue(&rspData,18, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->account_initiate_time,  0);
    DbAccessCommonGetValue(&rspData,19, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->account_ring_time,  0);
    DbAccessCommonGetValue(&rspData,20, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->account_answer_time,  0);
    DbAccessCommonGetValue(&rspData,21, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->account_disconnect_time,  0);
    DbAccessCommonGetValue(&rspData,22, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->account_hold_duration,  0);
    DbAccessCommonGetValue(&rspData,23, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->account_call_duration,  0);

    DbAccessCommonGetValue(&rspData,24, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->group_id,  0);
    DbAccessCommonGetValue(&rspData,25, &len, DB_VALUE_STRING,        pDbRecord->group_name, sizeof(pDbRecord->group_name));
    DbAccessCommonGetValue(&rspData,26, &len, DB_VALUE_UNSIGNED_LONG, &pDbRecord->enqueue_time,  0);
    DbAccessCommonGetValue(&rspData,27, &len, DB_VALUE_INT,           &pDbRecord->enqueue_times, 0);

    DbAccessCommonGetValue(&rspData,28, &len, DB_VALUE_INT,           &pDbRecord->total_enqueue_time, 0);
    DbAccessCommonGetValue(&rspData,29, &len, DB_VALUE_INT,           &pDbRecord->total_call_duration, 0);
    DbAccessCommonGetValue(&rspData,30, &len, DB_VALUE_INT,           &pDbRecord->call_reason, 0);
    DbAccessCommonGetValue(&rspData,31, &len, DB_VALUE_INT,           &pDbRecord->call_detail_reason, 0);

    return 0;
}


int DbAccessSessionRecordInsert(DB_SESSION_RECORD *pDbRecord)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_INSERT;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"insert into %s.fx_session_record(seid,eid,session_id,session_type,"
             "customer_id,customer_name,customer_number,"\
             "customer_hide_number,customer_encrypte_number,customer_gw_number,"\
             "customer_initiate_time,customer_ring_time,customer_answer_time,customer_disconnect_time,"\
             "account_uid,account_number,account_name,"
             "account_work_number,account_gw_number,"\
             "account_initiate_time,account_ring_time,account_answer_time,account_disconnect_time,"\
             "account_hold_duration,account_call_duration,"\
             "group_id,group_name,enqueue_time,enqueue_times,"\
             "total_enqueue_time,total_call_duration,call_reason,call_detail_reason,create_time,update_time) "\
             "values(%lu,%lu,'%s',%d,"
             "%lu,'%s','%s','%s','%s','%s',%lu,%lu,%lu,%lu,"\
             "%lu,'%s','%s','%s','%s',%lu,%lu,%lu,%lu,%d,%d,"\
             "%lu,'%s',%lu,%d,%d,%d,%d,%d,unix_timestamp(now()),unix_timestamp(now()))",DB_DATABASE_NAME, 
             pDbRecord->seid, pDbRecord->eid, 
             pDbRecord->session_id, pDbRecord->session_type, 
             pDbRecord->customer_id, pDbRecord->customer_name, pDbRecord->customer_number, 
             pDbRecord->customer_hide_number, pDbRecord->customer_encrypte_number, pDbRecord->customer_gw_number,
             pDbRecord->customer_initiate_time, pDbRecord->customer_ring_time, pDbRecord->customer_answer_time, pDbRecord->customer_disconnect_time,
             pDbRecord->account_uid, pDbRecord->account_number, pDbRecord->account_name, 
             pDbRecord->account_work_number, pDbRecord->account_gw_number,
             pDbRecord->account_initiate_time, pDbRecord->account_ring_time, pDbRecord->account_answer_time, pDbRecord->account_disconnect_time,
             pDbRecord->account_hold_duration, pDbRecord->account_call_duration,
             pDbRecord->group_id, pDbRecord->group_name, pDbRecord->enqueue_time, pDbRecord->enqueue_times, 
             pDbRecord->total_enqueue_time, pDbRecord->total_call_duration,pDbRecord->call_reason, pDbRecord->call_detail_reason);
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

int DbAccessSessionDetailRecordGet(unsigned long eid, char *session_id, DB_SESSION_DETAIL_RECORD **pDbDetailRecord, int *count)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 26;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select id,seid,session_type,call_index,"
             "customer_id,customer_name,customer_number,"\
             "customer_hide_number,customer_encrypte_number,"\
             "account_uid,account_number,account_name,"
             "account_work_number,account_gw_number,"\
             "account_initiate_time,account_ring_time,account_answer_time,account_disconnect_time,"\
             "account_hold_duration,account_call_duration,"\
             "group_id,group_name,enqueue_time,enqueue_time_duration,"\
             "call_reason,call_detail_reason"\
             " from %s.fx_session_detail_record where eid=%lu and session_id='%s'", 
             DB_DATABASE_NAME, eid, session_id);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 0 >= rspData.resultCnt)
    {
        return DB_ERROR_CODE_MYSQL_NO_ENTRY;
    }

    int i = 0;
    DB_SESSION_DETAIL_RECORD *pTmpDetailRecord = NULL;
    
    pTmpDetailRecord = (DB_SESSION_DETAIL_RECORD *)malloc(rspData.resultCnt*sizeof(DB_SESSION_DETAIL_RECORD));
    memset(pTmpDetailRecord, 0x0, rspData.resultCnt*sizeof(DB_SESSION_DETAIL_RECORD));
    *count           = rspData.resultCnt;
    *pDbDetailRecord = pTmpDetailRecord;

    for(; i < rspData.resultCnt; i++)
    {
        DbAccessCommonGetValue(&rspData, 0+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->id,           0);
        DbAccessCommonGetValue(&rspData, 1+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->seid,         0);
        DbAccessCommonGetValue(&rspData, 2+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmpDetailRecord->session_type, 0);
        DbAccessCommonGetValue(&rspData, 3+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmpDetailRecord->call_index, 0);

        DbAccessCommonGetValue(&rspData, 4+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->customer_id,  0);
        DbAccessCommonGetValue(&rspData, 5+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmpDetailRecord->customer_name, sizeof(pTmpDetailRecord->customer_name));
        DbAccessCommonGetValue(&rspData, 6+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmpDetailRecord->customer_number, sizeof(pTmpDetailRecord->customer_number));
        DbAccessCommonGetValue(&rspData, 7+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmpDetailRecord->customer_hide_number, sizeof(pTmpDetailRecord->customer_hide_number));
        DbAccessCommonGetValue(&rspData, 8+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmpDetailRecord->customer_encrypte_number, sizeof(pTmpDetailRecord->customer_encrypte_number));

        DbAccessCommonGetValue(&rspData, 9+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->account_uid,  0);
        DbAccessCommonGetValue(&rspData,10+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmpDetailRecord->account_number, sizeof(pTmpDetailRecord->account_number));
        DbAccessCommonGetValue(&rspData,11+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmpDetailRecord->account_name, sizeof(pTmpDetailRecord->account_name));
        DbAccessCommonGetValue(&rspData,12+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmpDetailRecord->account_work_number, sizeof(pTmpDetailRecord->account_work_number));
        DbAccessCommonGetValue(&rspData,13+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmpDetailRecord->account_gw_number, sizeof(pTmpDetailRecord->account_gw_number));
        DbAccessCommonGetValue(&rspData,14+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->account_initiate_time,  0);
        DbAccessCommonGetValue(&rspData,15+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->account_ring_time,  0);
        DbAccessCommonGetValue(&rspData,16+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->account_answer_time,  0);
        DbAccessCommonGetValue(&rspData,17+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->account_disconnect_time,  0);
        DbAccessCommonGetValue(&rspData,18+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->account_hold_duration,  0);
        DbAccessCommonGetValue(&rspData,19+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->account_call_duration,  0);

        DbAccessCommonGetValue(&rspData,20+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->group_id,  0);
        DbAccessCommonGetValue(&rspData,21+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmpDetailRecord->group_name, sizeof(pTmpDetailRecord->group_name));
        DbAccessCommonGetValue(&rspData,22+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmpDetailRecord->enqueue_time,  0);
        DbAccessCommonGetValue(&rspData,23+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmpDetailRecord->enqueue_time_duration, 0);
        DbAccessCommonGetValue(&rspData,24+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmpDetailRecord->call_reason, 0);
        DbAccessCommonGetValue(&rspData,25+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmpDetailRecord->call_detail_reason, 0);
        pTmpDetailRecord++;
    }

    return 0;
}

int DbAccessSessionDetailRecordInsert(DB_SESSION_DETAIL_RECORD *pDbDetailRecord)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_INSERT;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"insert into %s.fx_session_detail_record(seid,eid,session_id,session_type,call_index," 
            "customer_id,customer_name,customer_number,"\
            "customer_hide_number,customer_encrypte_number,"\
            "account_uid,account_number,account_name,"
            "account_work_number,account_gw_number,"\
            "account_initiate_time,account_ring_time,account_answer_time,account_disconnect_time,"\
            "account_hold_duration,account_call_duration,"\
            "group_id,group_name,enqueue_time,enqueue_time_duration,"\
            "call_reason,call_detail_reason,create_time,update_time) "\
            "values(%lu,%lu,'%s',%d,%d,"
            "%lu,'%s','%s','%s','%s',"\
            "%lu,'%s','%s','%s','%s',%lu,%lu,%lu,%lu,%d,%d,"\
            "%lu,'%s',%lu,%d,%d,%d,unix_timestamp(now()),unix_timestamp(now()))", DB_DATABASE_NAME, 
            pDbDetailRecord->seid, pDbDetailRecord->eid, 
            pDbDetailRecord->session_id, pDbDetailRecord->session_type, pDbDetailRecord->call_index, 
            pDbDetailRecord->customer_id, pDbDetailRecord->customer_name, pDbDetailRecord->customer_number, 
            pDbDetailRecord->customer_hide_number, pDbDetailRecord->customer_encrypte_number,
            pDbDetailRecord->account_uid, pDbDetailRecord->account_number, pDbDetailRecord->account_name, 
            pDbDetailRecord->account_work_number, pDbDetailRecord->account_gw_number,
            pDbDetailRecord->account_initiate_time, pDbDetailRecord->account_ring_time, pDbDetailRecord->account_answer_time, pDbDetailRecord->account_disconnect_time,
            pDbDetailRecord->account_hold_duration, pDbDetailRecord->account_call_duration,
            pDbDetailRecord->group_id, pDbDetailRecord->group_name, pDbDetailRecord->enqueue_time, pDbDetailRecord->enqueue_time_duration, 
            pDbDetailRecord->call_reason, pDbDetailRecord->call_detail_reason);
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

int DbAccessExternalNumberGet(unsigned long seid, DB_EXTERNAL_NUMBER **pDbExternalNumber, int *count)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 26;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select id,seid,eid,pub_name,"
             "pub_number,area_code,city,"\
             "username,password,realm,from_user,from_domain,extension,proxy,register_proxy,"\
             "expire_seconds,register,register_transport,"
             "retry_seconds,caller_id_in_from,contact_params,extension_in_contact,"\
             "ping,max_incall,max_outcall,max_call,mode_type,dtmf_type,type,"\
             "call_permission,call_permission,attribute,"\
             "is_allow_outcall,status,disabled,ivr_flow_id,"\
             "restrict_number,restrict_time,restrict_realtimestamp,restrict_realnumber,restrict_realtime"\
             " from %s.fx_external_number where seid=%lu", 
             DB_DATABASE_NAME, seid);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 0 >= rspData.resultCnt)
    {
        return DB_ERROR_CODE_MYSQL_NO_ENTRY;
    }

    int i = 0;
    DB_EXTERNAL_NUMBER *pTmp = NULL;
    
    pTmp = (DB_EXTERNAL_NUMBER *)malloc(rspData.resultCnt*sizeof(DB_EXTERNAL_NUMBER));
    memset(pTmp, 0x0, rspData.resultCnt*sizeof(DB_EXTERNAL_NUMBER));
    *count           = rspData.resultCnt;
    *pDbExternalNumber = pTmp;

    for(; i < rspData.resultCnt; i++)
    {
        DbAccessCommonGetValue(&rspData, 0+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->id,           0);
        DbAccessCommonGetValue(&rspData, 1+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->seid,         0);
        DbAccessCommonGetValue(&rspData, 2+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->eid,          0);
        DbAccessCommonGetValue(&rspData, 3+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->pub_name, sizeof(pTmp->pub_name));       
        DbAccessCommonGetValue(&rspData, 4+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->pub_number, sizeof(pTmp->pub_number));
        DbAccessCommonGetValue(&rspData, 5+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->area_code, sizeof(pTmp->area_code));
        DbAccessCommonGetValue(&rspData, 6+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->city, sizeof(pTmp->city));
        DbAccessCommonGetValue(&rspData, 7+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->username, sizeof(pTmp->username));       
        DbAccessCommonGetValue(&rspData, 8+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->password, sizeof(pTmp->password));
        DbAccessCommonGetValue(&rspData, 9+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->realm, sizeof(pTmp->realm));
        DbAccessCommonGetValue(&rspData,10+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->from_user, sizeof(pTmp->from_user));       
        DbAccessCommonGetValue(&rspData,11+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->from_domain, sizeof(pTmp->from_domain));
        DbAccessCommonGetValue(&rspData,12+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->extension, sizeof(pTmp->extension));
        DbAccessCommonGetValue(&rspData,13+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->proxy, sizeof(pTmp->proxy));
        DbAccessCommonGetValue(&rspData,14+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->register_proxy, sizeof(pTmp->register_proxy));

        DbAccessCommonGetValue(&rspData,15+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->expire_seconds, 0);
        DbAccessCommonGetValue(&rspData,16+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->is_register, 0);
        DbAccessCommonGetValue(&rspData,17+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->register_transport, sizeof(pTmp->register_transport));

        DbAccessCommonGetValue(&rspData,18+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->retry_seconds, 0);
        DbAccessCommonGetValue(&rspData,19+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->caller_id_in_from, 0);
        DbAccessCommonGetValue(&rspData,20+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->contact_params, sizeof(pTmp->contact_params));

        DbAccessCommonGetValue(&rspData,21+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->ping, 0);
        DbAccessCommonGetValue(&rspData,22+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->max_incall, 0);
        DbAccessCommonGetValue(&rspData,23+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->max_outcall, 0);
        DbAccessCommonGetValue(&rspData,24+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->max_call, 0);
        DbAccessCommonGetValue(&rspData,25+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->mode_type, 0);
        DbAccessCommonGetValue(&rspData,26+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->dtmf_type, 0);
        DbAccessCommonGetValue(&rspData,27+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->type, 0);
        DbAccessCommonGetValue(&rspData,28+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->call_permission, 0);
        DbAccessCommonGetValue(&rspData,29+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->change_flag, 0);
        DbAccessCommonGetValue(&rspData,30+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->attribute, 0);
        DbAccessCommonGetValue(&rspData,31+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->is_allow_outcall, 0);
        DbAccessCommonGetValue(&rspData,32+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->status, 0);
        DbAccessCommonGetValue(&rspData,33+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->disabled, 0);
        
        DbAccessCommonGetValue(&rspData,34+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->ivr_flow_id, 0);

        DbAccessCommonGetValue(&rspData,35+i*reqParam.readCnt, &len, DB_VALUE_INT, &pTmp->restrict_number, 0);
        DbAccessCommonGetValue(&rspData,36+i*reqParam.readCnt, &len, DB_VALUE_INT, &pTmp->restrict_time, 0);
        
        DbAccessCommonGetValue(&rspData,37+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->restrict_realtimestamp, 0);
        DbAccessCommonGetValue(&rspData,38+i*reqParam.readCnt, &len, DB_VALUE_INT, &pTmp->restrict_realnumber, 0);
        DbAccessCommonGetValue(&rspData,39+i*reqParam.readCnt, &len, DB_VALUE_INT, &pTmp->restrict_realtime, 0);

        pTmp++;
    }

    return 0;
}

int DbAccessExternalNumberGetByName(char *name, DB_EXTERNAL_NUMBER **pDbExternalNumber, int *count)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 26;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select id,seid,eid,pub_name,"
             "pub_number,area_code,city,"\
             "username,password,realm,from_user,from_domain,extension,proxy,register_proxy,"\
             "expire_seconds,register,register_transport,"
             "retry_seconds,caller_id_in_from,contact_params,extension_in_contact,"\
             "ping,max_incall,max_outcall,max_call,mode_type,dtmf_type,type,"\
             "call_permission,call_permission,attribute,"\
             "is_allow_outcall,status,disabled,ivr_flow_id,"\
             "restrict_number,restrict_time,restrict_realtimestamp,restrict_realnumber,restrict_realtime"\
             " from %s.fx_external_number where pub_name='%s'", 
             DB_DATABASE_NAME, name);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 0 >= rspData.resultCnt)
    {
        return DB_ERROR_CODE_MYSQL_NO_ENTRY;
    }

    int i = 0;
    DB_EXTERNAL_NUMBER *pTmp = NULL;
    
    pTmp = (DB_EXTERNAL_NUMBER *)malloc(rspData.resultCnt*sizeof(DB_EXTERNAL_NUMBER));
    memset(pTmp, 0x0, rspData.resultCnt*sizeof(DB_EXTERNAL_NUMBER));
    *count           = rspData.resultCnt;
    *pDbExternalNumber = pTmp;

    for(; i < rspData.resultCnt; i++)
    {
        DbAccessCommonGetValue(&rspData, 0+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->id,           0);
        DbAccessCommonGetValue(&rspData, 1+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->seid,         0);
        DbAccessCommonGetValue(&rspData, 2+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->eid,          0);
        DbAccessCommonGetValue(&rspData, 3+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->pub_name, sizeof(pTmp->pub_name));       
        DbAccessCommonGetValue(&rspData, 4+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->pub_number, sizeof(pTmp->pub_number));
        DbAccessCommonGetValue(&rspData, 5+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->area_code, sizeof(pTmp->area_code));
        DbAccessCommonGetValue(&rspData, 6+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->city, sizeof(pTmp->city));
        DbAccessCommonGetValue(&rspData, 7+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->username, sizeof(pTmp->username));       
        DbAccessCommonGetValue(&rspData, 8+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->password, sizeof(pTmp->password));
        DbAccessCommonGetValue(&rspData, 9+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->realm, sizeof(pTmp->realm));
        DbAccessCommonGetValue(&rspData,10+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->from_user, sizeof(pTmp->from_user));       
        DbAccessCommonGetValue(&rspData,11+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->from_domain, sizeof(pTmp->from_domain));
        DbAccessCommonGetValue(&rspData,12+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->extension, sizeof(pTmp->extension));
        DbAccessCommonGetValue(&rspData,13+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->proxy, sizeof(pTmp->proxy));
        DbAccessCommonGetValue(&rspData,14+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->register_proxy, sizeof(pTmp->register_proxy));

        DbAccessCommonGetValue(&rspData,15+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->expire_seconds, 0);
        DbAccessCommonGetValue(&rspData,16+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->is_register, 0);
        DbAccessCommonGetValue(&rspData,17+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->register_transport, sizeof(pTmp->register_transport));

        DbAccessCommonGetValue(&rspData,18+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->retry_seconds, 0);
        DbAccessCommonGetValue(&rspData,19+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->caller_id_in_from, 0);
        DbAccessCommonGetValue(&rspData,20+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->contact_params, sizeof(pTmp->contact_params));

        DbAccessCommonGetValue(&rspData,21+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->ping, 0);
        DbAccessCommonGetValue(&rspData,22+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->max_incall, 0);
        DbAccessCommonGetValue(&rspData,23+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->max_outcall, 0);
        DbAccessCommonGetValue(&rspData,24+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->max_call, 0);
        DbAccessCommonGetValue(&rspData,25+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->mode_type, 0);
        DbAccessCommonGetValue(&rspData,26+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->dtmf_type, 0);
        DbAccessCommonGetValue(&rspData,27+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->type, 0);
        DbAccessCommonGetValue(&rspData,28+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->call_permission, 0);
        DbAccessCommonGetValue(&rspData,29+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->change_flag, 0);
        DbAccessCommonGetValue(&rspData,30+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->attribute, 0);
        DbAccessCommonGetValue(&rspData,31+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->is_allow_outcall, 0);
        DbAccessCommonGetValue(&rspData,32+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->status, 0);
        DbAccessCommonGetValue(&rspData,33+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->disabled, 0);
        
        DbAccessCommonGetValue(&rspData,34+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->ivr_flow_id, 0);

        DbAccessCommonGetValue(&rspData,35+i*reqParam.readCnt, &len, DB_VALUE_INT, &pTmp->restrict_number, 0);
        DbAccessCommonGetValue(&rspData,36+i*reqParam.readCnt, &len, DB_VALUE_INT, &pTmp->restrict_time, 0);
        
        DbAccessCommonGetValue(&rspData,37+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->restrict_realtimestamp, 0);
        DbAccessCommonGetValue(&rspData,38+i*reqParam.readCnt, &len, DB_VALUE_INT, &pTmp->restrict_realnumber, 0);
        DbAccessCommonGetValue(&rspData,39+i*reqParam.readCnt, &len, DB_VALUE_INT, &pTmp->restrict_realtime, 0);

        pTmp++;
    }

    return 0;
}

int DbAccessGroupAccountGetByGid(unsigned long seid, unsigned long gid, DB_FX_ACCOUNT **pDbAccount, int *count)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 6;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select A.id,A.seid,A.eid,A.number,A.device_type,A.disabled "\
             "from %s.%s as A,%s.fx_group_account as B where A.seid=%lu and B.seid=%lu and B.uid=A.id and B.gid=%lu", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT, DB_DATABASE_NAME, seid, seid, gid);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 0 >= rspData.resultCnt)
    {
        return DB_ERROR_CODE_MYSQL_NO_ENTRY;
    }

    int i = 0;
    DB_FX_ACCOUNT *pTmp = NULL;
    
    pTmp = (DB_FX_ACCOUNT *)malloc(rspData.resultCnt*sizeof(DB_FX_ACCOUNT));
    memset(pTmp, 0x0, rspData.resultCnt*sizeof(DB_FX_ACCOUNT));
    *count           = rspData.resultCnt;
    *pDbAccount = pTmp;

    for(; i < rspData.resultCnt; i++)
    {
        DbAccessCommonGetValue(&rspData, 0+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->id,           0);
        DbAccessCommonGetValue(&rspData, 1+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->seid,         0);
        DbAccessCommonGetValue(&rspData, 2+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->eid,          0);
        DbAccessCommonGetValue(&rspData, 3+i*reqParam.readCnt, &len, DB_VALUE_STRING,        pTmp->number, sizeof(pTmp->number));      
        DbAccessCommonGetValue(&rspData, 4+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->device_type, 0);        
        DbAccessCommonGetValue(&rspData, 5+i*reqParam.readCnt, &len, DB_VALUE_INT,           &pTmp->disabled, 0);
        pTmp++;
    }

    return 0;
}

DATABASE_CLOUMN_NAME DBFxSuperEnterpriseColumns[] =
{
    { DB_FX_SUPER_ENTERPRISE_ID,              "id",   AUTO_DEFAULT_COLUMN },
    { DB_FX_SUPER_ENTERPRISE_NAME,            "name", 0 },    
    { DB_FX_SUPER_ENTERPRISE_STATUS,          "status", 0 },
    { DB_FX_SUPER_ENTERPRISE_CREATE_TIME,     "created_at", 0 },
    { DB_FX_SUPER_ENTERPRISE_UPDATE_TIME,     "updated_at", 0 },
};

int DbAccessSuperEnterpriseGet(DB_FX_SUPER_ENTERPRISE **pDbSuperEnterprise, int *count)
{
    BaseControl_REQUEST_PARAM      reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};
    char                       columns[DB_SQL_BUF_MAX_LEN] = {0};     

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt    = DB_FX_SUPER_ENTERPRISE_COLUMN_NUM;
    DbSqlColumnAssembling(columns,DBFxSuperEnterpriseColumns,DB_FX_SUPER_ENTERPRISE_COLUMN_NUM, TRUE);
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select %s from %s.%s", 
             columns, DB_DATABASE_NAME, DB_TABLE_NAME_FX_SUPER_ENTERPRISE);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 0 >= rspData.resultCnt)
    {
        return DB_ERROR_CODE_MYSQL_NO_ENTRY;
    }

    int i = 0;
    DB_FX_SUPER_ENTERPRISE *pTmp = NULL;
    
    pTmp = (DB_FX_SUPER_ENTERPRISE *)malloc(rspData.resultCnt*sizeof(DB_FX_SUPER_ENTERPRISE));
    memset(pTmp, 0x0, rspData.resultCnt*sizeof(DB_FX_SUPER_ENTERPRISE));
    *count           = rspData.resultCnt;
    *pDbSuperEnterprise = pTmp;

    for(; i < rspData.resultCnt; i++)
    {
        DbAccessCommonGetValue(&rspData, DB_FX_SUPER_ENTERPRISE_ID+i*reqParam.readCnt,          &len, DB_VALUE_UNSIGNED_LONG, &pTmp->id,           0);
        DbAccessCommonGetValue(&rspData, DB_FX_SUPER_ENTERPRISE_NAME+i*reqParam.readCnt,        &len, DB_VALUE_STRING,         pTmp->name, sizeof(pTmp->name));
        DbAccessCommonGetValue(&rspData, DB_FX_SUPER_ENTERPRISE_STATUS+i*reqParam.readCnt,      &len, DB_VALUE_INT, &pTmp->status,          0);
        DbAccessCommonGetValue(&rspData, DB_FX_SUPER_ENTERPRISE_CREATE_TIME+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG,&pTmp->createTime, 0);        
        DbAccessCommonGetValue(&rspData, DB_FX_SUPER_ENTERPRISE_UPDATE_TIME+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG,&pTmp->updateTime, 0);
        pTmp++;
    }

    return 0;
}

int DbAccessSuperEnterpriseGetById(DB_FX_SUPER_ENTERPRISE *pDbSuperEnterprise)
{
    BaseControl_REQUEST_PARAM      reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};
    char                       columns[DB_SQL_BUF_MAX_LEN] = {0};     

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt    = DB_FX_SUPER_ENTERPRISE_COLUMN_NUM;
    DbSqlColumnAssembling(columns,DBFxSuperEnterpriseColumns,DB_FX_SUPER_ENTERPRISE_COLUMN_NUM, TRUE);
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select %s from %s.%s where id=%lu", 
             columns, DB_DATABASE_NAME, DB_TABLE_NAME_FX_SUPER_ENTERPRISE, pDbSuperEnterprise->id);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }

    DbAccessCommonGetValue(&rspData, DB_FX_SUPER_ENTERPRISE_ID,          &len, DB_VALUE_UNSIGNED_LONG, &pDbSuperEnterprise->id,           0);
    DbAccessCommonGetValue(&rspData, DB_FX_SUPER_ENTERPRISE_NAME,        &len, DB_VALUE_STRING,        pDbSuperEnterprise->name, sizeof(pDbSuperEnterprise->name));
    DbAccessCommonGetValue(&rspData, DB_FX_SUPER_ENTERPRISE_STATUS,      &len, DB_VALUE_INT,           &pDbSuperEnterprise->status,          0);
    DbAccessCommonGetValue(&rspData, DB_FX_SUPER_ENTERPRISE_CREATE_TIME, &len, DB_VALUE_UNSIGNED_LONG, &pDbSuperEnterprise->createTime, 0);        
    DbAccessCommonGetValue(&rspData, DB_FX_SUPER_ENTERPRISE_UPDATE_TIME, &len, DB_VALUE_UNSIGNED_LONG, &pDbSuperEnterprise->updateTime, 0);

    return 0;
}

DATABASE_CLOUMN_NAME DBFxEnterpriseColumns[] =
{
    { DB_FX_ENTERPRISE_ID,              "id",         AUTO_DEFAULT_COLUMN },
    { DB_FX_ENTERPRISE_SEID,            "seid",       0 },
    { DB_FX_ENTERPRISE_NAME,            "name",       0 }, 
    { DB_FX_ENTERPRISE_APP_ID,          "app_id",     0 },
    { DB_FX_ENTERPRISE_APP_TOKEN,       "app_token",  0 },
    { DB_FX_ENTERPRISE_APP_NAME,        "app_name",   0 },
    { DB_FX_ENTERPRISE_APP_TYPE,        "app_type",   0 },
    { DB_FX_ENTERPRISE_APP_INDUSTRY,    "app_industry",         0 },
    { DB_FX_ENTERPRISE_APP_CALLBACK_URL,"app_callback_url",     0 },
    { DB_FX_ENTERPRISE_APP_CALLBACK_ID, "app_callback_Id",      0 },
    { DB_FX_ENTERPRISE_APP_CALLBACK_KEY,"app_callback_key",     0 },
    { DB_FX_ENTERPRISE_APP_CALLBACK_PROTO,"app_callBack_proto", 0 },  
    { DB_FX_ENTERPRISE_STATUS,          "status",     0 },
    { DB_FX_ENTERPRISE_CREATE_TIME,     "created_at", 0 },
    { DB_FX_ENTERPRISE_UPDATE_TIME,     "updated_at", 0 },
};

int DbAccessEnterpriseGetBySeid(unsigned long seid, DB_FX_ENTERPRISE **pDbEnterprise, int *count)
{
    BaseControl_REQUEST_PARAM      reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0, len = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};
    char                       columns[DB_SQL_BUF_MAX_LEN] = {0};     

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt    = DB_FX_ENTERPRISE_COLUMN_NUM;
    DbSqlColumnAssembling(columns,DBFxEnterpriseColumns,DB_FX_ENTERPRISE_COLUMN_NUM, TRUE);
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select %s from %s.%s where seid=%lu", 
             columns, DB_DATABASE_NAME, DB_TABLE_NAME_FX_ENTERPRISE, seid);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 0 >= rspData.resultCnt)
    {
        return DB_ERROR_CODE_MYSQL_NO_ENTRY;
    }

    int i = 0;
    DB_FX_ENTERPRISE *pTmp = NULL;
    
    pTmp = (DB_FX_ENTERPRISE *)malloc(rspData.resultCnt*sizeof(DB_FX_ENTERPRISE));
    memset(pTmp, 0x0, rspData.resultCnt*sizeof(DB_FX_ENTERPRISE));
    *count           = rspData.resultCnt;
    *pDbEnterprise = pTmp;

    for(; i < rspData.resultCnt; i++)
    {
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_ID+i*reqParam.readCnt,          &len, DB_VALUE_UNSIGNED_LONG, &pTmp->id,           0);
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_SEID+i*reqParam.readCnt,        &len, DB_VALUE_UNSIGNED_LONG, &pTmp->seid,         0);
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_NAME+i*reqParam.readCnt,        &len, DB_VALUE_STRING,        pTmp->name, sizeof(pTmp->name));
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_APP_ID+i*reqParam.readCnt,      &len, DB_VALUE_STRING,      pTmp->app_id, sizeof(pTmp->app_id));
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_APP_TOKEN+i*reqParam.readCnt,   &len, DB_VALUE_STRING,   pTmp->app_token, sizeof(pTmp->app_token));
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_APP_NAME+i*reqParam.readCnt,    &len, DB_VALUE_STRING,  pTmp->app_name, sizeof(pTmp->app_name));
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_APP_TYPE+i*reqParam.readCnt,    &len, DB_VALUE_INT,    &pTmp->app_type,          0);
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_APP_INDUSTRY+i*reqParam.readCnt,&len, DB_VALUE_INT,    &pTmp->app_industry,      0); 
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_APP_CALLBACK_URL+i*reqParam.readCnt, &len, DB_VALUE_STRING, pTmp->app_callback_url, sizeof(pTmp->app_callback_url));
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_APP_CALLBACK_ID+i*reqParam.readCnt,  &len, DB_VALUE_STRING, pTmp->app_callback_Id, sizeof(pTmp->app_callback_Id));
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_APP_CALLBACK_KEY+i*reqParam.readCnt,  &len, DB_VALUE_STRING,pTmp->app_callback_key, sizeof(pTmp->app_callback_key));
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_APP_CALLBACK_PROTO+i*reqParam.readCnt,&len, DB_VALUE_INT,   &pTmp->app_callBack_proto,0);
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_STATUS+i*reqParam.readCnt,      &len, DB_VALUE_INT,           &pTmp->status,          0);
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_CREATE_TIME+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->createTime, 0);        
        DbAccessCommonGetValue(&rspData, DB_FX_ENTERPRISE_UPDATE_TIME+i*reqParam.readCnt, &len, DB_VALUE_UNSIGNED_LONG, &pTmp->updateTime, 0);
        pTmp++;
    }

    return 0;
}

