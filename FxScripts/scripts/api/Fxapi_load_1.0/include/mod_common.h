/*
 *  mod_common.h
 */
#ifndef __INCLUDE_MOD_COMMON_H__
#define __INCLUDE_MOD_COMMON_H__

#include "httpd.h"
#include "http_config.h"
#include "http_protocol.h"
#include "ap_config.h"
#include "util_script.h"
#include "BaseDefinition.h"
#include "FxapiBaseDefinition.h"
#include "ConfigApi.h"
#include <libxml/parser.h>
#include <libxml/tree.h>
#include "json-c/json.h"

/* HTTP api body string and length */
#define HTTP_API_BODY_RESP             "resp"
#define HTTP_API_BODY_RESPCODE         "respCode"
#define HTTP_API_BODY_CODE             "code"
#define HTTP_API_BODY_DESCRIPTION      "description"

#define HTTP_API_BODY_ACC_NUMBER       "Acc-Number"
#define HTTP_API_BODY_ACTION           "Action"
#define HTTP_API_BODY_NAME             "Name"
#define HTTP_API_BODY_ENTERPRISE_ID    "EnterpriseId"

#define HTTP_API_BODY_ENTERPRISE_NAME   "Enterprise-Name"
#define HTTP_API_BODY_ENTERPRISE_NUMBER "EnterpriseNumber"
#define HTTP_API_BODY_NUMBER           "Number"
#define HTTP_API_BODY_WORK_NUMBER      "WorkNumber"
#define HTTP_API_BODY_STATE            "State"
#define HTTP_API_BODY_SESSION_ID       "SessionId"
#define HTTP_API_BODY_CALLOUT_NUMBER   "Callout-Number"


#define HTTP_API_ACTION_ADD_SUPER_ENTERPRISE        "AddSuperEnterprise"
#define HTTP_API_ACTION_DEL_SUPER_ENTERPRISE        "DelSuperEnterprise"
#define HTTP_API_ACTION_UPD_SUPER_ENTERPRISE_STATUS "UpdSuperEnterpriseStatus"

#define HTTP_API_ACTION_ADD_ENTERPRISE        "AddEnterprise"
#define HTTP_API_ACTION_DEL_ENTERPRISE        "DelEnterprise"
#define HTTP_API_ACTION_UPD_ENTERPRISE_STATUS "UpdEnterpriseStatus"


#define HTTP_API_ACTION_CALLOUT               "Callout"
#define HTTP_API_ACTION_ANSWER                "Answer"
#define HTTP_API_ACTION_HANGUP                "Hangup"

#define HTTP_API_RESPONSE_ENTERPRISE_KEY     "Enterprise-Key"
#define HTTP_API_RESPONSE_SESSION_ID         "Session-Id"


#define HTTP_API_BODY_APPID            "appId"
#define HTTP_API_BODY_VERIFYCODE       "verifyCode"
#define HTTP_API_BODY_FROM              "from"
#define HTTP_API_BODY_TO                    "to"
#define HTTP_API_BODY_CALLID           "callId"
#define HTTP_API_BODY_DISPLAYMODE      "displayMode"
#define HTTP_API_BODY_USERDATA         "userData"
#define HTTP_API_BODY_CREATETIME       "createTime"
#define HTTP_API_BODY_MOBILE           "mobile"
#define HTTP_API_BODY_PHONE            "phone"
#define HTTP_API_BODY_DIRECTNUMBER     "directNumber"
#define HTTP_API_BODY_CALLTIME         "callTime"
#define HTTP_API_BODY_DISPLAYNAME      "displayName"
#define HTTP_API_BODY_PROVINCEID       "provinceId"
#define HTTP_API_BODY_EMAIL            "email"
#define HTTP_API_BODY_LOGINPWD         "loginPwd"
#define HTTP_API_BODY_EMAILVERIFYCODE  "emailVerifyCode"
#define HTTP_API_BODY_EMAILVERIFYTIME  "emailVerifyTime"
#define HTTP_API_BODY_FEEDEDUCTIONMODE "feeDeductionMode"
#define HTTP_API_BODY_FREEBALANCE      "freebalance"
#define HTTP_API_BODY_BALANCETHRESHOLD "balanceThreshold"
#define HTTP_API_BODY_FORBIDMAINACCOUNTCALL "forbidMainAccountCall"
#define HTTP_API_BODY_BALANCEALERTDONE "balanceAlertDone"
#define HTTP_API_BODY_CHARGINGPROVINCIAL "chargingProvincial"
#define HTTP_API_BODY_ID               "id"
#define HTTP_API_BDOY_ACCOUNTSID       "accountSid"  
#define HTTP_API_BODY_SUBACCOUNTSID    "subAccountSid"
#define HTTP_API_BODY_SUBACCOUNTTOKEN  "subAccountToken"
#define HTTP_API_BODY_SWITCHNUMBER     "switchNumber"
#define HTTP_API_BODY_SWITCHNUMBERS    "switchNumbers"

#define HTTP_API_BODY_TOTALNUMBER      "totalNumber"
#define HTTP_API_BODY_PASSWORD         "password"
#define HTTP_API_BODY_CHARGEMODE       "chargeMode"
#define HTTP_API_BODY_ENTERPRISEID     "enterpriseId"
#define HTTP_API_BODY_UPDATETIME       "updateTime"
#define HTTP_API_BODY_TYPE             "type"
#define HTTP_API_BODY_CALLER           "caller"
#define HTTP_API_BODY_CALLED           "called"
#define HTTP_API_BODY_ESTABLISHTIME    "establishTime"
#define HTTP_API_BODY_HANGUPTIME       "hangupTime"
#define HTTP_API_BODY_STATUS           "status"
#define HTTP_API_BODY_STATUS_DURATION  "statusDuration"
#define HTTP_API_BODY_CUSTOMER         "customer"
#define HTTP_API_BODY_DURATION         "duration"
#define HTTP_API_BODY_RECORDURI        "recordUri"
#define HTTP_API_BODY_STARTTIME        "startTime"
#define HTTP_API_BODY_ENDTIME          "endTime"
#define HTTP_API_BODY_EXNUMBER         "exNumber"
#define HTTP_API_BODY_RESTCALLTIME     "restCallTime"
#define HTTP_API_BODY_ENTERPRISENAME   "enterpriseName"
#define HTTP_API_BODY_URL              "url"
#define HTTP_API_BODY_NICKNAME         "nickName"
#define HTTP_API_BODY_CALLREQURL       "callreqUrl"
#define HTTP_API_BODY_LASTMAXID        "lastMaxId"
#define HTTP_API_BODY_MAX_NUM          "maxNumber"
#define HTTP_API_BODY_BILLID           "billId"
#define HTTP_API_BODY_VOICEID          "voiceId"
#define HTTP_API_BODY_SUBNUMBER        "subNumber"
#define HTTP_API_BODY_ADTEL            "adtel"
#define HTTP_API_BODY_NUMBERA          "numberA"
#define HTTP_API_BODY_NUMBERB          "numberB"
#define HTTP_API_BODY_EFFECT_DURATION  "maxAge"
#define HTTP_API_BODY_MODE             "mode"
#define HTTP_API_BODY_RING_DURATION    "ringDuration"
#define HTTP_API_BODY_USENUMBER        "useNumber"
#define HTTP_API_BODY_OUTNUMBER        "outNumber"
#define HTTP_API_BODY_NUMBERPAIRID     "numberPairId"
#define HTTP_API_BODY_VIRTUALNUMBERID     "virtualNumberId"
#define HTTP_API_BODY_VIRTUALNUMBERLIST   "virtualNumberList"
#define HTTP_API_BODY_NUMBERPAIRLIST      "numberPairList"
#define HTTP_API_BODY_INFO                "info"
#define HTTP_API_BODY_RULEID              "ruleId"
#define HTTP_API_BODY_NUMBERPAIR          "numberPair"
#define HTTP_API_BODY_VIRTUALNUMBER       "virtualNumber"
#define HTTP_API_BODY_CALLERMOBILE        "callerMobile"
#define HTTP_API_BODY_CALLEDMOBILE        "calledMobile"








#define HTTP_API_BODY_TEXT             "text"
#define HTTP_API_BODY_TEXTID           "textId"
#define HTTP_API_BODY_EFFECTDURATION   "maxAge"

#define HTTP_API_BODY_GETFEEDBACK       "getFeedBack"
#define HTTP_API_BODY_FEEDBACKMODE      "feedBackMode"
#define HTTP_API_BODY_KEYRANGE          "keyRange"
#define HTTP_API_BODY_CALLLIMIT_TIME    "callLimitTime"

#define HTTP_API_BODY_REPEATTIMES       "repeatTimes"                   /* for voiceNotify keyFeedback */
#define HTTP_API_BODY_KEYWAITTIME       "keyWaitTime"

#define HTTP_API_BODY_PID               "pid"                           /* for group operation  */
#define HTTP_API_BODY_GROUPNAME         "groupName"
#define HTTP_API_BODY_GID               "gid"
#define HTTP_API_BODY_WORKNUMBER        "workNumber"

#define HTTP_API_BODY_TOTAL_USER_MAX    "totalUserMax"
#define HTTP_API_BODY_TOTAL_USER_AMOUNT "totalUserAmount"

#define HTTP_API_BODY_CC_USER_MAX       "callCenterUserMax"
#define HTTP_API_BODY_CC_USER_AMOUNT    "callCenterUserAmount"

#define HTTP_API_BODY_TEMP_USER_MAX     "tempUserMax"
#define HTTP_API_BODY_TEMP_USER_AMOUNT  "tempUserAmount"

#define HTTP_API_BODY_IM_USER_MAX       "imUserMax"
#define HTTP_API_BODY_IM_USER_AMOUNT    "imUserAmount"

#define HTTP_API_BODY_CONTENT          "content"                         /* for voice_text template */
#define HTTP_API_BODY_TEMPLATE         "template"
#define HTTP_API_BODY_TEMPLATE_MAX_NUM 16
#define HTTP_API_BODY_TEXT_CONTENT_MAX_LEN  (500 * VOICE_NOTIFY_MAX_CALLED)
#define HTTP_API_BODY_TEXT_SINGLE_UNIT_MAX_LEN  500
#define HTTP_API_BODY_NEW_TEXT_FILE_MAX_LEN (500 + HTTP_API_BODY_TEXT_SINGLE_UNIT_MAX_LEN)

#define HTTP_API_BODY_REPEATTIMES_MIN_VALUE 0
#define HTTP_API_BODY_REPEATTIMES_MAX_VALUE 5
#define HTTP_API_BODY_REPEATTIMES_DEFAULT   3
#define HTTP_API_BODY_KEYWAITTIME_MIN_VALUE 5
#define HTTP_API_BODY_KEYWAITTIME_MAX_VALUE 20
#define HTTP_API_BODY_KEYWAITTIME_DEFAULT   8

#define HTTP_API_BODY_DATE_TIME_MAX_LEN     32
#define HTTP_API_BODY_CALLID_MAX_LEN        CALL_RECORD_CALLID_MAX_LEN
#define HTTP_API_BODY_RESPCODE_MAX_LEN      16
#define HTTP_API_BODY_CONTENT_MAX_LEN       1024
#define HTTP_API_BODY_VERIFYCODE_MAX_LEN    16

#define HTTP_API_BODY_PHONE_NUM_MAX_LEN     32
#define HTTP_API_BODY_PROVINCEID_MAX_LEN    16

#define MOD_API_FUNCTION_NAME_MAX_LEN   64
#define MOD_API_OPERATION_NAME_MAX_LEN  64

#define HTTP_URL_SIG_MAX_LEN                    33
#define HTTP_SIG_HASH_MAX_LEN                   256
#define HTTP_HEADER_AUTHORIZATION_MAX_LEN       128
#define HTTP_AUTHORIZATION_DECODE_MAX_LEN       128
#define HTTP_TIME_FORMAT_MAX_LEN                15

/************** FOR PICC 2017-02-20 ********************/
#define HTTP_API_BODY_AGENTLD              "agentId"     // 工号 workNumber
#define HTTP_API_BODY_STATION              "station"     // 总机+分机 
#define HTTP_API_BODY_DNIS                 "dnis"        // 客户号码/被叫
#define HTTP_API_BODY_PERMISSION           "permission"  // 鉴权字符串
#define HTTP_API_BODY_EVENT                "event"       // 事件类型
#define HTTP_API_BODY_RECORDID             "recordId"    // 录音ID "recordId.MP3" 
#define HTTP_API_BODY_IP                   "ip" 
#define HTTP_API_BODY_PORT                 "port"
#define HTTP_API_BODY_URL                  "url"    
#define HTTP_API_BODY_PICC_PASSWORD        "passWord"    // 客户号码/被叫
#define HTTP_API_BODY_REASON               "reason"
#define HTTP_API_BODY_AGENTFROM            "agentForm"   // 客户代码

#define HTTP_API_BODY_RESULT               "result"      // 结果
#define HTTP_API_BODY_EXEREMK              "exeRemk"     // 失败详情 
#define HTTP_API_BODY_RECORDURL            "recordURL"   // 录音的url 
#define HTTP_API_BODY_FUNCTION             "function"    // 工号 workNumber
#define HTTP_API_BODY_UCID                 "ucid"        // 工号 recordId
#define HTTP_API_BODY_RECORDURLZIP         "recordURLzip"   // 录音的url 

#define HTTP_API_BODY_PICCNUMBER         	"piccNumber"   // 湖南人保坐席编码（930001）
/**********************************/

/****FOR MAINACCOUNT MANAGERMENT TOOL***********/
#define HTTP_API_BODY_ACCOUNTSID    "accountSid"
#define HTTP_API_BODY_ACCOUNTTOKEN  "accountToken"
#define HTTP_API_BODY_CHARGETYPE "chargeType"
#define HTTP_API_BODY_CHARGEDIFF "charge_diff"
#define HTTP_API_BODY_BALANCE       "balance"
#define HTTP_API_BODY_APPTYPE       "appType"
#define HTTP_API_BODY_APPINDUSTRY   "appIndustry"
#define HTTP_API_BODY_APPNAME       "appName"
#define HTTP_API_BODY_CALLESTABLISHURL   "callestablishUrl" 
#define HTTP_API_BODY_CALLHANGUPURL      "callhangupUrl"
#define HTTP_API_BODY_VOICENOTIFYURL     "voicenotifyUrl"
#define HTTP_API_BODY_VOICECODEURL       "voicecodeUrl"
#define HTTP_API_BODY_APPCALLBACKID      "appCallbackId"
#define HTTP_API_BODY_APPCALLBACKKEY     "appCallbackKey"
#define HTTP_API_BODY_KEYFEEDBACKURL     "keyFeedBackUrl"
#define HTTP_API_BODY_CALLTRANSFERURL    "calltransferUrl"
#define HTTP_API_BODY_RECORD_SD_URL      "record_sd_url"
#define HTTP_API_BODY_RECORD_BD_URL      "record_bd_url"
#define HTTP_API_BODY_CALLERLIMITED      "callerLimited"
#define HTTP_API_BODY_CALLEDLIMITED      "calledLimited"
#define HTTP_API_BODY_ONLINETIME         "onlineTime"
#define HTTP_API_BODY_APPCALLBACKPROTOID     "appCallbackProtoId"
#define HTTP_API_BODY_MAXVOICENUM        "maxVoiceNum"
#define HTTP_API_BODY_MAXTEXTNUM         "maxTextNum"
#define HTTP_API_BODY_MAXTEXTLENGTH      "maxTextLength"
#define HTTP_API_BODY_WHITELISTMAXNUM    "whiteListMaxNum"
#define HTTP_API_BODY_DAILYMAXCALLS      "dailyMaxCalls"
#define HTTP_API_BODY_VOICEVERIFY        "voiceVerify"
#define HTTP_API_BODY_LOCALRECORDDOWNLOAD "localRecordDownload"


#define HTTP_API_BODY_DESCRIPTION_MAX_LEN     256




#define MAX_VOICE_NUM       16
#define MAX_TEXT_NUM        16
#define MAX_TEXT_LENGTH     500
#define MAX_SIGNATURE_LENGTH (8 * 8)


/****FOR SMS ***********/
#define HTTP_API_BODY_SIGNATURE     "signature"
#define HTTP_API_BODY_SIGNATUREID   "signatureId"
#define HTTP_API_BODY_TEMPLATEID    "templateId"
#define HTTP_API_BODY_TEXT_TYPE     "textType"
#define HTTP_API_BODY_SEND_TIME     "sendTime"
#define HTTP_API_BODY_SMS_VERIFY_CODE    "verifyCode"
#define HTTP_API_BODY_TEMPL_TEXT    "templText"

#define HTPT_API_BODY_SMS_GATE_WAY   "smsGateWay"
#define HTPT_API_BODY_SMS_ACCOUNT    "smsAccount"
#define HTPT_API_BODY_SMS_PASSWORD   "smsPassword"


/**********************************/

/****FOR workTime    added by zt,10171117 ***********/
#define HTTP_API_BODY_WEEK        "week"
#define HTTP_API_BODY_IN_EFFECT        "in_effect"
#define HTTP_API_BODY_TIMEID       "timeId"
//added by huanglin 2018/11/04
#define HTTP_API_BODY_DATE           "date"
#define HTTP_API_BODY_TIME           "time"
#define HTTP_API_BODY_START_DATE        "startDate"
#define HTTP_API_BODY_END_DATE        "endDate"

/**********************************/


/******for called limit  2017-11-22**********************/
#define MAX_CALLED_LIMIT_DAY                    10
#define MAX_CALLED_LIMIT_WEEK                   25 
#define MAX_CALLED_LIMIT_MONTH                  50
#define HTTP_API_BODY_CALLED_LIMIT_TYPE         "limitType"
#define HTTP_API_BODY_CALLED_LIMIT_DAY          "dayLimit"
#define HTTP_API_BODY_CALLED_LIMIT_WEEK         "weekLimit"
#define HTTP_API_BODY_CALLED_LIMIT_MONTH        "monthLimit"
/********************************************************/

/*******add tgzurl 2018-01-03 ***************************/
#define HTTP_API_BODY_TGZURL                    "tgzurl"
/********************************************************/

/******for A-M-ext-N-B **********************************/
#define SERVICENUMBERS_PAIR_MAX_COUNT           500
#define SERVICENUMBERS_PAIR_ELEMENT_COUNT       2
#define SERVICENUMBERS_MAX_LEN                  (1024*20)
#define HTTP_API_BODY_SERVICENUMBER             "serviceNumber"
#define HTTP_API_BODY_SUCCESS                   "success"
#define HTTP_API_BODY_FAIL                      "fail"


#define HTTP_API_BODY_CURVOICENUM               "curVoiceNum"
#define HTTP_API_BODY_CURTEXTNUM                "curTextNum"

/********************************************************/

/****FOR numberPairList and virtualNumberList    added by zt,20180108 ***********/
#define NUMBER_PAIR_LIST_MAX_NUM      500
#define VIRTUAL_NUMBER_LIST_MAX_NUM   500

/**********************************/

/*start, added by zt, for batchCalls*/
#define HTTP_API_BODY_BATCHCALLS_TASK_NAME     "name"
#define HTTP_API_BODY_BATCHCALLS_WORKNUMBERS   "workNumbers"
#define HTTP_API_BODY_BATCHCALLS_CALL_RATE     "callRate"
#define HTTP_API_BODY_BATCHCALLS_STARTTIME     "startTime"
#define HTTP_API_BODY_BATCHCALLS_ENDTIME       "endTime"
#define HTTP_API_BODY_BATCHCALLS_TASK_ID       "taskId"
#define HTTP_API_BODY_BATCHCALLS_TELS          "tels"
#define HTTP_API_BODY_BATCHCALLS_BATCH_ID      "batchId"
#define HTTP_API_BODY_BATCHCALLS_LIMIT         "limit"
#define HTTP_API_BODY_BATCHCALLS_OFFSET        "offset"
#define HTTP_API_BODY_BATCHCALLS_AUTO_ANSWER   "autoAnswer"

#define HTTP_API_BODY_BATCHCALLS_TELS_CUSTOMERTEL   "customerTel"
#define HTTP_API_BODY_BATCHCALLS_TELS_CUSTOMERNAME  "customerName"
#define HTTP_API_BODY_BATCHCALLS_TELS_USERDATA      "userData"


#define HTTP_API_BODY_BATCHCALLS_PRESTARTTIME     "preStartTime"
#define HTTP_API_BODY_BATCHCALLS_PREENDTIME       "preEndTime"




#define HTTP_API_BODY_BATCHCALLS_TASKID                 "taskId"
#define HTTP_API_BODY_BATCHCALLS_STATUS                 "status"
#define HTTP_API_BODY_BATCHCALLS_MAXNUMBER              "maxNumber"

#define HTTP_API_BODY_COUNT                             "count"
#define HTTP_API_BODY_ATTRIBUTION                       "attribution"

#define HTTP_API_BODY_BATCHCALLS_CONNECTION_RATE        "preset_connection_rate"    //add for cm by hl 2018/11/19
#define HTTP_API_BODY_BATCHCALLS_SET_SWITCH_NUMBER      "isset_switch_number"
#define HTTP_API_BODY_BATCHCALLS_SET_PICKUP_VOICE       "isset_pickup_voice"
#define HTTP_API_BODY_BATCHCALLS_PICKUP_VOICE_ID        "pickup_voice_id"
#define HTTP_API_BODY_BATCHCALLS_SWITCH_NUMBER_MODE     "switch_number_mode"
#define HTTP_API_BODY_BATCHCALLS_SWITCH_NUMBER_CALL_MODE     "switch_number_call_mode"
#define HTTP_API_BODY_BATCHCALLS_SWITCH_NUMBER_CALL_ATTRIBUTION     "switch_number_attribution"
#define HTTP_API_BODY_BATCHCALLS_SWITCH_NUMBER_LIST     "switch_number_list"
#define HTTP_API_BODY_BATCHCALLS_PICKUP_VOICE_SOURCE     "pickup_voice_source"
#define HTTP_API_BODY_BATCHCALLS_PICKUP_VOICE_ID         "pickup_voice_id"
#define HTTP_API_BODY_BATCHCALLS_PICKUP_VOICE_CONTENT    "pickup_voice_content"
#define HTTP_API_BODY_BATCHCALLS_UNIQUE_TASK_ID          "unique_task_ids"
#define HTTP_API_BODY_BATCHCALLS_GID                     "gid"

/*end, added by zt, for batchCalls*/

/*added by zt 20190307,for multiCallOut*/
#define HTTP_API_BODY_ERRORCODE      "errorCode"
#define HTTP_API_BODY_REASON         "reason"

typedef enum
{
    api_function_api         = 0,
    api_function_application,
    api_function_client,
    api_function_enterprise,
    api_function_gateway,
    api_function_account,
    api_function_group,
    
    api_function_seat,
    api_function_call,
    api_function_robot,
    api_function_call_record,

    api_function_conference, 

    api_function_emic_test,
    api_function_invalid = 110,
} enum_api_function;

typedef enum
{   
    /*application operation*/
    api_operation_application_Admin       = 100,
    api_operation_application_GetAppToken = 101,
    api_operation_application_EnterpriseControl = 102,


    api_operation_Seat = 103,
    api_operation_Call = 104,

    api_operation_GetSeatDetail = 105,


    api_operation_Robot = 106,

    api_operation_GetCallRecord = 107,


    api_operation_EmicIVRQuery  = 108,


    /*client operation*/
    api_operation_client_GetInfo          = 200,


    /*enterprise operation*/
    api_operation_enterprise_base         = 300,
    api_operation_enterprise_UpdWorkTime  = 301,
    api_operation_enterprise_UpdConfig    = 302,

    /*gateway operation*/
    api_operation_gateway_base            = 400,

    /*account operation*/
    api_operation_account_base            = 500,
    api_operation_account_AddAccount      = 501,
    api_operation_account_DelAccount      = 502,
    api_operation_account_UpdAccount      = 503,
    api_operation_account_UpdAccountState = 504,

    /* api operation*/
    api_operation_api_createStaff       = 600,
    api_operation_api_deleteStaff       = 601,
    api_operation_api_createSipPhone    = 602,
    api_operation_api_deleteSipPhone    = 603,
    api_operation_api_staffControl      = 604,
    api_operation_api_staffCallout      = 605,
    api_operation_api_staffAnswer       = 606,    
    api_operation_api_staffRefuse       = 607,    
    api_operation_api_staffHangup       = 608,
    api_operation_api_getRecordUrl      = 609,


    /*call operation*/
    api_operation_call_base = 400,

    /* conference operation */
    api_operation_conference_bace = 1000,

    api_operation_invalid = 1100,
} enum_api_operation;

typedef enum
{
    content_type_invalid = 0x0000,
    content_type_xml = 0x0001,
    content_type_json = 0x0002   
} enum_content_type;

typedef enum
{
    call_type_call_back = 0,
    call_type_multi_call,
    call_type_voice_code
} enum_call_type;

typedef enum
{
	call_display_not_change_number = 0,
	call_display_change_number
}enum_call_display;

typedef struct __mod_operation_info__
{
    char operationName[MOD_API_OPERATION_NAME_MAX_LEN];
    enum_api_operation operationType;
    int (*HandleOperationName)(int, void*, char**);
} mod_operation_info;

typedef struct __mod_function_info__
{
    char funcName[MOD_API_FUNCTION_NAME_MAX_LEN];
    enum_api_function funcType;
    int (*OperationType)(char *, mod_operation_info**);
} mod_function_info;

typedef struct
{
    mod_function_info  *funcInfo;
    mod_operation_info *operationInfo;
    char sig[ACCOUNT_SID_MAX_LEN];
    unsigned long seid;
    unsigned long eid;
    

    BOOL isSubAccount;
    char accSid[ACCOUNT_SID_MAX_LEN];
    enum_api_function function; 
    int auth_mode;
    int operation;
    char uploadVoiceAppId[APPLICATION_ID_MAX_LEN];
    int uploadVoiceMaxAge;
} http_api_requst_path;

typedef struct
{
    int accept;
    int content_length;
    enum_content_type content_type;
    char authorization[HTTP_HEADER_AUTHORIZATION_MAX_LEN+1];
    char auth_decode[HTTP_AUTHORIZATION_DECODE_MAX_LEN+1];
    char real_source_ip[32];
} http_api_header;

typedef struct
{
    long count;
    dynamicKeyValuePair *pairs;
} http_api_request_body;

typedef struct
{
    http_api_requst_path  *path;
    http_api_header       *header;   
    http_api_request_body *body;
    Fxboot *bootcfg;
} HTTP_API_REQUEST;

static inline int read_post_data(request_rec *req, char **post, size_t *post_size,
                                 const char *accountSid, const char *module)
{
    char buffer[HTTP_CONTENT_BUFFER_SIZE+1] = {0};    
    int bytes, count, offset, rc;    
    bytes = count = offset = 0;     
    if((rc = ap_setup_client_block(req, REQUEST_CHUNKED_DECHUNK)) == OK)
    {
        if(ap_should_client_block(req))
        {
            //ap_hard_timeout("read_post_data", req);
            
            for(bytes = ap_get_client_block(req, buffer, HTTP_CONTENT_BUFFER_SIZE);
                bytes > 0; bytes = ap_get_client_block(req, buffer, HTTP_CONTENT_BUFFER_SIZE)) 
            {
                //ap_reset_timeout(req);
                offset = count;
                count += bytes;
                if(count > *post_size)
                {
                    *post = (char *)FxRealloc(*post, count+1);
                    if(*post == NULL)
                    {
                        return HTTP_INTERNAL_SERVER_ERROR;
                    }
                }

                memcpy((char *)*post+offset, buffer, bytes); 
            }

            if(bytes < 0)
            {
                FxDev_sys_log(LOG_LEVEL_ERROR, module, "Account %s read_post_data error", accountSid);
            }
            *(*post+count) = 0;
            
            //ap_kill_timeout(req);
        }
        
        *post_size = count;
    }

    return rc; 
}



#endif
