/*
 *  Database Access Encapsulation Module: Client APIs
 */
#include <string.h>
#include <errno.h>

#include "BaseCommChannel.h"
#include "DbAccessEncapsulation.h"
#include "DbAccessJsonParse.h"


#define TYPE BASE_UNIX_SOCKET_CHANNEL_TYPE

int DbChannelConnectToServer(int index, DB_ACCESS_REQUEST_TYPE db_type, char *rjson,
                             DB_ACCESS_RESPONSE_DATA **response, int *resp_len)
{
    int ret, fd;
    char ServerId[1024];
    DB_ACCESS_REQUEST_DATA *request;
    int request_len;
    char *rdata = NULL;
    char *error_log = NULL;

    if(NULL == response || NULL == resp_len)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_CLIENT, "DbChannelClientToServer: Invalid Argument");
        return DB_ERROR_CODE_PARAMETER_ERROR;
    }

    if(NULL == rjson)
        return DB_ACCESS_ERROR_CODE_CREATE_REQUEST_JSON_FAILED;

    CrCreatServerId(index, ServerId, 1024, TRUE);
    fd = BaseCommChannelConnectWithErrorLog(ServerId, BASE_UNIX_SOCKET_CHANNEL_TYPE, &error_log);
    if(fd < 0)
    {
        ret = 0 - fd;
        if(error_log)
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, "### BaseChannelLog ###", "%s, errno: %d", error_log, ret);
        }
        else
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_CLIENT,
                        "DbChannelClientToServer: CommChannelConnect failed, errno: %d", ret);
        }
        return ret;
    }
    
    request_len = sizeof(DB_ACCESS_REQUEST_DATA) + strlen(rjson) + 1;
    request = (DB_ACCESS_REQUEST_DATA *)FxMalloc(request_len);
    if(request == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_CLIENT,
                    "DbChannelConnectToServer: FxMalloc failed");
        BaseCommChannelClose(fd); 
        return DB_ERROR_CODE_MEMORY_ALLOC_FAILED;
    }
    
    memset(request, 0, request_len);
    request->total_len = request_len;
    request->db_type = db_type;
    memcpy(request->request_data, rjson, strlen(rjson) + 1);

    FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_ENCAPSULATION_CLIENT,
                "Channel connected, fd=%d, request total_len: %ld, db_type: %d, content: %s",
                fd, request->total_len, request->db_type, request->request_data);

    error_log = NULL;
    ret = BaseCommChannelSendAndReceiveWithErrorLog(fd, (char *)request, request->total_len,
                                                        (char **)response, resp_len, &error_log);
    if(DB_RET_NO_ERROR != ret)
    {
        if(error_log)
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, "### BaseChannelLog ###", "%s, errno: %d", error_log, ret);
        }
        else
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_CLIENT,
                        "DbChannelConnectToServer: CommChannelSendAndReceive failed, ret=%d", ret);
        }
        BaseCommChannelClose(fd); 
        FREE_IF_NOT_NULL(request);
        return ret;
    }

    if(*response == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_CLIENT,
                    "DbChannelConnectToServer: CommChannelSendAndReceive, no response data!");
        BaseCommChannelClose(fd); 
        FREE_IF_NOT_NULL(request);
        return DB_ACCESS_ERROR_CODE_NO_RESPONSE_DATA;
    }
    
    if((*response)->total_len > sizeof(DB_ACCESS_RESPONSE_DATA))
        rdata = (char *)(*response)->response_data;
    FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_ENCAPSULATION_CLIENT,
                "Request total_len: %ld, db_type: %d, content: %s, "
                "response total_len: %ld, ret_code: %d, content: %s",
                request->total_len, request->db_type, request->request_data,
                (*response)->total_len, (*response)->ret_code, rdata);
    
    if(DB_RET_NO_ERROR != (*response)->ret_code)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, DB_ACCESS_ENCAPSULATION_CLIENT,
                    "Request total_len: %ld, db_type: %d, content: %s, "
                    "response total_len: %ld, ret_code: %d",
                    request->total_len, request->db_type, request->request_data,
                    (*response)->total_len, (*response)->ret_code);
    }
   
    BaseCommChannelClose(fd); 
    FREE_IF_NOT_NULL(request);
    return 0;
}


