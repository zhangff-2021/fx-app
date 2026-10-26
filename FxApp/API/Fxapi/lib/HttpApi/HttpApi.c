#include <string.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "json-c/json_object.h"
#include "http_client_api.h"
#include "LogApi.h"
#include "MemoryAllocFunctionDefinition.h"
#include "FxapiBaseDefinition.h"
#include "HttpApi.h"

#define CM_HTTP_API_MOD       "CmHttpApi"

static struct curl_slist *GenSsuHeaderList(char *file_path, const char *src_mod, const char *key_name, const char *key_value)
{
    struct curl_slist *header_list = NULL;
    char source[64] = { 0 }, auth_type[64] = { 0 }, timestamp[32] = { 0 }, nonce[32] = { 0 }, nonce_src[32] = { 0 },
         keyname[128] = { 0 }, signature[128] = { 0 }, md5_str[64] = { 0 }, shr256_str[128] = { 0 }, temp_str[512] = { 0 };
    time_t cur_time = time(NULL);

    gen_rand_str(nonce_src, 10);
    FxGetFileMd5HexString(file_path, md5_str);
    sprintf(temp_str,
            "auth-type=%s&keyname=%s&nonce=%s&source=%s&state=%s&timestamp=%lu&signatureKey=%s",
            "signature", key_name, nonce_src, src_mod, md5_str, cur_time, key_value);
    FxGetSha256HexString((unsigned char *)temp_str, shr256_str);
    str_to_upr(shr256_str);

    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,
                                 "md5_str:%s, temp_str:%s, shr256_str:%s",
                                 md5_str, temp_str, shr256_str);

    snprintf(source, sizeof(source), "source:%s", src_mod);
    snprintf(auth_type, sizeof(auth_type), "auth-type:%s", "signature");
    snprintf(timestamp, sizeof(timestamp), "timestamp:%lu", cur_time);
    snprintf(nonce, sizeof(nonce), "nonce:%s", nonce_src);
    snprintf(keyname, sizeof(keyname), "keyname:%s", key_name);
    snprintf(signature, sizeof(signature), "signature:%s", shr256_str);

    header_list = curl_slist_append(header_list, source);
    header_list = curl_slist_append(header_list, auth_type);
    header_list = curl_slist_append(header_list, timestamp);
    header_list = curl_slist_append(header_list, nonce);
    header_list = curl_slist_append(header_list, keyname);
    header_list = curl_slist_append(header_list, signature);
    header_list = curl_slist_append(header_list, "Content-Type: multipart/form-data");

    return header_list;
}

static int gen_temp_file(const char *content, const char *mod_name, char *file_name)
{
    char _str[16] = { 0 };
    FILE *fp = NULL;

    memset(file_name, 0, 128);

    gen_rand_str(_str, 10);
    sprintf(file_name, "./%s_%u_%s", mod_name, (unsigned int)pthread_self(), _str);
    fp = fopen(file_name, "w+");
    if (fp == NULL){
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "open %s failed, %s", file_name, strerror(errno));
        return -1;
    }

    fwrite(content, strlen(content), 1,fp);
    fflush(fp);
    fclose(fp);

    return 0;
}

int ProcessSeatStateUploadHttp(char *url, const char *json_content, const char *source_mod, const char *key, const char *value)
{
    CURL *curl = NULL;
    struct curl_slist *header_list = NULL;
    HTTP_RESPONSE_HEADER header_data = {0};
    HTTP_RESPONSE response_data = {0};
    HTTP_POST *post = NULL;
    char file_path[64] = { 0 };
    int ret = CM_HTTP_POST_DATA_NO_ERROR;

    if (NULL == url || NULL == json_content)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.");
        return CM_HTTP_INVALID_ARGUMENTS;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientInitHandle failed.");
        return CM_HTTP_CURL_INIT_ERROR;
    }

    gen_temp_file(json_content, "ssu", file_path);
    header_list = GenSsuHeaderList(file_path, source_mod, key, value);

    post = MakeHttpPost_2(file_path, "state");
    ret = HttpClientPostFileRequestWithSelfDefHeader( curl,
                                                      (unsigned char *)url,
                                                      10L,
                                                      (char *)header_list,
                                                      post,
                                                      &header_data,
                                                      &response_data,
                                                      OnHttpResponseData);
    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,
                                "ssu upload http return : %d,\nhttp status: %ld, http content:%s",
                                ret, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)

    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientPostFileRequestWithSelfDefHeader failed:%d", ret);
        (ret < 0) ? (ret = CM_HTTP_CURL_REQUEST_ERROR) : (ret = CM_HTTP_CONNECT_CM_FAILED);
        goto __exit;
    }

__exit:
    unlink(file_path);
    FREE_IF_NOT_NULL(response_data.content);
    return ret;
}

static struct curl_slist *GenDynamicKeyGetHeaderList(const char *src_mod, const char *key_name, const char *key_value)
{
    struct curl_slist *header_list = NULL;
    char source[64] = { 0 }, auth_type[64] = { 0 }, timestamp[32] = { 0 }, nonce[32] = { 0 }, nonce_src[32] = { 0 },
         keyname[128] = { 0 }, signature[128] = { 0 }, shr256_str[128] = { 0 }, temp_str[512] = { 0 };
    time_t cur_time = time(NULL);

    gen_rand_str(nonce_src, 10);

    /* 不同接口拼接字符串的key值顺序可能不同，需要重新组织 */
    sprintf(temp_str,
            "auth-type=%s&keyname=%s&nonce=%s&source=%s&timestamp=%lu&signatureKey=%s",
            "signature", key_name, nonce_src, src_mod, cur_time, key_value);
    FxGetSha256HexString((unsigned char *)temp_str, shr256_str);
    str_to_upr(shr256_str);

    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,"temp_str:%s, shr256_str:%s\n", temp_str, shr256_str);

    snprintf(source, sizeof(source), "source:%s", src_mod);
    snprintf(auth_type, sizeof(auth_type), "auth-type:%s", "signature");
    snprintf(timestamp, sizeof(timestamp), "timestamp:%lu", cur_time);
    snprintf(nonce, sizeof(nonce), "nonce:%s", nonce_src);
    snprintf(keyname, sizeof(keyname), "keyname:%s", key_name);
    snprintf(signature, sizeof(signature), "signature:%s", shr256_str);

    header_list = curl_slist_append(header_list, source);
    header_list = curl_slist_append(header_list, auth_type);
    header_list = curl_slist_append(header_list, timestamp);
    header_list = curl_slist_append(header_list, nonce);
    header_list = curl_slist_append(header_list, keyname);
    header_list = curl_slist_append(header_list, signature);
    header_list = curl_slist_append(header_list, "Content-Type: multipart/form-data");

    return header_list;
}

int ProcessDynamicKeyGetHttp(char *url, const char *source_mod, const char *key, const char *value, CmHttpResp *rsp_content)
{
    CURL *curl = NULL;
    struct curl_slist *header_list = NULL;
    HTTP_RESPONSE_HEADER header_data = {0};
    HTTP_RESPONSE response_data = {0};
    HTTP_POST *post = NULL;
    int ret = 0;

    if (NULL == url || NULL == source_mod || NULL == key || NULL == value)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.\n");
        return -1;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD,"HttpClientInitHandle failed.\n");
        return -2;
    }

    header_list = GenDynamicKeyGetHeaderList( source_mod, key, value);

    ret = HttpClientPostRequestWithSelfDefinedHeader( curl,
                                                      (unsigned char *)url,
                                                      NULL,
                                                      (char *)header_list,
                                                      (char *)post,
                                                      10L,
                                                      &header_data,
                                                      &response_data,
                                                      OnHttpResponseData);
    FxDevLog(LOG_LEVEL_INFO, CM_HTTP_API_MOD, "dynamic key get http return : %d,\nhttp status: %ld, http content:%s\n",
                                ret, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientPostRequestWithSelfDefinedHeader failed:%d\n", ret);
        (ret < 0) ? (ret = -3) : (ret = -5);
        goto __exit;
    }
    rsp_content->resp_code = header_data.response_code;
    rsp_content->resp_content = FxStrdup((const char *)response_data.content);

__exit:
    FREE_IF_NOT_NULL(response_data.content);

    return ret;
}

static struct curl_slist *GenVoiceGetHeaderList(const char *src_mod, const char *key_name, const char *key_value)
{
    struct curl_slist *header_list = NULL;
    char source[64] = { 0 }, auth_type[64] = { 0 }, timestamp[32] = { 0 }, nonce[32] = { 0 }, nonce_src[32] = { 0 },
         keyname[128] = { 0 }, signature[128] = { 0 }, shr256_str[128] = { 0 }, temp_str[512] = { 0 };
    time_t cur_time = time(NULL);

    gen_rand_str(nonce_src, 10);

    /* 不同接口拼接字符串的key值顺序可能不同，需要重新组织 */
    sprintf(temp_str,
            "auth-type=%s&keyname=%s&nonce=%s&source=%s&timestamp=%lu&signatureKey=%s",
            "signature", key_name, nonce_src, src_mod, cur_time, key_value);
    FxGetSha256HexString((unsigned char *)temp_str, shr256_str);
    str_to_upr(shr256_str);

    FxDevLog(LOG_LEVEL_INFO, CM_HTTP_API_MOD, "temp_str:%s, shr256_str:%s\n", temp_str, shr256_str);

    snprintf(source, sizeof(source), "source:%s", src_mod);
    snprintf(auth_type, sizeof(auth_type), "auth-type:%s", "signature");
    snprintf(timestamp, sizeof(timestamp), "timestamp:%lu", cur_time);
    snprintf(nonce, sizeof(nonce), "nonce:%s", nonce_src);
    snprintf(keyname, sizeof(keyname), "keyname:%s", key_name);
    snprintf(signature, sizeof(signature), "signature:%s", shr256_str);

    header_list = curl_slist_append(header_list, source);
    header_list = curl_slist_append(header_list, auth_type);
    header_list = curl_slist_append(header_list, timestamp);
    header_list = curl_slist_append(header_list, nonce);
    header_list = curl_slist_append(header_list, keyname);
    header_list = curl_slist_append(header_list, signature);
    header_list = curl_slist_append(header_list, "Content-Type: multipart/form-data");

    return header_list;
}

int ProcessVoiceUrlGetHttp(char *url, const char *source_mod, const char *key, const char *value)
{
    CURL *curl = NULL;
    struct curl_slist *header_list = NULL;
    HTTP_RESPONSE_HEADER header_data = {0};
    HTTP_RESPONSE response_data = {0};
    int ret = 0;

    if (NULL == url || NULL == source_mod || NULL == key || NULL == value)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.\n");
        return -1;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientInitHandle failed.\n");
        return -2;
    }

    header_list = GenVoiceGetHeaderList(source_mod, key, value);

    ret = HttpClientGetRequestWithSelfDefHeader(curl,
                                                (unsigned char *)url,
                                                (char *)header_list,
                                                10L,
                                                &header_data,
                                                &response_data,
                                                OnHttpResponseData);
    FxDevLog(LOG_LEVEL_INFO, CM_HTTP_API_MOD, "voice get http return : %d,\nhttp status: %ld, http content:%s\n",
                                ret, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientGetRequestWithSelfDefHeader failed:%d\n", ret);
        (ret < 0) ? (ret = -3) : (ret = -5);
        goto __exit;
    }

__exit:
    FREE_IF_NOT_NULL(response_data.content);
    return ret;
}

static struct curl_slist *GenCallRecordUploadHeaderList(const char *file_path, const char *src_mod, const char *key_name, const char *key_value)
{
    struct curl_slist *header_list = NULL;
    char source[64] = { 0 }, auth_type[64] = { 0 }, timestamp[32] = { 0 }, nonce[32] = { 0 }, nonce_src[32] = { 0 },
         keyname[128] = { 0 }, signature[128] = { 0 }, md5_str[64] = { 0 },shr256_str[128] = { 0 }, temp_str[512] = { 0 };
    time_t cur_time = time(NULL);

    gen_rand_str(nonce_src, 10);
    FxGetFileMd5HexString(file_path, md5_str);

    /* 不同接口拼接字符串的key值顺序可能不同，需要重新组织 */
    sprintf(temp_str,
            "auth-type=%s&call_record=%s&keyname=%s&nonce=%s&source=%s&timestamp=%lu&signatureKey=%s",
            "signature", md5_str, key_name, nonce_src, src_mod, cur_time, key_value);

    FxGetSha256HexString((const char *)temp_str, shr256_str);
    str_to_upr(shr256_str);

    FxDevLog(LOG_LEVEL_INFO, CM_HTTP_API_MOD, "temp_str:%s, shr256_str:%s\n", temp_str, shr256_str);

    snprintf(source, sizeof(source), "source:%s", src_mod);
    snprintf(auth_type, sizeof(auth_type), "auth-type:%s", "signature");
    snprintf(timestamp, sizeof(timestamp), "timestamp:%lu", cur_time);
    snprintf(nonce, sizeof(nonce), "nonce:%s", nonce_src);
    snprintf(keyname, sizeof(keyname), "keyname:%s", key_name);
    snprintf(signature, sizeof(signature), "signature:%s", shr256_str);

    header_list = curl_slist_append(header_list, source);
    header_list = curl_slist_append(header_list, auth_type);
    header_list = curl_slist_append(header_list, timestamp);
    header_list = curl_slist_append(header_list, nonce);
    header_list = curl_slist_append(header_list, keyname);
    header_list = curl_slist_append(header_list, signature);
    header_list = curl_slist_append(header_list, "Content-Type: multipart/form-data");

    return header_list;
}

static struct curl_slist *GenAudioRecordingStatusUploadHeaderList(const char *file_path, const char *src_mod, const char *key_name, const char *key_value)
{
    struct curl_slist *header_list = NULL;
    char source[64] = { 0 }, auth_type[64] = { 0 }, timestamp[32] = { 0 }, nonce[32] = { 0 }, nonce_src[32] = { 0 },
         keyname[128] = { 0 }, signature[128] = { 0 }, md5_str[64] = { 0 },shr256_str[128] = { 0 }, temp_str[512] = { 0 };
    time_t cur_time = time(NULL);

    gen_rand_str(nonce_src, 10);
    FxGetFileMd5HexString(file_path, md5_str);

    /* 不同接口拼接字符串的key值顺序可能不同，需要重新组织 */
    sprintf(temp_str,
            "audio_recording_status=%s&auth-type=%s&keyname=%s&nonce=%s&source=%s&timestamp=%lu&signatureKey=%s",
            md5_str, "signature", key_name, nonce_src, src_mod, cur_time, key_value);

    FxGetSha256HexString((const char *)temp_str, shr256_str);
    str_to_upr(shr256_str);

    FxDevLog(LOG_LEVEL_INFO, CM_HTTP_API_MOD, "temp_str:%s, shr256_str:%s\n", temp_str, shr256_str);

    snprintf(source, sizeof(source), "source:%s", src_mod);
    snprintf(auth_type, sizeof(auth_type), "auth-type:%s", "signature");
    snprintf(timestamp, sizeof(timestamp), "timestamp:%lu", cur_time);
    snprintf(nonce, sizeof(nonce), "nonce:%s", nonce_src);
    snprintf(keyname, sizeof(keyname), "keyname:%s", key_name);
    snprintf(signature, sizeof(signature), "signature:%s", shr256_str);

    header_list = curl_slist_append(header_list, source);
    header_list = curl_slist_append(header_list, auth_type);
    header_list = curl_slist_append(header_list, timestamp);
    header_list = curl_slist_append(header_list, nonce);
    header_list = curl_slist_append(header_list, keyname);
    header_list = curl_slist_append(header_list, signature);
    header_list = curl_slist_append(header_list, "Content-Type: multipart/form-data");

    return header_list;
}

static struct curl_slist *GenCallConStatisHeaderList(const char *file_path, const char *src_mod, const char *key_name, const char *key_value)
{
    struct curl_slist *header_list = NULL;
    char source[64] = { 0 }, auth_type[64] = { 0 }, timestamp[32] = { 0 }, nonce[32] = { 0 }, nonce_src[32] = { 0 },
         keyname[128] = { 0 }, signature[128] = { 0 }, md5_str[64] = { 0 },shr256_str[128] = { 0 }, temp_str[512] = { 0 };
    time_t cur_time = time(NULL);

    gen_rand_str(nonce_src, 10);
    FxGetFileMd5HexString(file_path, md5_str);

    /* 不同接口拼接字符串的key值顺序可能不同，需要重新组织 */
    sprintf(temp_str,
            "auth-type=%s&call_concurrent=%s&keyname=%s&nonce=%s&source=%s&timestamp=%lu&signatureKey=%s",
            "signature", md5_str, key_name, nonce_src, src_mod, cur_time, key_value);

    FxGetSha256HexString((const char *)temp_str, shr256_str);
    str_to_upr(shr256_str);

    FxDevLog(LOG_LEVEL_INFO, CM_HTTP_API_MOD, "temp_str:%s, shr256_str:%s\n", temp_str, shr256_str);

    snprintf(source, sizeof(source), "source:%s", src_mod);
    snprintf(auth_type, sizeof(auth_type), "auth-type:%s", "signature");
    snprintf(timestamp, sizeof(timestamp), "timestamp:%lu", cur_time);
    snprintf(nonce, sizeof(nonce), "nonce:%s", nonce_src);
    snprintf(keyname, sizeof(keyname), "keyname:%s", key_name);
    snprintf(signature, sizeof(signature), "signature:%s", shr256_str);

    header_list = curl_slist_append(header_list, source);
    header_list = curl_slist_append(header_list, auth_type);
    header_list = curl_slist_append(header_list, timestamp);
    header_list = curl_slist_append(header_list, nonce);
    header_list = curl_slist_append(header_list, keyname);
    header_list = curl_slist_append(header_list, signature);
    header_list = curl_slist_append(header_list, "Content-Type: multipart/form-data");

    return header_list;
}

int ProcessCallRecordUploadHttp(char *url, const char *json_content, const char *source_mod, const char *key, const char *value, CmHttpResp *rsp_content)
{
    CURL *curl = NULL;
    struct curl_slist *header_list = NULL;
    HTTP_RESPONSE_HEADER header_data = {0};
    HTTP_RESPONSE response_data = {0};
    HTTP_POST *post = NULL;
    char file_path[64] = { 0 };
    int ret = CM_HTTP_POST_DATA_NO_ERROR;

    if (NULL == url || NULL == json_content || NULL == source_mod || NULL == key || NULL == value || NULL == rsp_content)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.");
        return CM_HTTP_INVALID_ARGUMENTS;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientInitHandle failed.");
        return CM_HTTP_CURL_INIT_ERROR;
    }

    gen_temp_file(json_content, "call_record_upload_json", file_path);
    header_list = GenCallRecordUploadHeaderList(file_path, source_mod, key, value);

    post = MakeHttpPost_2(file_path, "call_record");
    ret = HttpClientPostFileRequestWithSelfDefHeader( curl,
                                                      url,
                                                      10L,
                                                      (char *)header_list,
                                                      post,
                                                      &header_data,
                                                      &response_data,
                                                      OnHttpResponseData);
    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,
                                "ssu upload http return : %d,\nhttp status: %ld, http content:%s",
                                ret, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)

    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientPostFileRequestWithSelfDefHeader failed:%d", ret);
        (ret < 0) ? (ret = CM_HTTP_CURL_REQUEST_ERROR) : (ret = CM_HTTP_CONNECT_CM_FAILED);
        goto __exit;
    }
    rsp_content->resp_code = header_data.response_code;
    rsp_content->resp_content = FxStrdup((const char *)response_data.content);

__exit:
    unlink(file_path);
    FREE_IF_NOT_NULL(response_data.content);
    return ret;
}

int ProcessAudioRecordingStatusUploadHttp(char *url, const char *json_content, const char *source_mod, const char *key, const char *value, CmHttpResp *rsp_content)
{
    CURL *curl = NULL;
    struct curl_slist *header_list = NULL;
    HTTP_RESPONSE_HEADER header_data = {0};
    HTTP_RESPONSE response_data = {0};
    HTTP_POST *post = NULL;
    char file_path[64] = { 0 };
    int ret = CM_HTTP_POST_DATA_NO_ERROR;

    if (NULL == url || NULL == json_content || NULL == source_mod || NULL == key || NULL == value || NULL == rsp_content)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.");
        return CM_HTTP_INVALID_ARGUMENTS;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientInitHandle failed.");
        return CM_HTTP_CURL_INIT_ERROR;
    }

    gen_temp_file(json_content, "audio_recording_status_upload_json", file_path);
    header_list = GenAudioRecordingStatusUploadHeaderList(file_path, source_mod, key, value);

    post = MakeHttpPost_2(file_path, "audio_recording_status");
    ret = HttpClientPostFileRequestWithSelfDefHeader( curl,
                                                      url,
                                                      10L,
                                                      (char *)header_list,
                                                      post,
                                                      &header_data,
                                                      &response_data,
                                                      OnHttpResponseData);
    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,
                                "asp upload http return : %d,\nhttp status: %ld, http content:%s",
                                ret, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)

    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientPostFileRequestWithSelfDefHeader failed:%d", ret);
        (ret < 0) ? (ret = CM_HTTP_CURL_REQUEST_ERROR) : (ret = CM_HTTP_CONNECT_CM_FAILED);
        goto __exit;
    }
    rsp_content->resp_code = header_data.response_code;
    rsp_content->resp_content = FxStrdup((const char *)response_data.content);

__exit:
    unlink(file_path);
    FREE_IF_NOT_NULL(response_data.content);
    return ret;
}

int ProcessCallConStatisUploadHttp(char *url, const char *json_content, const char *source_mod, const char *key, const char *value, CmHttpResp *rsp_content)
{
    CURL *curl = NULL;
    struct curl_slist *header_list = NULL;
    HTTP_RESPONSE_HEADER header_data = {0};
    HTTP_RESPONSE response_data = {0};
    HTTP_POST *post = NULL;
    char file_path[64] = { 0 };
    int ret = CM_HTTP_POST_DATA_NO_ERROR;

    if (NULL == url || NULL == json_content || NULL == source_mod || NULL == key || NULL == value || NULL == rsp_content)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.");
        return CM_HTTP_INVALID_ARGUMENTS;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientInitHandle failed.");
        return CM_HTTP_CURL_INIT_ERROR;
    }

    gen_temp_file(json_content, "call_con_statis_json", file_path);
    header_list = GenCallConStatisHeaderList(file_path, source_mod, key, value);

    post = MakeHttpPost_2(file_path, "call_concurrent");
    ret = HttpClientPostFileRequestWithSelfDefHeader( curl,
                                                      url,
                                                      10L,
                                                      (char *)header_list,
                                                      post,
                                                      &header_data,
                                                      &response_data,
                                                      OnHttpResponseData);
    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,
                                "con_statis upload http return : %d,\nhttp status: %ld, http content:%s",
                                ret, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)

    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientPostFileRequestWithSelfDefHeader failed:%d", ret);
        (ret < 0) ? (ret = CM_HTTP_CURL_REQUEST_ERROR) : (ret = CM_HTTP_CONNECT_CM_FAILED);
        goto __exit;
    }
    rsp_content->resp_code = header_data.response_code;
    rsp_content->resp_content = FxStrdup((const char *)response_data.content);

__exit:
    unlink(file_path);
    FREE_IF_NOT_NULL(response_data.content);
    return ret;
}


int ProcessCallControlHttpGetChargeAndxfer(char *url, const char *json_content, CmHttpResp *rsp_content)
{
    CURL                                *curl          = NULL;
    struct  curl_slist                  *header_list   = NULL;
    HTTP_RESPONSE_HEADER                header_data    = {0};
    HTTP_RESPONSE                       response_data  = {0};    
    int                                 ret            = CM_HTTP_POST_DATA_NO_ERROR;

    if (NULL == url || NULL == json_content || NULL == rsp_content)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.");
        return CM_HTTP_INVALID_ARGUMENTS;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientInitHandle failed.");
        return CM_HTTP_CURL_INIT_ERROR;
    }

    ret = HttpClientPostRequest(curl, 
                                url, 
                                HTTP_HEADER_CONTENT_TYPE_XML,
                                json_content, 
                                5L, 
                                &header_data,
                                &response_data,
                                OnHttpResponseData); 
     
    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,
                                "ProcessCallControlHttpGetChargeAndxfer return : %d,\nURL: %s, json_content: %s, http status: %ld, http content:%s",
                                ret, url, json_content, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientGetRequest failed:%d", ret);
        (ret < 0) ? (ret = CM_HTTP_CURL_REQUEST_ERROR) : (ret = CM_HTTP_CONNECT_CM_FAILED);
        goto __exit;
    }
    rsp_content->resp_code = header_data.response_code;
    rsp_content->resp_content = FxStrdup((const char *)response_data.content);

__exit:
    FREE_IF_NOT_NULL(response_data.content);
    return ret;
}

static struct curl_slist *genSendBatchCallStatusHeaderList(const char *src_mod, const char *key_name, const char *key_value, 
                                                                     unsigned long seid, unsigned long ccgeid, unsigned long task_id, int status, int duration,
                                                                     char *post_data)
{
    struct curl_slist *header_list = NULL;
    char source[64] = { 0 }, auth_type[64] = { 0 }, timestamp[32] = { 0 }, nonce[32] = { 0 }, nonce_src[32] = { 0 },
         keyname[128] = { 0 }, signature[128] = { 0 }, md5_str[32] = { 0 }, shr256_str[128] = { 0 }, temp_str[512] = { 0 };
    time_t cur_time = time(NULL);

    gen_rand_str(nonce_src, 10);
    sprintf(temp_str,
            "auth-type=%s&ccgeid=%lu&duration=%d&keyname=%s&nonce=%s&seid=%lu&source=%s&status=%d&task_id=%lu&timestamp=%lu&signatureKey=%s",
            "signature", ccgeid, duration, key_name, nonce_src, seid, src_mod, status,task_id, cur_time, key_value);
    sprintf(post_data,
            "ccgeid=%lu&duration=%d&seid=%lu&status=%d&task_id=%lu",
            ccgeid, duration, seid, status, task_id);
    FxGetSha256HexString((unsigned char *)temp_str, shr256_str);
    str_to_upr(shr256_str);
    FxDevLog(LOG_LEVEL_INFO, CM_HTTP_API_MOD, "temp_str:%s, shr256_str:%s, post_data:%s",
                                 temp_str, shr256_str, post_data);

    snprintf(source, sizeof(source), "source:%s", src_mod);
    snprintf(auth_type, sizeof(auth_type), "auth-type:%s", "signature");
    snprintf(timestamp, sizeof(timestamp), "timestamp:%lu", cur_time);
    snprintf(nonce, sizeof(nonce), "nonce:%s", nonce_src);
    snprintf(keyname, sizeof(keyname), "keyname:%s", key_name);
    snprintf(signature, sizeof(signature), "signature:%s", shr256_str);

    header_list = curl_slist_append(header_list, source);
    header_list = curl_slist_append(header_list, auth_type);
    header_list = curl_slist_append(header_list, timestamp);
    header_list = curl_slist_append(header_list, nonce);
    header_list = curl_slist_append(header_list, keyname);
    header_list = curl_slist_append(header_list, signature);

    return header_list;
}

static struct curl_slist *genSendBatchCallJobStatusHeaderList(
    const char   *src_mod,
    const char   *key_name,
    const char   *key_value, 
    unsigned long seid,
    unsigned long ccgeid,
    unsigned long task_id,
    unsigned long job_id,
    int           status,
    char         *post_data)
{
 struct curl_slist *header_list = NULL;
 char source[64] = { 0 }, auth_type[64] = { 0 }, timestamp[32] = { 0 }, nonce[32] = { 0 }, nonce_src[32] = { 0 },
      keyname[128] = { 0 }, signature[128] = { 0 }, md5_str[32] = { 0 }, shr256_str[128] = { 0 }, temp_str[512] = { 0 };
 time_t cur_time = time(NULL);

 gen_rand_str(nonce_src, 10);
 sprintf(temp_str,
         "auth-type=%s&ccgeid=%lu&job_id=%lu&keyname=%s&nonce=%s&seid=%lu&source=%s&status=%d&task_id=%lu&timestamp=%lu&signatureKey=%s",
         "signature", ccgeid, job_id, key_name, nonce_src, seid, src_mod, status,task_id, cur_time, key_value);
 sprintf(post_data,
         "ccgeid=%lu&job_id=%lu&seid=%lu&status=%d&task_id=%lu",
         ccgeid, job_id, seid, status, task_id);
 FxGetSha256HexString((unsigned char *)temp_str, shr256_str);
 str_to_upr(shr256_str);
 FxDevLog(LOG_LEVEL_INFO, CM_HTTP_API_MOD, "temp_str:%s, shr256_str:%s, post_data:%s",
                              temp_str, shr256_str, post_data);

 snprintf(source, sizeof(source), "source:%s", src_mod);
 snprintf(auth_type, sizeof(auth_type), "auth-type:%s", "signature");
 snprintf(timestamp, sizeof(timestamp), "timestamp:%lu", cur_time);
 snprintf(nonce, sizeof(nonce), "nonce:%s", nonce_src);
 snprintf(keyname, sizeof(keyname), "keyname:%s", key_name);
 snprintf(signature, sizeof(signature), "signature:%s", shr256_str);

 header_list = curl_slist_append(header_list, source);
 header_list = curl_slist_append(header_list, auth_type);
 header_list = curl_slist_append(header_list, timestamp);
 header_list = curl_slist_append(header_list, nonce);
 header_list = curl_slist_append(header_list, keyname);
 header_list = curl_slist_append(header_list, signature);

 return header_list;
}

static struct curl_slist *genSendBatchCallErrorDataHeaderList(
    const char   *src_mod,
    const char   *key_name,
    const char   *key_value, 
    unsigned long seid,
    unsigned long ccgeid,
    unsigned long task_id,
    int           status,
    int           err_code,
    char         *json_data,
    char         *post_data)
{
 struct curl_slist *header_list = NULL;
 char source[64] = { 0 }, auth_type[64] = { 0 }, timestamp[32] = { 0 }, nonce[32] = { 0 }, nonce_src[32] = { 0 },
      keyname[128] = { 0 }, signature[128] = { 0 }, md5_str[32] = { 0 }, shr256_str[128] = { 0 }, temp_str[512] = { 0 };
 time_t cur_time = time(NULL);

 gen_rand_str(nonce_src, 10);
 sprintf(temp_str,
         "auth-type=%s&ccgeid=%lu&error_code=%d&error_data=%s&keyname=%s&nonce=%s&seid=%lu&source=%s&status=%d&task_id=%lu&timestamp=%lu&signatureKey=%s",
         "signature", ccgeid, err_code, json_data, key_name, nonce_src, seid, src_mod, status, task_id, cur_time, key_value);
 sprintf(post_data,
         "ccgeid=%lu&error_code=%d&error_data=%s&seid=%lu&status=%d&task_id=%lu",
         ccgeid, err_code, json_data, seid, status, task_id);
 FxGetSha256HexString((unsigned char *)temp_str, shr256_str);
 str_to_upr(shr256_str);
 FxDevLog(LOG_LEVEL_INFO, CM_HTTP_API_MOD, "temp_str:%s, shr256_str:%s, post_data:%s",
                              temp_str, shr256_str, post_data);

 snprintf(source, sizeof(source), "source:%s", src_mod);
 snprintf(auth_type, sizeof(auth_type), "auth-type:%s", "signature");
 snprintf(timestamp, sizeof(timestamp), "timestamp:%lu", cur_time);
 snprintf(nonce, sizeof(nonce), "nonce:%s", nonce_src);
 snprintf(keyname, sizeof(keyname), "keyname:%s", key_name);
 snprintf(signature, sizeof(signature), "signature:%s", shr256_str);

 header_list = curl_slist_append(header_list, source);
 header_list = curl_slist_append(header_list, auth_type);
 header_list = curl_slist_append(header_list, timestamp);
 header_list = curl_slist_append(header_list, nonce);
 header_list = curl_slist_append(header_list, keyname);
 header_list = curl_slist_append(header_list, signature);

 return header_list;
}

int ProcessBatchCallHttpUpdateTaskStatus(char *url, unsigned long seid, unsigned long ccgeid, unsigned long task_id, int status, int duration,
                                                    const char *source_mod, const char *key, const char *value, 
                                                    CmHttpResp *rsp_content)
{
    CURL                                *curl          = NULL;
    struct  curl_slist                  *header_list   = NULL;
    HTTP_RESPONSE_HEADER                header_data    = {0};
    HTTP_RESPONSE                       response_data  = {0};    
    int                                 ret            = CM_HTTP_POST_DATA_NO_ERROR;
    char                                post_data[512] = {0};

    if (NULL == url || NULL == rsp_content)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.");
        return CM_HTTP_INVALID_ARGUMENTS;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientInitHandle failed.");
        return CM_HTTP_CURL_INIT_ERROR;
    }   

    header_list = genSendBatchCallStatusHeaderList(source_mod, key, value, seid, ccgeid, task_id, status, duration, post_data);
    
    ret = HttpClientPostRequestWithSelfDefinedHeader(curl,
                                                (unsigned char *)url,
                                                NULL,
                                                (char *)header_list,
                                                post_data,
                                                10L,
                                                &header_data,
                                                &response_data,
                                                OnHttpResponseData);

    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,
                                "ProcessBatchCallHttpUpdateTaskStatus return : %d,\nURL: %s, http status: %ld, http content:%s",
                                ret, url, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientGetRequest failed:%d", ret);
        (ret < 0) ? (ret = CM_HTTP_CURL_REQUEST_ERROR) : (ret = CM_HTTP_CONNECT_CM_FAILED);
        goto __exit;
    }
    rsp_content->resp_code = header_data.response_code;
    rsp_content->resp_content = FxStrdup((const char *)response_data.content);

__exit:
    FREE_IF_NOT_NULL(response_data.content);
    return ret;
}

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
    CmHttpResp   *rsp_content)
{
    CURL                                *curl          = NULL;
    struct  curl_slist                  *header_list   = NULL;
    HTTP_RESPONSE_HEADER                header_data    = {0};
    HTTP_RESPONSE                       response_data  = {0};    
    int                                 ret            = CM_HTTP_POST_DATA_NO_ERROR;
    char                                post_data[512] = {0};

    if (NULL == url || NULL == rsp_content)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.");
        return CM_HTTP_INVALID_ARGUMENTS;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientInitHandle failed.");
        return CM_HTTP_CURL_INIT_ERROR;
    }

    header_list = genSendBatchCallJobStatusHeaderList(source_mod, key, value, seid, ccgeid, task_id, job_id, status, post_data);

    ret = HttpClientPostRequestWithSelfDefinedHeader(curl,
                                                (unsigned char *)url,
                                                NULL,
                                                (char *)header_list,
                                                post_data,
                                                10L,
                                                &header_data,
                                                &response_data,
                                                OnHttpResponseData);

    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,
                                "ProcessBatchCallHttpUpdateJobStatus return : %d,\nURL: %s, http status: %ld, http content:%s",
                                ret, url, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientGetRequest failed:%d", ret);
        (ret < 0) ? (ret = CM_HTTP_CURL_REQUEST_ERROR) : (ret = CM_HTTP_CONNECT_CM_FAILED);
        goto __exit;
    }
    rsp_content->resp_code = header_data.response_code;
    rsp_content->resp_content = FxStrdup((const char *)response_data.content);

__exit:
    FREE_IF_NOT_NULL(response_data.content);
    return ret;
}

int ProcessBatchCallHttpUploadErrorData(
    char         *url,
    unsigned long seid,
    unsigned long ccgeid,
    unsigned long task_id,
    int           status,
    int           err_code,
    char         *json_data,
    const char   *source_mod,
    const char   *key,
    const char   *value, 
    CmHttpResp   *rsp_content)
{
    CURL                                *curl           = NULL;
    struct  curl_slist                  *header_list    = NULL;
    HTTP_RESPONSE_HEADER                header_data     = {0};
    HTTP_RESPONSE                       response_data   = {0};
    int                                 ret             = CM_HTTP_POST_DATA_NO_ERROR;
    char                                post_data[4096] = {0};

    if (NULL == url || NULL == rsp_content)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.");
        return CM_HTTP_INVALID_ARGUMENTS;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientInitHandle failed.");
        return CM_HTTP_CURL_INIT_ERROR;
    }

    header_list = genSendBatchCallErrorDataHeaderList(source_mod, key, value, seid, ccgeid, task_id, status, err_code, json_data, post_data);

    ret = HttpClientPostRequestWithSelfDefinedHeader(curl,
                                                (unsigned char *)url,
                                                NULL,
                                                (char *)header_list,
                                                post_data,
                                                10L,
                                                &header_data,
                                                &response_data,
                                                OnHttpResponseData);

    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,
                                "ProcessBatchCallHttpUploadErrorData return : %d,\nURL: %s, http status: %ld, http content:%s",
                                ret, url, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientGetRequest failed:%d", ret);
        (ret < 0) ? (ret = CM_HTTP_CURL_REQUEST_ERROR) : (ret = CM_HTTP_CONNECT_CM_FAILED);
        goto __exit;
    }
    rsp_content->resp_code = header_data.response_code;
    rsp_content->resp_content = FxStrdup((const char *)response_data.content);

__exit:
    FREE_IF_NOT_NULL(response_data.content);
    return ret;
}

#if 0
static struct curl_slist *GenCallChargeAndxferHeaderList(const char *file_path, const char *src_mod, const char *key_name, const char *key_value)
{
    struct curl_slist *header_list = NULL;
    char source[64] = { 0 }, auth_type[64] = { 0 }, timestamp[32] = { 0 }, nonce[32] = { 0 }, nonce_src[32] = { 0 },
         keyname[128] = { 0 }, signature[128] = { 0 }, md5_str[64] = { 0 },shr256_str[128] = { 0 }, temp_str[512] = { 0 };
    time_t cur_time = time(NULL);

    gen_rand_str(nonce_src, 10);
    FxGetFileMd5HexString(file_path, md5_str);

    /* 不同接口拼接字符串的key值顺序可能不同，需要重新组织 */
    sprintf(temp_str,
            "auth-type=%s&call_charge_xfer=%s&keyname=%s&nonce=%s&source=%s&timestamp=%lu&signatureKey=%s",
            "signature", md5_str, key_name, nonce_src, src_mod, cur_time, key_value);

    FxGetSha256HexString((const char *)temp_str, shr256_str);
    str_to_upr(shr256_str);

    FxDevLog(LOG_LEVEL_INFO, CM_HTTP_API_MOD, "temp_str:%s, shr256_str:%s\n", temp_str, shr256_str);

    snprintf(source, sizeof(source), "source:%s", src_mod);
    snprintf(auth_type, sizeof(auth_type), "auth-type:%s", "signature");
    snprintf(timestamp, sizeof(timestamp), "timestamp:%lu", cur_time);
    snprintf(nonce, sizeof(nonce), "nonce:%s", nonce_src);
    snprintf(keyname, sizeof(keyname), "keyname:%s", key_name);
    snprintf(signature, sizeof(signature), "signature:%s", shr256_str);

    header_list = curl_slist_append(header_list, source);
    header_list = curl_slist_append(header_list, auth_type);
    header_list = curl_slist_append(header_list, timestamp);
    header_list = curl_slist_append(header_list, nonce);
    header_list = curl_slist_append(header_list, keyname);
    header_list = curl_slist_append(header_list, signature);
    header_list = curl_slist_append(header_list, "Content-Type: multipart/form-data");

    return header_list;
}


int ProcessCallControlHttpGetChargeAndxfer(char *url, const char *json_content, const char *source_mod, const char *key, const char *value, CmHttpResp *rsp_content)
{
    CURL *curl = NULL;
    struct curl_slist *header_list = NULL;
    HTTP_RESPONSE_HEADER header_data = {0};
    HTTP_RESPONSE response_data = {0};
    HTTP_POST *post = NULL;
    char file_path[64] = { 0 };
    int ret = CM_HTTP_POST_DATA_NO_ERROR;

    if (NULL == url || NULL == json_content || NULL == source_mod || NULL == key || NULL == value || NULL == rsp_content)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "Invalid Arguments.");
        return CM_HTTP_INVALID_ARGUMENTS;
    }

    curl = HttpClientInitHandle();
    if (NULL == curl)
    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientInitHandle failed.");
        return CM_HTTP_CURL_INIT_ERROR;
    }

    gen_temp_file(json_content, "call_charge_xfer_json", file_path);
    header_list = GenCallChargeAndxferHeaderList(file_path, source_mod, key, value);

    post = MakeHttpPost_2(file_path, "call_charge_xfer");
    ret = HttpClientPostFileRequestWithSelfDefHeader( curl,
                                                      url,
                                                      10L,
                                                      (char *)header_list,
                                                      post,
                                                      &header_data,
                                                      &response_data,
                                                      OnHttpResponseData);
    FxDevLog(LOG_LEVEL_DEBUG, CM_HTTP_API_MOD,
                                "con_statis upload http return : %d,\nhttp status: %ld, http content:%s",
                                ret, header_data.response_code, response_data.content);
    HttpClientCleanUpHandle(curl);

    if (0 != ret)

    {
        FxDevLog(LOG_LEVEL_ERROR, CM_HTTP_API_MOD, "HttpClientPostFileRequestWithSelfDefHeader failed:%d", ret);
        (ret < 0) ? (ret = CM_HTTP_CURL_REQUEST_ERROR) : (ret = CM_HTTP_CONNECT_CM_FAILED);
        goto __exit;
    }
    rsp_content->resp_code = header_data.response_code;
    rsp_content->resp_content = FxStrdup((const char *)response_data.content);

__exit:
    unlink(file_path);
    FREE_IF_NOT_NULL(response_data.content);
    return ret;
}
#endif



