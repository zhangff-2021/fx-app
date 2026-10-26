/*
 *  Header file for DbAccess function BaseControl: DbAccessBaseControlEncapsulation.h
 *  Should be included by DbAccessEncapsulation.h and DbAccessJsonParse.h.
 */
#ifndef __DB_ACCESS_BaseControl_ENCAPSULATION_H__
#define __DB_ACCESS_BaseControl_ENCAPSULATION_H__

#include "BaseDefinition.h"
#include "DatabaseBaseControl.h"

enum
{
    DB_BASE_CONTROL_TRANSATION_TYPE_COMMON       = 0,
    DB_BASE_CONTROL_TRANSATION_TYPE_GATEWAY_GET  = 1,

}BaseControlTransactionType;


typedef struct
{
    int           actionType;       
    int           actionSubType;  
    int           readCnt;      // == transaction type
	char          sql_buf[DB_SQL_BUF_MAX_LEN];
} BaseControl_REQUEST_PARAM;

typedef struct
{
    int           actionType;    
    int           actionSubType;  
    int           result;
} BaseControl_RESPONSE_DATA;

typedef struct
{
    int           actionType;
    int           actionSubType;
    int           result;
    unsigned long insert_id;
} BaseControlInsert_RESPONSE_DATA;

typedef struct
{
    int           actionType;    
    int           actionSubType;  
    int           resultCnt;                               // 结果个数
    int           rowLen[DB_SQL_READ_RESULT_ROW_NUM];      // 结果长度存储信息
	char          result_buf[DB_SQL_RESULT_BUF_MAX_LEN];   // 结果信息
} BaseControlRead_RESPONSE_DATA;

int DbChannelBaseControl(
int index, 
BaseControl_REQUEST_PARAM *reqParam, 
BaseControl_RESPONSE_DATA *rspData);


int DbServerChannelBaseControlParseRequestJson(char *request_data, char **src_data, int *src_len);
int DbServerChannelBaseControlCreateResponseJson(char *respond_data, char **ret_data, int *ret_len);

#endif

