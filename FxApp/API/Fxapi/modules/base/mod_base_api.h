/*
 *  mod_base_api.h
 */
#ifndef __INCLUDE_MOD_BASE_API_H__
#define __INCLUDE_MOD_BASE_API_H__

#include "mod_common.h"
#include "mysql.h"
#include "ConfigApi.h"

enum
{
    mod_base_ret_no_error = 0,
    mod_base_ret_invalid_parameter,
    mod_base_ret_getinfo_failed,
    mod_base_ret_update_comm_enterp_error,
};

typedef struct __mod_response_data__
{
    enum_content_type content_type;
    char OpName[MOD_API_OPERATION_NAME_MAX_LEN];
    keyValuePair *pairs;
    int index;
    int count;	
    int (*add)(void *, const char *, const char *);
    char *(*RespString)(void *);
    void (*free)(void *);
} MOD_RESPONSE_DATA;

typedef struct __mod_response_subdetail_data__
{
    MOD_RESPONSE_DATA response;
    keyValuePair **pairsSubDetails; 
    int subDetailsNumbers;
    int subDetailsCount;
    keyValuePair *pairsDetail;
    // int DetailNumbers[CALL_DETAIL_EXP_ITEMS_EACH_TIME];
    int *DetailNumbers;
    int DetailCount;
    int (*addSubDetails)(void *, const char *, const char *, int );
} MOD_RESPONSE_SUBDETAIL_DATA;


MOD_RESPONSE_DATA *CreateResponseData(char *OpName, enum_content_type content_type);
MOD_RESPONSE_SUBDETAIL_DATA *CreateResponseDataSubDetails(char *OpName, enum_content_type content_type);

char *GetValueByKeyFromBody(http_api_request_body *body, const char *key);

int GenResponseWithoutBody(enum_content_type content_type, int rsp_code, char **data);
int GenResponseWithDescription(enum_content_type content_type, int rsp_code, char *description, char **data);
int ReadBootCfg(Fxboot *cfg);
void FreeBootCfg(void);
int ModInitRedis(char *redisHost,char *redisUsername,char *redisPassword,int redisPort);
int EmicFlowCtrl(int index, char *sid, int num);
int RedisUpdateMsgNotify(int msg_type, char *accountSid, int divisor, double fee_diff);
int AccountBalanceJudgement(int index, HTTP_API_REQUEST *http_api_req);


http_api_request_body *GenResponseBodyCreate(long count);

void GenResponseBodyDestory(http_api_request_body *body);

void GenResponseBodyAddKeyValuePair(http_api_request_body *body, const char *key, const char *value);

int ApiGetIndexQuick();

#endif
