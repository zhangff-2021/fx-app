/*
 *  mod_base_api.c
 */
#include "mod_base_api.h"
#include "FxapiBaseDefinition.h"
#include "FxapiUdpApi.h"
#include "http_client_api.h"
#include "Fxapi_respCode.h"
#include "httpd.h"
#include "DbAccessEncapsulation.h"
#include "fxRedisCommon.h"
#include "BaseCommChannel.h"
#include "DbAccessBaseControlEncapsulation.h"
#include "DbAccessBaseAccountEncapsulation.h"
//#include "MessageManagementApi.h"
//#include "ConfigSharedMemApi.h"


#define KEY_VALUE_PAIR_DEFAULT_VALUE    16

static int AddResponseKeyValuePair(void *response, const char *key, const char *value);
static int AddResponseKeyValuePairDetails(void *response, const char *key, const char *value, int SubDetailIndex);
static char *GetResponseString(void *response);
static char *GetResponseStringDetails(void *response);
static void ReleaseResponseData(void *response);
static void ReleaseResponseDataDetails(void *response);

MOD_RESPONSE_DATA *CreateResponseData(char *OpName, enum_content_type content_type)
{
    MOD_RESPONSE_DATA *response = FxMalloc(sizeof(MOD_RESPONSE_DATA));
    
    if(NULL == response || NULL == OpName || OpName[0] == '\0')
    {
        FREE_IF_NOT_NULL(response);
        return NULL;
    }
    
    response->count = KEY_VALUE_PAIR_DEFAULT_VALUE;
    response->pairs = FxMalloc(sizeof(keyValuePair)*response->count);
    if(NULL == response->pairs)
    {
        FxFree(response);
        return NULL;
    }
    
    response->index = 0;
    response->content_type = content_type;
    Fx_strncpy(response->OpName, OpName, MOD_API_OPERATION_NAME_MAX_LEN);
    response->add = &AddResponseKeyValuePair;
    response->RespString = &GetResponseString;
    response->free = &ReleaseResponseData;

    return response;
}

MOD_RESPONSE_SUBDETAIL_DATA *CreateResponseDataSubDetails(char *OpName, enum_content_type content_type)
{
    MOD_RESPONSE_SUBDETAIL_DATA *responseDetail = FxMalloc(sizeof(MOD_RESPONSE_SUBDETAIL_DATA));
    
    if(NULL == responseDetail || NULL == OpName || OpName[0] == '\0')
    {
        FREE_IF_NOT_NULL(responseDetail);
        return NULL;
    }

    MOD_RESPONSE_DATA *response = &(responseDetail->response);
    response->count = KEY_VALUE_PAIR_DEFAULT_VALUE;
    response->pairs = FxMalloc(sizeof(keyValuePair)*response->count);
    if(NULL == response->pairs)
    {
        FxFree(responseDetail);
        return NULL;
    }
    memset(response->pairs, 0, sizeof(keyValuePair)*response->count);
    response->index = 0;
    response->content_type = content_type;
    Fx_strncpy(response->OpName, OpName, MOD_API_OPERATION_NAME_MAX_LEN);

    responseDetail->subDetailsCount = KEY_VALUE_PAIR_DEFAULT_VALUE;
    responseDetail->pairsSubDetails = FxMalloc(sizeof(keyValuePair*) * responseDetail->subDetailsCount);
    if(NULL == responseDetail->pairsSubDetails)
    {
        FxFree(response->pairs);
        FxFree(responseDetail);
        return NULL;
    }
    memset(responseDetail->pairsSubDetails, 0, sizeof(keyValuePair*)*responseDetail->subDetailsCount);
    responseDetail->subDetailsNumbers = 0;

    responseDetail->DetailCount = KEY_VALUE_PAIR_DEFAULT_VALUE;
    responseDetail->DetailNumbers = NULL;

    response->add = NULL;
    response->RespString = &GetResponseStringDetails;
    response->free = &ReleaseResponseDataDetails; 
    responseDetail->addSubDetails = &AddResponseKeyValuePairDetails;

    return responseDetail;
}

static void ReleaseResponseData(void *resp)
{
    MOD_RESPONSE_DATA *response = (MOD_RESPONSE_DATA *)resp;
    if(response)
    {
        if(response->pairs)
            FxFree(response->pairs);
            
        FxFree(response);
    }
}
static void ReleaseResponseDataDetails(void *resp)
{
    MOD_RESPONSE_SUBDETAIL_DATA *responseDetail = (MOD_RESPONSE_SUBDETAIL_DATA *)resp;
    MOD_RESPONSE_DATA *response = &(responseDetail->response);
    if(responseDetail)
    {
        if(response->pairs)
        {
            FxFree(response->pairs);
            response->pairs = NULL;
        }
            
        int i = 0;
        for(i = 0; i < responseDetail->subDetailsNumbers; i++)
        {
            if(responseDetail->pairsSubDetails[i])
            {

                FxFree(responseDetail->pairsSubDetails[i]);
                responseDetail->pairsSubDetails[i] = NULL;
            }
        }

        if(responseDetail->pairsSubDetails)
        {
            FxFree(responseDetail->pairsSubDetails);
            responseDetail->pairsSubDetails = NULL;
        }

        if (responseDetail->DetailNumbers)
        {
            FxFree(responseDetail->DetailNumbers);
            responseDetail->DetailNumbers = NULL;
        }

        FxFree(responseDetail);
        responseDetail = NULL;
    }
}


static int AddResponseKeyValuePair(void *resp, const char *key, const char *value)
{
    keyValuePair *pair;
    MOD_RESPONSE_DATA *response = (MOD_RESPONSE_DATA *)resp;
        
    if(NULL == response || NULL == key || NULL == value)
        return -1;

    if(response->index == response->count)
    {
        response->count += 4;
        response->pairs = FxRealloc(response->pairs, sizeof(keyValuePair)*response->count);
        if(NULL == response->pairs)
            return -1;
    }

    pair = &response->pairs[response->index];
    Fx_strncpy(pair->key, key, HTTP_BODY_KEY_MAX_LEN);
    Fx_strncpy(pair->value, value, HTTP_BODY_VALUE_MAX_LEN);
    response->index++;
    return 0;
}


static int AddResponseKeyValuePairDetails(void *resp, const char *key, const char *value, int SubDetailIndex)
{
    keyValuePair *pair;
    keyValuePair *pairsSubDtails;
    MOD_RESPONSE_SUBDETAIL_DATA *responseDetail = (MOD_RESPONSE_SUBDETAIL_DATA *)resp;
        
    if(NULL == responseDetail || NULL == key || NULL == value)
        return -1;

    MOD_RESPONSE_DATA *response = &(responseDetail->response);
    if(!SubDetailIndex)
    {   /* 0��ʾ���ӵ�һ�������� */
        if(response->index == response->count)
        {
            response->count += 4;
            response->pairs = FxRealloc(response->pairs, sizeof(keyValuePair)*response->count);
            if(NULL == response->pairs)
                return -1;
        }
        pair = &response->pairs[response->index];
        Fx_strncpy(pair->key, key, HTTP_BODY_KEY_MAX_LEN);
        Fx_strncpy(pair->value, value, HTTP_BODY_VALUE_MAX_LEN);
        response->index++;  
    }
    else
    {
        /* ��0 ��ʾ���ӵڶ��������� */
        int index = SubDetailIndex-1;   //0:��ʾ��һ��
        if(responseDetail->subDetailsNumbers == responseDetail->subDetailsCount)    // �Ƿ����� subDetails
        {
            responseDetail->subDetailsCount += 4;
            responseDetail->pairsSubDetails = FxRealloc(responseDetail->pairsSubDetails, sizeof(keyValuePair*)*responseDetail->subDetailsCount);
            if(NULL == responseDetail->pairsSubDetails)
                return -1;
        }

        if(responseDetail->DetailNumbers[index] == 0)   //�ж��Ƿ���Ҫ�·��� keyValuePair�Կռ�
        {
            responseDetail->subDetailsNumbers++; //�������Detail ,��ô subDetailsNumbers ��Ҫ��1 
            responseDetail->pairsSubDetails[index] = FxMalloc(sizeof(keyValuePair)*responseDetail->DetailCount);
            if(NULL == responseDetail->pairsSubDetails[index])
                return -1;
        }

        if(responseDetail->DetailNumbers[index] == responseDetail->DetailCount) // �Ƿ����� Details
        {
            responseDetail->DetailCount += 4;
            responseDetail->pairsSubDetails[index] = FxRealloc(responseDetail->pairsSubDetails[index], sizeof(keyValuePair)*responseDetail->DetailCount);
            if(NULL == responseDetail->pairsSubDetails[index])
                return -1;
        }

        int row = responseDetail->DetailNumbers[index];
        pairsSubDtails = &responseDetail->pairsSubDetails[index][row];
        Fx_strncpy(pairsSubDtails->key, key, HTTP_BODY_KEY_MAX_LEN);
        Fx_strncpy(pairsSubDtails->value, value, HTTP_BODY_VALUE_MAX_LEN);
        responseDetail->DetailNumbers[index]++;
        
    }
    return 0;
}

static char *GetResponseString(void *resp)
{
    char *respContent = NULL;
    keyValuePair *pair;
    MOD_RESPONSE_DATA *response = (MOD_RESPONSE_DATA *)resp;

    if(response->content_type == content_type_xml)
    {
    #if 0
        xmlDocPtr tpdoc = NULL;
        xmlNodePtr proot_node = NULL;

        tpdoc = xmlNewDoc(BAD_CAST "1.0");
        proot_node = xmlNewNode (NULL, BAD_CAST HTTP_API_BODY_RESP);
        if(NULL != tpdoc && NULL != proot_node)
        {
            int i;
            int len = 0;
            xmlChar *content = NULL;
            xmlNodePtr pnode = NULL;
        
            xmlDocSetRootElement (tpdoc, proot_node);
            xmlNewTextChild(proot_node, NULL, BAD_CAST HTTP_API_BODY_RESPCODE, BAD_CAST "0");
            pnode = xmlNewNode (NULL, BAD_CAST response->OpName );
            xmlAddChild (proot_node, pnode);
            
            for(i=0; i<response->index; i++)
            {
                pair = &response->pairs[i];
                xmlNewTextChild(pnode, NULL, BAD_CAST pair->key, BAD_CAST pair->value);
            }
            
            xmlDocDumpFormatMemoryEnc(tpdoc, &content, &len, "UTF-8", 0);
            xmlFreeDoc (tpdoc);
            if(NULL != content)
            {
                respContent = FxStrdup((char *)content);
                xmlFree(content);
            }
        }
        else
        {
            xmlFreeDoc (tpdoc);
            xmlFreeNode(proot_node);
        }
    #endif
    }
    else if(response->content_type == content_type_json)
    {
        int i;
        json_object *result_obj = json_object_new_object();
        json_object *resp_obj = json_object_new_object();
        json_object *info_obj = json_object_new_object();
        const char *to_string;
        
        if(NULL != result_obj && NULL != resp_obj && NULL != info_obj)
        {
            json_object_object_add( resp_obj, HTTP_API_BODY_RESPCODE,
                                    json_object_new_int(0));
            
            for(i=0; i<response->index; i++)
            {
                pair = &response->pairs[i];
                json_object_object_add( info_obj, pair->key, json_object_new_string(pair->value));
            }
            
            json_object_object_add( resp_obj, response->OpName, info_obj);
            json_object_object_add( result_obj, HTTP_API_BODY_RESP, resp_obj);
            
            to_string = json_object_to_json_string(result_obj);
            if(to_string)
                respContent = FxStrdup(to_string); 
            json_object_put(result_obj);
        }
        else
        {
            json_object_put(result_obj);
            json_object_put(resp_obj);
            json_object_put(info_obj);
        }
    }
    
    return respContent;
}

static char *GetResponseStringDetails(void *resp)
{
    char *respContent = NULL;
    keyValuePair *pair;
    keyValuePair *pairsSubDtails;
    MOD_RESPONSE_SUBDETAIL_DATA *responseDetail = (MOD_RESPONSE_SUBDETAIL_DATA *)resp;

    MOD_RESPONSE_DATA *response = &(responseDetail->response);
    if(response->content_type == content_type_xml)
    {
    #if 0
        xmlDocPtr tpdoc = NULL;
        xmlNodePtr proot_node = NULL;

        tpdoc = xmlNewDoc(BAD_CAST "1.0");
        proot_node = xmlNewNode (NULL, BAD_CAST HTTP_API_BODY_RESP);
        if(NULL != tpdoc && NULL != proot_node)
        {
            int i,j;
            int len = 0;
            xmlChar *content = NULL;
            xmlNodePtr pnode = NULL;
        
            xmlDocSetRootElement (tpdoc, proot_node);
            xmlNewTextChild(proot_node, NULL, BAD_CAST HTTP_API_BODY_RESPCODE, BAD_CAST "0");
            pnode = xmlNewNode (NULL, BAD_CAST response->OpName );
            xmlAddChild (proot_node, pnode);
        
            for(i=0; i<response->index; i++)
            {
                pair = &response->pairs[i];
                xmlNewTextChild(pnode, NULL, BAD_CAST pair->key, BAD_CAST pair->value);
            }

            if(responseDetail->subDetailsNumbers > 0 )
            {
                xmlNodePtr pSubDetails, pSubDetail;
                pSubDetails = xmlNewNode(NULL, "subDetails");
                
                for(i = 0; i < responseDetail->subDetailsNumbers; i++)
                {
                    pSubDetail = xmlNewNode(NULL, "SubDetail");
                    for(j = 0; j < responseDetail->DetailNumbers[i]; j++)
                    {       
                        pairsSubDtails = &responseDetail->pairsSubDetails[i][j];
                        xmlNewTextChild(pSubDetail, NULL, BAD_CAST pairsSubDtails->key, BAD_CAST pairsSubDtails->value);                    
                    }
                    xmlAddChild(pSubDetails, pSubDetail);   
                }              
                xmlAddChild(pnode, pSubDetails);
            }
            
            xmlDocDumpFormatMemoryEnc(tpdoc, &content, &len, "UTF-8", 0);
            xmlFreeDoc (tpdoc);
            if(NULL != content)
            {
                respContent = FxStrdup((char *)content);
                xmlFree(content);
            }
        }
        else
        {
            xmlFreeDoc (tpdoc);
            xmlFreeNode(proot_node);
        }
        #endif
    }
    else if(response->content_type == content_type_json)
    {
        int i,j;
        json_object *result_obj = json_object_new_object();
        json_object *resp_obj = json_object_new_object();
        json_object *info_obj = json_object_new_object();
        const char *to_string;
        json_object *arraySubDetails_obj = json_object_new_array();
        if(NULL == arraySubDetails_obj)
        {
            json_object_put(result_obj);
            return NULL;        
        }       
        
        if(NULL != result_obj && NULL != resp_obj && NULL != info_obj)
        {
            json_object_object_add( resp_obj, HTTP_API_BODY_RESPCODE,
                                    json_object_new_int(0));
            
            for(i=0; i<response->index; i++)
            {
                pair = &response->pairs[i];
                json_object_object_add( info_obj, pair->key, json_object_new_string(pair->value));
            }
                        
            if(responseDetail->subDetailsNumbers > 0 )
            {
                for(i = 0; i < responseDetail->subDetailsNumbers; i++)
                {
                    json_object *SubDetails_obj;
                    SubDetails_obj = json_object_new_object();
                    for(j = 0; j < responseDetail->DetailNumbers[i]; j++)
                    {       
                        pairsSubDtails = &responseDetail->pairsSubDetails[i][j];
                        json_object_object_add( SubDetails_obj, pairsSubDtails->key, json_object_new_string(pairsSubDtails->value));
                    }
                    json_object_array_add(arraySubDetails_obj, SubDetails_obj); 
                }              
                json_object_object_add(info_obj, "SubDetails", arraySubDetails_obj);
            }
            
            json_object_object_add( resp_obj, response->OpName, info_obj);
            json_object_object_add( result_obj, HTTP_API_BODY_RESP, resp_obj);
            
            to_string = json_object_to_json_string(result_obj);
            if(to_string)
                respContent = FxStrdup(to_string); 
            json_object_put(result_obj);
        }
        else
        {
            json_object_put(result_obj);
            json_object_put(resp_obj);
            json_object_put(info_obj);
        }
    }
    
    return respContent;
}

char *GetValueByKeyFromBody(http_api_request_body *body, const char *key)
{
    int i;
    dynamicKeyValuePair *pair = body->pairs;

    
    //FxDev_sys_log(LOG_LEVEL_DEBUG, "body", "count:%ld", body->count);
    for(i = 0; i < body->count; i++, pair++)
    {
        //FxDev_sys_log(LOG_LEVEL_DEBUG, "body", "key:%s %s", pair->key, key);
        if(0 == strncmp(key, pair->key, strlen(key)))
            return pair->value;
    }

    return NULL;
}

static int GenXmlResponseWithoutBody(int rsp_code, char *description, char **data)
{
#if 0
    xmlDocPtr doc = NULL;       
    xmlNodePtr root_node = NULL;
    char resp_code[HTTP_API_BODY_RESPCODE_MAX_LEN];
    char resp_description[HTTP_API_BODY_DESCRIPTION_MAX_LEN];
    xmlChar *content = NULL;
    char *rspContent = NULL;
    int len = 0;

    snprintf(resp_code, HTTP_API_BODY_RESPCODE_MAX_LEN, "%06d", rsp_code);

    doc = xmlNewDoc(BAD_CAST "1.0");
    root_node = xmlNewNode(NULL, BAD_CAST HTTP_API_BODY_RESP);
    xmlDocSetRootElement(doc, root_node);

    xmlNewTextChild(root_node, NULL, BAD_CAST HTTP_API_BODY_RESPCODE,
                    BAD_CAST resp_code);
    
    if(NULL != description && description[0] != '\0')
    {
        snprintf(resp_description, HTTP_API_BODY_DESCRIPTION_MAX_LEN, "%s", description);
        xmlNewTextChild(root_node, NULL, BAD_CAST HTTP_API_BODY_DESCRIPTION, BAD_CAST resp_description);
    }

    xmlDocDumpFormatMemory(doc, &content, &len, 0);
    xmlFreeDoc(doc);

    if(content)
    {
        rspContent = FxStrdup(content);
        xmlFree(content);
    }
    
    return rspContent; 
#endif
    return -1;
}

static int GenJsonResponseWithoutBody(int rsp_code, char *description, char **data)
{
    const char *content = NULL;
    char *rspContent = NULL;
    char resp_description[HTTP_API_BODY_DESCRIPTION_MAX_LEN];
    json_object *response_obj = NULL;
    int len  = 0;

    response_obj = json_object_new_object();
    if(response_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    json_object_object_add(response_obj, HTTP_API_BODY_CODE,
                           json_object_new_int(rsp_code));
    
    if(NULL != description && description[0] != '\0')
    {
        snprintf(resp_description, HTTP_API_BODY_DESCRIPTION_MAX_LEN, "%s", description);
        json_object_object_add(response_obj, HTTP_API_BODY_DESCRIPTION,
                               json_object_new_string(resp_description));
    }

    content = json_object_to_json_string(response_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    json_object_put(response_obj);
    return 0;
}

int GenJsonResponseHandleType95(int rsp_code, char *virtualKey, char **data)
{
    const char *content = NULL;
    char *rspContent = NULL;
    char resp_description[HTTP_API_BODY_DESCRIPTION_MAX_LEN];
    json_object *response_obj = NULL, *response_data_obj= NULL;
    int len  = 0;

    response_obj = json_object_new_object();
    if(response_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    response_data_obj = json_object_new_object();
    if(response_data_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response data object failed");
        return -1;
    }

    json_object_object_add(response_data_obj, "retcode",  json_object_new_int(rsp_code));
    json_object_object_add(response_data_obj, "virtualKey",   json_object_new_string(virtualKey));
    json_object_object_add(response_obj,      "response", response_data_obj);

    content = json_object_to_json_string(response_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    json_object_put(response_obj);
    return 0;
}

int GenJsonResponseHandleType97(int rsp_code, int nextAction, char **data)
{
    const char *content = NULL;
    char *rspContent = NULL;
    char resp_description[HTTP_API_BODY_DESCRIPTION_MAX_LEN];
    json_object *response_obj = NULL, *response_data_obj= NULL, *nextAction_data_obj = NULL, *params_obj = NULL;
    int len  = 0;

    response_obj = json_object_new_object();
    if(response_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    response_data_obj = json_object_new_object();
    if(response_data_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response data object failed");
        return -1;
    }

    json_object_object_add(response_data_obj, "retcode",  json_object_new_int(rsp_code));
 
    nextAction_data_obj = json_object_new_object();
    json_object_object_add(nextAction_data_obj, "action",  json_object_new_int(nextAction));

    switch(nextAction)
    {
/*
"nextAction" : {
    "action" : 1,
    "params" : {
        //下面四个参数选择其中之一
        "voiceId" : "播放语音文件id",
        "voiceName" : "播放语音文件唯一名称",
        "voiceTempId": "播放语音模板id",
        "voiceTempName": "播放语音模板名称",
        //语音模板参数，多个参数见用英文","
号隔开，当选择voiceTempId或者voiceTempName时需要传入
        "voiceTempParams": "语音模板参数",

        "allowBreak" : "是否允许打断: 0-不允许 1-允许"
    }
}
*/
        case 1: // 放音
        {
            params_obj = json_object_new_object();
            
            json_object_object_add(params_obj, "voiceTempName",  json_object_new_string("testvoice1"));
            json_object_object_add(params_obj, "allowBreak",  json_object_new_string("1"));
        
            json_object_object_add(nextAction_data_obj, "params",  params_obj);
            break;
        }
/*
"nextAction" : {
    "action" : 2,
    "params" : {
        //下面四个参数选择其中之一
        "voiceId" : "播放语音文件id",
        "voiceName" : "播放语音文件唯一名称",
        "voiceTempId": "播放语音模板id",
        "voiceTempName": "播放语音模板名称",
        //语音模板参数，多个参数见用英文","
号隔开，当选择voiceTempId或者voiceTempName时需要传入
        "voiceTempParams": "语音模板参数",

        "allowBreak" : "是否允许打断: 0-不允许 1-允许",
        "getKeyNumber" : "获取按键位数",
        "getKeyTimeout" : "收键超时时间",
        "endWithHashKey" : "是否以#号键结束, 0-不是, 1-是"
    }
}
*/
        case 2: // 放音收号
        {
            params_obj = json_object_new_object();

            json_object_object_add(params_obj, "voiceName",      json_object_new_string("语音IVR"));
            json_object_object_add(params_obj, "getKeyNumber",   json_object_new_string("1"));
            json_object_object_add(params_obj, "getKeyTimeout",  json_object_new_string("10"));
            json_object_object_add(params_obj, "endWithHashKey", json_object_new_string("0"));
            json_object_object_add(params_obj, "allowBreak",     json_object_new_string("1"));
        
            json_object_object_add(nextAction_data_obj, "params",  params_obj);
            break;
        }
/*
"nextAction" : {
    "action" : 3,
    "params" : {
        "acdId" : "技能组id",
        "acdName" : "技能组名称",
        "useAcdValue" : "0-不使用技能组配置 1-使用技能组配置",
        "queueTime" : "排队超时时长",
        "switchTimes" : "坐席流转次数",
        "ringTimeout" : "坐席振铃超时时长",
        "customerMemory" : "0-不记忆 1-优先熟客记忆 2-强制熟客记忆"
    }
}
*/
        case 3: // 转技能组
        {
            params_obj = json_object_new_object();

        
            json_object_object_add(nextAction_data_obj, "params",  params_obj);
            break;
        }   

/*
"nextAction" : {
    "action" : 4,
    "params" : {
        "workNumber" : "1001,1002,1003",
        "number" : "1001,1002,1003",
        "queueTime" : "坐席忙时排队时长",
        "ringTimeout" : "多坐席情况下，坐席振铃超时时长",
    }
}
*/
        case 4: // 转坐席
        {
            params_obj = json_object_new_object();


            json_object_object_add(params_obj, "workNumber",   json_object_new_string("8111"));
            json_object_object_add(params_obj, "number",       json_object_new_string("8111"));
            json_object_object_add(params_obj, "queueTime",    json_object_new_string("0"));
            json_object_object_add(params_obj, "ringTimeout",  json_object_new_string("10"));

        
            json_object_object_add(nextAction_data_obj, "params",  params_obj);
            break;
        }   

/*
"nextAction" : {
    "action" : 5,
    "params" : {
        "called" : "外线被叫号码",
        "outNumber" : "呼出总机号码"
    }
}
*/
        case 5: // 转外线
        {
            params_obj = json_object_new_object();

            json_object_object_add(params_obj, "called",   json_object_new_string("15850683338"));
            json_object_object_add(params_obj, "outNumber",json_object_new_string("02566684371"));
        
            json_object_object_add(nextAction_data_obj, "params",  params_obj);
            break;
        }         

/*
"nextAction" : {
    "action" : 6,
    "params" : {
        "ivrFlowId" : "IVR流程id",
        "ivrFlowName" : "IVR流程名称"
    }
}
*/
        case 6: // 转其他IVR流程
        {
            params_obj = json_object_new_object();

        
            json_object_object_add(nextAction_data_obj, "params",  params_obj);
            break;
        } 
        
/*
"nextAction" : {
    "action" : 7
}
*/
        case 7: // 结束流程
        {
            break;
        }
    }

    json_object_object_add(response_data_obj, "nextAction",  nextAction_data_obj);

    json_object_object_add(response_obj,      "response", response_data_obj);

    content = json_object_to_json_string(response_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    json_object_put(response_obj);
    return 0;
}

int GenJsonResponseWithoutBody2(int rsp_code, char *reason, char **data)
{
    const char *content = NULL;
    char *rspContent = NULL;
    char resp_description[HTTP_API_BODY_DESCRIPTION_MAX_LEN];
    json_object *response_obj = NULL, *response_data_obj= NULL;
    int len  = 0;

    response_obj = json_object_new_object();
    if(response_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    response_data_obj = json_object_new_object();
    if(response_data_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response data object failed");
        return -1;
    }

    json_object_object_add(response_data_obj, "retcode",  json_object_new_int(rsp_code));
    json_object_object_add(response_data_obj, "reason",   json_object_new_string(reason));
    json_object_object_add(response_obj,      "response", response_data_obj);

    content = json_object_to_json_string(response_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    json_object_put(response_obj);
    return 0;
}


int GenResponseWithoutBody(enum_content_type content_type, int rsp_code, char **data)
{
    return GenResponseWithDescription(content_type, rsp_code, NULL, data);
}

int GenResponseWithDescription(enum_content_type content_type, int rsp_code, char *description, char **data)
{
    if(content_type == content_type_xml)
        return GenXmlResponseWithoutBody(rsp_code, description, data);
    else if(content_type == content_type_json)
        return GenJsonResponseWithoutBody(rsp_code, description, data);
}

int GenApiDataWithResuestBody(http_api_request_body *body, char **data, char *action, 
                                          unsigned long seid,  unsigned long eid)
{
    const char *content = NULL;
    char *rspContent = NULL;
    json_object *data_obj = NULL;
    int len = 0, i = 0;
    
    data_obj = json_object_new_object();
    if(data_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    if(NULL != action)
    {
        json_object_object_add(data_obj, FX_JSON_ACTION, json_object_new_string(action));
    }

    json_object_object_add(data_obj, FX_JSON_SEID, json_object_new_int64(seid));
    json_object_object_add(data_obj, FX_JSON_EID,       json_object_new_int64(eid));
    
    for(;i<body->count;i++)
    {
        json_object_object_add(data_obj, body->pairs[i].key,
                               json_object_new_string(body->pairs[i].value));
    }
    content = json_object_to_json_string(data_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    json_object_put(data_obj);
    return 0;
}

http_api_request_body *GenResponseBodyCreate(long count)
{
    http_api_request_body *body = NULL;
    body = FX_MALLOC(http_api_request_body);
    body->count = 0;
    body->pairs = (dynamicKeyValuePair *)malloc(count*sizeof(dynamicKeyValuePair));
    memset(body->pairs, 0x0, count*sizeof(dynamicKeyValuePair));
    return body;
}

void GenResponseBodyDestory(http_api_request_body *body)
{
    if(body)
    {
        int i = 0;
        for(;i<body->count;i++)
        {
            if(body->pairs[i].value)
                FxFree(body->pairs[i].value);
        }
    
        if(body->pairs)
            FxFree(body->pairs);
            
        FxFree(body);
    }
    return ;
}

void GenResponseBodyAddKeyValuePair(http_api_request_body *body, const char *key, const char *value)
{
    FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "GenResponseBodyAddKeyValuePair enter1.");


    FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "GenResponseBodyAddKeyValuePair %ld %s %s.", body->count, key, value);

    Fx_strncpy(body->pairs[body->count].key, key, HTTP_BODY_KEY_MAX_LEN);
    body->pairs[body->count].value = (char *)malloc(MAX_BUF_LENGTH_64);
    Fx_strncpy(body->pairs[body->count].value, value, MAX_BUF_LENGTH_64);
    body->count++;
}

int GenResponseWithBody(enum_content_type content_type, int code, http_api_request_body *body, char **data)
{
    const char *content = NULL;
    char *rspContent = NULL;
    json_object *response_obj = NULL;
    int len = 0, i = 0;
    
    response_obj = json_object_new_object();
    if(response_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    json_object_object_add(response_obj, HTTP_API_BODY_CODE,
                           json_object_new_int(code));

    for(;i<body->count;i++)
    {
        json_object_object_add(response_obj, body->pairs[i].key,
                               json_object_new_string(body->pairs[i].value));
    }                           
    content = json_object_to_json_string(response_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    GenResponseBodyDestory(body);
    json_object_put(response_obj);
    return 0;
}

int GenApiDataWithClientGetInfoBody(int code, char **data)
{
    const char *content = NULL;
    char *rspContent = NULL;
    json_object *response_obj = NULL , *data_obj = NULL, *user_obj = NULL;
    int len = 0, i = 0;
    
    response_obj = json_object_new_object();
    if(response_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    json_object_object_add(response_obj, HTTP_API_BODY_CODE,
                           json_object_new_int(code));
    json_object_object_add(response_obj, HTTP_API_BODY_INFO,
                           json_object_new_string("success"));

    data_obj = json_object_new_object();
    if(data_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    json_object_object_add(data_obj, "real_domain",
                           json_object_new_string("106.15.183.72"));
    json_object_object_add(data_obj, "domain",
                           json_object_new_string("106.15.183.72"));
    json_object_object_add(data_obj, "http_port",
                           json_object_new_string("8080"));
    json_object_object_add(data_obj, "https_port",
                           json_object_new_string("8080"));
    json_object_object_add(data_obj, "epName",
                           json_object_new_string("testEpName"));
    json_object_object_add(data_obj, "port",
                           json_object_new_string("9990"));

    user_obj = json_object_new_object();
    if(user_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    json_object_object_add(user_obj, "mid",
                           json_object_new_string(""));
    json_object_object_add(user_obj, "uid",
                           json_object_new_string("8080"));
    json_object_object_add(user_obj, "eid",
                           json_object_new_string("1"));
    json_object_object_add(user_obj, "mobile",
                           json_object_new_string("15850683338"));
    json_object_object_add(user_obj, "number",
                           json_object_new_string("1000"));
    json_object_object_add(user_obj, "direct_number",
                           json_object_new_string("1000"));                      
    json_object_object_add(user_obj, "password",
                           json_object_new_string("123456"));
    json_object_object_add(user_obj, "displayname",
                           json_object_new_string("zhangff"));
    json_object_object_add(user_obj, "pinyin",
                           json_object_new_string("zhangff"));

    json_object_object_add(data_obj, "user",user_obj);

    json_object_object_add(response_obj, "data",data_obj);

    content = json_object_to_json_string(response_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    json_object_put(response_obj);
    return 0;
}

int GenCallRecordGetInfoBody(int code, DB_SESSION_RECORD *pDbRecord, 
DB_SESSION_DETAIL_RECORD *pDbDetailRecord, int count, char **data)
{
    const char *content = NULL;
    char *rspContent = NULL;
    json_object *response_obj = NULL , *call_record_obj = NULL, *call_detail_list_obj = NULL, *call_detail_obj = NULL;
    int len = 0, i = 0;
    char tmp[32] = {0};
    
    response_obj = json_object_new_object();
    if(response_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    json_object_object_add(response_obj, HTTP_API_BODY_CODE,
                           json_object_new_int(code));
    json_object_object_add(response_obj, HTTP_API_BODY_INFO,
                           json_object_new_string("success"));

    call_record_obj = json_object_new_object();
    if(call_record_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    snprintf(tmp, sizeof(tmp), "%lu", pDbRecord->seid);
    json_object_object_add(call_record_obj, "seid",
                           json_object_new_string(tmp));
    snprintf(tmp, sizeof(tmp), "%lu", pDbRecord->eid);
    json_object_object_add(call_record_obj, "eid",
                           json_object_new_string(tmp));
    json_object_object_add(call_record_obj, "session_id",
                           json_object_new_string(pDbRecord->session_id));
    snprintf(tmp, sizeof(tmp), "%d", pDbRecord->session_type);
    json_object_object_add(call_record_obj, "session_type",
                           json_object_new_string(tmp));
                           
    snprintf(tmp, sizeof(tmp), "%lu", pDbRecord->customer_id);
    json_object_object_add(call_record_obj, "customer_id",
                           json_object_new_string(tmp));
    json_object_object_add(call_record_obj, "customer_name",
                           json_object_new_string(pDbRecord->customer_name));
    json_object_object_add(call_record_obj, "customer_number",
                           json_object_new_string(pDbRecord->customer_number));
    json_object_object_add(call_record_obj, "customer_hide_number",
                           json_object_new_string(pDbRecord->customer_hide_number));
    json_object_object_add(call_record_obj, "customer_encrypte_number",
                           json_object_new_string(pDbRecord->customer_encrypte_number));
    json_object_object_add(call_record_obj, "customer_gw_number",
                           json_object_new_string(pDbRecord->customer_gw_number));
    snprintf(tmp, sizeof(tmp), "%lu", pDbRecord->customer_initiate_time);
    json_object_object_add(call_record_obj, "customer_initiate_time",
                           json_object_new_string(tmp));
    snprintf(tmp, sizeof(tmp), "%lu", pDbRecord->customer_ring_time);
    json_object_object_add(call_record_obj, "customer_ring_time",
                           json_object_new_string(tmp));
    snprintf(tmp, sizeof(tmp), "%lu", pDbRecord->customer_answer_time);
    json_object_object_add(call_record_obj, "customer_answer_time",
                           json_object_new_string(tmp));
    snprintf(tmp, sizeof(tmp), "%lu", pDbRecord->customer_disconnect_time);
    json_object_object_add(call_record_obj, "customer_disconnect_time",
                           json_object_new_string(tmp));

    if(count > 0)
    {
        call_detail_list_obj = json_object_new_array();
        if(call_detail_list_obj == NULL)
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
            return -1;
        }

        for (i = 0; i < count; i++)
        {
            call_detail_obj = json_object_new_object();

            snprintf(tmp, sizeof(tmp), "%d", pDbDetailRecord[i].call_index);
            json_object_object_add(call_record_obj, "call_index",
                                   json_object_new_string(tmp));
            json_object_object_add(call_detail_obj, "account_number",
                                   json_object_new_string(pDbDetailRecord[i].account_number));
            json_object_object_add(call_detail_obj, "account_name",
                                   json_object_new_string(pDbDetailRecord[i].account_name));
            json_object_array_add(call_detail_list_obj, call_detail_obj);
        }
        json_object_object_add(call_record_obj, "DetailRecord", call_detail_list_obj);
    }

    json_object_object_add(response_obj, "data", call_record_obj);

    content = json_object_to_json_string(response_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    json_object_put(response_obj);
    return 0;
}

int GenApiDataWithGetSeatDetailBody(int code,
unsigned long seid, unsigned long eid, char *enterprise_name, 
char *number, char *diaplayname, char *mobile, int answer_type, char **data)
{
    const char *content = NULL;
    char *rspContent = NULL;
    json_object *response_obj = NULL , *data_obj = NULL, *user_obj = NULL;
    int len = 0, i = 0;
    char tmp[32] = {0};
    
    response_obj = json_object_new_object();
    if(response_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    json_object_object_add(response_obj, HTTP_API_BODY_CODE,
                           json_object_new_int(code));
    json_object_object_add(response_obj, HTTP_API_BODY_INFO,
                           json_object_new_string("success"));

    data_obj = json_object_new_object();
    if(data_obj == NULL)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, "sys", "json new response object failed");
        return -1;
    }

    snprintf(tmp, sizeof(tmp), "%lu", seid);
    json_object_object_add(data_obj, "SuperEnterpriseId",
                           json_object_new_string(tmp));
    snprintf(tmp, sizeof(tmp), "%lu", eid);
    json_object_object_add(data_obj, "EnterpriseId",
                           json_object_new_string(tmp));
    json_object_object_add(data_obj, "EnterpriseName",
                           json_object_new_string(enterprise_name));
                           
    json_object_object_add(data_obj, "EnterpriseHttpAddr",
                           json_object_new_string("47.100.96.231:80"));
    json_object_object_add(data_obj, "EnterpriseRegAddr",
                           json_object_new_string("47.100.96.231:9991"));

    json_object_object_add(data_obj, "Number",
                           json_object_new_string(number));
    json_object_object_add(data_obj, "Diaplayname",
                           json_object_new_string(diaplayname));
    json_object_object_add(data_obj, "Mobile",
                           json_object_new_string(mobile));
    snprintf(tmp, sizeof(tmp), "%d", answer_type);
    json_object_object_add(data_obj, "AnswerType",
                           json_object_new_string(tmp));

    json_object_object_add(response_obj, "data", data_obj);

    content = json_object_to_json_string(response_obj);
    if(content)
    {
        len = strlen(content)+1;
        rspContent = FxMalloc(len);
        Fx_strncpy(rspContent, content, len);
        *data = rspContent;
    }
    json_object_put(response_obj);
    return 0;
}


static pthread_mutex_t FX_ReadCfgMutex = PTHREAD_MUTEX_INITIALIZER;
static Fxboot *bootcfg = NULL;

int ReadBootCfg(Fxboot *cfg)
{
    if(NULL == cfg)
        return HTTP_INTERNAL_SERVER_ERROR;

    pthread_mutex_lock(&FX_ReadCfgMutex);
    /* Read boot config */
    if(NULL == bootcfg)
    {
        bootcfg = ReadFxboot(FX_BOOT_CFG_FILE);
        if(NULL == bootcfg)
        {
            pthread_mutex_unlock(&FX_ReadCfgMutex);
            return HTTP_INTERNAL_SERVER_ERROR;
        }
    }
    memcpy((void *)cfg, (void *)bootcfg, sizeof(Fxboot));
    pthread_mutex_unlock(&FX_ReadCfgMutex);

    return 0;
}

void FreeBootCfg(void)
{
    pthread_mutex_lock(&FX_ReadCfgMutex);
    
    FREE_IF_NOT_NULL(bootcfg);
    
    pthread_mutex_unlock(&FX_ReadCfgMutex);
}


static pthread_mutex_t RedisInitMutex = PTHREAD_MUTEX_INITIALIZER;
static BOOL RedisInitialized = FALSE;

int ModInitRedis(char *redisHost,char *redisUsername,char *redisPassword,int redisPort)
{
    pthread_mutex_lock(&RedisInitMutex);
    
    if(!RedisInitialized)
    {
        fxRedisInit(redisHost, redisUsername, redisPassword, redisPort);
        RedisInitialized = TRUE;
    }

    pthread_mutex_unlock(&RedisInitMutex);
}

static pthread_mutex_t ApiMqInitMutex[64] = 
{
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,PTHREAD_MUTEX_INITIALIZER,
};

static int ApiMqQueueSendId[64] =
{
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
};


int ModInitApiMq(int index)
{
    pthread_mutex_lock(&ApiMqInitMutex[index]);
    
    if(ApiMqQueueSendId[index] < 0)
    {
        char buf[64] = {0};
        snprintf(buf, sizeof(buf), "%s_%d", FX_API_MQ_QUEUE_MESSAGE_FILE,index);
        ApiMqQueueSendId[index] = FxMessageQueueInit(buf);
    }

    pthread_mutex_unlock(&ApiMqInitMutex[index]);
}

int ModSendToRAMS(int mes_type, char *data, int len)
{
    int index = Get_API_MQ_Index_Quick(), snd_size = 0;
    BASE_COMMON_MESSAGE_BUF buf = {0};

    if(ApiMqQueueSendId[index] < 0)
    {
        ModInitApiMq(index);
    }
    
    buf.mtype    = FX_MQ_MESSAGE_TYPE_FOR_API;
    buf.mes_type = mes_type;
    snd_size += sizeof(int);
    memcpy(buf.mdata, (void *)data, len);
    snd_size += len;
    
    FxDev_sys_log(LOG_LEVEL_DEBUG, "", "%d size=%d len=%d data:%s", ApiMqQueueSendId[index], snd_size, len, data);
    FxSendToMessageQueue(ApiMqQueueSendId[index], (void *)&buf, snd_size);
    
    FREE_IF_NOT_NULL(data);
    return 0;
}

int ApiDbAccessEnterpriseInsert(char *name, char *key)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_INSERT;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"insert into %s.fx_enterprise(name, key, create_time) "
            "values('%s','%s', %lu)",FX_DEV_RUNNING_DB_NAME, name, key, time(NULL));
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

int ApiDbAccessEnterpriseRead(char *name, unsigned long *eid)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 1;
    
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select id from  %s.fx_enterprise where name='%s'", FX_DEV_RUNNING_DB_NAME, name);

    FxDev_sys_log(LOG_LEVEL_DEBUG, "db", "sql:%s", reqParam.sql_buf);

    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }

    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[0], rspData.result_buf);
    *eid = atol(tmp);
    return 0;
}

int ApiDbAccessEnterpriseReadByAppId(int index, char *appId, unsigned long *eid, unsigned long *seid, char *app_token, int *status)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 4;
    
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select id,seid,app_token,status from  %s.fx_enterprise where app_id='%s'", FX_DEV_RUNNING_DB_NAME, appId);

    FxDev_sys_log(LOG_LEVEL_DEBUG, "db", "sql:%s", reqParam.sql_buf);

    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }

    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[0], rspData.result_buf);
    *eid = atol(tmp);
    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[1], rspData.result_buf+rspData.rowLen[0]);
    *seid = atol(tmp); 
    snprintf(app_token, 64, "%.*s", rspData.rowLen[2], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]);
    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[3], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]);
    *status = atoi(tmp); 
    return 0;
}


int ApiDbAccessEnterpriseReadByNumber(char *number, 
unsigned long *eid, unsigned long *seid, char *name, int name_len, int *status)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 4;
    
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select id,seid,name,status from %s.fx_enterprise where number='%s'", 
             FX_DEV_RUNNING_DB_NAME, number);

    FxDev_sys_log(LOG_LEVEL_DEBUG, "db", "sql:%s", reqParam.sql_buf);

    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret)
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }
    
    FxDev_sys_log(LOG_LEVEL_DEBUG, "db", "%d %d %d %d result_buf:%s",rspData.rowLen[0], 
    rspData.rowLen[1],rspData.rowLen[2],rspData.rowLen[3], rspData.result_buf);

    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[0], rspData.result_buf);
    *eid = atol(tmp);
    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[1], rspData.result_buf+rspData.rowLen[0]);
    *seid = atol(tmp);
    snprintf(name, name_len, "%.*s", rspData.rowLen[2], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]);
    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[3], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]);
    *status = atoi(tmp);    
    return 0;
}


int ApiDbAccessPubAccountDelete( )
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControl_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_DELETE;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"delete from emicall_cc_running.fx_pub_account where pub_number='02566687872'");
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

int ApiDbAccessAccountReadByWorkNumber(unsigned long eid, char *work_number, char *number, int number_len,
char *displayname, int displayname_len,char *mobile, int mobile_len, int *answer_type, int *disabled)
{
    BaseControl_REQUEST_PARAM  reqParam;
    BaseControlRead_RESPONSE_DATA  rspData;
    int                        ret = -1, index = 0;
    char                       tmp[MAX_BUF_LENGTH_32] = {0};

    index = Get_DB_Index_Quick();
    memset(&reqParam, 0x0, sizeof(reqParam));
    memset(&rspData, 0x0, sizeof(rspData));
    reqParam.actionType = DB_ACCESS_ACTION_BASE_CONTROL_READ;
    reqParam.readCnt = 5;
    snprintf(reqParam.sql_buf, sizeof(reqParam.sql_buf),"select number,name,mobile,device_type,disabled from %s.%s "\
             "where eid=%lu and work_number='%s'", 
             DB_DATABASE_NAME, DB_TABLE_NAME_FX_ACCOUNT, eid, work_number);
    ret = DbChannelBaseControl(index,  &reqParam, (BaseControl_RESPONSE_DATA *)&rspData);
    if( DB_RET_NO_ERROR != ret )
    {
        return ret;
    }

    if( 1 != rspData.resultCnt)
    {
        return -1;
    }

    snprintf(number, number_len, "%.*s", 
             (int)rspData.rowLen[0], rspData.result_buf);
    snprintf(displayname, displayname_len, "%.*s", 
             rspData.rowLen[1], rspData.result_buf+rspData.rowLen[0]);
    snprintf(mobile, mobile_len, "%.*s", 
             rspData.rowLen[2], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]);
    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[3], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]);
    if( '\0' != tmp[0])
        *answer_type = atoi(tmp);
    snprintf(tmp, sizeof(tmp), "%.*s", rspData.rowLen[4], rspData.result_buf+rspData.rowLen[0]+rspData.rowLen[1]+rspData.rowLen[2]+rspData.rowLen[3]);
    if( '\0' != tmp[0])
        *disabled= atoi(tmp);

    return 0;
}


#define MAX_LOG_SIZE  1024

int ApiMyLoopRead(int fd, char *buf, int slice_length, int length)
{
    char *ptr = buf;
    int i = 0, recv_size = 0, left = length;
    int zero_num = 0;

    if (buf == NULL)
        return 501;

    while (left > 0)
    {
        if (left <= slice_length)
            recv_size = read(fd, ptr, left);
        else
            recv_size = read(fd, ptr, slice_length);
        if (recv_size < 0)
        {
            if (errno == EINTR)
                continue;
            else if ((errno == EAGAIN) && (i < 10))
            {
                ++i;
                continue;
            }
            else
            {
                if(errno > 0)
                    return errno;
                else
                    return 519;
            }
        }
        else if(recv_size == 0)
        {
            zero_num ++;
            if(zero_num > 16)
                return 518;
        }
        else
        {
            zero_num = 0;
            ptr += recv_size;
            left -= recv_size;
        }
    }

    return 0;
}

int ApiMyLoopWrite(int fd, char *buf, int slice_length, int length)
{
    char *ptr = buf;
    int i = 0, write_size = 0, left = length;

    if (buf == NULL)
    {
        return 501;
    }

    while (left > 0) {
        if (left <= slice_length)
            write_size = write(fd, ptr, left);
        else
            write_size = write(fd, ptr, slice_length);
        if (write_size < 0)
        {
            if (errno == EINTR)
                continue;
            else if ((errno == EAGAIN) && (i < 10))
            {
                ++i;
                continue;
            }
            else
            {
                if(errno > 0)
                    return errno;
                else
                    return 517;
            }
        }
        else
        {
            ptr += write_size;
            left -= write_size;
        }
    }

    return 0;
}

int ApiGetDataLengthFromOtherEnd(int fd, uInt64 *length)
{
    uInt64 package_length = 0;
    int recv_len = 0, i = 0;
    int left = sizeof(uInt64);
    char *ptr = (char *)&package_length;
    int zero_num = 0;

    if (length == NULL)
        return 501;
    
    while (left > 0)
    {
        recv_len = read(fd, ptr, left);
        if (recv_len < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }
            else if ((errno == EAGAIN) || (i < 10))
            {
                ++i;
                continue;
            }
            else
            {
                if(errno > 0)
                    return errno;
                else
                    return 519;
            }
        }
        else if(recv_len == 0)
        {
            zero_num ++;
            if(zero_num > 16)
                return 518;
        }
        else
        {
            zero_num = 0;
            ptr += recv_len;
            left -= recv_len;
        }
    }

    *length = (uInt64)package_length;

    return 0;
}

int ApiBaseCommChannelClose(int fd)
{
    close(fd);
    return 0;
}

int ApiBaseCommChannelConnectWithErrorLog(char *ServerId, BASE_COMM_CHANNEL_TYPE type, char **log)
{
    int connect_fd = 0, ret = -BASE_COMM_CHANNEL_INVALID_TYPE;
    static char error_log[MAX_LOG_SIZE+1];
    char ip[32];
    char port[16];
    char *p;

    memset(ip, 0, sizeof(ip));
    memset(port, 0, sizeof(port));

    error_log[0] = '\0';
    if (ServerId == NULL)
    {
        sprintf(error_log, "[%s:%d] ServerId is NULL", __func__, __LINE__);
        ret = -501;
        goto __error_exit__;
    }

    switch(type)
    {
        case BASE_UNIX_SOCKET_CHANNEL_TYPE:
            {
                struct sockaddr_un srv_addr;
                /* Create Unix Domain Socket */
                connect_fd = socket(AF_UNIX, SOCK_STREAM, 0);
                if (connect_fd < 0)
                {
                    sprintf(error_log, "[%s:%d] Create unix socket failed, errno:%d(%s)",
                                        __func__, __LINE__, errno, strerror(errno));
                    ret = -505;
                    goto __error_exit__;
                }
                srv_addr.sun_family = AF_UNIX;
                strcpy(srv_addr.sun_path, ServerId);

                /* Connect to Server */
                ret = connect(connect_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));
                if(ret >= 0)
                    return connect_fd;

                close(connect_fd);
                sprintf(error_log, "[%s:%d]Failed to connect to unix server, errno:%d(%s) ServerId:%s",
                                    __func__, __LINE__, errno, strerror(errno), ServerId);
                ret = -506;
            }
            break;
              
        default:
            sprintf(error_log, "Invalid channel type: %d", (int)type);
            ret = -500;
    }

__error_exit__:
    if(NULL != log)
        *log = error_log;
    return ret;
}

int ApiBaseCommChannelSendAndReceiveWithErrorLog(int fd, char *request, int req_len, char **response, int *resp_len, 
char **log)
{
    int ret = 0;
    uInt64 length = 0;
    ENCAPSULATION_DATA *encap_data = NULL;
    static char error_log[MAX_LOG_SIZE+1];

    error_log[0] = '\0';

    if (request == NULL || response == NULL || resp_len == NULL)
    {
        sprintf(error_log, "[%s:%d] Invalid argument: request: %016lx, response: %016lx, resp_len: %016lx, fd: %d",
                            __func__, __LINE__, (unsigned long)request, (unsigned long)response, (unsigned long)
resp_len, fd);
        ret = 501;
        goto __error_exit__;
    }

    encap_data = (ENCAPSULATION_DATA *)malloc(sizeof(ENCAPSULATION_DATA)+ req_len + 1);
    if (NULL == encap_data)
    {
        sprintf(error_log, "[%s:%d] Memory alloc for encap_data failed.", __func__, __LINE__);
        ret = 503;
        goto __error_exit__;
    }
    encap_data->length = req_len;
    if (__BYTE_ORDER == __BIG_ENDIAN)
        reverse_uInt64(&encap_data->length, sizeof(uInt64));
    memcpy((void *)encap_data->data, (void *)request, req_len);

    ret = ApiMyLoopWrite(fd, (char *)encap_data, SLICE_LENGTH, req_len + sizeof(ENCAPSULATION_DATA));
    if (ret != 0)
    {
        FREE_IF_NOT_NULL(encap_data);
        sprintf(error_log, "[%s:%d] MyLoopWrite failed, errno: %d", __func__, __LINE__, ret);
        if(ret < 500)
            ret = 517;
        goto __error_exit__;
    }

    ret = ApiGetDataLengthFromOtherEnd(fd, &length);
    if(ret != 0)
    {
        FREE_IF_NOT_NULL(encap_data);
        sprintf(error_log, "[%s:%d] GetDataLengthFromOtherEnd failed, errno: %d", __func__, __LINE__, ret);
        if(ret < 500)
            ret = 517;
        goto __error_exit__;
    }
    
    if (__BYTE_ORDER == __BIG_ENDIAN)
        reverse_uInt64(&length, sizeof(uInt64));

    *response = (char *)malloc(length + 1);
    if(*response == NULL)
    {
        FREE_IF_NOT_NULL(encap_data);
        sprintf(error_log, "[%s:%d] Memory alloc for response buffer failed.", __func__, __LINE__);
        ret = 503;
        goto __error_exit__;
    }

    ret = ApiMyLoopRead(fd, *response, SLICE_LENGTH, length);
    if(ret != 0)
    {
        FREE_IF_NOT_NULL(encap_data);
        free(*response);
        *response = NULL;
        sprintf(error_log, "[%s:%d] MyLoopRead failed, errno: %d", __func__, __LINE__, ret);
        if(ret < 500)
            ret = 517;
        goto __error_exit__;
    }
    
    FREE_IF_NOT_NULL(encap_data);
    *resp_len = length;
    return 0;

__error_exit__:
    if(NULL != log)
        *log = error_log;
    return ret;
}

int ApiChannelConnectToServer(int index, char *request,int request_len, 
                                         char **response, int *resp_len, char **error_log)
{
    int ret, fd;
    char ServerId[1024];

    if(NULL == response || NULL == resp_len)
    {
        return -1;
    }

    snprintf(ServerId, sizeof(ServerId), "/usr/local/FxDev/comm/api/ApiAccessServer_%02d", index);
    
    fd = ApiBaseCommChannelConnectWithErrorLog(ServerId, BASE_UNIX_SOCKET_CHANNEL_TYPE, NULL);
    if(fd < 0)
    {
        ret = 0 - fd;
        return ret;
    }
    
    ret = ApiBaseCommChannelSendAndReceiveWithErrorLog(fd, (char *)request, request_len,
                                                        (char **)response, resp_len, error_log);
    if(0 != ret)
    {
        ApiBaseCommChannelClose(fd); 
        return ret;
    }

    if(*response == NULL)
    {
        ApiBaseCommChannelClose(fd); 
        return -1;
    }
    
    ApiBaseCommChannelClose(fd); 
    return 0;
}

int ApiGetIndexQuick()
{
    srand((unsigned)time(NULL) + rand()); 
    return rand() % 64;
}

