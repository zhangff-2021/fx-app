/*
 *  Server source file for DbAccess function BaseControl: DbAccessBaseControl.c
 */
#include "DbAccessThread.h"
#include "DbAccessEncapsulation.h"
#include "DatabaseBaseControl.h"

typedef struct __db_transation_type_gateway_get__
{
    unsigned long id;
    char          name[128];    
    char          number[128];    
    int           callout_max_number;
} DB_TRANSATION_TYPE_GATEWAY_GET;

typedef struct __db_transation_type_gateway_concurrency_get__
{
    unsigned long id;  
    int           count;
} DB_TRANSATION_TYPE_GATEWAY_CONCURRENCY_GET;

int DbServerChannelBaseControl(MYSQL *pDb, char *src_data, char **ret_data, int *ret_len)
{
    int ret = 0, dataLen = 0;
    BaseControl_REQUEST_PARAM *request = (BaseControl_REQUEST_PARAM *)src_data;
    BaseControl_RESPONSE_DATA *rspData = NULL;

    if(NULL == pDb || NULL == request || NULL == ret_data || NULL == ret_len)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "Invalid parameter");
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    /* Add code for database access. */
    if (request->actionType == DB_ACCESS_ACTION_BASE_CONTROL_READ)
    {
        BaseControlRead_RESPONSE_DATA *read_rspData = FxMalloc(sizeof(BaseControlRead_RESPONSE_DATA));
        memset(read_rspData, 0, sizeof(BaseControlRead_RESPONSE_DATA));  
        read_rspData->actionType = request->actionType;         
        read_rspData->actionSubType = request->actionSubType; 
        ret = DbReadBaseControl(pDb, FX_DEV_RUNNING_DB_NAME, request->sql_buf, request->readCnt,
                                &read_rspData->resultCnt, &read_rspData->rowLen[0], read_rspData->result_buf);
        
        rspData = (BaseControl_RESPONSE_DATA *)read_rspData;
    }
    else if(request->actionType == DB_ACCESS_ACTION_BASE_CONTROL_TRANSACTION)
    {
        char *del = ";", *sav = NULL, *tmpSql = NULL;
        switch(request->actionSubType)
        {
            case DB_BASE_CONTROL_TRANSATION_TYPE_GATEWAY_GET:
            {
                MYSQL_RES *res;
                MYSQL_ROW Row;
                int i = 0, j = 0, k = 0, index = 0;

                int gateway_num = 0;
                DB_TRANSATION_TYPE_GATEWAY_GET *gateway = NULL;
                
                int gateway_concurrency_num = 0;
                DB_TRANSATION_TYPE_GATEWAY_CONCURRENCY_GET *gateway_concurrency = NULL;

                int gateway_useful_num = 0;
                DB_TRANSATION_TYPE_GATEWAY_GET *gateway_useful = NULL;

                char          tmpSqlBuf[1024] = {0};
                BaseControlRead_RESPONSE_DATA *read_rspData = FxMalloc(sizeof(BaseControlRead_RESPONSE_DATA));
                memset(read_rspData, 0, sizeof(BaseControlRead_RESPONSE_DATA));  
                read_rspData->actionType = request->actionType;         
                read_rspData->actionSubType = request->actionSubType; 

                /* 1. 获取gateway */
                FxDevDatabaseTransaction(pDb); 
                
                tmpSql = strtok_r(request->sql_buf, del, &sav);
                if(tmpSql == NULL)
                {                
                    goto on_rollback;
                }
    
                FxDevDatabaseExecute(pDb, tmpSql, ret);
                if(ret)
                {
                    goto on_rollback;
                }
                ret = DbMysqlGetTable(pDb, &res);
                if(ret)
                {
                    FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__,  "get table failed");
                    goto on_rollback;
                }

                if( (gateway_num = mysql_num_rows(res)) > 0)
                {
                    gateway = FxMalloc(gateway_num*sizeof(DB_TRANSATION_TYPE_GATEWAY_GET));
                    memset(gateway, 0x0, gateway_num*sizeof(DB_TRANSATION_TYPE_GATEWAY_GET));
                    for(i = 0; i < gateway_num; i++)
                    {
                        Row = mysql_fetch_row(res);
                        if(!Row)
                        {
                            gateway_num = i;
                            break;
                        }
                        
                        gateway[i].id = atol(Row[0]);
                        strncpy(gateway[i].name, Row[1], sizeof(gateway[i].name));                        
                        strncpy(gateway[i].number, Row[2], sizeof(gateway[i].number));
                        gateway[i].callout_max_number = atoi(Row[3]); 
                    }                
                }
                else
                {
                    FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__,  "get not use gateway, failed.");
                    DbMysqlFreeResult(res);
                    goto on_rollback;
                }

                if(gateway_num <= 0)
                {
                    FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__,  "get not use gateway, failed");
                    DbMysqlFreeResult(res);
                    goto on_rollback;
                }
                DbMysqlFreeResult(res);

                /* 2. 获取gateway concurrency */
                tmpSql = strtok_r(NULL, del, &sav);
                if(tmpSql == NULL)
                {
                    goto on_rollback;
                }

                FxDevDatabaseExecute(pDb, tmpSql, ret);
                if(ret)
                {
                    goto on_rollback;
                }
                ret = DbMysqlGetTable(pDb, &res);
                if(ret)
                {
                    FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__,  "get table failed, SQL: %s", tmpSql);
                    goto on_rollback;
                }

                if( (gateway_concurrency_num = mysql_num_rows(res)) > 0)
                {
                    gateway_concurrency = FxMalloc(gateway_concurrency_num*sizeof(DB_TRANSATION_TYPE_GATEWAY_CONCURRENCY_GET));
                    memset(gateway_concurrency, 0x0, gateway_concurrency_num*sizeof(DB_TRANSATION_TYPE_GATEWAY_CONCURRENCY_GET));
                    for(i = 0; i < gateway_concurrency_num; i++)
                    {
                        Row = mysql_fetch_row(res);
                        if(!Row)
                        {
                            gateway_concurrency_num = i;
                            break;
                        }
                        
                        gateway_concurrency[i].id = atol(Row[0]);
                        gateway_concurrency[i].count = atoi(Row[1]); 
                    }                
                }
                DbMysqlFreeResult(res);

                /* 3. 排除并发数超过的网关 */
                gateway_useful = FxMalloc(gateway_num*sizeof(DB_TRANSATION_TYPE_GATEWAY_GET));
                memset(gateway_useful, 0x0, gateway_num*sizeof(DB_TRANSATION_TYPE_GATEWAY_GET));

                for(i = 0; i < gateway_num; i++)
                {
                    for(j = 0; j < gateway_concurrency_num; j++)
                    {
                        if(gateway[i].id == gateway_concurrency[j].id)
                        {
                            if(gateway[i].callout_max_number > gateway_concurrency[j].count)
                            {
                                 memcpy(&gateway_useful[k], &gateway[i], sizeof(DB_TRANSATION_TYPE_GATEWAY_GET)); 
                                 k++;
                            }
                            break;
                        }
                    }

                    if(j == gateway_concurrency_num)
                    {
                        memcpy(&gateway_useful[k], &gateway[i], sizeof(DB_TRANSATION_TYPE_GATEWAY_GET)); 
                        k++;
                    }
                }

                gateway_useful_num = k;
                if(gateway_useful_num <= 0)
                {
                    FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__,  "get not useful gateway");
                    goto on_rollback;
                }

                /* 4. 随机获取网关 */
                srand(time(NULL) + rand()); 
                index = rand() % gateway_useful_num;

                FxDev_sys_log(LOG_LEVEL_DEBUG, __FUNCTION__,  "get gateway %lu, %s, %s success", 
                              gateway_useful[index].id, gateway_useful[index].name, gateway_useful[index].number);

                 
                /* 5. update restrict_count=restrict_count+1 */
                tmpSql = strtok_r(NULL, del, &sav);
                if(tmpSql == NULL)
                {
                    goto on_rollback;
                }

                snprintf(tmpSqlBuf, sizeof(tmpSqlBuf), tmpSql, gateway_useful[index].id);

                FxDevDatabaseExecute(pDb, tmpSqlBuf, ret);
                if(ret)
                {
                    goto on_rollback;
                }

                tmpSql = strtok_r(NULL, del, &sav);
                if(tmpSql == NULL)
                {
                    goto on_rollback;
                }

                snprintf(tmpSqlBuf, sizeof(tmpSqlBuf), tmpSql, gateway_useful[index].id);

                if(0 == DbMysqlAffectedResult(pDb))
                {
                    FxDevDatabaseExecute(pDb, tmpSqlBuf, ret);
                    if(ret)
                    {
                        goto on_rollback;
                    }                    
                }

                /* 6. insert into fx_gateway_concurrency(seid, eid, gwid, session_id, call_index, call_timeout_timestamp) */
                tmpSql = strtok_r(NULL, del, &sav);
                if(tmpSql == NULL)
                {
                    goto on_rollback;
                }

                snprintf(tmpSqlBuf, sizeof(tmpSqlBuf), tmpSql, gateway_useful[index].id);
                FxDevDatabaseExecute(pDb, tmpSqlBuf, ret);
                if(ret)
                {
                    goto on_rollback;
                } 
                    
                ret = FxDevDatabaseCommit(pDb);
                if (ret)
                {
                    FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__,  "EmicDatabaseCommit failed.ret:%d",ret);
                    goto on_rollback;
                }

                read_rspData->resultCnt = 1;
                read_rspData->rowLen[0] = snprintf(read_rspData->result_buf,sizeof(read_rspData->result_buf),"%lu",gateway_useful[index].id);
                read_rspData->rowLen[1] = snprintf(read_rspData->result_buf+read_rspData->rowLen[0],
                                                   sizeof(read_rspData->result_buf)-read_rspData->rowLen[0],"%s",gateway_useful[index].name);
                read_rspData->rowLen[2] = snprintf(read_rspData->result_buf+read_rspData->rowLen[0]+read_rspData->rowLen[1],
                                                   sizeof(read_rspData->result_buf)-read_rspData->rowLen[0]-read_rspData->rowLen[1],"%s",gateway_useful[index].number);

                read_rspData->rowLen[3] = -1;
                goto on_return;

on_rollback:
                read_rspData->resultCnt = 0;                    
                read_rspData->rowLen[0] = -1;
                FxDevDatabaseRollback(pDb);
                
on_return:
                rspData = (BaseControl_RESPONSE_DATA *)read_rspData;                
                FREE_IF_NOT_NULL(gateway);                
                FREE_IF_NOT_NULL(gateway_concurrency);
                FREE_IF_NOT_NULL(gateway_useful);
                break;
            }
            default:
            {    
                rspData = FxMalloc(sizeof(BaseControl_RESPONSE_DATA));
                memset(rspData, 0, sizeof(BaseControl_RESPONSE_DATA));
                rspData->actionType = request->actionType; 
                rspData->actionSubType = request->actionSubType; 
            
                FxDevDatabaseTransaction(pDb);

                tmpSql = strtok_r(request->sql_buf, del, &sav);
                while(tmpSql != NULL)
                {
                    ret = DbExecuteBaseControlData(pDb, FX_DEV_RUNNING_DB_NAME, tmpSql);
                    if(DB_RET_NO_ERROR != ret)
                    {
                        break;    
                    }
                    tmpSql = strtok_r(NULL, del, &sav);
                }
                if( DB_RET_NO_ERROR != ret )
                {
                    FxDevDatabaseRollback(pDb);
                }
                else
                {
                    FxDevDatabaseCommit(pDb);
                }                
                rspData->result = ret;
                break;
            }
        }
    }
    else if (request->actionType == DB_ACCESS_ACTION_BASE_CONTROL_INSERT)
    {
        rspData = FxMalloc(sizeof(BaseControl_RESPONSE_DATA));
        memset(rspData, 0, sizeof(BaseControl_RESPONSE_DATA));
        rspData->actionType = request->actionType; 
        rspData->actionSubType = request->actionSubType; 

        ret = DbExecuteBaseControlData(pDb, FX_DEV_RUNNING_DB_NAME, request->sql_buf);
        rspData->result = ret;
    }
	else
	{
        rspData = FxMalloc(sizeof(BaseControl_RESPONSE_DATA));
        memset(rspData, 0, sizeof(BaseControl_RESPONSE_DATA));
        rspData->actionType = request->actionType; 
        rspData->actionSubType = request->actionSubType; 

        ret = DbExecuteBaseControlData(pDb, FX_DEV_RUNNING_DB_NAME, request->sql_buf);
        rspData->result = ret;
	}

    /* Add code for database access, end */

    /* set ret_data and ret_len value, if no response, they call be all NULL */
    *ret_data = (char *)rspData;
    *ret_len = dataLen;

    return ret;
}

