#include "DatabaseBaseControl.h"

int DbReadBaseControl(MYSQL *pDb, 
						     char  *db_name,
						     char  *sql,
						     int    readCnt,
						     int   *count,
						     int   *rowLen,
						     char  *result_buf)
{
    int ret = 0, row_num = 0, i = 0, j = 0, sum = 0,len = 0;
    MYSQL_RES *res;
    MYSQL_ROW Row;
    
    FxDevDatabaseExecute(pDb, sql, ret);
    if(ret)
	{
		FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__,  "err SQL: %s",sql);
        return ret;
	}
    ret = DbMysqlGetTable(pDb, &res);
    if(ret)
	{
		FxDev_sys_log(LOG_LEVEL_ERROR, __FUNCTION__,  "get table failed");
        return ret;
	}

    row_num = mysql_num_rows(res);
    *count = row_num;

    if(row_num > 0)
    {
        for(i = 0; i < row_num; i++)
        {
            Row = mysql_fetch_row(res);
            if(!Row)
            {
                *count = i;
                break;
            }
            
            for(j = 0; j < readCnt; j++)
            {
                if(NULL != Row[j] && Row[j][0] != '\0')
                {
                    *(rowLen+sum) = snprintf(result_buf + len, 4095 -len, "%s" , Row[j]);
                    len          += *(rowLen+sum);
                }
                else
                {
                    *(rowLen+sum) = 0;
                }
                sum++;
            }
        }
    }

    *(rowLen+sum) = -1;

    DbMysqlFreeResult(res);
	return ret;
}


int DbInsertBaseControlData(MYSQL *pDb, char *dbName, char *sql)
{
    int                         ret                          = 0;
    
    if (pDb == NULL || dbName == NULL )
    {
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    FxDevDatabaseExecute(pDb, (char *)sql, ret);

    return ret;
}

int DbExecuteBaseControlData(MYSQL *pDb, char *dbName, char *sql)
{
    int                         ret                          = 0;
    
    if (pDb == NULL || dbName == NULL )
    {
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    FxDevDatabaseExecute(pDb, (char *)sql, ret);

    return ret;
}
