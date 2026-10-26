#ifndef __INC_CM_HTTP_API_H__
#define __INC_CM_HTTP_API_H__

enum
{
    CM_HTTP_POST_DATA_NO_ERROR = 0,
    CM_HTTP_INVALID_ARGUMENTS = 1,
    CM_HTTP_ALLOC_FAILED,
    CM_HTTP_CURL_INIT_ERROR,
    CM_HTTP_CURL_REQUEST_ERROR,
    CM_HTTP_CM_HANDLE_ERROR,
    CM_HTTP_CONNECT_CM_FAILED = 5,
    CM_HTTP_NO_URL_CONFIG,

};

typedef struct __comm_http_resp__
{
    int     resp_code;
    char    *resp_content;
} CmHttpResp;

int ProcessSeatStateUploadHttp(char *url, const char *json_content, const char *source_mod, const char *key, const char *value);

int ProcessDynamicKeyGetHttp(char *url, const char *source_mod, const char *key, const char *value, CmHttpResp *rsp_content);

int ProcessVoiceUrlGetHttp(char *url, const char *source_mod, const char *key, const char *value);

int ProcessCallRecordUploadHttp(char *url, const char *json_content, const char *source_mod, const char *key, const char *value, CmHttpResp *rsp_content);

int ProcessCallConStatisUploadHttp(char *url, const char *json_content, const char *source_mod, const char *key, const char *value, CmHttpResp *rsp_content);

int ProcessCallControlHttpGetChargeAndxfer(char *url, const char *json_content, CmHttpResp *rsp_content);

int ProcessBatchCallHttpUpdateTaskStatus(char *url, unsigned long seid, unsigned long ccgeid, unsigned long task_id, int status, int duration,
                                                    const char *source_mod, const char *key, const char *value, 
                                                    CmHttpResp *rsp_content);

int ProcessBatchCallHttpUpdateJobStatus(
    char         *url,
    unsigned long seid,
    unsigned long ccgeid,
    unsigned long task_id,
    unsigned long job_id,
    int           status,
    const char   *source_mod,
    const char   *key,
    const char   *value, 
    CmHttpResp   *rsp_content);


//int ProcessCallControlHttpGetChargeAndxfer(char *url, const char *json_content, const char *source_mod, const char *key, const char *value, CmHttpResp *rsp_content);
#endif /* __INC_CM_HTTP_API_H__ */
