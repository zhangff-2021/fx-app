#ifndef __DATABASE_BASE_CONTROL_H__
#define __DATABASE_BASE_CONTROL_H__

#include "FxapiBaseDefinition.h"
#include "DbApi.h"

int DbReadBaseControl(MYSQL *pDb, 
						     char *db_name,
						     char *sql,
						     int   readCnt,
						     int  *count,
						     int  *rowLen,
						     char *result_buf);

int DbInsertBaseControlData(MYSQL *pDb, char *dbName, char *sql);

int DbExecuteBaseControlData(MYSQL *pDb, char *dbName, char *sql);

#endif
