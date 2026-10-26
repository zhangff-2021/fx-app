/*
 *  Source file for DbAccess function BaseControl: DbAccessBaseControlEncapsulation.c
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "BaseCommChannel.h"
#include "DbAccessEncapsulation.h"
#include "DbAccessJsonParse.h"
#include "DbAccessBaseControlEncapsulation.h"

/*  1) Static functon for Client request data encapsuation(json) */
static int DbClientChannelBaseControlRequestJson(BaseControl_REQUEST_PARAM *param, char **request_json)
{
    char *string = NULL;
    struct json_object *request_object = NULL;

    if(NULL == param || NULL == request_json) 
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "Invalid argument");
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    request_object = (struct json_object *)json_object_new_object();
    if (NULL == request_object)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "json_object_new_object error");
        return DB_ACCESS_ERROR_CODE_CREATE_REQUEST_JSON_FAILED;
    }

    /* Add detailed data into request_object here */
	json_object_object_add(request_object, "actionType", json_object_new_int(param->actionType));	
	json_object_object_add(request_object, "actionSubType", json_object_new_int(param->actionSubType));	
    json_object_object_add(request_object, "readCnt", json_object_new_int(param->readCnt));
    json_object_object_add(request_object, "sql_buf", json_object_new_string(param->sql_buf));
    
    /* Add detailed data into request_object, end */
    
    string = FxStrdup(json_object_to_json_string(request_object));
    if(NULL == string)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "FxStrdup error");
        json_object_put(request_object);
        return DB_ERROR_CODE_MEMORY_ALLOC_FAILED;
    }

    FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_JSON_PRASE, "DbClientChannelBaseControlRequestJson : %s", string);
    *request_json = string;
    json_object_put(request_object);
    return 0;
}

/*  2) Static function for response data parsing, if no json response returned, it is useless. */
static int DbClientChannelBaseControlParseResponseJson(
char *response_data, 
BaseControl_RESPONSE_DATA *rspData)
{
    struct json_object *respond_object = NULL;

    if(NULL == response_data || NULL == rspData)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "Invalid argument");
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_JSON_PRASE, "DbClientChannelBaseControlParseResponseJson : %s", response_data);
    respond_object = (struct json_object *)json_tokener_parse(response_data);
    if (NULL == respond_object)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "json_tokener_parse error: %s", response_data);
        return DB_ACCESS_ERROR_CODE_RESPONSE_JSON_INVALID;
    }

    /* Parse response detail here. */
    rspData->actionType = json_object_get_int(json_object_object_get(respond_object, "actionType"));    
    rspData->actionSubType = json_object_get_int(json_object_object_get(respond_object, "actionSubType"));
    if (rspData->actionType == DB_ACCESS_ACTION_BASE_CONTROL_READ ||
        (rspData->actionType == DB_ACCESS_ACTION_BASE_CONTROL_TRANSACTION && DB_BASE_CONTROL_TRANSATION_TYPE_GATEWAY_GET == rspData->actionSubType))
    {
        BaseControlRead_RESPONSE_DATA *read_rspData = (BaseControlRead_RESPONSE_DATA *)rspData;
            
        read_rspData->resultCnt = json_object_get_int(json_object_object_get(respond_object, "resultCnt"));

        char rowList[DB_SQL_BUF_MAX_LEN] = {0};
        char *delim = ",", *p = NULL, *sav = NULL;
        int  i = 0;

        Fx_strncpy(rowList,
                    json_object_get_string(json_object_object_get(respond_object, "rowList")),
                    DB_SQL_BUF_MAX_LEN);
        p = strtok_r(rowList, delim, &sav);
        while( NULL != p )
        {
            read_rspData->rowLen[i++] = atoi(p);      
            p = strtok_r(NULL, delim, &sav);
        }    

        Fx_strncpy(read_rspData->result_buf,
                    json_object_get_string(json_object_object_get(respond_object, "result_buf")),
                    DB_SQL_RESULT_BUF_MAX_LEN);
    }
	else
    {
        rspData->result = json_object_get_int(json_object_object_get(respond_object, "result"));
    }
    /* Parse response detail, end */

    json_object_put(respond_object);
    return 0;
}

/*  3) DbChannel Api function called by other modules. */
int DbChannelBaseControl(
int index, 
BaseControl_REQUEST_PARAM *reqParam, 
BaseControl_RESPONSE_DATA *rspData)
{
    int ret;
    int response_len = 0;
    char *request_json = NULL;
    DB_ACCESS_RESPONSE_DATA *response = NULL;

    /* Check input/output parameter and create request param here. */
    if( NULL == rspData )
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "Invalid argument");
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    /* Check input/output parameter create request param. end */

    ret = DbClientChannelBaseControlRequestJson(reqParam, &request_json);
    if(0 != ret)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_CLIENT,
                    "DbClientChannelBaseControlRequestJson failed, ret=%d", ret);
        return ret;
    }

    ret = DbChannelConnectToServer(index, DB_ACCESS_TYPE_BaseControl,
                                   request_json, &response, &response_len);
    if(ret == DB_RET_NO_ERROR)
    {
        ret = response->ret_code;
#if 1
        /* Parse response data here if it exists */
        if(response->ret_code == DB_RET_NO_ERROR)
        {
            ret = DbClientChannelBaseControlParseResponseJson((char *)response->response_data, rspData);
            if(ret != DB_RET_NO_ERROR)
            {
                FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_CLIENT,
                            "DbClientChannelBaseControlParseResponseJson, ret=%d", ret);
            }
        }
		else
		{
			FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_CLIENT,
                            "DbClientChannelBaseControlParseResponseJson, ret=%d", ret);
		}
#endif
    }

    FREE_IF_NOT_NULL(request_json);
    FREE_IF_NOT_NULL(response);
    return ret;
}

/*  4) Request data parsing function in server end. */
int DbServerChannelBaseControlParseRequestJson(char *request_data, char **src_data, int *src_len)
{
    //int ret = 0;
    //char *string = NULL;
    struct json_object *request_object = NULL;
    //struct json_object *obj = NULL;
    BaseControl_REQUEST_PARAM *param = NULL;

    if(NULL == request_data || NULL == src_data || NULL == src_len)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "Invalid argument");
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_JSON_PRASE, "DbServerChannelBaseControlParseRequestJson : %s", request_data);
    param = (BaseControl_REQUEST_PARAM *)FxMalloc(sizeof(BaseControl_REQUEST_PARAM));
    if (NULL == param)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "FxMalloc failed");
        return DB_ERROR_CODE_MEMORY_ALLOC_FAILED;
    }

    request_object = json_tokener_parse(request_data);
    if (NULL == request_object)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "json_tokener_parse error: %s", request_data);
        FREE_IF_NOT_NULL(param);
        return DB_ACCESS_ERROR_CODE_REQUEST_JSON_INVALID;
    }

    /* Parse request detail here. */
    param->actionType = json_object_get_int(json_object_object_get(request_object, "actionType")); 
    param->actionSubType = json_object_get_int(json_object_object_get(request_object, "actionSubType"));
    param->readCnt = json_object_get_int(json_object_object_get(request_object, "readCnt"));
    Fx_strncpy(param->sql_buf,
                json_object_get_string(json_object_object_get(request_object, "sql_buf")),
                DB_SQL_BUF_MAX_LEN);

    /* Parse request detail, end */

    *src_data = (char *)param;
    *src_len = sizeof(BaseControl_REQUEST_PARAM);
    json_object_put(request_object);
    return 0;
}

/*  5) Server Response Json Encap function, if no response data returned, it is useless */
int DbServerChannelBaseControlCreateResponseJson(char *respond_data, char **ret_data, int *ret_len)
{
    struct json_object *respond_object = NULL;
    BaseControlRead_RESPONSE_DATA *rspData = (BaseControlRead_RESPONSE_DATA *)respond_data;

    if(NULL == respond_data || NULL == ret_data || NULL ==ret_len)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "Invalid argument");
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }

    respond_object = (struct json_object *)json_object_new_object();
    if(NULL == respond_object)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "json_object_new_object  error");
        return DB_ACCESS_ERROR_CODE_CREATE_RESPONSE_JSON_FAILED;
    }

    /* Add sub-objects into respond_object from respond_data here. */
    json_object_object_add(respond_object, "actionType", json_object_new_int(rspData->actionType));    
    json_object_object_add(respond_object, "actionSubType", json_object_new_int(rspData->actionSubType));
    if (rspData->actionType == DB_ACCESS_ACTION_BASE_CONTROL_READ ||
        (rspData->actionType == DB_ACCESS_ACTION_BASE_CONTROL_TRANSACTION && DB_BASE_CONTROL_TRANSATION_TYPE_GATEWAY_GET == rspData->actionSubType))
    {
        json_object_object_add(respond_object, "resultCnt", json_object_new_int(rspData->resultCnt));

        char rowList[DB_SQL_BUF_MAX_LEN] = {0};
        int i = 0, len = 0;
        while(rspData->rowLen[i] != -1)
        {               
            len += snprintf(rowList+len, DB_SQL_BUF_MAX_LEN-len, "%d,", rspData->rowLen[i]);
            i++;
        }
        rspData->rowLen[len] = '\0';
        json_object_object_add(respond_object, "rowList", json_object_new_string(rowList));
        json_object_object_add(respond_object, "result_buf", json_object_new_string(rspData->result_buf));
    }
    /*else if (rspData->actionType == DB_ACCESS_ACTION_BASE_CONTROL_INSERT)
    {
        BaseControlInsert_RESPONSE_DATA *tmp_rspData = (BaseControlInsert_RESPONSE_DATA *)respond_data;
        json_object_object_add(respond_object, "result", json_object_new_int(tmp_rspData->result));
        json_object_object_add(respond_object, "insert_id", json_object_new_int64(tmp_rspData->insert_id));
    }*/
    else
    {
        BaseControl_RESPONSE_DATA *tmp_rspData = (BaseControl_RESPONSE_DATA *)respond_data;
        json_object_object_add(respond_object, "result", json_object_new_int(tmp_rspData->result));
    }

    /* Add sub-objects into respond_object from respond_data, end. */

    *ret_data = FxStrdup(json_object_to_json_string(respond_object));
    if(NULL == *ret_data) 
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "FxStrdup  error");
        json_object_put(respond_object);
        return DB_ERROR_CODE_MEMORY_ALLOC_FAILED;
    }

    FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_JSON_PRASE, "DbServerChannelCcTalkPubAccountCreateResponseJson : %s", *ret_data);
    *ret_len  = strlen(*ret_data) + 1;
    json_object_put(respond_object);
    return 0;
}

