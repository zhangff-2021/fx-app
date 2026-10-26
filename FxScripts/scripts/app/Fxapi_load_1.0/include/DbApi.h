/*
 *  DbApi.h
 *  Base definition on database apis.
 */


#ifndef __INCLUDE_STATISTIC_DBAPI_H__
#define __INCLUDE_STATISTIC_DBAPI_H__

#ifndef _BSD_SOURCE
#define _BSD_SOURCE
#endif
#include "db_api.h"
#include "LogApi.h"
#include <string.h>
#include <stdio.h>


#define STATISTIC_DB_LOG_NAME    "DATABASE_API"

#define FxDevDatabaseExecute(pDb, sql_str, error_code) \
    do { \
        FxDev_database_log(LOG_LEVEL_DEBUG, "SQL: %s", sql_str); \
        error_code = DbMysqlExecute(pDb, sql_str); \
        if(error_code) { \
            FxDev_database_log(LOG_LEVEL_ERROR, \
                         "SQL ERROR: %s, SQL: %s", \
                         mysql_error(pDb), sql_str); \
        } \
    } while(0)

#define FxDevDatabaseExecuteNoLog(pDb, sql_str, error_code) \
    do { \
        error_code = DbMysqlExecute(pDb, sql_str); \
        if(error_code) { \
            FxDev_database_log(LOG_LEVEL_ERROR, \
                         "SQL ERROR: %s, SQL: %s", \
                         mysql_error(pDb), sql_str); \
        } \
    } while(0)

static inline int FxDevDatabaseCommit(MYSQL *pDb)
{
    int ret;
    FxDevDatabaseExecute(pDb, "COMMIT", ret);
    return ret;
}

static inline int FxDevDatabaseRollback(MYSQL *pDb)
{
    int ret;
    FxDevDatabaseExecute(pDb, "ROLLBACK", ret);
    return ret;
}

static inline int FxDevDatabaseTransaction(MYSQL *pDb)
{
    int ret;
    FxDevDatabaseExecute(pDb, "START TRANSACTION", ret);
    return ret;
}

static inline int FxDevDatabaseChooseDB(MYSQL *pDb, char *databaseName)
{
    int ret;
    char buf[128] = {0};
    if (NULL == databaseName)
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    sprintf(buf, "USE %s", databaseName);
    FxDevDatabaseExecute(pDb, buf, ret);

    return ret;
}

static inline int DbSingleGetReturnValue(int ret, int num)
{
    if(ret)
        return ret;
    if(num == 0)
        return DB_ERROR_CODE_MYSQL_NO_ENTRY;
    if(num > 1)
        return DB_ERROR_CODE_MYSQL_ENTRIES_ABNORMAL;
    return DB_RET_NO_ERROR;
}

static inline BOOL FxDevDbConnectionLost(int err_no)
{
    if( err_no == CR_SERVER_LOST || err_no == CR_SERVER_GONE_ERROR || 
        err_no == CR_CONN_HOST_ERROR || err_no == CR_CONNECTION_ERROR || 
        err_no == ER_SERVER_SHUTDOWN || err_no == CR_COMMANDS_OUT_OF_SYNC ) 
    {
        return TRUE;
    }

    return FALSE;
}

#include <time.h>
#define FxDevCheckDbConnection(pDb, bConnected, last_time, module_name) \
    do \
    { \
        if(bConnected && time(NULL) - last_time > DB_TIMEOUT) \
        { \
            int r; \
            int  resultCnt, rowLen[8]; \
            char result_buf[64] = {0}; \
            r = DbReadBaseControl(pDb, FX_DEV_RUNNING_DB_NAME, "select `value` from fx_config where `key`='version'", 1,  &resultCnt, &rowLen[0], result_buf);\
            if (r != DB_RET_NO_ERROR) \
            { \
                FxDev_sys_log(LOG_LEVEL_ERROR, module_name, "CheckDbConnect mysql DB failed"); \
            } \
            else \
            { \
                FxDev_sys_log(LOG_LEVEL_DEBUG, module_name, "version: %s", result_buf); \
            } \
            last_time = time(NULL); \
        } \
    } while(0)

#define MYSQL_CONNECT_PING(pDb) mysql_ping(pDb)



#define DATABSE_CLOUMN_NAME_MAX_LEN     128
#define AUTO_DEFAULT_COLUMN 0x0001
#define TIMESTAMP_COLUMN    0x0002
#define VIRTUAL_COLUMN      0x0004

typedef struct __Database_Cloumn_Name__
{
    int             seq;
    char   name[DATABSE_CLOUMN_NAME_MAX_LEN+1];
    int             type;
} DATABASE_CLOUMN_NAME;

static inline void DbSqlColumnAssembling(char *ColumnLine,
                                                  DATABASE_CLOUMN_NAME *ColumnName,
                                                  int num, BOOL ForSelectSql)
{
    int i;
    int len = 0;
    for(i=0; i<num; i++)
    {
        /* ����ʱ�Զ�ȡֵ���У����ٲ��� */
        if(!ForSelectSql && (ColumnName[i].type&(AUTO_DEFAULT_COLUMN|VIRTUAL_COLUMN)))
            continue;
        
        if(len > 0)
            len += sprintf(ColumnLine+len, ",");
        if(ForSelectSql && (ColumnName[i].type&TIMESTAMP_COLUMN))
            len += sprintf(ColumnLine+len, "UNIX_TIMESTAMP(%s)", ColumnName[i].name);
        else
            len += sprintf(ColumnLine+len, "`%s`", ColumnName[i].name);
    }
}

#endif
