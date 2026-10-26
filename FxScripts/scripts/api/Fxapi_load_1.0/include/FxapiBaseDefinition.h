/*
 *  FxapiBaseDefinition.h
 */


#ifndef __INCLUDE_FXAPI_BASE_DEFINITION_H__
#define __INCLUDE_FXAPI_BASE_DEFINITION_H__

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/time.h>
#include "MemoryAllocFunctionDefinition.h"

#ifndef BOOL
#define BOOL int
#endif

#ifndef TRUE
#define TRUE    1
#endif

#ifndef FALSE
#define FALSE   0
#endif

#define IF_NAME "eth0"

#define CALL_CONTROL_THREAD_MAX_NUM 64

#define ASYNC_TASK_MANAGER_MIN_NUM  2
#define ASYNC_TASK_MANAGER_MAX_NUM  16
#define ASYNC_CALL_PUSH_MANAGER_MIN_NUM  2
#define ASYNC_CALL_PUSH_MANAGER_MAX_NUM  16
#define ASYNC_CALL_PUSH_MANAGER_DEFAULT_NUM 8

#define VOICE_NOTIFY_FORWARD_THRESHOLD      3
#define VOICE_NOTIFY_FORWARD_MAIN_THREADS   64
#define VOICE_NOTIFY_FORWARD_SUB_THREADS    64
#define VOICE_NOTIFY_THREAD_MIN_RUN_NUM     8

#define APP_CALLBACK_FORWARD_THRESHOLD      3
#define APP_CALLBACK_FORWARD_THREADS        64
#define APP_CB_FORWARD_THREAD_MIN_RUN_NUM   4
#define GET_APP_ABSTRACTS_MAX_NUM           100

#define DB_ACCESS_THREAD_SLOW_QUERY_NUM    16
#define DB_ACCESS_THREAD_QUICK_QUERY_NUM   48
#define DB_ACCESS_THREAD_MAX_NUM    (DB_ACCESS_THREAD_SLOW_QUERY_NUM + DB_ACCESS_THREAD_QUICK_QUERY_NUM)
#define FXDEV_VOICE_FILE_NAME_MAX_LEN     64
#define PBX_VOICE_VALID_TIME            (60*40)
#define FXDEV_SOUHU_TEXT_MAX_UTF8_LENGTH  20

#define FXDEV_CALLIN_INTERACTION_ACTION_CALLED        0
#define FXDEV_CALLIN_INTERACTION_ACTION_TRANSFER      1
#define FXDEV_CALLIN_INTERACTION_ACTION_VOICE_PLAY    2
#define FXDEV_CALLIN_INTERACTION_ACTION_HANGUP        3

#define VOICE_NOTIFY_THREAD_MAX_NUM 16
#define DEDUCTION_RECORD_THREAD_MAX_NUM 16
#define CALL_STATISTICS_THREAD_MAX_NUM 16

#define SIP_DEVICENUMBER_MIN_LEN 4
#define SIP_DEVICENUMBER_MAX_LEN 6
#define FXDEV_BATCHCALLS_FILE_NAME_MAX_LEN     64


#define WEIGHT2_WEIGHT 2
#define WEIGHT3_WEIGHT 3
#define WEIGHT4_WEIGHT 4
#define UPDATE_WEIGHT_TIME_INTERVAL 180

/*added by zt 20180710*/
#define VOICE_COMMON_ACCOUNT_ACCOUNT         "95c97250e629beb9d49d2d352d1baf47"
#define VOICE_COMMON_ACCOUNT_ACCOUNTTOKEN    "60678e4dd0cc09f62610ac7f7c4f1a1c"
#define VOICE_COMMON_ACCOUNT_APPID           "aa6f5e49f354829f8ea5a6184627d363"
#define VOICE_COMMON_ACCOUNT_CODE_LEN        6
#define VOICE_CODE_VERIFY_MAX_TIMES          6
#define VOICE_CODE_PERIOD_OF_VALIDITY        (60*2)
/*added by zt 20180710*/


/*for new_cc,added by zt,start,20180802*/
#define API_CM_DEFAULT_KEYNAME    "api_cm_default_keyname"
#define API_CM_DEFAULT_KEYVALUE      "api_cm_default_keyvalue"

#define API_CM_DYNAMIC_KEYNAME    "api_cm_dynamic_keyname"
#define API_CM_DYNAMIC_KEYVALUE   "api_cm_dynamic_keyvalue"

#define API_CM_DEFAULT_GID        "0"

#define API_CM_DOMAIN             "api_cm_domain"
#define API_AUTH_TYPE          "signature"
#define API_SOURCE             "server.api"
#define API_TIMING_STATISTICS_INTERVAL         "timing_statistics_interval"

#define HTTP_CM_GET_SIGN_KEY           "/server/signkey"
#define HTTP_CM_GET_ENTERPRISE         "/enterprise/get_by_outline_number"
#define HTTP_CM_GET_AVAILABLE_NUMBER   "/enterprise/number"
#define HTTP_CM_GET_GROUP              "/group"
#define HTTP_CM_GET_UPGRADE_INFO       "/sync"
#define HTTP_CM_GET_SWITCHNUMBER        "/pub_account/switchnumber/"
#define HTTP_CM_GET_DIRECTNUMBER        "/pub_account/directnumber/"
#define HTTP_CM_SEAT                   "/seat"
#define HTTP_CM_SEAT_CHECKIN                   "/seat/checkin"
#define HTTP_CM_SETTING                "/enterprise/setting"
#define HTTP_CM_SEAT_MONITOR                   "/seat/monitor"
#define HTTP_CM_SUPER_SETTING                "/enterprise/super/settings"
#define HTTP_CM_ADD_GROUP_USER         "/attach"
#define HTTP_CM_DELETE_GROUP_USER         "/detach"
#define HTTP_CM_CREATE_WORKTIME         "/work-time/weekly/"
#define HTTP_CM_GET_WORKTIME         "/work-time/weekly"
#define HTTP_CM_CREATE_SPECIFIC_WORKTIME         "/work-time/daily"
#define HTTP_CM_MODIFY_SPECIFIC_WORKTIME         "/work-time/daily/"
#define HTTP_CM_ADD_BATCHCALLS_TASK         "/batchcall/task"
#define HTTP_CM_BATCHCALLS_JOB         "/batchcall/job"
#define HTTP_CM_GET_BATCHCALLS_JOB_TELS         "/batchcall/customer"
#define HTTP_CM_IVR_VOICE                       "/ivr/voice"
#define HTTP_CM_GET_RECORD_URL                  "/call_record/recording"
#define HTTP_CR_MUTUAL_URL                      "/smm/mutual"

#define CM_UPGADE_TYPE_MAX_LEN        32
#define CM_UPGADE_ACTION_MAX_LEN        32

#define API_CM_VALUE_DEFAULT_LEN  64
#define CM_NONCE_MAX_LEN          16
#define CM_GET_UPGRADE_PAGE_SIZE        100
#define CM_SIG_MAX_LEN            65
#define SHA256_MAX_LEN            33
#define CM_SIG_BEFORE_MAX_LEN     2048
#define CM_SIG_SINGLE_BODY_MAX_LEN     128
#define CM_HEADER_PARAM_MAX_LEN   256
#define CM_POST_DATA_MAX_LEN      2048
#define CM_PAGE_MAX_NUMBER   1024
#define CM_SIG_FILE_BEFORE_MAX_LEN     2048
#define CM_POST_FILE_MAX_LEN      1024*1024
#define CM_SETTING_KEY_MAX_LEN    256
#define CM_GID_MAX_LEN          32
#define CM_UID_MAX_LEN          32
#define CM_SYNC_IP_SIZE 16

#define HTTP_CONTENT_JSON_META            "meta"
#define HTTP_CONTENT_CM_JSON_NAME               "name"
#define HTTP_CONTENT_CM_JSON_VALUE              "value"
#define HTTP_CONTENT_CM_JSON_CODE               "code"
#define HTTP_CONTENT_CM_JSON_INFO               "info"
#define HTTP_CONTENT_CM_JSON_DATA               "data"
#define HTTP_CONTENT_CM_JSON_VOICE               "voice"
#define HTTP_CONTENT_CM_JSON_NUMBER             "number"
#define HTTP_CONTENT_CM_JSON_PUB_ACCOUNT        "pub_account"
#define HTTP_CONTENT_CM_JSON_ENTERPRISE         "enterprise"
#define HTTP_CONTENT_CM_JSON_MOBILE             "mobile"
#define HTTP_CONTENT_CM_JSON_ID                 "id"
#define HTTP_CONTENT_CM_JSON_SEATS              "seats"
#define HTTP_CONTENT_CM_JSON_CM_SERECT_KEY      "cm_secret_key"
#define HTTP_CONTENT_CM_JSON_CR_URL             "cr_url"
#define HTTP_CONTENT_CM_JSON_SYNCID             "current_sync_id"
#define HTTP_CONTENT_CM_JSON_ENTERPRISE_MAX_ACCOUNT             "enterprise_max_account"

#define CM_CONFIG_NAME_MAX_LEN                  64
#define CM_CONFIG_VALUE_MAX_ACCOUNT             "enterprise_max_account"
#define GROUPS_USER_MAX_LEN                     128             //maybe not enough


#define API_CR_DOMAIN             "api_cr_domain"
#define API_CR_DYNAMIC_KEYNAME    "api_cr_dynamic_keyname"
#define API_CR_DYNAMIC_KEYVALUE   "api_cr_dynamic_keyvalue"
#define API_CR_DEFAULT_KEY        "api_cr_default_secret"
#define HTTP_CONTENT_CR_JSON_CODE               "code"
#define HTTP_CONTENT_CR_JSON_STATUS               "status"

#define API_CR_PBX_SUCCESS        105000
/*for new_cc,added by zt,end,20180802*/

#define TTS_CLIENT_TO_SERVER_HOST    "TTS_CLIENT_TO_SERVER_HOST"
#define TTS_CLIENT_TO_SERVER_IP      "TTS_CLIENT_TO_SERVER_IP"
#define TTS_CLIENT_TO_SERVER_PORT    "TTS_CLIENT_TO_SERVER_PORT"
#define TTS_XF2_THREAD_MAX  "TTS_XF2_Thread_Max"

#define TTS_DEFAULT_PORT    "8600"

#define TTS_XF_SERVER_IP    "TTS_XF_Ip"
#define TTS_XF_DEFAULT_IP   "39.107.15.146"
#define TTS_XUNFEI_6_5_MAX_THREADS 5
#define TTS_XUNFEI_6_0_MAX_THREADS 64


#define TTS_HOST_PORT_NAME_CLIENT_DEFINE      "TTS_HOST_PORT"

#define DB_SQL_BUF_MAX_LEN                  4096
#define DB_SQL_READ_RESULT_ROW_NUM          256
#define DB_SQL_RESULT_BUF_MAX_LEN           4096


typedef enum
{
    BASE_HTTP_NO_ERROR = 0, 

    BASE_HTTP_NOT_SUPPORT_RECORD = 601,
    BASE_HTTP_RECORD_NOT_READY,
    BASE_HTTP_RECORD_PACKING, 

} BASE_COMM_HTTP_STATUS;


typedef struct _udp_send_buff_
{
    BOOL isCommonEnterprise;
    unsigned long app_id;
    unsigned long provinceId;
    unsigned long enterpriseId;
    unsigned long callLogId;
    int type;
} FX_UDP_SEND_BUF;


static inline int FxAtoi(char *ptr)
{
    if(ptr)
        return atoi(ptr);
    else
        return 0;
}

static inline long FxAtol(char *ptr)
{
    if(ptr)
        return atol(ptr);
    else
        return 0;
}

static inline double FxAtof(char *ptr)
{
    if(ptr)
        return atof(ptr);
    else
        return 0;
}

static inline unsigned long FxAtolHex(char *ptr)
{
    int                 i    = 0;  
    unsigned long       res  = 0;  

    if(ptr)
    {
        if (ptr[0] == '0' && (ptr[1]=='x' || ptr[1]=='X'))  
        {  
            i = 2;  
        }  
        else  
        {  
            i = 0;  
        }  
        for (; (ptr[i] >= '0' && ptr[i] <= '9') || (ptr[i] >= 'a' && ptr[i] <= 'z') || (ptr[i] >='A' && ptr[i] <= 'Z')
;++i)  
        {  
            if (tolower(ptr[i]) > '9')  
            {  
              res = 16 * res + (10 + tolower(ptr[i]) - 'a');  
            }  
            else  
            {  
              res = 16 * res + (tolower(ptr[i]) - '0');  
            }  
        } 
        return res;
    }
    else
    {
        return 0;
    }
}


static inline unsigned int FxStrlen(char *src)
{
    if(src == NULL)
        return 0;
    else
        return strlen(src);
}

/*
* description:calculate the number of bytes from utf8'character
* ret: 0 - err; >1 ok
*/
static inline inline int GetUtf8charByteNum(unsigned char ch)
{
    int byteNum = 0;

    if (ch >= 0xFC && ch < 0xFE)
        byteNum = 6;
    else if (ch >= 0xF8)
        byteNum = 5;
    else if (ch >= 0xF0)
        byteNum = 4;
    else if (ch >= 0xE0)
        byteNum = 3;
    else if (ch >= 0xC0)
        byteNum = 2;
    else if (0 == (ch & 0x80))
        byteNum = 1;

    return byteNum;
}

/*
* description:judge utf8 format
* ret: 0 - err; 1-ok
*/
static inline int IsUtf8Format(const char *str)
{
    int byteNum = 0;
    unsigned char ch;
    const char *ptr = str;

    if (NULL == str)
        return 0;

    while (*ptr != '\0')
    {
        ch = (unsigned char)*ptr;
        if (byteNum == 0)
        {
            if (0 == (byteNum = GetUtf8charByteNum(ch)))
                return 0;
        }
        else
        {
            if ((ch & 0xC0) != 0x80)
                return 0;
        }
        byteNum--;
        ptr++;
    }

    if (byteNum > 0)
        return 0;

    return 1;
}

/*
* calculate the number of characters from utf8'text 
* ret: 0 - err; >1-ok
*/
static inline int GetUtf8Length(const char *str)
{
    int clen = 0;
    int len = 0;
    int byteNum = 0;
    unsigned char ch;
    const char *ptr = str;

    if (NULL == str)
        return 0;

    clen = strlen(str);
    while (*ptr != '\0' && len < clen)
    {
        ch = (unsigned char)*ptr;
        if (0 == (byteNum = GetUtf8charByteNum(ch)))
            return 0;
        ptr += byteNum;
        len++;
    }

    return len;
}

#define FX_BOOT_CFG_FILE    "/usr/local/FxDev/config/boot.cfg"
#define FX_QUEUE_VOICE_NOTIFY_HOST_FILE "/usr/local/FxDev/config/QueuegVoiceNotifyHost"
#define FX_LOG_CONF_FILE    "/usr/local/FxDev/config/FxDev_log.conf"
#define FX_DB_UPGRADE_FILE  "/usr/local/FxDev/database/FX_upgrade.sql"
#define FX_DOCUMENT_DIR     "/usr/local/FxDev/documents"
#define FX_SYS_DEBUG_LOG    "/usr/local/FxDev/var/log/sys.debug.log"
#define FX_SYS_LOG_FILE     "/usr/local/FxDev/var/log/sys.log"
#define FX_VOICENOTIFYCALLED_DIR     "/usr/local/FxDev/documents/voiceNotifyCalled"
#define FX_SMS_DAEMIN_HOST_FILE "/usr/local/FxDev/config/smsDaemonHostFile"
#define FX_DEDUCTION_RECORD_MANAGE_HOST_FILE "/usr/local/FxDev/config/DeductionRecordManageHost"
#define FX_TTS_SERVER_MANAGE_HOST_FILE "/usr/local/FxDev/config/TTSServerManageHost"

#define FX_API_MQ_QUEUE_MESSAGE_FILE   "/usr/local/FxDev/comm/ApiMq"

#define FX_DEV_RUNNING_DB_NAME         "fx_dev_db"


/* Length defintion for all columns in database, can be used anywhere */

/* Table 'config' */
#define DATABASE_CONFIG_KEY_MAX_LEN     64
#define DATABASE_CONFIG_VALUE_MAX_LEN   64

#define DATABASE_CONFIG_VERSION_NAME        "version"
#define DATABASE_CONFIG_DB_VERSION_NAME     "db_version"

/* Table 'config' */
#define CONFIG_KEY_MAX_LEN              64
#define CONFIG_VALUE_MAX_LEN            64

/* Table 'province' */
#define PROVINCE_NAME_MAX_LEN           64
#define ENTERPRISE_NAME_MAX_LEN         64
#define PHONE_NUMBER_MAX_LEN            64  /* mobile, switch number, direct number, etc. */
#define PHONE_NUMBER_MIN_LEN            10  /* including district number */
#define UNISERVER_NAME_MAX_LEN          64

/* Table 'app_type' */
#define APPTYPE_NAME_MAX_LEN            64

/* Table 'app_industry' */
#define APPINDUSTRY_NAME_MAX_LEN        64


/* Table 'charge' */
#define CHARGE_NAME_MAX_LEN             64

/* Table 'accounts' */
#define ACCOUNT_SID_MAX_LEN             64  /* including sub-account */
#define AUTH_TOKEN_MAX_LEN              64
#define ACCOUT_NICKNAME_MAX_LEN         64
#define EMAIL_MAX_LEN                   128
#define PASSWORD_MAX_LEN                64
#define VERIFY_CODE_MAX_LEN             64

#define AUTH_KEY_MAX_LEN                9 /* including sub-account */
#define UNIX_TIMESTAMP_MAX_LEN          20

/* Table 'applications' */
#define APPLICATION_ID_MAX_LEN          64
#define APPLICATION_NAME_MAX_LEN        64
#define CALLBACK_URL_MAX_LEN            256
#define CALL_REQ_URL_MAX_LEN            256
#define CALL_ESTABLISH_URL_MAX_LEN      256
#define CALL_HANGUP_URL_MAX_LEN         256
#define VOICE_CODE_URL_MAX_LEN          256
#define VOICE_NOTIFY_URL_MAX_LEN        256
#define APPLICATION_TTS_CONFIG          64
#define APPLICATION_DAYLIMIT            10
#define APPLICATION_WEEKLIMIT           25
#define APPLICATION_MONTHLIMIT          50
#define APPLICATION_RECORDNOTIFYFORVOICECODE_NOT_PUSH 0
#define APPLICATION_RECORDNOTIFYFORVOICECODE_PUSH  1
#define APPLICATION_RECORDNOTIFYFORVOICENOTIFY_NOT_PUSH  0
#define APPLICATION_RECORDNOTIFYFORVOICENOTIFY_PUSH  1
#define APPLICATION_LOCALRECORDDOWNLOAD_TYPE_NO_RECORD 0
#define APPLICATION_LOCALRECORDDOWNLOAD_TYPE_BATCH_DOWNLOAD 1
#define APPLICATION_LOCALRECORDDOWNLOAD_TYPE_DOWNLOAD_PUSHURL 2
#define APPLICATION_MULTITRACKRECORD_NOT_PUSH 0
#define APPLICATION_MULTITRACKRECORD_PUSH  1
#define APPLICATION_NOT_CALLSTATISTICS  0
#define APPLICATION_CALLSTATISTICS  1
#define APPLICATION_CALLBACK_FORMAT_XML  0
#define APPLICATION_CALLBACK_FORMAT_JSON  1




/* Table 'double_numbser_users' */
#define USER_DISPLAY_NAME_MAX_LEN       64
#define USER_NUMBER_MAX_LEN             PHONE_NUMBER_MAX_LEN
#define DISTRICT_NUMBER_MAX_LEN         8

/* Table 'enterprise_users' */
#define USER_WORKNUMBER_MIN_LEN         1
#define USER_WORKNUMBER_MAX_LEN         64
#define USER_GROUPS_MAX_LEN             128
#define USER_EXTENSION_NUMBER_MIN_LEN   1
#define USER_EXTENSION_NUMBER_MAX_LEN   20
#define USER_PASSWORD_MAX_LEN   20
#define USER_PASSWORD_MIN_LEN   6
#define USER_DEVICENUM_MAX_LEN          64

/*Table 'common_enterprises' */
#define HTTP_URL_MAX_LEN                256
#define CALL_RECORD_URL_MAX_LEN         1024
/* Table 'call_records' */
#define CALL_RECORD_CALLED_MAX_LEN      64
#define CALL_RECORD_MULTI_CALLED_MAX_LEN 8192
#define CALL_RECORD_USER_DATA_MAX_LEN   256
#define CALL_RECORD_CALLID_MAX_LEN      64
#define CALL_RECORD_FEEDBACK_MAX_LEN    32
#define CALL_RECORD_FEEDBACK_KEY_RANGE  32

#define CALL_RECORD_INSERTDETAILS_RATE  100
#define CALL_RECORD_CALLINPATH_MAX_LEN  32

#define USER_DATA_MAX_LEN               64
#define CALL_RECORD_RULEID_MAX_LEN      64

/* Table 'voice_file' */
#define FILE_PATH_MAX_LEN               256 /* localPath, pbxName etc. */

/* Table 'voice_text' */
#define VOICE_TEXT_MAX_LENG             (1024 * 8)

#define PICC_NUMBER_MAX_LEN             64

#define CALL_RING_2_ESTABLISH_TIMEOUT   300
#define CALL_ESTABLISH_2_HANGUP_CHECK_TIMEOUT   3600
#define CALL_ESTABLISH_2_HANGUP_TIMEOUT (86400*1)
#define CALL_CALLNUM_UPDATE_TIMEOUT     600
#define CALL_RING_EXCEPTION_TIMEOUT     300
#define NOTIRY_CHECK_EXCEPTION_TIMEOUT  120

#define CALL_RECORDS_GET_INTERVAL_PER_TIME  3600
#define CALL_RECORDS_GET_MAX_INTERVAL   (86400*7)

#define MULTI_CALL_MAX_PARTICIPANT      16
#define VOICE_NOTIFY_MAX_CALLED         500
#define VOICE_NITIFY_CALLING_MAX_NUM    50
#define VOICE_NITIFY_CALL_RATE_NUM     3
#define VOICE_NITIFY_CALL_RATE_MAX_NUM     10
#define VOICE_NOTIFY_MAX_GET_ENTERPRISE 100

#define NOTIFY_CALLING_EXCEPTIONAL_TIMEOUT  60
#define NOTIFY_EXCEPTIONAL_CHECK_TIMEOUT    300
#define VOICE_NOTIFY_ESTABLISH_2_HANGUP_TIMEOUT 1200
#define NOTIRY_QUEUING_TIMEOUT              43200
#define NOTIFY_RING_2_ESTABLISH_TIMEOUT 300

#define DEFALUT_CALL_TIME_FOR_SHUNICOM  200
#define CALL_RECORD_EXP_ITEMS_EACH_TIME 100
#define CALL_RECORD_MAX_ITEMS_EACH_TIME 500

#define CALL_DETAIL_EXP_ITEMS_EACH_TIME 100
#define CALL_DETAIL_MAX_ITEMS_EACH_TIME VOICE_NOTIFY_MAX_CALLED

/* Table 'enterprise_groups' */
#define ENTERPRISE_GROUP_NAME_MAX_LEN   64

#define CALLCENTER_WORKNUMBER_MAX_LEN   64

/* Table 'record_files' */
#define RECORD_FILES_RECORD_ID_MAX_LEN  2048
#define RECORD_FILES_FILE_NAME_MAX_LEN  256
#define RECORD_FILES_FILE_PATH_MAX_LEN  256
#define RECORD_FILES_AUTH_KEY_MAX_LEN   64

/* Table 'charge' */
#define CHARGE_CHARGE_NAME_MAX_LEN      64


/* Table 'picc_district' */
#define PICCDISTRICT_REGION_NAME_MAX_LEN      64
#define PICCDISTRICT_SRCIP_MAX_LEN      64

/* Table 'hosts' */
#define FX_DB_HOST_NAME_MAX_LEN     128

/* Table 'sms_*' */
#define SMS_SN_MAX_LEN 64
#define SMS_PASSWORD_MAX_LEN 64
#define SMS_EXT_MAX_LEN 64
#define SMS_HOST_MAX_LEN 64
#define SMS_SMSID_MAX_LEN 64
#define SMS_TEXT_MAX_LEN 2048
#define SMS_TO_MAX_LEN 256
#define SMS_STIME_MAX_LEN 64
#define SMS_SERIALNUM_MAX_LEN 64
#define SMS_SIGNATURE_TEXT_MAX_LEN 64
#define SMS_STRING_LENTH 64
#define SMS_RET_CODE   16
#define SMS_BALCNCE_LEN 16
#define SMS_MOBILE_MAX_LEN 64
#define SMS_ZHUTONG_RSP_CONTENT_MAX_LEN     64



#define CHARGE_PACKAGES_ANNOTATION_MAX_LEN    256

/* Table 'virtual_number' */
#define VIRTUAL_NUMBER_MIN_LEN         1
#define VIRTUAL_NUMBER_MAX_LEN         20
#define VIRTUAL_PHONE_MIN_LEN          10
#define VIRTUAL_PHONE_MAX_LEN          20
#define NUMBERPAIR_INFO_MAX_LEN        512
#define VIRTUALNUMBER_INFO_MAX_LEN  512

#define ALARM_ERR_MSG_MAX_LEN   256

#define NAME_MAX_LEN  64
#define CONTENT_MAX_LEN  1024
#define ALARM_HOST_NAME_MAX_LEN  64

#define TIME_MAX_LEN          6

#define NUMBER_PAIR_LIST_INFO_MALLOC_PER_TIME 20
#define VIRTUAL_NUMBER_LIST_INFO_MALLOC_PER_TIME 20

#define ENTERPRISE_USER_UID_MAX_LEN 10

/*for CLI getrecordsList and downLoad record file*/
#define DIGIST_NUMBER_MAX_LEN 16

/* Table 'call_record_cc_extends' */
#define VENDOR_ID_MAX_LEN     64
#define BRANCH_ID_MAX_LEN     64
#define BATCH_TASK_ID_MAX_LEN 64
#define BATCH_ID_MAX_LEN      64
#define EVALUATE_RESULT_MAX_LEN  64
#define CM_RESULT_MAX_LEN     64
#define ATTRIBUTION_MAX_LEN   64

/* Table 'callpush_host_log' */
#define API_HOST_MAX_LEN      64
#define API_IP_MAX_LEN        64


#define API_TIME_MAX_LEN      64

#define API_SERVERID_MAX_LEN  64
#define API_REASON_MAX_LEN    256

#define POST_DATA_MAX_LEN 1024

/*for timing statistics*/
#define DATA_UPLOAD_INTERVAL_TIME  5 * 60

typedef enum
{
    ACCOUNT_TYPE_PERSONAL = 1,
    ACCOUNT_TYPE_ENTERPRISE,
    ACCOUNT_TYPE_FOR_WEB_PUSHUP,
    ACCOUNT_TYPE_FOR_PBX_PUSHUP,
    ACCOUNT_TYPE_FOR_SHANGHAI_UNICOM,
    ACCOUNT_TYPE_FOR_PICC,
    ACCOUNT_TYPE_FOR_PRIVATE_NET = 8,          
} FX_ACCOUNT_TYPE;
/*
    判断type值是否合��?
    MainAccountClid.c UpdateAccountInfo  
    
*/
typedef enum
{
    ENTERPRISE_MODE_NORMAL_PBX = 0,
    ENTERPRISE_MODE_CALL_CENTER = 4,
} FX_ENTERPRISE_MODE;

typedef enum
{
    ENTERPRISE_WAV_RECORD_NO_SUPPORT = 0,
    ENTERPRISE_WAV_RECORD_FTP_MODE,
    ENTERPRISE_WAV_RECORD_HTTP_MODE,
} FX_WAV_RECORD_VALUE;

typedef enum
{
    ENTERPRISE_MULTI_CALLS_NO_SUPPORT = 0,
    ENTERPRISE_MULTI_CALLS_SUPPORT,
} FX_MULTI_CALLS_FEATURE;


typedef enum
{
    ENTERPRISE_USER_CALL_PERMISSION_INLINE = 0,
    ENTERPRISE_USER_CALL_PERMISSION_LOCAL,
    ENTERPRISE_USER_CALL_PERMISSION_NATIONAL,
    ENTERPRISE_USER_CALL_PERMISSION_INTERNATIONAL
} FX_ENTERPRISE_USER_TYPE;

typedef enum
{
    ENTERPRISE_USER_ROLE_NORMAL = 0,
    ENTERPRISE_USER_ROLE_ADMIN, 
} FX_ENTERPRISE_USER_ROLE;

typedef enum
{
    ENTERPRISE_USER_CALL_TYPE_DIRECT = 1,
    ENTERPRISE_USER_CALL_TYPE_VOIP = 2,
    ENTERPRISE_USER_CALL_TYPE_CALLBACK = 4,
    ENTERPRISE_USER_CALL_TYPE_SIP = 5,
} FX_ENTERPRISE_USER_CALL_TYPE;

typedef enum
{
    ENTERPRISE_USER_MODE_FIXED = 0,
    ENTERPRISE_USER_MODE_MOBILE,
} FX_ENTERPRISE_USER_MODE;

typedef enum
{
    APP_CALLBACK_FLAG_BIT_RINGING = 0,
    APP_CALLBACK_FLAG_BIT_FAILED,
    APP_CALLBACK_FLAG_BIT_ESTABLISHED,
    APP_CALLBACK_FLAG_BIT_HANGUP,
    APP_CALLBACK_FLAG_BIT_VOICECODE,
    APP_CALLBACK_FLAG_BIT_VOICENOTIFY,
    APP_CALLBACK_FLAG_BIT_START_RECORD,
    APP_CALLBACK_FLAG_BIT_RECORD_ONTIME,
} APP_CALLBACK_FLAG_BITS;

#define HTTP_BODY_KEY_MAX_LEN                   64
#define HTTP_BODY_VALUE_MAX_LEN                 (1024 * 8)

typedef struct
{
    char key[HTTP_BODY_KEY_MAX_LEN];
    char *value;
} dynamicKeyValuePair;

typedef struct
{
    char key[HTTP_BODY_KEY_MAX_LEN];
    char value[HTTP_BODY_VALUE_MAX_LEN];
} keyValuePair;

#define ENTERPRISE_HTTP_USER_DEFAULT    "api4100"
#define ENTERPRISE_HTTP_PASSWD_DEFAULT  "888888"
#define ENTERPRISE_HTTP_PASSWD_DEF_MD5  "21218cca77804d2ba1922c33e0151105"

#define ENTERPRISE_USER_DEFAULT_PASSWORD    "123456"

/*PBX SERVER API*/
#define HTTP_PBX_GET_INFO_API               "/Api/Client/getinfo"
#define HTTP_PBX_SERVER_INTERFACE           "/Talk/Mapi/json_interface"
#define HTTP_PBX_UPLOAD_VOICEFILE           "/Talk/Mapi/uploadVoicefile"
#define HTTP_PBX_CREATE_USER_API            "/Talk/Api/createUser"
#define HTTP_PBX_CREATE_MEMBER_API          "/Talk/Api/createMembers"
#define HTTP_PBX_UPDATE_INFO_API            "/Talk/Api/updateInfo"
#define HTTP_PBX_DEL_SIP_MEMBER_API         "/Talk/Api/delSipMember"
#define HTTP_PBX_GET_MEMBER_API             "/Talk/Api/getMember"
#define HTTP_PBX_SET_EP_PROFILE             "/Talk/Api/setEpProfile"
#define HTTP_PBX_GET_EP_PROFILE             "/Talk/Api/getEpProfile"
#define HTTP_PBX_GET_ACCESS_URL             "/Talk/Api/getAccessUrl"
//added by hl for call_record_supported function
#define HTTP_PBX_SET_VOIP_EP_PROFILE             "/Talk/Api/setVoipEpProfile"

#define HTTP_PBX_CREATE_GROUP_API           "/Talk/Api/createGroup"
#define HTTP_PBX_DELETE_GROUP_API           "/Talk/Api/delGroup"
#define HTTP_PBX_DEL_GROUP_USER_API         "/Talk/Api/delGroupMembers"

#define HTTP_PBX_CALLCENTER_ACCESS_URL      "/Talk/Mapi/saveApiMsg"
#define HTTP_PBX_UPDATE_WORKTIME            "/Talk/Api/updateWorkTime"
#define HTTP_PBX_DELETE_WORKTIME            "/Talk/Api/delWorkTime"
#define HTTP_PBX_CREATE_BATCH_TASK          "/Talk/Api/modifyBatchTask"
#define HTTP_PBX_DELETE_BATCH_TASK          "/Talk/Api/delBatchTask"
#define HTTP_PBX_ADD_TASK_TELS              "/Talk/Api/importTaskCustomer"
#define HTTP_PBX_DELETE_TASK_TELS           "/Talk/Api/delTaskCustomer"
#define HTTP_PBX_GET_TASK_TELS              "/Talk/Api/getTaskCustomer"
#define HTTP_PBX_GET_IMPORT_BATCH_STATUS    "/Talk/Api/getImportStatus"

//[==>>] 20180314
#define HTTP_PBX_BATCHCALLS_SWITCH_TASK     "/Talk/Api/switchTask"
#define HTTP_PBX_BATCHCALLS_MONITOR_TASK    "/Talk/Api/getTaskRealtimeDatas"
#define HTTP_PBX_BATCHCALLS_GET_TASK_INFO   "/Talk/Api/getTaskInfo"
#define HTTP_PBX_BATCHCALLS_GET_TASK_INFOS  "/Talk/Api/getTaskInfos"
#define HTTP_PBX_BATCHCALLS_GET_BATCH_INFO  "/Talk/Api/getTaskBatch"
#define HTTP_PBX_BATCHCALLS_GET_BATCH_INFOS "/Talk/Api/getTaskBatchs"

//==end
#define HTTP_PBX_SEND_API_VERIFYCODE       "/Talk/Api/sendApiVerifyCode"
#define HTTP_PBX_VERIFY_MEMBER_MOBILE       "/Talk/Api/verifyMemberMobile"


/*SPI SERVER API*/
#define HTTP_API_SEARCH_NUMBER              "/safenumber/searchNumber"
#define HTTP_API_GET_SWITCHNUMBER_LIST      "/safenumber/switchNumberList"

/*PBX API RESPONSE DATA */
#define HTTP_CONTENT_JSON_STATUS            "status"
#define HTTP_CONTENT_JSON_INFO              "info"
#define HTTP_CONTENT_JSON_DATA              "data"
#define HTTP_CONTENT_JSON_DOMAIN            "real_domain"
#define HTTP_CONTENT_JSON_PORT              "port"
#define HTTP_CONTENT_JSON_HTTP_PORT         "http_port"
#define HTTP_CONTENT_JSON_HTTPS_PORT        "https_port"
#define HTTP_CONTENT_JSON_EPNAME            "epName"
#define HTTP_CONTENT_JSON_EID               "eid"
#define HTTP_CONTENT_JSON_UID               "uid"
#define HTTP_CONTENT_JSON_TELEPHONE         "telephone"
#define HTTP_CONTENT_JSON_SIP_TELEPHONE     "sip_telephone"

#define HTTP_CONTENT_JSON_OUT_NUMBER        "outside_callnumber"
#define HTTP_CONTENT_JSON_PEMISSION         "permission"
#define HTTP_CONTENT_JSON_CALLINTYPE        "callintype"
#define HTTP_CONTENT_JSON_TIMELIMIT         "time_limit"
#define HTTP_CONTENT_JSON_UIDS              "uids"
#define HTTP_CONTENT_JSON_NUMBERS           "numbers"
#define HTTP_CONTENT_JSON_MOBILES           "mobiles"
#define HTTP_CONTENT_JSON_REGISTERKEYS      "registerKeys"
#define HTTP_CONTENT_JSON_CCNUMBER          "cc_number"
#define HTTP_CONTENT_JSON_COUNT             "count"
#define HTTP_CONTENT_JSON_MEMBERS           "members"
#define HTTP_CONTENT_JSON_MEMBER            "member"
#define HTTP_CONTENT_JSON_DIRECTS           "directs" 
#define HTTP_CONTENT_JSON_DISPLAYNAME       "displayname"
#define HTTP_CONTENT_JSON_PASSWORD          "password"
#define HTTP_CONTENT_JSON_WORKNUMBER        "work_number"
#define HTTP_CONTENT_JSON_MOBILE            "mobile"
#define HTTP_CONTENT_JSON_SYNCID            "syncId"
#define HTTP_CONTENT_JSON_MAXSYNCID         "maxSyncId"
#define HTTP_CONTENT_JSON_GROUPS            "groups"
#define HTTP_CONTENT_JSON_DELETEUIDS        "deleteUids"
#define HTTP_CONTENT_JSON_DELETEGIDS        "deleteGids"
#define HTTP_CONTENT_JSON_URL               "url"
#define HTTP_CONTENT_JSON_OUTNUMBER         "outNumber"
#define HTTP_CONTENT_JSON_DELPAIDS          "delPaids"
#define HTTP_CONTENT_JSON_EPPROFILE         "epProfile"
#define HTTP_CONTENT_JSON_RESULT            "result"
#define HTTP_CONTENT_JSON_STRING            "string"
#define HTTP_CONTENT_JSON_TIMEID            "id"
#define HTTP_CONTENT_JSON_TGZURL            "tgzurl"

/* 20170111 New Add (Group User) */
#define HTTP_CONTENT_JSON_GID               "id"
#define HTTP_CONTENT_JSON_LEVEL             "level"



/*start,added by zt,20180314 for batch calls*/

#define HTTP_CONTENT_JSON_TASKID            "taskId"
#define HTTP_CONTENT_JSON_BATCHID           "batchId"
#define HTTP_CONTENT_JSON_TELS              "tels"
#define HTTP_CONTENT_JSON_CM_DATA           "cm_data"

/*end,added by zt,20180314 for batch calls*/

#define SMS_CHANGE_REQUEST_HOST_HOST "SmsChangeReqHost_Host"
#define SMS_CHANGE_REQUEST_HOST_PORT "SmsChangeReqHost_Port"


#define  HTTP_CONTENT_JSON_NUMBER           "number"
#define  HTTP_CONTENT_JSON_PROVINCE_CITY    "province_city"

#define  HTTP_CONTENT_JSON_CODE             "code"
#define  HTTP_CONTENT_JSON_BALANCE          "balance"
#define  HTTP_CONTENT_JSON_SMSID            "smsId"


typedef enum
{
    pbx_wav_play_type_welcome = 1,              /* 欢迎词，提示输入分机号，按键等待 */
    pbx_wav_play_type_no_m_n_found,             /* 既不是M也不是N池号��? */
    pbx_wav_play_type_no_called,                /* 未找到真实被��? */
    pbx_wav_play_type_no_n_found,               /* 未在N池找到号��? */
    pbx_wav_play_type_no_original_caller,       /* 未找到原主叫号码 */
} PBX_WAV_PLAY_TYPE;


#define HTTP_CONTENT_BUFFER_SIZE                4096
#define UPGRADE_INFO_DEFALUT_AMOUNT             500

#define ENTERPRISES_VOICENOTIFYBURSTMAX_DEFAULT     VOICE_NITIFY_CALLING_MAX_NUM
#define ENTERPRISES_VOICENOTIFYTIMESPERSEC_DEFAULT  VOICE_NITIFY_CALL_RATE_NUM

typedef struct __enterprise_base_info__
{
    unsigned long               provinceId;
    unsigned long               enterpriseId;
    unsigned char               enterpriseName[ENTERPRISE_NAME_MAX_LEN];
    unsigned char               switchNumber[PHONE_NUMBER_MAX_LEN];
    unsigned char               domain[HTTP_URL_MAX_LEN];
    unsigned short              port;
    unsigned short              httpPort;
    unsigned short              httpsPort;
    unsigned short              feeDeductionMode;    
    unsigned char               httpUser[USER_NUMBER_MAX_LEN];
    unsigned char               httpPasswd[PASSWORD_MAX_LEN];
    unsigned long               chargeType;
    unsigned long               platformId;
    unsigned long               voiceNotifyBurstMax;
    unsigned long               voiceNotifyTimesPerSec;
    unsigned long               ccgeid;
    unsigned long               seid;
    unsigned char               api_cm_dynamic_keyname[API_CM_VALUE_DEFAULT_LEN];
    unsigned char               api_cm_dynamic_keyvalue[API_CM_VALUE_DEFAULT_LEN];
    unsigned char               api_cr_dynamic_keyname[API_CM_VALUE_DEFAULT_LEN];
    unsigned char               api_cr_dynamic_keyvalue[API_CM_VALUE_DEFAULT_LEN];
    unsigned char               cr_domain[HTTP_URL_MAX_LEN];    
    BOOL                        smartRoute;
    int                         mode;
} ENTERPRISE_BASE_INFO;

/* 安安租专用接口关键字、数据结构和接口定义 */
#define APP_ANANZU_KEY_CODE     "code"
#define APP_ANANZU_KEY_MSG      "msg"
#define APP_ANANZU_KEY_DATA     "data"
#define APP_ANANZU_KEY_CALLER   "caller"
#define APP_ANANZU_KEY_CALLEE   "callee"
#define APP_ANANZU_KEY_ZZNUM    "zznum"
#define APP_ANANZU_KEY_APPID    "appid"
#define APP_ANANZU_KEY_APPKEY   "appkey"
#define APP_ANANZU_KEY_TIME     "time"
#define APP_ANANZU_KEY_RANDOM   "randomstr"
#define APP_ANANZU_KEY_SIG      "signature"

#define APP_ANANZU_MSG_MAX_LEN  64
typedef struct
{
    unsigned long retCode;
    unsigned char msg[APP_ANANZU_MSG_MAX_LEN];
    unsigned char caller[PHONE_NUMBER_MAX_LEN];
    unsigned char callee[PHONE_NUMBER_MAX_LEN];
    unsigned char zznum[PHONE_NUMBER_MAX_LEN];
} APP_ANANZU_RESPONSE_INFO;

/* 平安二手房专用接口关键字、数据结构和接口定义 */
#define APP_PINGAN_SHHOUSE_KEY_CODE     "code"
#define APP_PINGAN_SHHOUSE_KEY_MSG      "msg"
#define APP_PINGAN_SHHOUSE_KEY_DATA     "data"
#define APP_PINGAN_SHHOUSE_KEY_CALLER   "caller"
#define APP_PINGAN_SSHOUSE_KEY_SHOWNUM  "show_num"
#define APP_PINGAN_SSHOUSE_KEY_CALLED   "recipient"
#define APP_PINGAN_SSHOUSE_KEY_SUBNUM   "sub_num"
#define APP_PINGAN_SSHOUSE_KEY_FIXEDNUM "fixed_num"
#define APP_PINGAN_SSHOUSE_KEY_FORMAT   "_format"
#define APP_PINGAN_SSHOUSE_KEY_FROM     "_from"
#define APP_PINGAN_SSHOUSE_KEY_TOKEN    "_token"
#define APP_PINGAN_SSHOUSE_KEY_TRACKID  "_trackid"
#define APP_PINGAN_SSHOUSE_KEY_TIME     "_requesttime"
#define APP_PINGAN_SSHOUSE_KEY_CALLID   "call_id"

#define APP_PINGAN_SSHOUSE_SHOWNUMBER_EMPTY_STRING  "0"
#define APP_PINGAN_SSHOUSE_VALUE_FORMAT "json"
#define APP_PINGAN_SSHOUSE_MSG_MAX_LEN  64
typedef struct
{
    unsigned long retCode;
    unsigned char msg[APP_PINGAN_SSHOUSE_MSG_MAX_LEN];
    unsigned char caller[PHONE_NUMBER_MAX_LEN];
    unsigned char show_num[PHONE_NUMBER_MAX_LEN];
    unsigned char called[PHONE_NUMBER_MAX_LEN];
} APP_PINGAN_SSHOUSE_RESPONSE_INFO;


/* 巧房专用接口关键字�?�数据结构和接口定义 */
#define APP_QiaoFang_KEY_CALLER   "caller"
#define APP_QiaoFang_KEY_ADTEL   "adtel"
#define APP_QiaoFang_KEY_CALLINGTIME  "callingtime"

#define APP_QiaoFang_KEY_MSG      "msg"
#define APP_QiaoFang_KEY_PHONE    "phone"
#define APP_QiaoFang_KEY_RETCODE  "retcode"
#define APP_QiaoFang_MSG_MAX_LEN  64
typedef struct
{
    unsigned long retCode;
    unsigned char msg[APP_QiaoFang_MSG_MAX_LEN];
    unsigned char caller[PHONE_NUMBER_MAX_LEN];
    unsigned char callee[PHONE_NUMBER_MAX_LEN];
} APP_QiaoFang_RESPONSE_INFO;


/* Added at 2016-10-11 */
typedef struct __update_call_record_request_param__
{
    int                         provinceId;
    int                         type;
    int                         status;
    int                         callFailedReason;
    unsigned long               app_id;
    unsigned char               appId[APPLICATION_ID_MAX_LEN];
    char                        callId[CALL_RECORD_CALLID_MAX_LEN];
    char                        ccNumber[CALL_RECORD_CALLID_MAX_LEN]; 
    char                        caller[PHONE_NUMBER_MAX_LEN]; 
    char                        called[CALL_RECORD_CALLED_MAX_LEN]; 
    BOOL                        extCaller;
    BOOL                        extCalled;
    BOOL                        updateDetailStatus;
    BOOL                        initRecordingStatus;

    /* The following is not transfered by DbAccess channel */
    BOOL                        initAppCallbackStatus;
    BOOL                        increaseCallNumber;
    char                        multiCalled[CALL_RECORD_MULTI_CALLED_MAX_LEN]; 
    unsigned long               totalNumber;
    unsigned long               establishTime;
    unsigned long               hangupTime; 
    unsigned long               gid; 
    
    double                      charge;
    char                        userData[CALL_RECORD_USER_DATA_MAX_LEN]; 
    char                        useNumber[PHONE_NUMBER_MAX_LEN]; 
    char                        subNumber[PHONE_NUMBER_MAX_LEN];
    char                        callerNumber[PHONE_NUMBER_MAX_LEN]; 
    char                        callerMobile[PHONE_NUMBER_MAX_LEN]; 
    char                        calledNumber[PHONE_NUMBER_MAX_LEN];
    char                        calledMobile[PHONE_NUMBER_MAX_LEN];
    unsigned char               keyFeedbackConfig[DATABASE_CONFIG_VALUE_MAX_LEN];
//    unsigned char               ruleId[CALL_RECORD_RULEID_MAX_LEN]; remove by zt,20180112,write a separate DB interface to update ruleId by calld
    char                        switchNumber[PHONE_NUMBER_MAX_LEN]; //added by zt,20180830
    unsigned char               virtNumber[PHONE_NUMBER_MAX_LEN];

} UPDATE_CALL_RECORD_REQUEST_PARAM;

typedef struct __get_enterprise_users_request_param__
{
    unsigned long               provinceId;
    unsigned long               enterpriseId;
    unsigned long               uid;
    unsigned char               mobile[PHONE_NUMBER_MAX_LEN];
    char                        directNumber[PHONE_NUMBER_MAX_LEN];
    char                        number[USER_NUMBER_MAX_LEN];
    char                        workNumber[CALLCENTER_WORKNUMBER_MAX_LEN];
} GET_CALL_ENTERPRISE_USERS_REQUEST_PARAM;

typedef struct __test_called_respond_data__
{
    char called[PHONE_NUMBER_MAX_LEN];
    char showNumber[PHONE_NUMBER_MAX_LEN];
} TEST_CALLED_RESPOND_DATA;

/* PICC MODULE 2017-02-21 */
#define PICC_EVENT_MAX_LEN          32
#define PICC_RESULT_MAX_LEN         32
#define PICC_EXE_REMK_MAX_LEN       128
#define PICC_PERMISSION_MAX_LEN     64
#define PICC_REASON_MAX_LEN         64
#define PICC_IP_ADDRS_MAX_LEN       128
#define PICC_PORTS_MAX_LEN          64
#define PICC_ACTION_MAX_LEN         16
#define PICC_RECORDID_MAX_LEN       64
#define PICC_UCID_MAX_LEN           64
#define PICC_AGENT_FORM_MAX_LEN     32


#define FX_PICC_OPERATION_THREAD_NUMS   16

#define PICC_CALLBACK_EVENT_DIAL_TYPE        "Dial"
#define PICC_CALLBACK_EVENT_RECORD_TYPE      "Record"
#define PICC_CALLBACK_EVENT_RINGING_TYPE     "Ringing"
#define PICC_CALLBACK_EVENT_ESTABLISH_TYPE   "Establish"
#define PICC_CALLBACK_EVENT_HANGUP_TYPE      "Hangup"
#define PICC_CALLBACK_EVENT_P_CALLINFO_TYPE  "postCallInfo"

#define PICC_CALLBACK_ACTION_LOGIN_TYPE     "Login"
#define PICC_CALLBACK_ACTION_LOGOUT_TYPE    "Logout"
#define PICC_CALLBACK_ACTION_MAKECALL_TYPE  "MakeCall"
#define PICC_CALLBACK_ACTION_RECORD_TYPE    "Record"

enum CC_API_MSG_DIR {
    CC_API_MSG_DIR_REQUEST = 1,
    CC_API_MSG_DIR_RESPONSE =2
};

enum CC_API_ACTION_TYPE{
    CC_API_ACTION_LOG_IN = 0,  //签入
    CC_API_ACTION_LOG_OUT, //签出
    
    CC_API_ACTION_SET_MOBILE=200,//设置固定坐席
    CC_API_ACTION_SET_FIX,//设置移动坐席
    CC_API_ACTION_SET_IDLE,//示闲
    CC_API_ACTION_SET_BUSY, //示忙
    CC_API_ACTION_SET_AFTERCALL,//整理

    CC_API_ACTION_CALL_TRANSFER_SEAT=400,//转坐��?
    CC_API_ACTION_CALL_TRANSFER_GROUP,//转技能组
    CC_API_ACTION_CALL_OUTSIDE_CALL,//外呼
    CC_API_ACTION_CALL_HOLD,//保持
    CC_API_ACTION_CALL_UNHOLD,//解除保持
    CC_API_ACTION_CALL_RETURN_NUMBER,
    CC_API_ACTION_CALL_INVITE_USER,//三方通话
    CC_API_ACTION_CALL_CANCEL_INVITE,
    CC_API_ACTION_CALL_MULTI_CALLOUT,
    CC_API_ACTION_CALL_CONFERENCE,      // 409


    CC_API_ACTION_CALL_MONITOR = 500,
    CC_API_ACTION_CALL_BREAK,
    CC_API_ACTION_CALL_INSERT = 502,

    CC_API_ACTION_NOTIFY_RING = 600,//振铃
    CC_API_ACTION_NOTIFY_ANSWER,//应答
    CC_API_ACTION_NOTIFY_HANGUP,//挂断
    CC_API_ACTION_NOTIFY_TRANSFER_SUCCESS,//转接成功

    CC_API_ACTION_VOICE_NOTIFY_WITH_KEY = 10000,
    CC_API_ACTION_GET_CALLEE_WITH_KEY = 11000,
};

enum CC_API_CR_ACTION_TYPE{
    API_CHECK_IN=0,             //签入
    API_CHECK_OUT=1,            //签出
    API_SET_MOBILE=200,         //设置移动模式
    API_SET_FIXED=201,          //设置固定模式
    API_MOD_STATE_FREE=202,     //修改状�?? ��?
    API_MOD_STATE_BUSY=203,     //修改状�?? ��?
    API_MOD_STATE_DEAL=204,     //修改状�?? 话后处理
    API_CALL_OUT=205,           //外呼
    API_TRANSFER=400,           //转接
    API_HANG_UP=402,            //挂断
    API_KEEP=403,               //通话保持
    API_CANCEL_KEEP=404,        //解除通话保持
};


static inline unsigned int HashString(char *str, unsigned int hash_size)
{	 
    unsigned int seed = 131; // 31 131 1313 13131 131313 etc..
    unsigned int hash = 0;

    while (*str)
    {
        hash = hash * seed + (*str++);
    }

    return (hash & (hash_size-1));
}

static inline BOOL CharInString(const char *src, char c)
{
    char *p = (char *)src;
    while(*p != '\0')
    {
        if(c == *p++)
            return TRUE;
    }

    return FALSE;
}

static inline char *Fx_strcpy_remove_delim(char *dest, const char *src, const char *delim)
{
    char *pDst = dest;
    char *pSrc = (char *)src;
    char c;
    if(NULL == src || NULL == dest)
    {
        if(NULL != dest)
            dest[0] = '\0';
        return dest;
    }

    while(*pSrc != '\0')
    {
        c = *pSrc++;
        if(!CharInString(delim, c))
            *pDst++ = c;
    }

    *pDst = '\0';

    return dest;
}

#include <unistd.h>
static inline int Fx_gethostname(char *name, int len)
{
    int ret = gethostname(name, len);
    name[len-1] = '\0';
    return ret;
}

static inline char *Fx_strncpy(char *dest, const char *src, int len)
{
    if(NULL == src || NULL == dest)
    {
        if(NULL != dest)
            dest[0] = '\0';
        return dest;
    }
    strncpy(dest, src, len-1);
    dest[len-1] = '\0';
    return dest;
}

static inline int Fx_strcasecmp(const char *src1, const char *src2)
{
    if(NULL == src1 || NULL == src2)
    {
        return -1;
    }
    return strcasecmp(src1, src2);
}

static inline int str_cut_space(char *from, char *to, char delim, int max_len)
{
    unsigned char *p1,*p2,*p1f;
    int len = 0;

    p1f=from;
    while(*p1f!='\0' && *p1f<=0x20)
        p1f ++;
    
    if(*p1f=='\0')
    {
        to[0] = '\0';
        return 0;
    }

    p1=p1f+1;
    p2=to;

    while(*p1!='\0' && len < max_len-1)
    {
        if(*p1<0x20)
            *p1=0x20;
        if(*p1==0x20)
        {
            if(*p1f==0x20||*p1f==delim)
            {
                p1++;
                continue;
            }
        }
        else if(*p1==delim)
        {
            if(*p1f==0x20)
            {
                p1f=p1;
                p1++;
                continue;
            }
        }
        *p2=*p1f;
        p1f=p1;
        p1++;
        p2++;
        len++;
    }
    *p2=*p1f;
    while(*p2<=0x20)
    {
        p2--;
        len --;
    }
    if(len < max_len - 1)
        p2++;
    *p2='\0';
    return len;
}

static inline char *str_to_upr(char *str)
{
    char *p = str;
    char sub = 'A' - 'a';
    if(p)
    {        
        while(*p)
        {
            if(*p >= 'a' && *p <= 'z')
                *p += sub;

            p++;
        }
    }
    
    return str;
}

static inline BOOL isDigitalString(const char *str)
{
    char *ptr;

    if(NULL == str)
        return FALSE;
    
    for(ptr = (char *)str; *ptr != '\0'; ptr++)
    {
        if(*ptr < '0' || *ptr > '9')
            return FALSE;
    }

    return TRUE;
}


static inline BOOL CheckWorkNumberString(const char *str)
{
    int len = 0;
    char *ptr;

    if(NULL == str)
        return FALSE;

    len = strlen(str);
    if(len < USER_WORKNUMBER_MIN_LEN || len >= USER_WORKNUMBER_MAX_LEN)
    {
        return FALSE;
    }

    if(str[0] == '-' || str[0] == '_' || str[len -1] == '-' || str[len-1] == '_')
    {
        return FALSE;
    }
    for(ptr = (char *)str; *ptr != '\0'; ptr++)
    {
        if((*ptr >= '0' && *ptr <= '9') || (*ptr >= 'A' && *ptr <= 'Z') || (*ptr >= 'a' && *ptr <= 'z') || *ptr == '-' || *ptr == '_')
            continue;
        else
            return FALSE;
    }

    return TRUE;
}

static inline BOOL CheckNumberString(const char *str)
{
    char *ptr;
    int len = 0;
    
    if(NULL == str)
        return FALSE;
    if(!isDigitalString(str))
    {
        return FALSE;
    }

    len = strlen(str);

    if(len < USER_EXTENSION_NUMBER_MIN_LEN || len > USER_EXTENSION_NUMBER_MAX_LEN)
    {
        return FALSE;
    }

    if(4 == len)
    {
        if(str[0] == '0' || str[0] == '9' || strcmp(str,"4000") == 0)
            return FALSE;
    }

    if(5 == len || 6 == len)
    {
        if(str[0] == '0'  || str[0] == '9')
            return FALSE;
    }

    return TRUE;
}

static inline BOOL CheckVirtualNumberString(const char *str)
{
    char *ptr;
    int len = 0;
    
    if(NULL == str)
        return FALSE;
    if(!isDigitalString(str))
    {
        return FALSE;
    }

    len = strlen(str);

    if(len < VIRTUAL_NUMBER_MIN_LEN || len > VIRTUAL_NUMBER_MAX_LEN)
    {
        return FALSE;
    }

    return TRUE;
}

static inline BOOL CheckVirtualPhoneString(const char *str)
{
    char *ptr;
    int len = 0;
    
    if(NULL == str)
        return FALSE;
    if(!isDigitalString(str))
    {
        return FALSE;
    }

    len = strlen(str);

    if(len < VIRTUAL_PHONE_MIN_LEN || len > VIRTUAL_PHONE_MAX_LEN)
    {
        return FALSE;
    }
    if(str[0] != '0' && str[0] != '1')
    {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL CheckServiceNumberString(const char *str)
{
    char *ptr;
    int len = 0;
    
    if(NULL == str || str[0] == '\0')
        return FALSE;

    if(strlen(str) < 3 || strlen(str) > 20)
    {
        return FALSE;
    }
    
    if(str[0] == '0')
    {
        if((str[1] == '0' && str[2] == '0') || (str[1] == '1' && str[2] != '0'))
        {
            return FALSE;
        }
    }
    
    return TRUE;
}

static inline BOOL judgeIsFloatNumber(char *str)
{
    int i = 0, j = 0;
    int len = strlen(str);
    int countPoint = 0;
    for(i = 0; i < len; i++)
    {
        if(str[i] == '.')
        {
            if(countPoint >= 1 || 0 == i || i == len - 1) // point can not be the first or the last char,and the number of point can not bigger than 1.
                return FALSE;
            countPoint++;
        }
        else if(str[i] < '0' || str[i] > '9')
            return FALSE;
    }
    return TRUE;
    
}



static void RemoveSpace(char *s)
{
    int i = 0,j = 0;
    for(i = 0,j = 0; s[i] != '\0'; i++)
    {
        if(s[i] != ' ')
        {
            s[j] = s[i];
            j++;
        }
    }
    s[j] = '\0';
    return;
}

static BOOL ReMakeEnterpriseUserGroupsWhenDeleteIt(char *enterprise_groups, char *gid, char *groups_now)
{
    char *flag=NULL;
    int len = 0;
    
    len = FxStrlen(gid);
    flag = strstr(enterprise_groups,gid);
    if(flag)
    {
        if(flag == enterprise_groups)                              //it's the first one 
        {
            if(flag+len=='\0')                                   //only one
                sprintf(groups_now,"%c%c",'\'','\'');
            else
            {
                flag=flag+len+1;                                //the first one of some groups
                sprintf(groups_now,"%s",flag);
            }
        }
        else
        {   
            if(flag+len=='\0')                                   //the last one of some groups
            {
                *(flag-1)='\0';
                sprintf(groups_now,"%s",enterprise_groups);
            }
            else                                                //in the middle
            {
                *(flag-1)='\0'; 
                sprintf(groups_now,"%s",enterprise_groups);
                flag=flag+len;
                strcat(groups_now,flag);
            }
        }
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


static inline unsigned int hash_value( unsigned int a, unsigned int b, int bits )
{
    unsigned int hash = (((b&0xF0F0F0F0)>>4)|((b&0x0F0F0F0F)<<4));
    hash = hash^(hash>>16);
    hash = hash^a^((a>>4)|(a<<4));
    hash = (hash^(hash>>8))&((1<<bits)-1);
    return hash;
}

#include <time.h>
static inline void gen_rand_str(char * buff, int n)
{
    int i = 0;
    char metachar[] = "abcdefghijklmnopqrstuvwxyz0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    struct timespec time_start = { 0, 0 };

    clock_gettime(CLOCK_REALTIME, &time_start);
    srand(time_start.tv_sec + time_start.tv_nsec);
    for (i = 0; i < n; i++)
        buff[i] = metachar[rand() % 62];
    buff[n] = '\0';
}

#include <openssl/md5.h>
#include <openssl/evp.h> 
static inline int FxGetMd5Hash(char *src, int src_len, unsigned char *hash)
{
    MD5_CTX ctx;
    if(NULL == src || NULL == hash)
        return -1;

    MD5_Init(&ctx);
    MD5_Update(&ctx, src, src_len);
    MD5_Final(hash, &ctx);
    
    return 0;
}

static inline int FxGetMd5HexString(char *src, int src_len, char *HexStr)
{
    int ret, len, i;
    unsigned char Md5Hash[16];
    ret = FxGetMd5Hash(src, src_len, Md5Hash);
    if(ret != 0)
        return ret;
    
    len = 0;
    for(i=0; i<16; i++)
    {
        len += sprintf(HexStr+len, "%02x", (unsigned char)Md5Hash[i]);
    }
    HexStr[32] = '\0';

    return 0;
}

static inline int FxGetFileMd5Hash(char *file_name, unsigned char *hash)
{
    MD5_CTX ctx;
    FILE *fp = NULL;
    char pData[1024] = { 0 };
    size_t len;

    if (NULL == file_name || NULL == hash)
        return -1;

    MD5_Init(&ctx);
    fp = fopen(file_name, "r");
    if (fp == NULL)
        return -2;

    while((len = fread(pData, 1, 1024, fp))>0)
    {
        MD5_Update(&ctx, pData, len);
        memset(pData, 0, sizeof(pData));
    }
    MD5_Final(hash, &ctx);

    fclose(fp);
    return 0;
}

static inline int FxGetFileMd5HexString(char *file_name, char *hex_str)
{
    int ret, len, i;
    unsigned char Md5Hash[16];
    ret = FxGetFileMd5Hash(file_name, Md5Hash);
    if(ret != 0)
        return ret;
    
    len = 0;
    for(i=0; i<16; i++)
    {
        len += sprintf(hex_str+len, "%02x", (unsigned char)Md5Hash[i]);
    }
    hex_str[32] = '\0';

    return 0;
}

#include <openssl/sha.h>
#include <openssl/crypto.h> 
static inline int FxGetSha1Hash(const unsigned char *src, int src_len, unsigned char *hash)
{
    // SHA_CTX ctx;
    if(NULL == src || NULL == hash)
        return -1;

#if 1
    SHA1(src, src_len, hash);
#else
    SHA1_Init(&ctx);
    SHA1_Update(&ctx, src, src_len);
    SHA1_Final(hash, &ctx);
    OPENSSL_cleanse(&ctx, sizeof(ctx));
#endif
    
    return 0;
}

static inline int FxGetSha1HexString(const unsigned char *src, char *HexStr)
{
    int ret, len, i;
    unsigned char Sha1Hash[20];
    ret = FxGetSha1Hash(src, strlen((const char *)src), Sha1Hash);
    if(ret != 0)
        return ret;
    
    len = 0;
    for(i=0; i<20; i++)
    {
        len += sprintf(HexStr+len, "%02x", (unsigned char)Sha1Hash[i]);
    }
    HexStr[40] = '\0';

    return 0;
}

static inline int FxGetSha256Hash(const unsigned char *src, int src_len, unsigned char *hash)
{
    // SHA_CTX ctx;
    if(NULL == src || NULL == hash)
        return -1;

#if 1
    SHA256(src, src_len, hash);
#else
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, src, src_len);
    SHA256_Final(hash, &ctx);
    OPENSSL_cleanse(&ctx, sizeof(ctx));
#endif
    
    return 0;
}

static inline int FxGetSha256HexString(const unsigned char *src, char *HexStr)
{
    int ret, len, i;
    unsigned char Sha256Hash[32];
    ret = FxGetSha256Hash(src, strlen((const char *)src), Sha256Hash);
    if(ret != 0)
        return ret;
    
    len = 0;
    for(i=0; i<32; i++)
    {
        len += sprintf(HexStr+len, "%02x", (unsigned char)Sha256Hash[i]);
    }
    HexStr[64] = '\0';

    return 0;
}


#include <openssl/md5.h>
#include <openssl/evp.h> 
static inline int FXGetMd5Hash(char *src, int src_len, char *hash)
{
    MD5_CTX ctx;
    if(NULL == src || NULL == hash)
        return -1;

    MD5_Init(&ctx);
    MD5_Update(&ctx, src, src_len);
    MD5_Final(hash, &ctx);
    
    return 0;
}

static inline int FXGetMd5HexString(char *src, int src_len, char *HexStr)
{
    int ret, len, i;
    unsigned char Md5Hash[16];
    ret = FXGetMd5Hash(src, strlen(src), Md5Hash);
    if(ret != 0)
        return ret;
    
    len = 0;
    for(i=0; i<16; i++)
    {
        len += sprintf(HexStr+len, "%02x", (unsigned char)Md5Hash[i]);
    }
    HexStr[32] = '\0';

    return 0;
}

static inline int FXGetMd5HexFileString(char *src, int src_len, char *HexStr)
{
    int ret, len, i;
    unsigned char Md5Hash[16];
    ret = FXGetMd5Hash(src, src_len, Md5Hash);
    if(ret != 0)
        return ret;
    
    len = 0;
    for(i=0; i<16; i++)
    {
        len += sprintf(HexStr+len, "%02x", (unsigned char)Md5Hash[i]);
    }
    HexStr[32] = '\0';

    return 0;
}


static inline int FXGetMd5HexString_toUpper(char *src, int src_len, char *HexStr)
{
    int ret, len, i;
    unsigned char Md5Hash[16];
    ret = FXGetMd5Hash(src, strlen(src), Md5Hash);
    if(ret != 0)
        return ret;
    
    len = 0;
    for(i=0; i<16; i++)
    {
        len += sprintf(HexStr+len, "%02X", (unsigned char)Md5Hash[i]);
    }
    HexStr[32] = '\0';

    return 0;
}

#if 1

#include <openssl/md5.h>
#include <openssl/evp.h> 

/** 
* Use EVP to Base64 encode the input byte array to readable text 
*/  
static inline int FxBase64Encode( unsigned char *input, int inputLen,
                                    unsigned char *output, int *outLen )
{  
    EVP_ENCODE_CTX  ctx;  
    int base64Len = (((inputLen+2)/3)*4) + 1; // Base64 text length  
    int pemLen = base64Len + base64Len/64; // PEM adds a newline every 64 bytes  
    int result, tmpLen, i;

    if(*outLen < pemLen)
        return -1;
    
    EVP_EncodeInit(&ctx);  
    EVP_EncodeUpdate(&ctx, output, &result, input, inputLen);  
    EVP_EncodeFinal(&ctx, &output[result], &tmpLen);
    result += tmpLen;  
    *outLen = result;  

    return 0;  
}  
  
/** 
* Use EVP to Base64 decode the input readable text to original bytes 
*/  
static inline int FxBase64Decode( unsigned char *input, int inputLen,
                                    unsigned char *output, int* outLen)  
{  
    int ret;
    EVP_ENCODE_CTX  ctx;  
    int orgLen = (((inputLen+2)/4)*3) + 1;  
    int result, tmpLen, i;

    if(*outLen < orgLen)
        return -1;
    
    EVP_DecodeInit(&ctx);  
    ret = EVP_DecodeUpdate(&ctx, output, &result, input, inputLen);
    if(ret < 0)
        return ret;
    ret = EVP_DecodeFinal(&ctx, &output[result], &tmpLen);  
    if(ret < 0)
        return ret;
    result += tmpLen;  
    *outLen = result;  

    return 0;  
}  
#endif

static inline char *FormatPhoneNumber(unsigned char *number)
{
    if(number == NULL)
        return NULL;
    
    char *format;

    if(strncmp(number, "+86", 3) == 0)
        number += 3;
    else if(strncmp(number, "0086", 4) == 0)
        number += 4;

    if(*number <= 0x20)
        return NULL;

    format = (char *)FxMalloc(PHONE_NUMBER_MAX_LEN);
    if(format == NULL)
        return NULL;

    snprintf(format, PHONE_NUMBER_MAX_LEN, "9%s", number);
    return format;
}

static inline unsigned char *format_number(unsigned char *mobile)
{
    char *format_to;
    char *p, *tmp, *tos, *savePtr = NULL;

    tos = FxStrdup(mobile);
    if(NULL == tos)
    {
        return NULL;
    }
    
    p = strchr(tos, ',');
    if(p != NULL)
    {
        if(p == tos)
        {
            FxFree(tos);
            return NULL;
        }

        format_to = (char *)FxMalloc(512);
        if(NULL == format_to)
        {
            FxFree(tos);
            return NULL;
        }
        memset(format_to, 0, 512);

        p = strtok_r(tos, ",", &savePtr);
        while(p != NULL)
        {
            tmp = FormatPhoneNumber(p);
            if(*format_to == 0)
            {
                strcat(format_to, tmp);
            }
            else
            {
                strcat(format_to, ";");
                strcat(format_to, tmp);
            }

            FxFree(tmp);
            p = strtok_r(NULL, ",", &savePtr);
        }
    }
    else
    {
        format_to = FormatPhoneNumber(tos);
        if(format_to == NULL)
        {
            FxFree(tos);
            return NULL;
        }
    }
    FxFree(tos);
    return format_to;
}


/*****************************************************************************
 Function Name: fx_mysql_escape_string
 Description  : Escape mysql string
 Parameter    : const char *pStr --- source string
                int max_len --- max length of the new string, include '\0'        
 Return Value : the new string
*****************************************************************************/
static inline char *Fx_mysql_escape_string(const char *pStr, int max_len)
{
    char *to;
    int i, offset;

    if(NULL == pStr)
        return NULL;

    to = FxMalloc(max_len<<1);
    if(NULL == to)
        return to;

    offset = 0;
    for(i=0; i<max_len-1; i++) 
    {
        if(pStr[i] == '\0')
            break;
        if (strchr("\r\n\t\b", pStr[i]))
        {
           //bad character, skip
        }
        else if(strchr("\"'", pStr[i]))
        {
            to[offset++] = '\\';
            to[offset++] = pStr[i];
        }
        else
        {
           to[offset++] = pStr[i];
        }
    }

    to[offset] = '\0';

    return to;
}

static inline void Fx_random_string(struct timeval *tv, char *randomStr, int len)
{
    int flag, i;
    srand((unsigned)tv->tv_usec + rand()); 
    for(i = 0; i < len; i++)
    {
        flag = rand() % 3;
        switch(flag)
        {
            case 0:
                randomStr[i] = 'A' + rand() % 26;
                break;
            case 1:
                randomStr[i] = 'a' + rand() % 26;
                break;
            case 2:
                randomStr[i] = '0' + rand() % 10;
                break;
            default:
                randomStr[i] = 'x';
                break;
        }        
    }
    randomStr[i] = '\0';
}

static inline void GenerateCallId(char *callId, unsigned long provinceId, unsigned long enterpriseId)
{
    struct timeval tv;
    char _rand[6];

    if(NULL == callId)
        return;

    gettimeofday(&tv, NULL);
    Fx_random_string(&tv, _rand, 5);

    /* callId: api(3) + provinceId(3) + enterpriseId(8) + timer(13) + rand(5) */
    snprintf(callId, CALL_RECORD_CALLID_MAX_LEN, "api%03lu%08x%ld%s", 
             provinceId, (unsigned int)enterpriseId,tv.tv_sec * 1000 + tv.tv_usec / 1000, _rand);
}

static inline int Fx_random_voicecode(char *voiceCode, int len)
{
    int i = 0;
    struct timeval tv;
    if(NULL == voiceCode)
        return -1;
    gettimeofday(&tv, NULL);
    
    srand((unsigned)tv.tv_usec + rand()); 
    for(i = 0; i < len; i++)
    {
        *(voiceCode + i) = rand()%10 + '0';
    }
    voiceCode[i] = '\0';
    return 0;
}

typedef enum
{
    OS_RELEASE_VERSION_UNRECOG = 0,
    OS_RELEASE_VERSION_UBUNTU = 1,
    OS_RELEASE_VERSION_CENTOS = 2,
} FXDEV_OS_RELEASE_VERSION;

#define OS_RELEASE_SHELL_COMMOND "lsb_release -i | awk '{print $NF}'"
static inline int os_release_version()
{
    FILE *p_fp = NULL;
    char buf[32] = { 0 };
    FXDEV_OS_RELEASE_VERSION fx_os_release = OS_RELEASE_VERSION_UNRECOG;

    p_fp = popen(OS_RELEASE_SHELL_COMMOND, "r");
    if (!p_fp)
    {
        printf("popen error\n");
        return fx_os_release;
    }
    if (fgets(buf, 32, p_fp))
    {
        if (strstr(buf, "CentOS"))
            fx_os_release = OS_RELEASE_VERSION_CENTOS;
        else if (strstr(buf, "Ubuntu"))
            fx_os_release = OS_RELEASE_VERSION_UBUNTU;
    }
    else
        printf("fgets error\n");
    pclose(p_fp);
    return fx_os_release;
}

#include <errno.h>
static inline int get_bin_cmd_path(const char *cmd, char *out_cmd_path)
{
    FILE *p_fp = NULL;
    char buf[128] = { 0 }, *p = NULL, *token = NULL, *save_ptr = NULL;

    if (NULL == cmd || NULL == out_cmd_path)
        return -1; 

    p_fp = popen(cmd, "r");
    if (!p_fp)
        return -1; 
    if (fgets(buf, 128, p_fp))
    {
        if ((p=strchr(buf, '\n')) != NULL)
            *p = '\0';
        token = strtok_r(buf, ";", &save_ptr);
        if (NULL == token)
            strcpy(out_cmd_path, buf);
        else
            strcpy(out_cmd_path, token);
    }
    else
    {
        out_cmd_path[0] = '\0';
        printf("errno:%d, strerror:%s\n", errno, strerror(errno));
    }

    pclose(p_fp);
    return 0;
}

static inline BOOL process_running(char *pid_file, char *pname)
{
    FILE *fp = NULL;
    pid_t pid = 0;
    int ret;
    
    fp = fopen(pid_file, "r");
    if(fp)
    {
        ret = fscanf(fp, "%d", &pid);
        if(pid > 0)
        {
            unsigned char proc_file[64];
            FILE *proc_fp;

            sprintf(proc_file, "/proc/%d/status", pid);
            proc_fp = fopen(proc_file, "r");
            if(proc_fp)
            {
                unsigned char string[120];
                if(fgets(string, 120, proc_fp))
                {
                    if(strstr(string, pname) && strstr(string, "Name:"))
                    {
                        fclose(proc_fp);
                        fclose(fp);
                        return TRUE;
                    }
                    else
                    {
                        printf("%s\n", string);
                    }
                }
                else
                {
                    printf("fgets error, pid=%d, proc_file: %s\n", pid, proc_file);
                }
                fclose(proc_fp);
            }
        }
        else
        {
            printf("pid=%d\n", pid);
        }
        fclose(fp);
    }

    return FALSE;
}

#include <sys/types.h>
#include <grp.h>
#include <pwd.h>
#include <sys/stat.h>
#include <unistd.h>
static inline int ChangeFileOwnerToWWWData(char *file)
{
    int ret = 0;
    struct passwd *pwd;
    pwd = getpwnam("www-data");
    if(pwd)
    {
        struct group *group = getgrnam("www-data");
        if(group)
        {
            ret = chown(file, pwd->pw_uid, group->gr_gid);
            if(ret)
                return ret;
        }
    }
    ret = chmod(file, 0755);
    return ret;
}

static inline int ConstructRecordDownloadUrl(char *ipAddrAndPort, char *authKey, unsigned long authTime,
                                                        char *fileName, char *url)
{
    if (NULL == ipAddrAndPort || NULL == authKey || NULL == fileName || NULL == url)
        return -1;

    char sigSource[128] = {0};
    char auth_time[32] = {0};
    char sig[64] = {0};
    struct tm localTime;
    localtime_r(&authTime, &localTime);
    sprintf(auth_time, "%04d%02d%02d%02d%02d%02d", localTime.tm_year+1900, localTime.tm_mon+1, localTime.tm_mday,
        localTime.tm_hour, localTime.tm_min, localTime.tm_sec);
    sprintf(sigSource, "%s:%s:%s", fileName, authKey, auth_time);
    FXGetMd5HexString(sigSource, strlen(sigSource), sig);

    char tempUrl[512] = {0};
    sprintf(tempUrl, "http://%s/piccdownload/record/%s/%s", ipAddrAndPort, sig, fileName);
    strcpy(url, tempUrl);

    return 0;
}

static inline unsigned long picc_callback_mask()
{
    return (1L << APP_CALLBACK_FLAG_BIT_FAILED) | (1L << APP_CALLBACK_FLAG_BIT_HANGUP );
}

#include <ifaddrs.h>
#include <net/if.h> 
#include <arpa/inet.h>

#if 1
#define PRIVATE_ADDR_10_SUBNET_BASE     0x0A000000
#define PRIVATE_ADDR_172_SUBNET_BASE    0xAC100000
#define PRIVATE_ADDR_192_SUBNET_BASE    0xC0A80000
#define PRIVATE_ADDR_22_SUBNET_BASE     0x16000000

#define PRIVATE_ADDR_10_SUBNET_MASK     0xFF000000
#define PRIVATE_ADDR_172_SUBNET_MASK    0xFFF00000
#define PRIVATE_ADDR_192_SUBNET_MASK    0xFFFF0000
#define PRIVATE_ADDR_22_SUBNET_MASK     0xFF000000

static inline BOOL IsPrivateAddress(unsigned int ipaddr)
{               
    if( (ipaddr&PRIVATE_ADDR_10_SUBNET_MASK) == PRIVATE_ADDR_10_SUBNET_BASE ||
        (ipaddr&PRIVATE_ADDR_172_SUBNET_MASK) == PRIVATE_ADDR_172_SUBNET_BASE ||
        (ipaddr&PRIVATE_ADDR_192_SUBNET_MASK) == PRIVATE_ADDR_192_SUBNET_BASE ||
        (ipaddr&PRIVATE_ADDR_22_SUBNET_MASK) == PRIVATE_ADDR_22_SUBNET_BASE)
    {       
        return TRUE;
    }           
                    
    return FALSE;   
}

static inline int getHostIpAddr(char *intranet, char *extranet)
{
    struct ifaddrs * ifAddrStruct=NULL, *ifAddrHeader = NULL;
    void * tmpAddrPtr=NULL;

    getifaddrs(&ifAddrStruct);
    ifAddrHeader = ifAddrStruct;
    while (NULL != ifAddrStruct)
    {
        if (ifAddrStruct->ifa_addr->sa_family==AF_INET)
        {
            char addressBuffer[INET_ADDRSTRLEN];
            tmpAddrPtr = &((struct sockaddr_in *)ifAddrStruct->ifa_addr)->sin_addr;
            inet_ntop(AF_INET, tmpAddrPtr, addressBuffer, INET_ADDRSTRLEN);
            if (IsPrivateAddress(ntohl((unsigned int)((struct sockaddr_in *)ifAddrStruct->ifa_addr)->sin_addr.s_addr)))
            {
                Fx_strncpy(intranet, addressBuffer, INET_ADDRSTRLEN);
                //printf("======%s IPV4 Address %s\n", ifAddrStruct->ifa_name, addressBuffer);
            }
            else
            {   
                if (0 != strcmp(addressBuffer, "127.0.0.1"))
                {   
                    Fx_strncpy(extranet, addressBuffer, INET_ADDRSTRLEN);
                    //printf("======%s IPV4 Address %s\n", ifAddrStruct->ifa_name, addressBuffer);
                }
            }
        }
        else if (ifAddrStruct->ifa_addr->sa_family==AF_INET6)
        {   
            tmpAddrPtr=&((struct sockaddr_in *)ifAddrStruct->ifa_addr)->sin_addr;
            char addressBuffer[INET6_ADDRSTRLEN];
            inet_ntop(AF_INET6, tmpAddrPtr, addressBuffer, INET6_ADDRSTRLEN);
            //printf("%s IPV6 Address %s\n", ifAddrStruct->ifa_name, addressBuffer); 
        } 
        ifAddrStruct = ifAddrStruct->ifa_next;
    }
    if (NULL != ifAddrHeader)
        freeifaddrs(ifAddrHeader);
    return 0;
}
#endif

static inline char *GenVoiceFileName(char *fileName)
{   
    if(NULL == fileName)
        return NULL;

    int flag, i;
    struct timeval tv;
    char _rand[6];

    gettimeofday(&tv, NULL);

    srand((unsigned)tv.tv_usec + rand()); 

    for(i = 0; i < 5; i++)
    {           
        flag = rand() % 3;
        switch(flag)
        {
            case 0:
                _rand[i] = 'A' + rand() % 26;
                break;
            case 1:
                _rand[i] = 'a' + rand() % 26;
                break;
            case 2:
                _rand[i] = '0' + rand() % 10;
                break;
            default:
                _rand[i] = 'x';
                break;
        }
    }
    _rand[i] = '\0';

    snprintf(fileName, FXDEV_VOICE_FILE_NAME_MAX_LEN, "%ld%s.wav", tv.tv_sec * 1000 + tv.tv_usec / 1000, _rand);

    return fileName;
}


static inline char *GenBatchCallsTelsFileName(char *fileName)
{   
    if(NULL == fileName)
        return NULL;

    int flag, i;
    struct timeval tv;
    char _rand[6];

    gettimeofday(&tv, NULL);

    srand((unsigned)tv.tv_usec + rand()); 

    for(i = 0; i < 5; i++)
    {           
        flag = rand() % 3;
        switch(flag)
        {
            case 0:
                _rand[i] = 'A' + rand() % 26;
                break;
            case 1:
                _rand[i] = 'a' + rand() % 26;
                break;
            case 2:
                _rand[i] = '0' + rand() % 10;
                break;
            default:
                _rand[i] = 'x';
                break;
        }
    }
    _rand[i] = '\0';

    snprintf(fileName, FXDEV_BATCHCALLS_FILE_NAME_MAX_LEN, "%ld%s.csv", tv.tv_sec * 1000 + tv.tv_usec / 1000, _rand);

    return fileName;
}


static inline int CreateWWWDATAAppDir(char *dir)
{       
    int ret = 0; 
    if(access(dir, F_OK) != 0)
    {
        if(mkdir(dir, 0755) == -1)  
        {
            return -1;
        }

        ChangeFileOwnerToWWWData(dir);
    }   

    return ret;
}

static inline int TextToVoiceOperation(char *doc_dir, char *text, char *file_path, char *voice_path)
{
    int ret;
    int  textId  = 0;
    int  textLen = 0;
    char cmd[1024] = {0};
    char filePath[FILE_PATH_MAX_LEN] = {0};
    char fileName[FILE_PATH_MAX_LEN] = {0};
    char textPath[FILE_PATH_MAX_LEN] = {0};
    char voicePath[FILE_PATH_MAX_LEN] = {0};

    char * pchar = NULL;
    char buf[4096] = {0};
    char tmp[2048] = {0};
    snprintf(filePath, sizeof(filePath), "%s/%s", FX_DOCUMENT_DIR, doc_dir);

    if(CreateWWWDATAAppDir(filePath) != 0)
    {
        return -1;
    }

    GenVoiceFileName(fileName);
    snprintf(textPath, sizeof(textPath), "%s/%s.txt", filePath, fileName);
    FILE *fp = fopen(textPath, "wb");
    if(NULL == fp)
    {
        return -1;
    }
    textLen = strlen(text) + 1;
    fwrite(text, sizeof(char), textLen, fp);
    fclose(fp);
    fp = NULL;

    snprintf(cmd, 1024, "ttsdemo %s %s %s", textPath, filePath, fileName);
    fp = popen(cmd,"r");
    memset(buf, 0, sizeof(buf));
    while (fgets(tmp, sizeof(tmp), fp) != NULL) {
        if (tmp[strlen(tmp) - 1] == '\n') {
            tmp[strlen(tmp) - 1] = '\0';
        }
        strcat(buf, tmp);
    }
    pclose(fp);

    if (strstr(buf, "合成完毕") == NULL)
    {
        // printf("[%s:%d]TTS operation failed...\n", __func__, __LINE__);
        return -1;
    }
    else
    {
        snprintf(voicePath, sizeof(voicePath), "%s/%s", filePath, fileName);
        // printf("[%s:%d]TTS operation succeed...\n", __func__, __LINE__);
    }
    Fx_strncpy(file_path, filePath, FILE_PATH_MAX_LEN);
    Fx_strncpy(voice_path, voicePath, FILE_PATH_MAX_LEN);
    unlink(textPath);

    return 0;
}


/*
return:
0, the number is valid
< 0, the number is illegal
> 0, the number is invalid
*/
static inline int CheckCallerNumber(unsigned char *number)
{
    if(number == NULL || number[0] == '\0')
        return 1;

    unsigned char *p = number;
    int i, len, nlen = strlen(p);

    if(strncmp(p, "+86", 3) == 0)
    {
        p += 3;
        nlen -= 3;
    }
    else if(strncmp(p, "0086", 4) == 0)
    {
        p += 4;
        nlen -= 4;
    }

    /* is digit */
    for(i = 0; i < nlen; i++)
    {
        if(p[i] <= 0x20)
        {
            p[i] = '\0';
            i++;
            while(i < nlen)
            {
                if(p[i] > 0x20)
                    return 2;
                i++;
            }

            nlen = strlen(p);
            break;
        }
        else if(p[i] < '0' || p[i] > '9')
            return 2;
    }

    if(nlen < 3)
        return 3;

    // 主叫号码要么是带区号的固话号��?(��?0��?��?)，要么是手机��?(��?1��?��?)
    if(p[0] == '0')
    {
        if(p[1] == '0' || (p[1] == '1' && p[2] != '0'))
            return 4;

        //the caller length is more than 9
        if(nlen < 10)
            return 5;    
    }
    else if(p[0] == '1')
    {
        /* illegal caller numbers */
        if(strncmp(p, "11", 2) == 0 ||
           strncmp(p, "12", 2) == 0)
            return -1;

        if(nlen < 11)
            return 6;
    }
    else if(strncmp(p, "400", 3) && strncmp(p, "800", 3))
        return -2;

    return 0;
}


static inline int CheckCallerSipNumber(unsigned char *number)
{
    if(number == NULL || number[0] == '\0')
        return 1;

    int  nlen = strlen(number);
    int i = 0;
    
    if (nlen < SIP_DEVICENUMBER_MIN_LEN || nlen > SIP_DEVICENUMBER_MAX_LEN)
        return 2;
    for(i = 0; i < nlen; i++ )
    {
        if(number[i] < '0' || number[i] > '9')
            return 3;
    }

    return 0;
}


static inline int balanceThresholdAlertBase(char *accountSid, char *cmd, char *op, int sign, int id)
{
    char phpcmdbuf[1024];
    const int buflen = 1024;
    int ret = 0;
    snprintf(phpcmdbuf, buflen, "php /var/www/cliVoice/cli.php %s %s accountSid=\"%s\" sign=%d order_id=%d",
                                 cmd, op, accountSid, sign, id);
    printf("%s\n",phpcmdbuf);
    //if ((ret = system(phpcmdbuf)) == -1)
    //{
    //    FxDev_sys_log(LOG_LEVEL_ERROR, ASYNC_CALL_PUSH_TREAD_NAME, "%s failed: %d", __func__, ret);
    //}
    ret = system(phpcmdbuf);
    return ret;
}


static inline int balanceThresholdAlert(char *accountSid, char *cmd, char *op)
{
    int ret = 0;
    ret = balanceThresholdAlertBase(accountSid, cmd, op, 1, 1);
    return ret;
}


static inline int packageStatusChangeAlert(unsigned long packageId, int status)
{
    int ret = 0;
    char PhpBuffer[1024];

    //push packageInfo for web
/*
    DB_CHARGE_PACKAGES_STATUS_ACTIVE = 0,
    DB_CHARGE_PACKAGES_STATUS_INVALID,
    DB_CHARGE_PACKAGES_STATUS_DELETE,
    DB_CHARGE_PACKAGES_STATUS_FROZEN,
    DB_CHARGE_PACKAGES_STATUS_OVERDUE,
*/
    memset(PhpBuffer,0,sizeof(PhpBuffer));
    if(1 == status)
        status = status + 1;
    else if(0 == status)
        status = status + 1;
    else if(3 == status)
        status = status;
    else if(4 == status)
        status = status;
    
    sprintf(PhpBuffer,"php /var/www/cliVoice/cli.php OrderGoods updStatus id=%ld goods_status=%d", packageId,status);

    ret=system(PhpBuffer);
    if(ret != 0)
    {
        printf("system():phpcmdbuf error[%d]\n",ret);
        return ret;
    }
    return 0;
}

static inline char *constructDbTableName(char *dbTable, char *table)
{
#if defined(DEFAULT_DATABSE_NAME)
    snprintf(dbTable, 128, "%s.%s", DEFAULT_DATABSE_NAME, table);
#else
    snprintf(dbTable, 128, "%s", table);
#endif
    return dbTable;
}

extern void constructServiceNumberSql(unsigned long provinceId, unsigned long enterpriseId, char *sqlStr);
extern void constructMNMatchingCacheByN(unsigned long provinceId, unsigned long enterpriseId, char *sqlStr);
extern void constructMNPoolByType(unsigned long provinceId, unsigned long enterpriseId, char *sqlStr);
extern void constructMNMatchingCacheByB(unsigned long provinceId, unsigned long enterpriseId, char *useNumberN, char *sqlStr);



#define FX_CALL_STOPPED_REASON_API_VALUE      100000
#define FX_CALL_SECONDARY_REASON_API_VALUE    200000

/*added by zt,20180522*/
enum
{
    API_CALL_CALLER_NO_ANSWER = 1,
    API_CALL_CALLER_BUSY,
    API_CALL_CALLER_DECLINE,
    API_CALL_CALLEE_NO_ANSWER,
    API_CALL_CALLEE_BUSY,       //5
    API_CALL_CALLEE_DECLINE,
    API_CALL_CLI_CANCEL,
    API_CALL_CALLER_HANGUP,
    API_CALL_CALLEE_HANGUP,
    API_CALL_NO_PUB_ACC,        //10
    API_CALL_PUB_ACC_STOP,
    API_CALL_NO_PERM_CALL,
    API_CALL_WORKTIME_LIMIT,
    API_CALL_CALL_TIMEOUT,
    API_CALL_PBX_EINVALIDOP,    //15
    API_CALL_PUB_ACC_LIMIT,
    API_CALL_SVC_INFO_NOT_FOUND,
    API_CALL_SVC_INFO_ERROR,
    API_CALL_NOT_SUPPORT_IN_API_CC,
    API_CALL_SERVICE_TRANSTION, //20
    API_CALL_TIMEOUT_TRANSTION,
    API_CALL_CUSTOMER_HANGUP,
    API_CALL_CUSTOMER_CANCEL_XFER,
    API_CALL_KEY_TIMEOUT,      
    API_CALL_USER_INPUT,        //25
    API_CALL_INPUT_TIMES_LIMIT,
    API_CALL_NOTIFY_FINISH,
    API_CALL_MONITOR_TERMINATE = 28,                    //监控强拆
    API_CALL_SIP_TELEPHONE_NOT_BIND  = 29,              //sip phone 没有配置
    API_CALL_SIP_TELEPHONE_OFF_LINE = 30,               // sip phone 未登��?
    
    API_CALL_NOT_LOGIN = 31,                            //未签��?
    API_CALL_NOT_ONLINE,                                //非空闲坐��?
    API_CALL_NOT_INVALID_ACC,                           //非企业内坐席
    API_CALL_NO_CALLEE,                                 //未查到被��?
    API_CALL_QUERY_CALLEE_TIMEOUT,                      //查询被叫超时

    API_CALL_ASR_CALLER_CLOSE = 36,                     //主叫关机
    API_CALL_ASR_CALLEE_CLOSE = 37,                     //被叫关机
    API_CALL_ASR_CALLER_NO_ANSWER=38,                   //主叫无应��?
    API_CALL_ASR_CALLEE_NO_ANSWER=39,                   //被叫无应��?
    API_CALL_ASR_CALLER_IN_TALKING = 40,                //主叫正在通话��?
    API_CALL_ASR_CALLEE_IN_TALKING = 41,                //被叫正在通话��?
    API_CALL_ASR_CALLER_CNC_MISHU = 42,                 //主叫联�?�秘��?
    API_CALL_ASR_CALLEE_CNC_MISHU = 43,                 //被叫联�?�秘��?
    API_CALL_ASR_CALLER_NO_SIGNAL=44,                   //主叫无法接�??
    API_CALL_ASR_CALLEE_NO_SIGNAL=45,                   //被叫无法接�??
    API_CALL_ASR_CALLER_EMPTY_NUMBER=46,                //主叫空号
    API_CALL_ASR_CALLEE_EMPTY_NUMBER=47,                //被叫空号
    API_CALL_ASR_CALLER_USER_REJECT = 48,               //主叫拒接
    API_CALL_ASR_CALLEE_USER_REJECT = 49,               //被叫拒接
    API_CALL_ASR_CALLER_CHARGE=50,                      //主叫欠费
    API_CALL_ASR_CALLEE_CHARGE=51,                      //被叫欠费
    API_CALL_ASR_CALLER_STOP=52,                        //主叫停机
    API_CALL_ASR_CALLEE_STOP=53,                        //被叫停机
    API_CALL_ASR_CALLER_CALL_LIMIT=54,                  //主叫受限
    API_CALL_ASR_CALLEE_CALL_LIMIT=55,                  //被叫受限
    API_CALL_ASR_CALLER_NO_SERVICE=56,                  //主叫不在服务��?
    API_CALL_ASR_CALLEE_NO_SERVICE=57,                  //被叫不在服务��?
    API_CALL_ASR_CALLER_NET_BUSY=58,                    //主叫网络��?
    API_CALL_ASR_CALLEE_NET_BUSY=59,                    //被叫网络��?
    API_CALL_ASR_CALLER_PUBACC_CHARGE=60,               //主叫总机欠费
    API_CALL_ASR_CALLEE_PUBACC_CHARGE=61,               //被叫总机欠费
    API_CALL_ASR_CALLER_PUBACC_STOP=62,                 //主叫总机停机
    API_CALL_ASR_CALLEE_PUBACC_STOP=63,                 //被叫总机停机
    API_CALL_ASR_CALLER_PUBACC_LONG_LIMIT=64,           //主叫总机国际长�?�限��?
    API_CALL_ASR_CALLEE_PUBACC_LONG_LIMIT=65,           //被叫总机国际长�?�限��?
    API_CALL_ASR_CALLER_NO_LONG_AREA=66,                //主叫总机拨号未加长�?�区��?
    API_CALL_ASR_CALLEE_NO_LONG_AREA=67,                //被叫总机拨号未加长�?�区��?
    API_CALL_ASR_CALLER_NOT_OPENING_VOICE_SERVICE=68,   //主叫未开通语音服��?
    API_CALL_ASR_CALLEE_NOT_OPENING_VOICE_SERVICE=69,   //被叫未开通语音服��?
    API_CALL_ASR_CALLER_CALL_REMINDER=70,               //主叫来电提醒
    API_CALL_ASR_CALLEE_CALL_REMINDER=71,               //被叫来电提醒
    API_CALL_EID_REQUEST_LIMIT = 72,                    //企业呼叫数限��?
    API_CALL_SVC_REQUEST_LIMIT = 73,                    //服务呼叫数限��?

    API_CALL_CALLOUT_PC_SYSTEM_HUNGUP = 74,               //PC客户端系统挂��?
    API_CALL_CALLER_NGN_ERROR = 75,                     //线路错误
    API_CALL_CALLEE_NGN_ERROR = 76,                     //被叫线路错误
    API_CALL_CALLER_HANGUP_RECORD_SHORT =77,            //主叫挂断且录音太��?
    API_CALL_CALLEE_HANGUP_RECORD_SHORT = 78,           //被叫挂断且录音太��?
    API_CALL_CALLER_TIMEOUT_RECORD_SHORT =79,           //呼叫主叫超时且录音太��?
    API_CALL_CALLEE_TIMEOUT_RECORD_SHORT = 80,          //呼叫被叫超时且录音太��?
    API_CALL_CALLER_NO_CONFIRM = 81,                    //主叫未接��?
    API_CALL_CALLEE_NO_CONFIRM =82,                     //被叫未接��?
    API_CALL_CALLER_NO_CONFIRM_RECORD_SHORT=83,         //主叫未接通且录音太短
    API_CALL_CALLEE_NO_CONFIRM_RECORD_SHORT =84,        //被叫未接通且录音太短
    API_CALL_CALLER_TIMEOUT_NO_CONFIRM = 85,            //主叫超时未接��?
    API_CALL_CALLEE_TIMEOUT_NO_CONFIRM = 86,            //被叫超时未接��?
    API_CALL_CALLOUT_SYSTEM_HUNGUP = 88,                //系统挂断
    API_CALL_OUTNUMBER_CALL_TOO_MANY_TIMES = 89,       //来显号码呼叫次数超过限制
    
    API_CALL_IVR_CUSTOM_HANGUP = 100,                   //菜单呼损
    API_CALL_IVR_CUSTOM_GIVEUP_QUEUE = 101,             //排队放弃

    
    DB_CALL_DETAILS_STOP_REASON_EXCEPTION = 2000,                   //语音超时1分钟未收到有效的通话推�??
    DB_CALL_DETAILS_STOP_REASON_TIMEOUT,                            //收到通话建立，但超时(语音通知:20分钟,其它通话:1��?)未收到�?�话挂断
    DB_CALL_DETAILS_STOP_REASON_NO_CALLPUSH_DATA,                   //超时向PBX回查时，未能找到任何有效的�?�话推�?�；
    DB_CALL_DETAILS_STOP_REASON_QUERY_RETURN_ERROR,                 //向用户应用服务器查询被叫失败��?
    DB_CALL_DETAILS_STOP_REASON_QUERY_CALLED_INVALID,               //向用户应用服务器查询的被叫格式错误；
    DB_CALL_DETAILS_STOP_REASON_QUERY_NO_CALLED,                    //向用户应用服务器查询被叫时未能返回被叫；
    DB_CALL_DETAILS_STOP_REASON_QUERY_PATH_INVALID,                 //向用户应用服务器查询时，返回的路径格式错误；
    DB_CALL_DETAILS_STOP_REASON_QUERY_NO_TRANSFER,                  //向用户应用服务器查询时，未返回正确的转接对象��?
    DB_CALL_DETAILS_STOP_REASON_QUERY_NO_FEES,                      //被叫查询因欠费�?�结束；
    DB_CALL_DETAILS_STOP_REASON_QUERY_TO_PBX_FAILED,                //连接PBX服务器失败；
    DB_CALL_DETAILS_STOP_REASON_QUERY_TO_PBX_RESP_ERROR,            //PBX返回的status值非0��?
    DB_CALL_DETAILS_STOP_REASON_PBX_NO_SWITCHNUMER,                 //PBX直拨接口未能返回总机号码��?
    DB_CALL_DETAILS_STOP_REASON_NOTIFY_CALLED_FILE_MISSED,          //语音通知被叫文件丢失��?

    /*99查被叫多被叫功能使用,modified by zt 20190423*/
    API_CALL_QUERY_CALLED_WORKNUMBER_FORMAT_ERROR = 10000,
    API_CALL_QUERY_CALLED_NUMBER_FORMAT_ERROR,
    API_CALL_QUERY_CALLED_DB_ACCESS_FAIL,


/*以下为新架构的错误原因，API进行转换，added by zt 20190423*/
    FX_CALL_STOPPED_BY_ENTERPRISE_WORK_TIME_LIMITATION = FX_CALL_STOPPED_REASON_API_VALUE+1,  /* value : 100001, 企业工作时间限制 100000+1*/
    FX_CALL_STOPPED_BY_CALLIN_WHITE_LIST_LIMITATION,      /* value : 100002, 白名单限��? */
    FX_CALL_STOPPED_BY_CALLIN_BLACK_LIST,                 /* value : 100003, 黑名��? */
    FX_CALL_STOPPED_BY_CUSTOMER_IN_IVR_FLOW,              /* value : 100004, 菜单放弃 */
    FX_CALL_STOPPED_BY_CUSTOMER_IN_GROUP,                 /* value : 100005, ��?能组放弃 */
    FX_CALL_STOPPED_BY_CUSTOMER_IN_QUEUE,                 /* value : 100006, 排队放弃 */
    FX_CALL_STOPPED_BY_CUSTOMER_DURING_RINGING,           /* value : 100007, 振铃放弃 */

    /******************************* 以下只能用于call detail *******************************/
    FX_CALL_STOPPED_BY_GROUP_WORK_TIME_LIMITATION,        /* value : 100008, ��?能组下班时间   */
    FX_CALL_STOPPED_DUE_TO_NO_FREE_SEAT_IN_GROUP,         /* value : 100009, 无空闲座��?       */
    FX_CALL_STOPPED_DUE_TO_SEAT_OFFLINE,                  /* value : 100010,座席离线         */
    FX_CALL_STOPPED_DUE_TO_SEAT_BUSY,                     /* value : 100011,座席忙绿         */
    FX_CALL_STOPPED_DUE_TO_SEAT_CALL_FAILED,              /* value : 100012,呼叫座席失败     */
    FX_CALL_STOPPED_DUE_TO_SEAT_MISSED,                   /* value : 100013,座席未接         */
    FX_CALL_STOPPED_DUE_TO_SEAT_REFUSED,                  /* value : 100014,座席流转         */
    FX_CALL_STOPEED_DUE_TO_NO_ANSWER_IN_GROUP,            /* value : 100015,��?能组无人接听   */
    FX_CALL_STOPPED_DUE_TO_OUTLINE_CALL_FAILED,           /* value : 100016,呼叫外线失败     */
    FX_CALL_STOPPED_DUE_TO_OUTLINE_MISSED,                /* value : 100017,外线未接         */
    /******************************* 以上只能用于call detail *******************************/
    
    FX_CALL_STOPPED_DUE_TO_CUSTOMER_CALL_FAILED,          /* value : 100018,呼叫客户失败 */
    FX_CALL_STOPPED_DUE_TO_CUSTOMER_MISSED,               /* value : 100019,客户未接 */
    FX_CALL_STOPPED_BY_SEAT_BEFORE_CALL_ESTABLISHED,      /* value : 100020,呼出放弃 */
    FX_CALL_STOPPED_BY_CALLOUT_WHITE_LIST_LIMITATION,     /* value : 100021,呼出白名单限��? */
    FX_CALL_STOPPED_BY_CALLOUT_BLACK_LIST,                /* value : 100022,呼出黑名��? */
    FX_CALL_STOPPED_BY_CUSTOMER_CALL_LIMITATION,          /* value : 100023,呼出防骚扰限��? */
    FX_CALL_STOPPED_BY_CALLOUT_TIME_LIMITATION,           /* value : 100024,呼出时间限制 */
    FX_CALL_STOPPED_BY_CUSTOMER_IN_CALL,                  /* value : 100025,客户挂断 */
    FX_CALL_STOPPED_BY_SEAT_IN_CALL,                      /* value : 100026,座席挂断 */
    FX_CALL_STOPPED_BY_OUTLINE_IN_CALL,                   /* value : 100027,外线挂断 */
    FX_CALL_STOPPED_EXCEPTIONAL_IN_CALL,                  /* value : 100028,异常中断 */
    FX_CALL_STOPPED_BY_MONITOR_BREAK_DOWN,                /* value : 100029,班长强拆 */

    /******************************* 以下只能用于call detail ***************************/
    FX_CALL_STOPPED_BY_MONITOR_KICK_OFF,                  /* value : 100030,班长拦截 */
    FX_CALL_STOPPED_AFTER_CALL_TRANSFERED,                /* value : 100031,转接挂断 */
    /******************************* 以上只能用于call detail ***************************/

    FX_CALL_STOPPED_DUE_TO_IVR_END,                       /* value : 100032,菜单结束 */
    FX_CALL_STOPPED_DUE_TO_SEAT_DISABLED,                 /* value : 100033,坐席停用 */
    FX_CALL_STOPPED_BY_CALLIN_PUBACCOUNT_DISABLED,        /* value : 100034,总机号码停机 */



    FX_CALL_SECONDARY_STOPPED_ASR_FAILED = FX_CALL_SECONDARY_REASON_API_VALUE + 1,             /* value : 200001 ,未识别等的其他原��? 200000+1*/
    FX_CALL_SECONDARY_STOPPED_CLOSE,                      /* value : 200002 ,关机*/
    FX_CALL_SECONDARY_STOPPED_NO_ANSWER,                  /* value : 200003 ,无人接听*/
    FX_CALL_SECONDARY_STOPPED_IN_TALKING,                 /* value : 200004 ,用户正忙*/
    FX_CALL_SECONDARY_STOPPED_CNC_MISHU =FX_CALL_SECONDARY_REASON_API_VALUE + 6 ,             /* value : 200006 ,联�?�秘��?*/
    FX_CALL_SECONDARY_STOPPED_NO_SINGAL,                  /* value : 200007 ,无法接�??*/
    FX_CALL_SECONDARY_STOPPED_EMPTY_NUMBER,               /* value : 200008 ,空号*/
    FX_CALL_SECONDARY_STOPPED_USER_REJECT,                /* value : 200009 ,用户拒接*/
    FX_CALL_SECONDARY_STOPPED_CHARGE,                     /* value : 200010,用户欠费*/
    FX_CALL_SECONDARY_STOPPED_STOP,                       /* value : 200011,用户停机*/
    FX_CALL_SECONDARY_STOPPED_CALL_LIMIT,                 /* value : 200012,呼叫受限*/
    FX_CALL_SECONDARY_STOPPED_NO_SERVICE,                 /* value : 200013,不在服务��?*/
    FX_CALL_SECONDARY_STOPPED_NET_BUSY,                   /* value : 200014,网络��?*/
    FX_CALL_SECONDARY_STOPPED_NO_AUDIO_SERVICE,           /* value : 200015,未开通语音服��?*/
    FX_CALL_SECONDARY_STOPPED_CALL_REMINDER_SERVICE,      /* value : 200016,转来电提��?*/
    FX_CALL_SECONDARY_STOPPED_LONG_LIMIT,                 /* value : 200017,总机无国际长途权��?*/
    FX_CALL_SECONDARY_STOPPED_NO_LONG_AREA,               /* value : 200018,未加长�?�区��?*/
    FX_CALL_SECONDARY_STOPPED_GIVE_UP,                    /* value : 200019,主动放弃*/                    
        
    FX_CALL_SECONDARY_STOPPED_PUBACCOUNT_ARREARS =FX_CALL_SECONDARY_REASON_API_VALUE + 30,    /* value : 200030,总机欠费 */
    FX_CALL_SECONDARY_STOPPED_PUBACCOUNT_DISABLED,        /* value : 200031,总机停用 */
    FX_CALL_SECONDARY_STOPPED_PUBACCOUNT_NOTALLOW_OUTCALL,/* value : 200032,总机禁止外呼 */
    FX_CALL_SECONDARY_STOPPED_SYSTEM_ABNORMAL,            /* value : 200033,系统异常 */
    FX_CALL_SECONDARY_STOPPED_CONCURRENT_LIMITED,         /* value : 200034,并发受限*/
    FX_CALL_SECONDARY_STOPPED_NUMBER_ILLEGAL=FX_CALL_SECONDARY_REASON_API_VALUE + 36,          /* value : 200036,非法号码 */
    FX_CALL_SECONDARY_STOPPED_NO_USEFUL_SWITCHBORAD,      /* value : 200037,无可用号��? */

    FX_CALL_SECONDARY_STOPPED_NO_DEFAULT_FLOW = FX_CALL_SECONDARY_REASON_API_VALUE + 10000,    /* value : 210000,获取默认流程失败 */
    FX_CALL_SECONDARY_STOPPED_NO_START_NODE,              /* value : 210001,根据流程id获取��?始节点失��? */
    FX_CALL_SECONDARY_STOPPED_BAN_FLOW,                   /* value : 210002,��?能组不允许流��? */
};

enum
{
    APP_REASON_CALLER_HANGUP = 1000,
    APP_REASON_CALLED_HANGUP,
    APP_REASON_CALLER_NO_ANSWER,
    APP_REASON_CALLED_NO_ANSWER,
    APP_REASON_CLI_CANCEL,
    APP_REASON_CALL_TIMEOUT,        //1005
    APP_REASON_SERVICE_TRANSTION,
    APP_REASON_TIMEOUT_TRANSTION,
    APP_REASON_CUSTOMER_HANGUP,
    APP_REASON_KEY_TIMEOUT,
    APP_REASON_USER_INPUT,          //1010
    APP_REASON_INPUT_TIMES_LIMIT,
    APP_REASON_NOTIFY_FINISH,

   /* added by zt,20180504 */
    API_REASON_CALLER_BUSY,
    API_REASON_CALLER_DECLINE,
    API_REASON_CALLEE_BUSY,          //1015
    API_REASON_CALLEE_DECLINE,
    API_REASON_NO_PUB_ACC,
    API_REASON_PUB_ACC_STOP,
    API_REASON_NO_PERM_CALL,
    API_REASON_WORKTIME_LIMIT,          //1020
    API_REASON_PBX_EINVALIDOP,
    API_REASON_PUB_ACC_LIMIT,
    API_REASON_SVC_INFO_NOT_FOUND,
    API_REASON_SVC_INFO_ERROR,
    API_REASON_NOT_SUPPORT_IN_API_CC,          //1025
    API_REASON_CUSTOMER_CANCEL_XFER,
    API_REASON_MONITOR_TERMINATE,
    API_REASON_SIP_TELEPHONE_NOT_BIND,
    API_REASON_SIP_TELEPHONE_OFF_LINE,
    /* end,added by zt,20180504 */

    
    //=======2018-04-28 add=======
    API_REASON_CALLER_CLOSE,        //主叫关机 1030
    API_REASON_CALLEE_CLOSE,        //被叫关机 1031
//   API_REASON_CALLER_IN_TALKING,   主叫正在通话��?,��?1013
//   API_REASON_CALLEE_IN_TALKING,  被叫正在通话��?,��?1015
    API_REASON_CALLER_CNC_MISHU,    //主叫联�?�秘��? 1032
    API_REASON_CALLEE_CNC_MISHU,    //被叫联�?�秘��? 1033 
 //   API_REASON_CALLER_NO_SIGNAL,    主叫无法接�??,��?1014
 //   API_REASON_CALLEE_NO_SIGNAL,    被叫无法接�??   ,��?1016
    API_REASON_CALLER_EMPTY_NUMBER, //主叫空号 1034
    API_REASON_CALLEE_EMPTY_NUMBER, //被叫空号 1035
    API_REASON_CALLER_USER_REJECT,  //主叫拒接 1036
    API_REASON_CALLEE_USER_REJECT,  //被叫拒接 1037
    API_REASON_CALLER_CHARGE,       //主叫欠费 1038
    API_REASON_CALLEE_CHARGE,       //被叫欠费 1039
    API_REASON_CALLER_STOP,         //主叫停机 1040
    API_REASON_CALLEE_STOP,         //被叫停机 1041
    API_REASON_CALLER_CALL_LIMIT,   //主叫受限 1042
    API_REASON_CALLEE_CALL_LIMIT,   //被叫受限     1043
    API_REASON_CALLER_NO_SERVICE,   //主叫不在服务��? 1044
    API_REASON_CALLEE_NO_SERVICE,   //被叫不在服务��? 1045
    API_REASON_CALLER_NET_BUSY,     //主叫网络��? 1046
    API_REASON_CALLEE_NET_BUSY,     //被叫网络��? 1047
    API_REASON_CALLER_PUBACC_CHARGE,       //主叫总机欠费 1048
    API_REASON_CALLEE_PUBACC_CHARGE,       //被叫总机欠费 1049
    //========== End =============

    API_REASON_CALLCENTER_NOT_LOGIN =1050,
    API_REASON_CALLCENTER_NOT_ONLINE,
    API_REASON_CALLCENTER_NOT_INVALID_ACC,//非企业内坐席
    API_REASON_NO_CALLEE,
    API_REASON_QUERY_CALLEE_TIMEOUT,
    API_REASON_QUERY_CALLED_WORKNUMBER_FORMAT_ERROR,
    API_REASON_QUERY_CALLED_NUMBER_FORMAT_ERROR,
    API_REASON_QUERY_CALLEE_DB_ACCESS_FAIL,


    API_REASON_CALLER_PUBACC_STOP = 1100,           //主叫总机停机       1100
    API_REASON_CALLEE_PUBACC_STOP,                  //被叫总机停机 1101
    API_REASON_CALLER_PUBACC_LONG_LIMIT,            //主叫总机国际长�?�限��? 1102
    API_REASON_CALLEE_PUBACC_LONG_LIMIT,            //被叫总机国际长�?�限��? 1103
    API_REASON_CALLER_NO_LONG_AREA,                 //主叫总机拨号未加长�?�区��? 1104
    API_REASON_CALLEE_NO_LONG_AREA,                 //被叫总机拨号未加长�?�区��? 1105
    API_REASON_CALLER_NOT_OPENING_VOICE_SERVICE,    //主叫未开通语音服��? 1106
    API_REASON_CALLEE_NOT_OPENING_VOICE_SERVICE,    //被叫未开通语音服��? 1107
    API_REASON_CALLER_CALL_REMINDER,                //主叫来电提醒 1108
    API_REASON_CALLEE_CALL_REMINDER,                //被叫来电提醒 1109
    API_REASON_CALL_IVR_CUSTOM_HANGUP,              //菜单呼损 1110
    API_REASON_CALL_IVR_CUSTOM_GIVEUP_QUEUE,        //排队放弃 1111

/*added by zt,for new architechture stopReason*/
    API_REASON_WHITE_LIST_LIMIT,                    //白名单限��?1112
    API_REASON_CALLIN_BLACK_LIST_LIMIT,             //呼入黑名单限��?1113
    API_REASON_CALL_IVR_CUSTOM_GROUP_HANGUP,        //��?能组放弃1114
    API_REASON_CALL_IVR_CUSTOM_RING_HANGUP,         //振铃放弃1115
    API_REASON_GROUP_WORKTIME_LIMIT,                //��?能组非工作时��?1116
    API_REASON_NO_FREE_SEAT_IN_GROUP,               //��?能组无空闲坐��?1117
    API_REASON_SEAT_OFFLINE,                        //座席离线1118
    API_REASON_SEAT_BUSY,                           //座席忙碌1119
    API_REASON_SEAT_CALL_FAILED,                    //坐席呼叫失败1120
    API_REASON_SEAT_MISSED,                         //坐席未接1121
    APP_REASON_NO_ANSWER_IN_GROUP,                  //��?能组无人接听 1122
    APP_REASON_OUTLINE_CALL_FAILED,                 //呼叫外线失败 1123
    APP_REASON_SEAT_GIVEUP,                         //呼出放弃     1124
    APP_REASON_CALLOUT_WHITE_LIST_LIMIT,            //呼出白名单限��? 1125
    APP_REASON_CALLOUT_BLACK_LIST_LIMIT,            //呼出黑名单限��? 1126
    APP_REASON_CALLOUT_HARASS_LIMIT,                //呼出防骚扰限��? 1127
    APP_REASON_SEAT_HANGUP,                         //坐席挂断     1128
    APP_REASON_OUTLINE_HANGUP,                      //外线挂断 1129
    APP_REASON_CALL_EXCEPTION,                      //异常中断 1130
    APP_REASON_MONITOR_BREAK,                       //班长强拆 1131
    APP_REASON_MONITOR_KICK_OFF,                    //班长拦截 1132
    APP_REASON_TRANSFER_STOPPED,                    //转接挂断 1133
    APP_REASON_IVR_END,                             //菜单结束 1134
    APP_REASON_SEAT_DISABLED,                       //坐席停用 1135
    APP_REASON_PUBACCOUNT_DISABLED,                 //总机号码停机 1136
    API_REASON_PUBACCOUNT_NOT_ALLOWED_CALLOUT,      //总机禁止外呼 1137
    API_REASON_SYTEM_ABNORMAL,                      //系统异常 1138
    API_REASON_CONCURRENT_LIMIT,                    //并发受限 1139
    API_REASON_NO_DEFAULT_FLOW,                     //获取默认流程失败 1140
    API_REASON_NO_START_NODE,                       //根据流程id获取��?始节点失��? 1141
    API_REASON_GROUP_BAN_FLOW,                      //��?能组不允许流��? 1142
    API_REASON_NUMBER_ILLEGAL,                      //非法号码 1143
    API_REASON_NO_USEFUL_SWITCHBOARD,               //无可用号��? 1144


    /* Added by cheny, 2018-12-29 */
    API_REASON_CALLER_NGN_ERROR = 1200,             // 主叫线路错误
    API_REASON_CALLED_NGN_ERROR,                    // 被叫线路错误 1201
    API_REASON_CALLER_HANGUP_RECORD_TOO_SHORT,      // 主叫挂断且录音时长过��? 1202
    API_REASON_CALLED_HANGUP_RECORD_TOO_SHORT,      // 被叫挂断且录音时长过��? 1203
    API_REASON_CALLER_FAILED_AND_RECORD_TOO_SHORT,  // 主叫未接通且录音时长过短 1204
    API_REASON_CALLED_FAILED_AND_RECORD_TOO_SHORT,  // 被叫未接通且录音时长过短 1205
    API_REASON_CALLER_TIMEOUT_AND_RECORD_TOO_SHORT, // 呼叫主叫超时且录音时长过��? 1206
    API_REASON_CALLED_TIMEOUT_AND_RECORD_TOO_SHORT, // 呼叫被叫超时且录音时长过��? 1207
    API_REASON_CALLER_TIMEOUT,                      // 主叫超时未接 1208
    API_REASON_CALLED_TIMEOUT,                      // 被叫超时未接 1209
    API_REASON_PC_SYSTEM_HUNGUP,                    // PC端客户系统挂��?
    API_REASON_SYSTEM_HUNGUP,                       // 系统挂机
    API_REASON_OUTNUMBER_CALL_TOO_MANY_TIMES,       // 来显号码呼叫次数超过限制

    APP_REASON_NOT_DEFINE = 9999,
};

typedef struct __pbx_reason_transfer_to_api__
{
    unsigned long pbxrRreason;
    unsigned long apiReason;
} PBX_REASON_TRANSFER_TO_API;

static PBX_REASON_TRANSFER_TO_API pbxReasonTransferToApi[] =
{
    {0,-1},
    {API_CALL_CALLER_NO_ANSWER, APP_REASON_CALLER_NO_ANSWER},
    {API_CALL_CALLEE_NO_ANSWER, APP_REASON_CALLED_NO_ANSWER},
    {API_CALL_CLI_CANCEL, APP_REASON_CLI_CANCEL},
    {API_CALL_CALLER_HANGUP, APP_REASON_CALLER_HANGUP},
    {API_CALL_CALLEE_HANGUP, APP_REASON_CALLED_HANGUP},
    {API_CALL_CALL_TIMEOUT, APP_REASON_CALL_TIMEOUT},
    {API_CALL_SERVICE_TRANSTION, APP_REASON_SERVICE_TRANSTION},
    {API_CALL_TIMEOUT_TRANSTION, APP_REASON_TIMEOUT_TRANSTION},
    {API_CALL_CUSTOMER_HANGUP, APP_REASON_CUSTOMER_HANGUP},
    {API_CALL_KEY_TIMEOUT, APP_REASON_KEY_TIMEOUT},
    {API_CALL_USER_INPUT, APP_REASON_USER_INPUT},
    {API_CALL_INPUT_TIMES_LIMIT, APP_REASON_INPUT_TIMES_LIMIT},
    {API_CALL_NOTIFY_FINISH, APP_REASON_NOTIFY_FINISH},
    {API_CALL_NOT_LOGIN, API_REASON_CALLCENTER_NOT_LOGIN},
    {API_CALL_NOT_ONLINE, API_REASON_CALLCENTER_NOT_ONLINE},
    {API_CALL_NOT_INVALID_ACC, API_REASON_CALLCENTER_NOT_INVALID_ACC},
    {API_CALL_NO_CALLEE, API_REASON_NO_CALLEE},
    {API_CALL_QUERY_CALLEE_TIMEOUT, API_REASON_QUERY_CALLEE_TIMEOUT},
    {API_CALL_QUERY_CALLED_WORKNUMBER_FORMAT_ERROR, API_REASON_QUERY_CALLED_WORKNUMBER_FORMAT_ERROR},
    {API_CALL_QUERY_CALLED_NUMBER_FORMAT_ERROR, API_REASON_QUERY_CALLED_NUMBER_FORMAT_ERROR},
    {API_CALL_QUERY_CALLED_DB_ACCESS_FAIL, API_REASON_QUERY_CALLEE_DB_ACCESS_FAIL},

    /*added by zt,20180504,for 1013-1029*/
    {API_CALL_CALLER_BUSY, API_REASON_CALLER_BUSY},
    {API_CALL_CALLER_DECLINE, API_REASON_CALLER_DECLINE},
    {API_CALL_CALLEE_BUSY, API_REASON_CALLEE_BUSY},
    {API_CALL_CALLEE_DECLINE, API_REASON_CALLEE_DECLINE},
    {API_CALL_NO_PUB_ACC, API_REASON_NO_PUB_ACC},
    {API_CALL_PUB_ACC_STOP, API_REASON_PUB_ACC_STOP},
    {API_CALL_NO_PERM_CALL, API_REASON_NO_PERM_CALL},
    {API_CALL_WORKTIME_LIMIT, API_REASON_WORKTIME_LIMIT},
    {API_CALL_PBX_EINVALIDOP, API_REASON_PBX_EINVALIDOP},
    {API_CALL_PUB_ACC_LIMIT, API_REASON_PUB_ACC_LIMIT},
    {API_CALL_SVC_INFO_NOT_FOUND, API_REASON_SVC_INFO_NOT_FOUND},
    {API_CALL_SVC_INFO_ERROR, API_REASON_SVC_INFO_ERROR},
    {API_CALL_NOT_SUPPORT_IN_API_CC, API_REASON_NOT_SUPPORT_IN_API_CC},
    {API_CALL_CUSTOMER_CANCEL_XFER, API_REASON_CUSTOMER_CANCEL_XFER},
    {API_CALL_MONITOR_TERMINATE, API_REASON_MONITOR_TERMINATE},
    {API_CALL_SIP_TELEPHONE_NOT_BIND, API_REASON_SIP_TELEPHONE_NOT_BIND},
    {API_CALL_SIP_TELEPHONE_OFF_LINE, API_REASON_SIP_TELEPHONE_OFF_LINE},



    //=======2018-04-28 added by sqz=======
    {API_CALL_ASR_CALLER_CLOSE, API_REASON_CALLER_CLOSE},
    {API_CALL_ASR_CALLEE_CLOSE, API_REASON_CALLEE_CLOSE},
    {API_CALL_ASR_CALLER_NO_ANSWER, APP_REASON_CALLER_NO_ANSWER},
    {API_CALL_ASR_CALLEE_NO_ANSWER, APP_REASON_CALLED_NO_ANSWER},
    {API_CALL_CALLER_NO_CONFIRM, APP_REASON_CALLER_NO_ANSWER},
    {API_CALL_CALLEE_NO_CONFIRM, APP_REASON_CALLED_NO_ANSWER},
    {API_CALL_ASR_CALLER_IN_TALKING, API_REASON_CALLER_BUSY},
    {API_CALL_ASR_CALLEE_IN_TALKING, API_REASON_CALLEE_BUSY},
    {API_CALL_ASR_CALLER_CNC_MISHU, API_REASON_CALLER_CNC_MISHU},
    {API_CALL_ASR_CALLEE_CNC_MISHU, API_REASON_CALLEE_CNC_MISHU},
    {API_CALL_ASR_CALLER_NO_SIGNAL, API_REASON_CALLER_DECLINE},
    {API_CALL_ASR_CALLEE_NO_SIGNAL, API_REASON_CALLEE_DECLINE},
    
    {API_CALL_ASR_CALLER_EMPTY_NUMBER, API_REASON_CALLER_EMPTY_NUMBER},
    {API_CALL_ASR_CALLEE_EMPTY_NUMBER, API_REASON_CALLEE_EMPTY_NUMBER},
    {API_CALL_ASR_CALLER_USER_REJECT, API_REASON_CALLER_USER_REJECT},
    {API_CALL_ASR_CALLEE_USER_REJECT, API_REASON_CALLEE_USER_REJECT},
    {API_CALL_ASR_CALLER_CHARGE, API_REASON_CALLER_CHARGE},
    {API_CALL_ASR_CALLEE_CHARGE, API_REASON_CALLEE_CHARGE},
    {API_CALL_ASR_CALLER_STOP, API_REASON_CALLER_STOP},
    {API_CALL_ASR_CALLEE_STOP, API_REASON_CALLEE_STOP},
    {API_CALL_ASR_CALLER_CALL_LIMIT, API_REASON_CALLER_CALL_LIMIT},
    {API_CALL_ASR_CALLEE_CALL_LIMIT, API_REASON_CALLEE_CALL_LIMIT},
    {API_CALL_ASR_CALLER_NO_SERVICE, API_REASON_CALLER_NO_SERVICE},
    {API_CALL_ASR_CALLEE_NO_SERVICE, API_REASON_CALLEE_NO_SERVICE},
    {API_CALL_ASR_CALLER_NET_BUSY,   API_REASON_CALLER_NET_BUSY},
    {API_CALL_ASR_CALLEE_NET_BUSY,   API_REASON_CALLEE_NET_BUSY},
    {API_CALL_ASR_CALLER_PUBACC_CHARGE,     API_REASON_CALLER_PUBACC_CHARGE},
    {API_CALL_ASR_CALLEE_PUBACC_CHARGE,     API_REASON_CALLEE_PUBACC_CHARGE},
    {API_CALL_ASR_CALLER_PUBACC_STOP,       API_REASON_CALLER_PUBACC_STOP},
    {API_CALL_ASR_CALLEE_PUBACC_STOP,       API_REASON_CALLEE_PUBACC_STOP},
    {API_CALL_ASR_CALLER_PUBACC_LONG_LIMIT, API_REASON_CALLER_PUBACC_LONG_LIMIT},
    {API_CALL_ASR_CALLEE_PUBACC_LONG_LIMIT, API_REASON_CALLEE_PUBACC_LONG_LIMIT},
    {API_CALL_ASR_CALLER_NO_LONG_AREA,      API_REASON_CALLER_NO_LONG_AREA},
    {API_CALL_ASR_CALLEE_NO_LONG_AREA,      API_REASON_CALLEE_NO_LONG_AREA},
    {API_CALL_ASR_CALLER_NOT_OPENING_VOICE_SERVICE, API_REASON_CALLER_NOT_OPENING_VOICE_SERVICE},
    {API_CALL_ASR_CALLEE_NOT_OPENING_VOICE_SERVICE, API_REASON_CALLEE_NOT_OPENING_VOICE_SERVICE},
    {API_CALL_ASR_CALLER_CALL_REMINDER, API_REASON_CALLER_CALL_REMINDER},
    {API_CALL_ASR_CALLEE_CALL_REMINDER, API_REASON_CALLEE_CALL_REMINDER},
    {API_CALL_IVR_CUSTOM_HANGUP, API_REASON_CALL_IVR_CUSTOM_HANGUP},
    {API_CALL_IVR_CUSTOM_GIVEUP_QUEUE, API_REASON_CALL_IVR_CUSTOM_GIVEUP_QUEUE},

    { API_CALL_CALLER_NGN_ERROR, API_REASON_CALLER_NGN_ERROR },             // 主叫线路错误
    { API_CALL_CALLEE_NGN_ERROR, API_REASON_CALLED_NGN_ERROR },                    // 被叫线路错误 1201
    { API_CALL_CALLER_HANGUP_RECORD_SHORT, API_REASON_CALLER_HANGUP_RECORD_TOO_SHORT },      // 主叫挂断且录音时长过��? 1202
    { API_CALL_CALLEE_HANGUP_RECORD_SHORT, API_REASON_CALLED_HANGUP_RECORD_TOO_SHORT },      // 被叫挂断且录音时长过��? 1203
    { API_CALL_CALLER_NO_CONFIRM_RECORD_SHORT, API_REASON_CALLER_FAILED_AND_RECORD_TOO_SHORT },  // 主叫未接通且录音时长过短 1204
    { API_CALL_CALLEE_NO_CONFIRM_RECORD_SHORT, API_REASON_CALLED_FAILED_AND_RECORD_TOO_SHORT },  // 被叫未接通且录音时长过短 1205
    { API_CALL_CALLER_TIMEOUT_RECORD_SHORT, API_REASON_CALLER_TIMEOUT_AND_RECORD_TOO_SHORT }, // 呼叫主叫超时且录音时长过��? 1206
    { API_CALL_CALLEE_TIMEOUT_RECORD_SHORT, API_REASON_CALLED_TIMEOUT_AND_RECORD_TOO_SHORT }, // 呼叫被叫超时且录音时长过��? 1207
    { API_CALL_CALLER_TIMEOUT_NO_CONFIRM, API_REASON_CALLER_TIMEOUT },                      // 主叫超时未接 1208
    { API_CALL_CALLEE_TIMEOUT_NO_CONFIRM, API_REASON_CALLED_TIMEOUT },                      // 被叫超时未接 1209
    { API_CALL_CALLOUT_PC_SYSTEM_HUNGUP, API_REASON_PC_SYSTEM_HUNGUP },                      // 多呼功能,客户端系统挂��?
    { API_CALL_CALLOUT_SYSTEM_HUNGUP, API_REASON_SYSTEM_HUNGUP },                      // 多呼功能,系统挂断
    { API_CALL_OUTNUMBER_CALL_TOO_MANY_TIMES, API_REASON_OUTNUMBER_CALL_TOO_MANY_TIMES },                      // 来显号码呼叫次数超过限制



/*========================================================new architecture========================================================================*/
/*added by zt 20190423, for new architecture*/
    { FX_CALL_STOPPED_BY_ENTERPRISE_WORK_TIME_LIMITATION, API_REASON_WORKTIME_LIMIT },                      // 企业工作时间限制
    { FX_CALL_STOPPED_BY_CALLIN_WHITE_LIST_LIMITATION, API_REASON_WHITE_LIST_LIMIT },                       // 白名单限��?
    { FX_CALL_STOPPED_BY_CALLIN_BLACK_LIST, API_REASON_CALLIN_BLACK_LIST_LIMIT },                           // 呼入黑名单限��?
    { FX_CALL_STOPPED_BY_CUSTOMER_IN_IVR_FLOW, API_REASON_CALL_IVR_CUSTOM_HANGUP },                         // 菜单放弃
    { FX_CALL_STOPPED_BY_CUSTOMER_IN_GROUP, API_REASON_CALL_IVR_CUSTOM_GROUP_HANGUP },                      // ��?能组放弃
    { FX_CALL_STOPPED_BY_CUSTOMER_IN_QUEUE, API_REASON_CALL_IVR_CUSTOM_GIVEUP_QUEUE },                      // 排队放弃
    { FX_CALL_STOPPED_BY_CUSTOMER_DURING_RINGING, API_REASON_CALL_IVR_CUSTOM_RING_HANGUP },                 // 振铃放弃
    { FX_CALL_STOPPED_BY_GROUP_WORK_TIME_LIMITATION, API_REASON_GROUP_WORKTIME_LIMIT },                     // ��?能组下班时间
    { FX_CALL_STOPPED_DUE_TO_NO_FREE_SEAT_IN_GROUP, API_REASON_NO_FREE_SEAT_IN_GROUP },                     // 无空闲座��?
    { FX_CALL_STOPPED_DUE_TO_SEAT_OFFLINE, API_REASON_SEAT_OFFLINE },                                       // 座席离线
    { FX_CALL_STOPPED_DUE_TO_SEAT_BUSY, API_REASON_SEAT_BUSY },                                             // 座席忙绿
    { FX_CALL_STOPPED_DUE_TO_SEAT_CALL_FAILED, API_REASON_SEAT_CALL_FAILED },                               // 呼叫座席失败
    { FX_CALL_STOPPED_DUE_TO_SEAT_MISSED, API_REASON_SEAT_MISSED },                                         // 座席未接
    { FX_CALL_STOPPED_DUE_TO_SEAT_REFUSED, APP_REASON_SERVICE_TRANSTION },                                  // 座席流转
    { FX_CALL_STOPEED_DUE_TO_NO_ANSWER_IN_GROUP, APP_REASON_NO_ANSWER_IN_GROUP },                           // ��?能组无人接听
    { FX_CALL_STOPPED_DUE_TO_OUTLINE_CALL_FAILED, APP_REASON_OUTLINE_CALL_FAILED },                         // 呼叫外线失败
    { FX_CALL_STOPPED_DUE_TO_OUTLINE_MISSED, APP_REASON_CALLED_NO_ANSWER },                                 // 外线未接

    { FX_CALL_STOPPED_DUE_TO_CUSTOMER_CALL_FAILED, APP_REASON_OUTLINE_CALL_FAILED },                        // 呼叫客户失败
    { FX_CALL_STOPPED_DUE_TO_CUSTOMER_MISSED, APP_REASON_CALLED_NO_ANSWER },                                // 客户未接
    { FX_CALL_STOPPED_BY_SEAT_BEFORE_CALL_ESTABLISHED, APP_REASON_SEAT_GIVEUP },                            // 呼出放弃
    { FX_CALL_STOPPED_BY_CALLOUT_WHITE_LIST_LIMITATION, APP_REASON_CALLOUT_WHITE_LIST_LIMIT },              // 呼出白名单限��?
    { FX_CALL_STOPPED_BY_CALLOUT_BLACK_LIST, APP_REASON_CALLOUT_BLACK_LIST_LIMIT },                         // 呼出黑名单限��?
    { FX_CALL_STOPPED_BY_CUSTOMER_CALL_LIMITATION, APP_REASON_CALLOUT_HARASS_LIMIT },                       // 呼出防骚扰限��?
    { FX_CALL_STOPPED_BY_CALLOUT_TIME_LIMITATION, API_REASON_WORKTIME_LIMIT },                              // 呼出时间限制
    { FX_CALL_STOPPED_BY_CUSTOMER_IN_CALL, APP_REASON_CUSTOMER_HANGUP },                                    // 客户挂断
    { FX_CALL_STOPPED_BY_SEAT_IN_CALL, APP_REASON_SEAT_HANGUP },                                            // 坐席挂断
    { FX_CALL_STOPPED_BY_OUTLINE_IN_CALL, APP_REASON_OUTLINE_HANGUP },                                      // 外线挂断
    { FX_CALL_STOPPED_EXCEPTIONAL_IN_CALL, APP_REASON_CALL_EXCEPTION },                                     // 异常中断
    { FX_CALL_STOPPED_BY_MONITOR_BREAK_DOWN, APP_REASON_MONITOR_BREAK },                                    // 班长强拆
    { FX_CALL_STOPPED_BY_MONITOR_KICK_OFF, APP_REASON_MONITOR_KICK_OFF },                                   // 班长拦截
    { FX_CALL_STOPPED_AFTER_CALL_TRANSFERED, APP_REASON_TRANSFER_STOPPED },                                 // 转接挂断
    { FX_CALL_STOPPED_DUE_TO_IVR_END, APP_REASON_IVR_END },                                                 // 菜单结束
    { FX_CALL_STOPPED_DUE_TO_SEAT_DISABLED, APP_REASON_SEAT_DISABLED },                                     // 坐席停用
    { FX_CALL_STOPPED_BY_CALLIN_PUBACCOUNT_DISABLED, APP_REASON_PUBACCOUNT_DISABLED },                      // 总机号码停机

    { FX_CALL_SECONDARY_STOPPED_ASR_FAILED, APP_REASON_NOT_DEFINE },                                        // 未识别等的其他原��?
    { FX_CALL_SECONDARY_STOPPED_CLOSE, API_REASON_CALLEE_CLOSE },                                           // 关机
    { FX_CALL_SECONDARY_STOPPED_NO_ANSWER, APP_REASON_CALLED_NO_ANSWER },                                   // 无人接听
    { FX_CALL_SECONDARY_STOPPED_IN_TALKING, API_REASON_CALLEE_BUSY },                                       // 用户正忙

    { FX_CALL_SECONDARY_STOPPED_CNC_MISHU, API_REASON_CALLEE_CNC_MISHU },                                   // 联�?�秘��?
    { FX_CALL_SECONDARY_STOPPED_NO_SINGAL, API_REASON_CALLEE_DECLINE },                                     // 无法接�??
    { FX_CALL_SECONDARY_STOPPED_EMPTY_NUMBER, API_REASON_CALLEE_EMPTY_NUMBER },                             // 空号
    { FX_CALL_SECONDARY_STOPPED_USER_REJECT, API_REASON_CALLEE_USER_REJECT },                               // 用户拒接
    { FX_CALL_SECONDARY_STOPPED_CHARGE, API_REASON_CALLEE_CHARGE },                                         // 用户欠费
    { FX_CALL_SECONDARY_STOPPED_STOP, API_REASON_CALLEE_STOP },                                             // 用户停机
    { FX_CALL_SECONDARY_STOPPED_CALL_LIMIT, API_REASON_CALLEE_CALL_LIMIT },                                 // 呼叫受限
    { FX_CALL_SECONDARY_STOPPED_NO_SERVICE, API_REASON_CALLEE_NO_SERVICE },                                 // 不在服务��?
    { FX_CALL_SECONDARY_STOPPED_NET_BUSY, API_REASON_CALLEE_NET_BUSY },                                     // 网络��?
    { FX_CALL_SECONDARY_STOPPED_NO_AUDIO_SERVICE, API_REASON_CALLEE_NOT_OPENING_VOICE_SERVICE },            // 未开通语音服��?
    { FX_CALL_SECONDARY_STOPPED_CALL_REMINDER_SERVICE, API_REASON_CALLEE_CALL_REMINDER },                   // 转来电提��?
    { FX_CALL_SECONDARY_STOPPED_LONG_LIMIT, API_REASON_CALLEE_PUBACC_LONG_LIMIT },                          // 总机无国际长途权��?
    { FX_CALL_SECONDARY_STOPPED_NO_LONG_AREA, API_REASON_CALLER_NO_LONG_AREA },                             // 未加长�?�区��?
    { FX_CALL_SECONDARY_STOPPED_GIVE_UP, APP_REASON_SEAT_GIVEUP },                                          // 主动放弃


    { FX_CALL_SECONDARY_STOPPED_PUBACCOUNT_ARREARS, API_REASON_CALLEE_PUBACC_CHARGE },                      // 总机欠费
    { FX_CALL_SECONDARY_STOPPED_PUBACCOUNT_DISABLED, API_REASON_PUB_ACC_STOP },                             // 总机停用
    { FX_CALL_SECONDARY_STOPPED_PUBACCOUNT_NOTALLOW_OUTCALL, API_REASON_PUBACCOUNT_NOT_ALLOWED_CALLOUT },   // 总机禁止外呼
    { FX_CALL_SECONDARY_STOPPED_SYSTEM_ABNORMAL, API_REASON_PUBACCOUNT_NOT_ALLOWED_CALLOUT },               // 系统异常
    { FX_CALL_SECONDARY_STOPPED_CONCURRENT_LIMITED, API_REASON_CONCURRENT_LIMIT },                          // 并发受限
    { FX_CALL_SECONDARY_STOPPED_NO_DEFAULT_FLOW, API_REASON_NO_DEFAULT_FLOW },                              // 获取默认流程失败

    { FX_CALL_SECONDARY_STOPPED_NO_START_NODE, API_REASON_NO_START_NODE},                                   // 根据流程id获取��?始节点失��?
    { FX_CALL_SECONDARY_STOPPED_BAN_FLOW, API_REASON_GROUP_BAN_FLOW},                                       // ��?能组不允许流��?
    { FX_CALL_SECONDARY_STOPPED_NUMBER_ILLEGAL, API_REASON_NUMBER_ILLEGAL},                                 // 非法号码
    { FX_CALL_SECONDARY_STOPPED_NO_USEFUL_SWITCHBORAD, API_REASON_NO_USEFUL_SWITCHBOARD},                   // 无可用号��?


    //========== End =============
};

static inline int iGetTransferReason(int seq)
{
    int i = 0;
    int length = sizeof(pbxReasonTransferToApi) / sizeof(PBX_REASON_TRANSFER_TO_API);
    for(i = 1; i < length; i++)
    {
        if(pbxReasonTransferToApi[i].pbxrRreason == seq)
        {
            return pbxReasonTransferToApi[i].apiReason;
        }
    }
    return 9999;
}


#define API_USERDATA_MIN_LEN 1
#define API_USERDATA_MAX_LEN 63

static inline BOOL IsValidUserData(char *userData)
{
#if 0
    char *p = userData;
    if (NULL == userData || 0 == strlen(userData))
        return TRUE;
    
    if (strlen(userData) < API_USERDATA_MIN_LEN ||
        strlen(userData) > API_USERDATA_MAX_LEN)
        return FALSE;

    while(*p != '\0')
    {
        if(!( (*p >='0' && *p <= '9') || (*p >= 'A' && *p <='Z') || (*p >= 'a' && *p <= 'z') ||
               *p=='@' || *p =='_' || *p =='-' || *p == '.' ))
        {
            return FALSE;
        }
        p++;
    }
#endif
    return TRUE;
}
#define API_TASKNAME_CHARACTER_MIN_NUM 1
#define API_TASKNAME_CHARACTER_MAX_NUM 20
#define BYTE_OF_EACH_CHINESE_CHARACTE_BY_UTF8 3

typedef enum{
    CHARACTER_TYPE_UTF8,
}CHARACTER_TYPE;

static inline int CountTheCharacterNumOfStringByCharacteType(char *string, CHARACTER_TYPE type)
{
    int byte_each_chinese_char = 1;
    int character_num = 0;
    int i = 0;
    
    switch(type)
    {
        case CHARACTER_TYPE_UTF8:
        {
            byte_each_chinese_char = BYTE_OF_EACH_CHINESE_CHARACTE_BY_UTF8;
            break;
        }
        default:
        {
            byte_each_chinese_char = 1;
            break;
        }
    }
    
    for(i=0; string[i]!=0;i++)
    {
        /*
         * 强制装换为无符号长整型，避免与负数进行比��?
         */
        if((unsigned long)string[i] > 127)
            i += 2;
        character_num++;
    }

    return character_num;
}

static inline BOOL IfNameConfirmToCmFormat(char *name, int *num)
{
    char *ptr = name;
    if(NULL == name || 0 == strlen(name))
        return FALSE;

    *num = CountTheCharacterNumOfStringByCharacteType(name, CHARACTER_TYPE_UTF8);
    if (*num < API_TASKNAME_CHARACTER_MIN_NUM ||
        *num > API_TASKNAME_CHARACTER_MAX_NUM)
        return FALSE;
    
    while(*ptr != '\0')
    {
        if(*ptr=='&')
        {
            return FALSE;
        }
        ptr++;
    }

    return TRUE;
}

#include <iconv.h>
static inline int code_convert(char *from_charset, char *to_charset, char *inbuf, size_t inlen, char *outbuf, size_t outlen)
{
    iconv_t cd;
    char **pin = &inbuf;
    char **pout = &outbuf;

    cd = iconv_open(to_charset, from_charset);
    if (cd == 0)  
        return -1;  
    memset(outbuf, 0, outlen);
    if (iconv(cd, pin, &inlen, pout, &outlen) == -1)
        return -1;
    iconv_close(cd);
    *pout = '\0';

    return 0;
}

static inline int utf8_to_gbk(char *inbuf, size_t inlen, char *outbuf, size_t outlen)
{
    return code_convert("utf-8", "gb2312", inbuf, inlen, outbuf, outlen);
}

static inline int gbk_to_utf8(char *inbuf, size_t inlen, char *outbuf, size_t outlen)
{
    return code_convert("gb2312", "utf-8", inbuf, inlen, outbuf, outlen);
}

#include <sys/types.h>
#include <unistd.h>
static time_t api_mq_last_r_time = 0;
static pid_t api_mq_current_pid = 0;
static inline int Get_API_MQ_Index_Quick()
{
    int index;
    time_t current_time = time(NULL);
    if(current_time - api_mq_last_r_time > 5)
    {
        unsigned int seed = 0;
        if(api_mq_current_pid == 0)
            api_mq_current_pid = getpid();
        seed = hash_value(api_mq_current_pid, current_time, 32);
        srand(seed);
        api_mq_last_r_time = current_time;
    }
    index = rand() % 64;
    return index;
}

typedef enum{
    FX_MQ_MESSAGE_TYPE_FOR_API              = 1,
}FX_MQ_MESSAGE_TYPE;

#endif /* for .h */

