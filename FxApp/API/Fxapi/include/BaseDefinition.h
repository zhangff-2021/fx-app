
#ifndef _FX_BASE_DEFINITION_H__
#define _FX_BASE_DEFINITION_H__

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <ctype.h>

/* 具体数据库表参考 DbAccessBaseAccountEncapsulation.h */
#define DB_DATABASE_NAME                               "fx_dev_db"                    /* 数据库名 */

#define DB_TABLE_NAME_FX_SUPER_ENTERPRISE              "fx_super_enterprise"          /* 超级企业表 */
#define DB_TABLE_NAME_FX_SUPER_ENTERPRISE_CONFIG       "fx_super_enterprise_config"   /* 超级企业配置表 */
#define DB_TABLE_NAME_FX_ENTERPRISE                    "fx_enterprise"                /* 企业表 */
#define DB_TABLE_NAME_FX_ENTERPRISE_CONFIG             "fx_enterprise_config"         /* 企业配置表 */

#define DB_TABLE_NAME_FX_GATEWAY                       "fx_gateway"                   /* 网关表 */
#define DB_TABLE_NAME_FX_GATEWAY_CONFIG                "fx_gateway_config"            /* 网关配置表 */
#define DB_TABLE_NAME_FX_GATEWAY_CONCURRENCY           "fx_gateway_concurrency"       /* 网关并发表 */

#define DB_TABLE_NAME_FX_EXTRENAL_NUMBER               "fx_external_number"            /* 外线表 */


#define DB_TABLE_NAME_FX_ACCOUNT                       "fx_account"                    /* 座席表 */
#define DB_TABLE_NAME_FX_ACCOUNT_STATE_RECORD          "fx_account_state_record"       /* 座席状态记录表 */
#define DB_TABLE_NAME_FX_ACCOUNT_REALTIME_STATE        "fx_account_realtime_state"     /* 座席实时状态表 */
#define DB_TABLE_NAME_FX_ACCOUNT_STATE_CONFIG          "fx_account_state_config"       /* 座席状态配置表 */

/* 账号属性：0-普通账号 1-AI机器人 2-内线账号  */
typedef enum
{
    ACCOUNT_ATTRIBUTE_SEAT         = 0,
    ACCOUNT_ATTRIBUTE_ROBOT        = 1,
    ACCOUNT_ATTRIBUTE_INTER        = 2,
}AccountAttribute;

/* 账号模式：0. sip对接模式，1 api对接模式，2 移动手机模式  */
typedef enum
{
    ACCOUNT_MODE_SIP              = 0,
    ACCOUNT_MODE_API              = 1,
    ACCOUNT_MODE_MOBILE           = 2,
}AccountMode;

/* 设备类型：0. 网络，1 sip话机，2 pstn话机  */
typedef enum
{
    ACCOUNT_DEVICETYPE_VOIP       = 0,
    ACCOUNT_DEVICETYPE_SIP        = 1,
    ACCOUNT_DEVICETYPE_PSTN       = 2,
}AccountDeviceType;

#define DB_TABLE_NAME_FX_PSTN_PHONE                    "fx_pstn_phone"                   /* pstn话机表 */

#define DB_TABLE_NAME_FX_SIP_PHONE                     "fx_sip_phone"                    /* sip话机表 */
#define DB_TABLE_NAME_FX_SIP_PHONE_STATE_RECORD        "fx_sip_phone_state_record"       /* 话机状态记录表 */

#define DB_TABLE_NAME_FX_GROUP                         "fx_group"                      /* 组表 */
#define DB_TABLE_NAME_FX_GROUP_ACCOUNT                 "fx_group_acount"
#define DB_TABLE_NAME_FX_GROUP_CONFIG                  "fx_group_config"

#define DB_TABLE_NAME_FX_DAY_WORK_TIME                 "fx_day_work_time"
#define DB_TABLE_NAME_FX_ANTI_HARASS                   "fx_anti_harass"
#define DB_TABLE_NAME_FX_BLACKLIST_OF_INCALL           "fx_blacklist_of_incall"
#define DB_TABLE_NAME_FX_BLACKLIST_OF_OUTCALL          "fx_blacklist_of_outcall"

#define DB_TABLE_NAME_FX_SESSION_RECORD                "fx_session_record"             /* 通话记录表 */
#define DB_TABLE_NAME_FX_SESSION_DETAIL_RECORD         "fx_session_detail_record"      /* 通话记录详情表 */

#define DB_TABLE_NAME_FX_STATISTICS_FOR_ENTERPISE_CALL "statistics_for_enterprise_call"
#define DB_TABLE_NAME_FX_STATISTICS_FOR_GROUP_CALL     "statistics_for_group_call"
#define DB_TABLE_NAME_FX_STATISTICS_FOR_SEAT_CALL      "statistics_for_seat_call"

/* 坐席管理服务   msgKey=acId=ac_[eid]_[number]*/
#define ACMS_MODULE_NAME      "ACMS"
#define ACMS_THREAD_MAX_NUM   256

/* SIP话机管理服务msgKey=pcId=pc_[eid]_[number]*/
#define PCMS_MODULE_NAME      "PCMS"
#define PCMS_THREAD_MAX_NUM   256

/* 通话管理服务 msgKey=sessionId=cc_[eid]_[timestamp]_[callout/callin]_[8位随机串]*/
#define CCMS_MODULE_NAME      "CCMS"
#define CCMS_THREAD_MAX_NUM   256

/* 技能组管理服务 msgKey=gcId=gc_[eid]_[gid]*/
#define GCMS_MODULE_NAME      "GCMS"
#define GCMS_THREAD_MAX_NUM   256

/* 呼入管理服务 （sip对接坐席呼入、网关呼入）*/
#define CIMS_MODULE_NAME      "CIMS"
#define CIMS_THREAD_MAX_NUM   256

/* 网关管理服务 msgKey=gwId=gw_[seid] */
#define GWMS_MODULE_NAME      "GWMS"

/* IVR管理服务 */
#define VCMS_MODULE_NAME      "VCMS"

/* 企业管理服务    msgKey=ecId   =ec_[seid] */
#define ECMS_MODULE_NAME      "ECMS"

/* SIP代理管理服务 */
#define PXMS_MODULE_NAME      "PXMS"
#define RSPX_MODULE_NAME      "RSPX" //已取消

/*接收API代理管理服务*/
#define RAMS_MODULE_NAME      "RAMS"

/*NLP语义识别服务*/
#define NLPSManager           "NLPS"

#define CAP_MODULE_NAME       "CAP" //已取消

#define MAX_BUF_LENGTH_8       8
#define MAX_BUF_LENGTH_16      16
#define MAX_BUF_LENGTH_32      32
#define MAX_BUF_LENGTH         64
#define MAX_BUF_LENGTH_64      64
#define MAX_BUF_LENGTH_128     128
#define MAX_BUF_LENGTH_256     256
#define MAX_URI_BUF_LENGTH     256
#define MAX_BUF_LENGTH_512     512
#define MAX_BUF_LENGTH_1024     1024
#define MAX_BUF_LENGTH_2048    2048
#define MAX_BUF_LENGTH_4096    4096
#define ACC_ATTR_LEN              16  /* out_call_prefix&area_code buffer len */
#define MAX_LEN_COLUMN_VALUE      64

#define MAX_HANDLE_SC_NUM        256

#define IVR_FILE_ID_LENGTH   MAX_BUF_LENGTH_16
#define IVR_FILE_MD5_LENGTH  MAX_BUF_LENGTH_16
#define IVR_FILE_NAME_LENGTH MAX_URI_BUF_LENGTH

#define FX_MALLOC(type) (type *)malloc(sizeof(type))
#define FX_CALLOC(count, type) (type *)calloc(count, sizeof(type))
#define FX_FREE(ptr) if(ptr) { free(ptr);  ptr = NULL; }
#define FX_MEMSET(ptr, c) memset(ptr, c, sizeof(*ptr))

/* CCMS msgKey */
#define FX_JSON_SESSION_ID           "SessionId"
/* ACMS msgKey */
#define FX_JSON_ACC_NUMBER           "AccNumber"
/* GCMS msgKey */
#define FX_JSON_GROUP_ID             "GroupId"
/* VCMS msgKey */
#define FX_JSON_FLOW_ID              "FlowId"
/* GWMS msgKey */
#define FX_JSON_GATEWAY_ID           "GatewayId"
/* ECMS msgKey */
#define FX_JSON_EC_ID                "EcId"

#define FX_JSON_MSG_NAME             "MsgName"
#define FX_JSON_MSG_ADDR             "MsgAddr"
#define FX_JSON_ACTION               "action"
#define FX_JSON_SEID                 "seid"
#define FX_JSON_EID                  "eid"
#define FX_JSON_MSG_ENTERPRISE_NAME  "EnterpriseName"
#define FX_JSON_NUMBER               "number"
#define FX_JSON_WORK_NUMBER          "workNumber"

#define FX_JSON_REQUEST_UUID         "RequestUuid"

#define FX_JSON_MSG_CALL_CONF        "CallConf"

#define FX_JSON_MCCP_ADDR            "MccpAddr"

#define FX_JSON_CHANNEL_NAME         "ChannelName"
#define FX_JSON_CHANNEL_ID           "ChannelId"

#define FX_JSON_NEW_SESSION_ID       "NewSessionId"
#define FX_JSON_NEW_CCMS_ADDR        "NewCCMSAddr"

#define FX_JSON_CALL_STATE           "CallState"
#define FX_JSON_DESTINATION_NUMBER   "DestinationNumber"

#define FX_JSON_INVITE_CONTACT       "InviteContact"
#define FX_JSON_INVITE_FROM_URI      "InviteFromUri"
#define FX_JSON_INVITE_FROM_DISPLAY  "InviteFromDisplay"
#define FX_JSON_INVITE_ROUTE_URI     "InviteRouteUri"

#define FX_JSON_CONTROL_ACT          "ControlAct"
#define FX_JSON_PEER_UUID            "PeerUuid"
#define FX_JSON_MIX_UUID             "MixUuid"

#define FX_JSON_CONTROL_RECORD       "ControlRecord"


#define FX_JSON_DATA             "data"

#define FX_JSON_CALLING          "calling"
#define FX_JSON_INCOMING         "inCall"
#define FX_JSON_MSG_ASR_RECORD   "asrRecord"

#define FX_JSON_PUB_NUMBER       "pub_number"
#define FX_JSON_CALLED           "called"
#define FX_JSON_USER_FIELD       "userField"

#define FX_JSON_FNAME            "fName"

#define FX_JSON_MSG_ACC_INDEX    "AccIndex"
#define FX_JSON_MSG_CONTACT      "Contact"
#define FX_JSON_MSG_EXPIRES      "Expires"
#define FX_JSON_MSG_USER_AGENT   "userAgent"
#define FX_JSON_MSG_REGS_ADDR    "RegsAddr"

#define FX_JSON_CALL_ID          "CallId"

#define FX_JSON_CLIENT_ADDR      "ClientAddr"
#define FX_JSON_REGS_ROUTE_URI   "RegsRouteUri"

#define FX_JSON_RSP_CODE         "RspCode"

#define FX_JSON_IS_ROBOT_CALLOUT "IsRobotCallout"
#define FX_JSON_CALLOUT_NUMBER   "CalloutNumber"

#define FX_JSON_STATE            "state"
#define FX_JSON_SUB_STATE        "subState"
#define FX_JSON_MODE             "mode"
#define FX_JSON_DEVICE_TYPE      "deviceType"
#define FX_JSON_DEVICE_NUMBER    "deviceNumber"

#define FX_JSON_STATE_DATA       "StateData"
#define FX_JSON_DTMF_DATA        "DtmfData"
#define FX_JSON_SPEECH_DATA      "SpeechData"
#define FX_JSON_CODEC_NAME       "CodecName"

#define FX_JSON_FILE_NAME        "FileName"
#define FX_JSON_ALLOW_SAY        "AllowSay"
#define FX_JSON_ALLOW_DIGIT      "AllowDigit"
#define FX_JSON_TIME_DURATION    "TimeDuration"

#define FX_JSON_DIGIT_NUM        "DigitNum"
#define FX_JSON_IS_END_KEY       "IsEndKey"
#define FX_JSON_DIGIT_TEMINATOR  "DigitTerminator"


#define FX_JSON_READ_FILENAME    "ReadFilename"
#define FX_JSON_WRITE_FILENAME   "WriteFilename"

#define FX_JSON_ANSWER_TYPE      "AnswerType"
#define FX_JSON_CALLOUT_GROUP    "CalloutGroup"
#define FX_JSON_CALLIN_GROUP     "CallinGroup"

#define FX_JSON_CODE             "code"

#define FX_JSON_CALL_CONTROL     "CallControl"

#define FX_JSON_INDEX            "Index"
#define FX_JSON_GATEWAYNAME      "GatewayName"
#define FX_JSON_EID_STR          "Eid"
#define FX_JSON_STATE_STR        "State"
#define FX_JSON_EXPIRES_STR      "Expires"

#define FX_JSON_TRANS_UID        "TransUid"
#define FX_JSON_TRANS_GID        "TransGid"
#define FX_JSON_QUEUE_TIME       "QueueTime"
#define FX_JSON_REFUSE_NUM       "RefuseNum"
#define FX_JSON_REFUSE_TIME      "RefuseTime"

#define FX_JSON_REFUSE_CURNUM    "RefuseCurNum"

#define FX_JSON_CUSTOMER_NUMBER  "CustomerNumber"
#define FX_JSON_REFUSE_ACCLIST   "RefuseAccList"
#define FX_JSON_REASON_STR       "ReasonStr"
#define FX_JSON_RESULT_CODE      "ResultCode"

#define FX_JSON_STATUS           "Status"

#define FX_JSON_NAME             "name"
#define FX_JSON_USERNAME             "username"
#define FX_JSON_PASSWORD "password"
#define FX_JSON_FROM_USER "from-user"
#define FX_JSON_FROM_DOMAIN "from-domain"
#define FX_JSON_PROXY "proxy"
#define FX_JSON_REALM "realm"
#define FX_JSON_REGISTER_TRANSPORT "register-transport"
#define FX_JSON_REGISTER "register"
#define FX_JSON_RETRY_SECONDS "retry-seconds"
#define FX_JSON_EXPIRE_SECONDS "expire-seconds"
#define FX_JSON_EXTENSION_IN_CONTACT "extension-in-contact"

#define FX_JSON_DATA_STR             "Data"

#define FX_JSON_STREAM_URL           "streamUrl"
#define FX_JSON_STREAM_ACTION        "streamAction"
#define FX_JSON_METADATA             "metadata"

enum
{
    FX_JSONINT = 1,
    FX_JSONSTR = 2,
    FX_JSONINT64 = 3,
    FX_JSONOBJ = 4,
};

typedef enum
{
    TASK_TYPE_OutMsg,         // mq获取的消息
    TASK_TYPE_ParseMsg,       // 解析完成的事件
    TASK_TYPE_InternalEvent,  // 内部事件    
    TASK_TYPE_TimerEvent,     // 内部定时器事件
}FXTaskType;

typedef struct __fx_msg_data_{
    int                    state;
    char                   msg_name[32];    
    char                   send_name[32];    
    char                   recv_name[32];
}FX_MSG_DATA;

/* 交互消息详细信息
(1) CCMS --> MCCP  MQ：向FS发起呼叫
{ "MsgName": "CallCallin", "MsgAddr": "SI_CCMS_0:SI_CCMS_0_2000000", "CallConf": "
1_20201224_172532_callout_523_ZRv8zt9H", "SessionId": "1_20201224_172532_callout_523_ZRv8zt9H", "ChannelName": "10086@
cc-jskf02-cr-test-sp.emic.com.cn:9500", "ChannelId": "e64492f2-eb92-417f-9d21-ae50434c3664", "InviteContact": "sip:
g243n1065@47.100.96.231:9996", "InviteFromUri": "sip:g243n1065@47.100.96.231:9996", "InviteFromDisplay": "g243n1065", 
"InviteRouteUri": "sip:47.100.96.231:9996" }

(2) CCMS --> MCCP  MQ：向FS发起通话响应接听
{ "MsgName": "CallControl", "MsgAddr": "SI_CCMS_0:SI_CCMS_0_2000000", "CallConf": "
1_20201224_172532_callout_523_ZRv8zt9H", "SessionId": "1_20201224_172532_callout_523_ZRv8zt9H", "ChannelName": "1001@
58.240.254.106:53342", "ChannelId": "d4f63f2e-7a17-4f39-
84ec-ddfd76296d81", "ControlAct": "pre_answer"(answer) }

(4) CCMS --> MCCP  MQ：向FS发起通话媒体操作
{ "MsgName": "MediaControl", "MsgAddr": "SI_CCMS_0:SI_CCMS_0_2000000", "CallConf": "
1_20201224_172532_callout_523_ZRv8zt9H", "SessionId": "1_20201224_172532_callout_523_ZRv8zt9H", "ChannelName": "10086@
cc-jskf02-cr-test-sp.emic.com.cn:9500", "ChannelId": "e64492f2-eb92-417f-9d21-ae50434c3664", "ControlAct": "MixConnect", "MixUuid": "d4f63f2e-7a17-4f39-84ec-ddfd76296d81" }

(5) MCCP --> CCMS  MQ：向通用通道发送呼入请求消息
{"MsgName":"CallState",
"MsgAddr":"S_FSC_0_1_1:S_FSC_0_1_1",
"CallConf":"inbound_546dced5-8384-4dcb-a32d-d7d6f77dc4a7",
"ChannelName":"sofia/external/1_1000@58.240.254.106:51907",
"ChannelId":"546dced5-8384-4dcb-a32d-d7d6f77dc4a7",
"CallState":"ringing",
"DestinationNumber":"1001",
"CallId":"M2FmMDExZjI2ZjdhNzU1YjY0MDc4OTdhOTE5MDdhMDc."}

(13) MCCP --> CCMS  MQ：向通用通道发送媒体协商
{"MsgName":"MediaCodec","MsgAddr":"S_FSC_0_1_2:S_FSC_0_1_2","CallConf":"1_20201222_111746_callout_532_L5NJHR1t","
ChannelName":"sofia/external/1001@58.240.254.106:52430","ChannelId":"a21db7a3-53e2-4a6e-914f-485bdd152326","CodecName":"PCMA"}

(20) ACMS  --> RCMS 
{ "MsgName": "RCMSGmqrsp", "MsgAddr": "SI_ACMS_0:SI_ACMS_0_3000000", "CallConf": "1_1000", "ChannelId": "
NWExNGYyNzdkNmU4ZWJmZmFhOGM1MzdlYWUwMTlkNjM." }

(21) RCMS  --> ACMS MQ：向通用通道发送注册成功消息
{"MsgName":"RegsSuccess","MsgAddr":"S_FSC_0_1_2:S_FSC_0_1_2","AccNumber":"1_1001","CallId":"
MzZlMzZiN2Y2ZDM5MDRmNzRjNTBlMTgxZTYwZjg2MTc.","Contact":"58.240.254.106:53342","Expires":"660","RegsAddr":"sip:47.100.
96.231:9996"}


(30) CCMS --> ACMS  MQ：向专属通道通知ACMS发送呼出设备呼入请求
{ "MsgName": "CalloutCallin",
 "MsgAddr": "SI_CCMS_0:SI_CCMS_0_2000000", 
"Seid": 1, "Eid": 1, 
"AccNumber": "1_1000", 
"MccpAddr": "S_FSC_0_1_1:S_FSC_0_1_1", 
"ChannelId": "546dced5-8384-4dcb-a32d-d7d6f77dc4a7", 
"DestinationNumber": "1001", 
"SessionId": "inbound_546dced5-8384-4dcb-a32d-d7d6f77dc4a7" }

(31) CCMS --> ACMS MQ：外呼请求响应
{ "MsgName": "AccountCalloutRsp", 
"MsgAddr": "SI_CCMS_0:SI_CCMS_0_2000000", 
"Seid": 1, "Eid": 1, 
"AccNumber": "1_1000", "AccIndex": 0, 
"SessionId": "1_20201118_144724_callout_63_3hW2j986", 
"RspCode": 0 }

(35) CCMS --> ACMS  MQ： （专属通道）请求消息呼入
{ "MsgName": "CallinAccount", 
"MsgAddr": "SI_CCMS_0:SI_CCMS_0_2000000", 
"Seid": 1, "Eid": 1, 
"AccNumber": "1_1001", 
"AccIndex": 1, 
"SessionId": "1_20201118_144724_callout_63_3hW2j986", 
"DestinationNumber": "1000" }

(37) MQ：向专属通道推送呼出设备呼入请求消息
{ "MsgName": "CalloutCallinToCCMS", 
"MsgAddr": "SI_ACMS_0:SI_ACMS_0_3000000", 
"AccNumber": "1_1000", "AccIndex": 0, 
"MccpAddr": "S_FSC_0_1_1:S_FSC_0_1_1", 
"ChannelId": "546dced5-8384-4dcb-a32d-d7d6f77dc4a7" }

(38) ACMS --> CCMS  MQ：外呼请求
{ "MsgName": "AccountCallout", 
"MsgAddr": "SI_ACMS_0:SI_ACMS_0_3000000", 
"Seid": 1, "Eid": 1, 
"SessionId": "1_20201118_144724_callout_63_3hW2j986", 
"AccNumber": "1_1000", 
"AccIndex": 0, 
"ClientAddr": "58.240.254.106:51907", 
"RegsRouteUri": "sip:47.100.96.231:9991", 
"CalloutNumber": "1001" }

(40) ACMS --> CCMS MQ： 请求消息呼入响应
{ "MsgName": "CallinAccountRsp", 
"MsgAddr": "SI_ACMS_0:SI_ACMS_0_3000000", 
"Seid": 1, "Eid": 1, 
"SessionId": "1_20201118_144724_callout_63_3hW2j986", 
"AccNumber": "1_1001", 
"AccIndex": 0, 
"RspCode": 0, 
"ClientAddr": "58.240.254.106:51920", 
"RegsRouteUri": "sip:47.100.96.231:9991" }

(41) ACMS --> CCMS MQ：向专属通道发送呼出设备呼入响应消息带上真正SessionID和CCMS专属通道
{ "MsgName": "CalloutCallinRsp", 
"MsgAddr": "SI_ACMS_0:SI_ACMS_0_3000000", 
"RspCode": 0, 
"NewSessionId": "1_20201118_144724_callout_63_3hW2j986", 
"NewCCMSAddr": "SI_CCMS_0:SI_CCMS_0_2000000" }


*/
typedef enum{
    FX_MSG_TYPE_GMQ_RSP                        = 0,  /* 响应通用通道 */

    /* MCCP<->CCMS消息交互 */
	FX_MSG_TYPE_TO_FS_call                     = 1,  
    FX_MSG_TYPE_TO_FS_call_control             = 2,
    FX_MSG_TYPE_TO_FS_play_control             = 3,
    FX_MSG_TYPE_TO_FS_media_control	           = 4,
    FX_MSG_TYPE_FS_SD_call_state               = 5,   //MCCP --> CCMS      //  == SWITCH_EVENT_CHANNEL_CALLSTATE	
	/* 播放提示音结束 Play-Over , 收号超时 Dtmf-Timeout, 听话超时 Speech-Timeout */
	FX_MSG_TYPE_FS_SD_state_data	           = 6, 
	FX_MSG_TYPE_TO_FS_dtmf_control	           = 7,
	FX_MSG_TYPE_FS_SD_dtmf_data	               = 8,
	FX_MSG_TYPE_TO_FS_record_control           = 9,
	FX_MSG_TYPE_TO_FS_asr_control              = 10,
    FX_MSG_TYPE_FS_SD_speech_data              = 11, 
    /*CIMS <-> MCCP 消息交互 */
    FX_MSG_TYPE_TO_FS_callin_rsp               = 12,   // MCCP<--CIMS 
    /* MCCP<->CCMS消息交互 */
    FX_MSG_TYPE_FS_SD_media_codec              = 13,   
    /* MCCP<->ECMS消息交互 */   
	FX_MSG_TYPE_TO_FS_gateway_control          = 14,   //ECMS      --> MCCP/FS
    FX_MSG_TYPE_FS_SD_gateway_state            = 15,   //MCCP/FS   --> ECMS


    /* RCMS(FS) <-> ACMS消息交互 */
    FX_MSG_TYPE_TO_RCMS_GMQ_RSP                = 20,   //ACMS  --> RCMS
	FX_MSG_TYPE_TO_ACMS_REGS_SUCCESS           = 21,   //RCMS  --> ACMS
	FX_MSG_TYPE_TO_ACMS_UNREGS_SUCCESS         = 22,   //RCMS  --> ACMS
	FX_MSG_TYPE_TO_ACMS_INVITE_CALL            = 23,   //RCMS  --> ACMS

    /*RCMS(FS) <-> PCMS消息交互*/
	FX_MSG_TYPE_RCMS_TO_PCMS_REGS_SUCCESS      = 24,   //RCMS  --> PCMS
	FX_MSG_TYPE_RCMS_TO_PCMS_UNREGS_SUCCESS    = 25,   //RCMS  --> PCMS
	
    /*PCMS<-> ACMS消息交互*/
	FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS      = 26,   //PCMS  --> ACMS
	FX_MSG_TYPE_PCMS_TO_ACMS_UNREGS_SUCCESS    = 27,   //PCMS  --> ACMS

    /* ACMS<->CCMS消息交互 */
    FX_MSG_TYPE_TO_ACMS_callout_rsp            = 30,   //CCMS --> ACMS
	FX_MSG_TYPE_TO_ACMS_state_notify           = 31,   //CCMS --> ACMS
    FX_MSG_TYPE_TO_ACMS_called_state_notify    = 32,   //CCMS --> ACMS
    FX_MSG_TYPE_TO_ACMS_call_control_rsp       = 33,   //CCMS --> ACMS
    FX_MSG_TYPE_TO_ACMS_callin_account         = 34,   //CCMS --> ACMS
    FX_MSG_TYPE_TO_ACMS_callin_account_cancel  = 35,   //CCMS --> ACMS 
    FX_MSG_TYPE_TO_CCMS_callout                = 36,   //ACMS --> CCMS
    FX_MSG_TYPE_TO_CCMS_call_control           = 37,   //ACMS --> CCMS
    FX_MSG_TYPE_TO_CCMS_callin_account_rsp     = 38,   //ACMS --> CCMS
    
    /*CIMS <-> ACMS/GWMS 消息交互 */
    FX_MSG_TYPE_TO_ACMS_callout_callin         = 40,   //CIMS --> ACMS, sip对接坐席向发起外呼请求    
    FX_MSG_TYPE_TO_ACMS_callout_callin_cancel  = 41,   //CIMS --> ACMS
    FX_MSG_TYPE_TO_CIMS_callout_callin_rsp     = 42,   //ACMS --> CIMS    

    /* VCMS<->CCMS消息交互 */
    FX_MSG_TYPE_TO_VCMS_enter_ivr              = 50,   //CCMS --> VCMS
    FX_MSG_TYPE_TO_VCMS_out_ivr                = 51,   //CCMS --> VCMS
    FX_MSG_TYPE_TO_VCMS_state_data             = 52,   //CCMS --> VCMS
    FX_MSG_TYPE_TO_VCMS_dtmf_data              = 53,   //CCMS --> VCMS
    FX_MSG_TYPE_TO_VCMS_speech_data            = 54,   //CCMS --> VCMS
    FX_MSG_TYPE_TO_CCMS_start_play             = 55,   //VCMS --> CCMS
    FX_MSG_TYPE_TO_CCMS_stop_play              = 56,   //VCMS --> CCMS
    FX_MSG_TYPE_TO_CCMS_start_digit            = 57,   //VCMS --> CCMS
    FX_MSG_TYPE_TO_CCMS_stop_digit             = 58,   //VCMS --> CCMS
    FX_MSG_TYPE_TO_CCMS_start_say              = 59,   //VCMS --> CCMS
    FX_MSG_TYPE_TO_CCMS_stop_say               = 60,   //VCMS --> CCMS
    FX_MSG_TYPE_TO_CCMS_trans_seat             = 61,   //VCMS --> CCMS
    FX_MSG_TYPE_TO_CCMS_trans_group            = 62,   //VCMS --> CCMS
    FX_MSG_TYPE_TO_CCMS_ivr_over               = 63,   //VCMS --> CCMS
       
    /* GCMS<->CCMS消息交互 */ 
    FX_MSG_TYPE_CCMS_TO_GCMS_trans_group       = 80,   //CCMS   --> GCMS
    FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify      = 81,   //GCMS   --> CCMS
    FX_MSG_TYPE_GCMS_TO_CCMS_trans_result      = 82,   //GCMS   --> CCMS
    FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat        = 83,   //GCMS   --> CCMS
    FX_MSG_TYPE_CCMS_TO_GCMS_trans_over        = 84,   //CCMS   --> GCMS
    /* GCMS<->ACMS消息交互 */ 
    FX_MSG_TYPE_GCMS_TO_ACMS_group_load        = 90,   //GCMS   --> ACMS
    FX_MSG_TYPE_ACMS_TO_GCMS_acc_state         = 91,   //ACMS   --> GCMS
    FX_MSG_TYPE_GCMS_TO_ACMS_lock_query        = 92,   //GCMS   --> ACMS
    FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query      = 93,   //GCMS   --> ACMS
    FX_MSG_TYPE_ACMS_TO_GCMS_lock_result       = 94,   //ACMS   --> GCMS
    FX_MSG_TYPE_GCMS_TO_ACMS_group_unload      = 95,   //GCMS   --> ACMS

    /* GWMS<->ECMS消息交互 */    
    FX_MSG_TYPE_ECMS_TO_GWMS_gateway_load      = 100,   //ECMS   --> GWMS 已取消
    FX_MSG_TYPE_ECMS_TO_GWMS_gateway_unload    = 101,   //ECMS   --> GWMS 已取消    
    FX_MSG_TYPE_ECMS_TO_GWMS_gateway_control   = 102,   //ECMS   --> GWMS 已取消

    /* GWMS<->CCMS消息交互 */  
    FX_MSG_TYPE_CCMS_TO_GWMS_query_gateway     = 110,   //CCMS   --> GWMS   已取消
    FX_MSG_TYPE_GWMS_TO_CCMS_query_gateway_rsp = 112,   //GWMS   --> CCMS   已取消

    /* ECMS<->ALL消息交互 */ 
    FX_MSG_TYPE_ALL_TO_ECMS_query_config       = 120,   //ALL    --> ECMS
    FX_MSG_TYPE_ECMS_TO_ALL_query_config_rsp   = 121,   //ECMS   --> ALL

    /* API(RAMS) -> ACMS消息交互 */
	FX_MSG_TYPE_TO_ACMS_LOGIN                  = 200,   //API  --> ACMS
	FX_MSG_TYPE_TO_ACMS_CALLOUT                = 201,   //API  --> ACMS
	FX_MSG_TYPE_TO_ACMS_ANSWER                 = 202,   //API  --> ACMS
	FX_MSG_TYPE_TO_ACMS_HANGUP                 = 203,   //API  --> ACMS
    FX_MSG_TYPE_TO_ACMS_ROBOT_CALLOUT          = 204,   //API  --> ACMS

    /* API(RAMS) -> ECMS/ACMS消息交互 */
	FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus = 205,   //API  --> ECMS  (企业操作：超级企业启用/停用)
	FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus      = 206,   //API  --> ECMS  (企业操作：企业启用/停用)

	
	FX_MSG_TYPE_API_TO_ECMS_config_control     = 207,   //API  --> ECMS  (配置操作：更新配置)
    FX_MSG_TYPE_API_TO_ECMS_gateway_control    = 208,   //API  --> ECMS  (网关操作：网关增删改)
	FX_MSG_TYPE_API_TO_ECMS_account_control    = 209,   //API  --> ECMS (坐席操作：坐席增删改)
	
    /* API -> APIM /ACMS消息交互 (新定义) */
	FX_MSG_TYPE_API_TO_APIM_createStaff            = 210,   //API  --> APIM (创建客服)
	FX_MSG_TYPE_API_TO_APIM_deleteStaff            = 211,   //API  --> APIM (删除客服)
	FX_MSG_TYPE_API_TO_APIM_createSipPhone         = 212,   //API  --> APIM (创建sip话机)
	FX_MSG_TYPE_API_TO_APIM_deleteSipPhone         = 213,   //API  --> APIM (删除sip话机)
	FX_MSG_TYPE_API_TO_APIM_getRecordUrl           = 214,   //API  --> APIM (获取录音下载地址)
	
	FX_MSG_TYPE_API_TO_ACMS_staffControl           = 215,   //API  --> ACMS (客服控制状态、模式消息)
	FX_MSG_TYPE_API_TO_ACMS_staffCallout           = 216,   //API  --> ACMS (客服外呼请求)， api对接坐席向发起外呼请求 
	FX_MSG_TYPE_API_TO_ACMS_staffAnswer            = 217,   //API  --> ACMS (客服接听响应)	
	FX_MSG_TYPE_API_TO_ACMS_staffRefuse            = 218,   //API  --> ACMS (客服拒绝响应)
	FX_MSG_TYPE_API_TO_ACMS_staffHangup            = 219,   //API  --> ACMS (客服挂断请求)
  
    FX_MSG_TYPE_MAX,
}FX_MSG_TYPE;

static FX_MSG_DATA g_msg_data[] = {
{FX_MSG_TYPE_GMQ_RSP,                        "RspGmq",             "ALL" ,      "ALL"},              /* 0 */
{FX_MSG_TYPE_TO_FS_call,                     "CallCallin",         "CCMS",      "MCCP"},
{FX_MSG_TYPE_TO_FS_call_control,             "CallControl",        "CCMS",      "MCCP"},
{FX_MSG_TYPE_TO_FS_play_control,             "PlayControl",        "CCMS",      "MCCP"},
{FX_MSG_TYPE_TO_FS_media_control,            "MediaControl",       "CCMS",      "MCCP"},
{FX_MSG_TYPE_FS_SD_call_state,               "CallState",          "MCCP",      "CCMS"},             /* 5 */
{FX_MSG_TYPE_FS_SD_state_data,               "StateData",          "MCCP",      "CCMS"},
{FX_MSG_TYPE_TO_FS_dtmf_control,             "DtmfControl",        "CCMS",      "MCCP"},
{FX_MSG_TYPE_FS_SD_dtmf_data,                "DtmfData",           "MCCP",      "CCMS"},
{FX_MSG_TYPE_TO_FS_record_control,           "RecordControl",      "CCMS",      "MCCP"},
{FX_MSG_TYPE_TO_FS_asr_control,              "AsrControl",         "CCMS" ,     "MCCP"},             /* 10 */
{FX_MSG_TYPE_FS_SD_speech_data,              "SpeechData",         "MCCP",      "CCMS"},
{FX_MSG_TYPE_TO_FS_callin_rsp,               "CallinRsp",          "CIMS",      "MCCP"},
{FX_MSG_TYPE_FS_SD_media_codec,              "MediaCodec",         "MCCP",      "CCMS"},
{FX_MSG_TYPE_TO_FS_gateway_control,          "GatewayControl",     "CCMS",      "MCCP"},
{FX_MSG_TYPE_FS_SD_gateway_state,            "GatewayState",       "MCCP",      "CCMS"},             /* 15 */
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{FX_MSG_TYPE_TO_RCMS_GMQ_RSP,                "RCMSGmqrsp",          "ACMS",      "RCMS"},            /* 20 */
{FX_MSG_TYPE_TO_ACMS_REGS_SUCCESS,           "RegsSuccess",         "RCMS",      "ACMS"},
{FX_MSG_TYPE_TO_ACMS_UNREGS_SUCCESS,         "UnregsSuccess",       "RCMS",      "ACMS"},
{FX_MSG_TYPE_TO_ACMS_INVITE_CALL,            "InviteCall",          "RCMS",      "ACMS"},
{0, "", "",  ""},
{0, "", "",  ""},                                                                                    /* 25 */
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{FX_MSG_TYPE_TO_ACMS_callout_rsp,            "AccountCalloutRsp",   "CCMS",      "ACMS"},            /* 30 */
{FX_MSG_TYPE_TO_ACMS_state_notify,           "StateNotify",         "CCMS",      "ACMS"},
{FX_MSG_TYPE_TO_ACMS_called_state_notify,    "CalledStateNotify",   "CCMS",      "ACMS"},
{FX_MSG_TYPE_TO_ACMS_call_control_rsp,       "CallControlRsp",      "CCMS",      "ACMS"},
{FX_MSG_TYPE_TO_ACMS_callin_account,         "CallinAccount",       "CCMS",      "ACMS"},            
{FX_MSG_TYPE_TO_ACMS_callin_account_cancel,  "CallinAccountCancel", "CCMS",      "ACMS"},            /* 35 */
{FX_MSG_TYPE_TO_CCMS_callout,                "AccountCallout",      "ACMS",      "CCMS"},         
{FX_MSG_TYPE_TO_CCMS_call_control,           "CallControl",         "ACMS",      "CCMS"},
{FX_MSG_TYPE_TO_CCMS_callin_account_rsp,     "CallinAccountRsp",    "ACMS",      "CCMS"},
{0, "", "",  ""},
{FX_MSG_TYPE_TO_ACMS_callout_callin,         "CalloutCallin",       "CIMS",      "ACMS"},            /* 40 */
{FX_MSG_TYPE_TO_ACMS_callout_callin_cancel,  "CalloutCallinCancel", "CIMS",      "ACMS"}, 
{FX_MSG_TYPE_TO_CIMS_callout_callin_rsp,     "CalloutCallinRsp",    "ACMS",      "CIMS"},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 45 */  
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{FX_MSG_TYPE_TO_VCMS_enter_ivr,              "EnterIvr",            "CCMS",      "VCMS"},            /* 50 */
{FX_MSG_TYPE_TO_VCMS_out_ivr,                "OutIvr",              "CCMS",      "VCMS"},
{FX_MSG_TYPE_TO_VCMS_state_data,             "StateData",           "CCMS",      "VCMS"},
{FX_MSG_TYPE_TO_VCMS_dtmf_data,              "DtmfData",            "CCMS",      "VCMS"},
{FX_MSG_TYPE_TO_VCMS_speech_data,            "SpeechData",          "CCMS",      "VCMS"},
{FX_MSG_TYPE_TO_CCMS_start_play,             "StartPlay",           "VCMS",      "CCMS"},            /* 55 */
{FX_MSG_TYPE_TO_CCMS_stop_play,              "StopPlay",            "VCMS",      "CCMS"},
{FX_MSG_TYPE_TO_CCMS_start_digit,            "StartDigit",          "VCMS",      "CCMS"},
{FX_MSG_TYPE_TO_CCMS_stop_digit,             "StopDigit",           "VCMS",      "CCMS"},
{FX_MSG_TYPE_TO_CCMS_start_say,              "StartSay",            "VCMS",      "CCMS"},
{FX_MSG_TYPE_TO_CCMS_stop_say,               "StopSay",             "VCMS",      "CCMS"},            /* 60 */
{FX_MSG_TYPE_TO_CCMS_trans_seat,             "TransSeat",           "VCMS",      "CCMS"},
{FX_MSG_TYPE_TO_CCMS_trans_group,            "TransGroup",          "VCMS",      "CCMS"},
{FX_MSG_TYPE_TO_CCMS_ivr_over,               "IvrOver",             "VCMS",      "CCMS"},
{0, "", "",  ""},
{0, "", "",  ""},/* 65 */  
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 70 */
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 75 */  
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{FX_MSG_TYPE_CCMS_TO_GCMS_trans_group,        "TransGroup",          "CCMS",      "GCMS"},            /* 80 */
{FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify,       "QueueNotify",         "GCMS",      "CCMS"},
{FX_MSG_TYPE_GCMS_TO_CCMS_trans_result,       "TransResult",         "GCMS",      "CCMS"},
{FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat,         "TransSeat",           "GCMS",      "CCMS"},
{FX_MSG_TYPE_CCMS_TO_GCMS_trans_over,         "TransOver",           "CCMS",      "GCMS"},
{0, "", "",  ""},/* 85 */
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{FX_MSG_TYPE_GCMS_TO_ACMS_group_load,        "GroupLoad",            "GCMS",      "ACMS"},            /* 90 */
{FX_MSG_TYPE_ACMS_TO_GCMS_acc_state,         "AccState",             "ACMS",      "GCMS"},
{FX_MSG_TYPE_GCMS_TO_ACMS_lock_query,        "LockQuery",            "GCMS",      "ACMS"},
{FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query,      "UnlockQuery",          "GCMS",      "ACMS"},
{FX_MSG_TYPE_ACMS_TO_GCMS_lock_result,       "LockResult",           "ACMS",      "GCMS"},
{FX_MSG_TYPE_GCMS_TO_ACMS_group_unload,      "GroupUnload",          "GCMS",      "ACMS"},            /* 95 */
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{FX_MSG_TYPE_ECMS_TO_GWMS_gateway_load,      "GatewayLoad",          "ECMS",      "GWMS"},            /* 100 */
{FX_MSG_TYPE_ECMS_TO_GWMS_gateway_unload,    "GatewayUnload",        "ECMS",      "GWMS"},
{FX_MSG_TYPE_ECMS_TO_GWMS_gateway_control,   "GatewayControl",       "ECMS",      "GWMS"},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 105 */  
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{FX_MSG_TYPE_CCMS_TO_GWMS_query_gateway,     "QueryGateway",        "CCMS",      "GWMS"},            /* 110 */
{FX_MSG_TYPE_GWMS_TO_CCMS_query_gateway_rsp, "QueryGatewayRsp",     "GWMS",      "CCMS"},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 115 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{FX_MSG_TYPE_ALL_TO_ECMS_query_config,        "QueryConfig",        "ALL",      "ECMS"},            /* 120 */
{FX_MSG_TYPE_ECMS_TO_ALL_query_config_rsp,    "QueryConfigRsp",     "ECMS",      "ALL"},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 125 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 130 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 135 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 140 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 145 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 150 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 155 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 160 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 165 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 170 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 175 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 180 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 185 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 190 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},/* 195 */ 
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{0, "", "",  ""},
{FX_MSG_TYPE_TO_ACMS_LOGIN,                       "LoginSeat",                 "API",       "ACMS"}, /* 200 */ 
{FX_MSG_TYPE_TO_ACMS_CALLOUT,                     "Callout",                   "API",       "ACMS"}, 
{FX_MSG_TYPE_TO_ACMS_ANSWER,                      "Answer",                    "API",       "ACMS"},
{FX_MSG_TYPE_TO_ACMS_HANGUP,                      "Hangup",                    "API",       "ACMS"},
{FX_MSG_TYPE_TO_ACMS_ROBOT_CALLOUT,               "RobotCallout",              "API",       "ACMS"},

{FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus, "UpdSuperEnterpriseStatus", "API",       "ECMS"},
{FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus,      "UpdEnterpriseStatus",      "API",       "ECMS"},

{FX_MSG_TYPE_API_TO_ECMS_config_control,           "ApiConfigControl",         "API",       "ECMS"},
{FX_MSG_TYPE_API_TO_ECMS_gateway_control,          "ApiGatewayControl",        "API",       "ECMS"},
{FX_MSG_TYPE_API_TO_ECMS_account_control,          "ApiAccountControl",        "API",       "ECMS"},

{FX_MSG_TYPE_API_TO_APIM_createStaff,              "createStaff",              "API",       "APIM"}, /* 210 */ 
{FX_MSG_TYPE_API_TO_APIM_deleteStaff,              "deleteStaff",              "API",       "APIM"},
{FX_MSG_TYPE_API_TO_APIM_createSipPhone,           "createSipPhone",           "API",       "APIM"},
{FX_MSG_TYPE_API_TO_APIM_deleteSipPhone,           "deleteSipPhone",           "API",       "APIM"},
{FX_MSG_TYPE_API_TO_APIM_getRecordUrl,             "getRecordUrl",             "API",       "APIM"},
{FX_MSG_TYPE_API_TO_ACMS_staffControl,             "staffControl",             "API",       "ACMS"}, /* 215 */ 
{FX_MSG_TYPE_API_TO_ACMS_staffCallout,             "staffCallout",             "API",       "ACMS"},
{FX_MSG_TYPE_API_TO_ACMS_staffAnswer,              "staffAnswer",              "API",       "ACMS"},
{FX_MSG_TYPE_API_TO_ACMS_staffRefuse,              "staffRefuse",              "API",       "ACMS"},
{FX_MSG_TYPE_API_TO_ACMS_staffHangup,              "staffHangup",              "API",       "ACMS"},

};


typedef enum
{
    ACMS_EVENT_ACCOUNT_REGS                       = 1,  // 账号注册
    ACMS_EVENT_ACCOUNT_UNREGS                     = 2,  // 账号解注册
    ACMS_EVENT_SIPPHONE_REGS                      = 3,  // sip话机注册
    ACMS_EVENT_SIPPHONE_UNREGS                    = 4,  // sip话机解注册
    ACMS_EVENT_API_staffControl                   = 5,  // 账号控制事件
    ACMS_EVENT_API_staffCallout                   = 6,  // 账号外呼  
    ACMS_EVENT_API_staffAnswer                    = 7,  // 账号接听
    ACMS_EVENT_API_staffRefuse                    = 8,  // 账号拒绝
    ACMS_EVENT_API_staffHangup                    = 9,  // 账号挂断

   
    ACMS_EVENT_HASH_TIMEOUT                       = 1000000,
    ACMS_EVENT_ACCOUNT_REGS_EXPIRES_TIMEOUT       = 1000001,    
    ACMS_EVENT_SIPPHONE_REGS_EXPIRES_TIMEOUT      = 1000002,
    ACMS_EVENT_ACCOUNT_STATE_TIMEOUT              = 1000003,

    ACMS_EVENT_STATE_NOTIFY                       = 100004,
    ACMS_EVENT_CALLED_STATE_NOTIFY                = 100005,    
    ACMS_EVENT_CALLIN_ACCOUNT                     = 100006,
    ACMS_EVENT_CALLIN_ACCOUNT_CANCEL              = 100007,

    ACMS_EVENT_SEAT_ANSWER                        = 100010,
    ACMS_EVENT_SEAT_HANGUP                        = 100011,
    ACMS_EVENT_SEAT_CALLOUT_CALLIN                = 100012,    
    ACMS_EVENT_SEAT_CALLOUT_CALLIN_CANCEL         = 100013,
    ACMS_EVENT_SEAT_CALLOUT_RSP                   = 100014,
    ACMS_EVENT_SEAT_CALLCONTROL_RSP               = 100015,

    ACMS_EVENT_INT_IN_CALL                        = 1000,

    ACMS_EVENT_GROUP_LOAD                         = 20,    
    ACMS_EVENT_LOCK_QUERY                         = 21,
    ACMS_EVENT_UNLOCK_QUERY                       = 22,
    ACMS_EVENT_GROUP_UNLOAD                       = 23,

    PCMS_EVENT_REGS                               = 1,
    PCMS_EVENT_UNREGS                             = 2,
    PCMS_EVENT_HASH_TIMEOUT                       = 1000000,
    PCMS_EVENT_REGS_EXPIRES_TIMEOUT               = 1000001,    


    CCMS_EVENT_CL_CI                               = 1,    /* 外线呼入 */
    CCMS_EVENT_SM_CO                               = 2,    /* 账号消息请求呼出 (MsgCall)*/
    CCMS_EVENT_SD_CO                               = 3,    /* 账号设备呼入     (SipCall)*/
    CCMS_EVENT_CL_CO                               = 4,    /* 客户呼出 (批量外呼、语音通知) */
    CCMS_EVENT_AI_CO                               = 5,    /* 机器人消息请求呼出 (MsgCall)*/

    CCMS_EVENT_SM_RP                               = 10,    /* 账号消息请求响应 */
    CCMS_EVENT_SM_RX                               = 11,    /* 账号消息请求振铃 */
    CCMS_EVENT_SM_RF                               = 12,    /* 账号消息请求流转/拒绝 */
    CCMS_EVENT_SM_CT                               = 13,    /* 账号消息请求超时 */
    CCMS_EVENT_SM_AW                               = 14,    /* 账号消息请求接听 */
    CCMS_EVENT_SM_HU                               = 15,    /* 账号消息请求挂断 */

    CCMS_EVENT_SD_CT                               = 19,   /* 账号呼出设备呼入超时 */
    CCMS_EVENT_SD_CF                               = 20,   /* 呼叫账号设备失败 */
    CCMS_EVENT_SD_RX                               = 21,   /* 账号设备振铃 */
    CCMS_EVENT_SD_HU                               = 22,   /* 账号设备挂断 */
    CCMS_EVENT_SD_AW                               = 23,   /* 账号设备接通 */
    CCMS_EVENT_SD_CM                               = 24,   /* 账号设备超时未接 */
    CCMS_EVENT_SD_MC                               = 25,   /* 账号媒体连接 */

    CCMS_EVENT_CL_CF                               = 30,   /* 呼叫外线设备失败*/
    CCMS_EVENT_CL_RX                               = 31,   /* 外线振铃 */
    CCMS_EVENT_CL_HU                               = 32,   /* 外线挂断 */
    CCMS_EVENT_CL_AW                               = 33,   /* 外线接通 */
    CCMS_EVENT_CL_CM                               = 34,   /* 外线超时未接 */
    CCMS_EVENT_CL_MC                               = 35,   /* 外线媒体连接 */

    CCMS_EVENT_CL_IP                               = 60,   /* 呼叫外线进入预处理 */
    CCMS_EVENT_SL_IP                               = 61,   /* 账号呼出进入预处理 */
    CCMS_EVENT_CI_IP                               = 62,   /* 外线呼入进入预处理 */
    CCMS_EVENT_AI_IP                               = 63,   /* 机器人呼出进入预处理 */

    CCMS_EVENT_CI_IA                               = 64,   /* 外线呼入预处理成功进入接听阶段 */
    CCMS_EVENT_SL_IA                               = 65,   /* 账号呼叫预处理成功进入接听阶段 */
    CCMS_EVENT_SL_IB                               = 66,   /* 账号呼出预处理成功进入回拨阶段 */
    
    CCMS_EVENT_CL_IL                               = 67,   /* 呼叫外线预处理成功进入呼叫外线阶段 */
    CCMS_EVENT_SL_IL                               = 68,   /* 账号呼出进入呼叫外线阶段 */
    CCMS_EVENT_SL_IN                               = 69,   /* 账号呼出进入呼叫账号阶段 */  
    CCMS_EVENT_CI_IN                               = 70,   /* 外线呼入进入菜单前处理 */

    CCMS_EVENT_CL_IM                               = 71,   /* 呼叫外线进入菜单处理 */
    CCMS_EVENT_CI_IM                               = 72,   /* 外线呼入进入菜单处理 */

    CCMS_EVENT_SL_IC                               = 73,   /* 账号呼出进入通话中阶段 */  
    CCMS_EVENT_CL_IW                               = 74,   /* 机器人呼叫进入话术处理 */

    CCMS_EVENT_FS_IS                               = 90,   /* MCCP、FS通知播放提示音结束, 收号超时、听话超时 */
    CCMS_EVENT_FS_SY                               = 91,   /* MCCP、FS通知说话信息 */
    CCMS_EVENT_FS_SD                               = 92,   /* MCCP、FS通知收号信息 */
    
    CCMS_EVENT_VC_PY                               = 100,  /* VCMS通知播放提示音 */
    CCMS_EVENT_VC_SY                               = 101,  /* VCMS通知进行听话 */
    CCMS_EVENT_VC_SD                               = 102,  /* VCMS通知进行收号 */    
    CCMS_EVENT_VC_TS                               = 103,  /* VCMS通知转账号 */
    CCMS_EVENT_VC_TG                               = 104,  /* VCMS通知转组 */
    CCMS_EVENT_VC_OV                               = 199,  /* VCMS通知IVR流程结束 */

    CCMS_EVENT_GC_QN                               = 200,  /* GCMS通知排队 */
    CCMS_EVENT_GC_TR                               = 201,  /* GCMS通知转接结果 */
    CCMS_EVENT_GC_TS                               = 202,  /* GCMS通知转接坐席 */


    CCMS_EVENT_CC_RS                               = 9999, /* 释放内存 */

    CCMS_EVENT_HASH_TIMEOUT                        = 1000000,
    CCMS_EVENT_UA_STATE_TIMEOUT                    = 1000001,
    CCMS_EVENT_UA_STATE_CALLED                     = 1000002,
    CCMS_EVENT_UA_STATE_DISCONNECT                 = 1000003,

    
    CCMS_EVENT_UA_GW_CONCURRENCY_TIMEOUT           = 1000004,
    
    CCMS_EVENT_common_DtmfNotify                   = 1069999,
    CCMS_EVENT_common_PlayOverNotify               = 1079999,
    CCMS_EVENT_common_MediaState                   = 1089999,


    VCMS_EVENT_ENTER_IVR      = 1,
    VCMS_EVENT_OUT_IVR        = 2,
    VCMS_EVENT_STATE_DATA     = 3,
    VCMS_EVENT_DTMF_DATA      = 4,
    VCMS_EVENT_SPEECH_DATA    = 5,
    VCMS_EVENT_IVR_ENTER_NODE = 6,  
    VCMS_EVENT_HASH_TIMEOUT   = 1000000,


    ECMS_EVENT_SUPER_ENTERPRISE_START = 1,
    ECMS_EVENT_SUPER_ENTERPRISE_STOP  = 2,
    ECMS_EVENT_ENTERPRISE_START       = 3,
    ECMS_EVENT_ENTERPRISE_STOP        = 4,
    ECMS_EVENT_GATEWAY_STATE          = 5,
    ECMS_EVENT_HASH_TIMEOUT           = 1000000,
    ECMS_EVENT_ADD_GATEWAY_WAIT_RESPONSE_TIMEOUT,
    ECMS_EVENT_GATEWAY_KA_TIMEOUT,
    ECMS_EVENT_TRY_ADD_GATEWAY_TIMEOUT,

    CIMS_EVENT_MCCP_CALLSTATE         = 1,
    CIMS_EVENT_CALLOUT_CALLIN_RSP     = 2,
    CIMS_EVENT_HASH_TIMEOUT           = 1000000,


    GWMS_EVENT_INIT_GATEWAY         = 1,         /* ECMS向GWMS请求网关初始化 */
    GWMS_EVENT_RELEASE_GATEWAY      = 2,         /* ECMS向GWMS请求网关释放 */

    GWMS_EVENT_QUERY_GATEWAY        = 3,         /* CCMS向GWMS请求GATEWAY */
    GWMS_EVENT_GATEWAY_STATE        = 4,         /* MCCP向GWMS网关状态 */

    
    GWMS_EVENT_ADD_GATEWAY_WAIT_RESPONSE_TIMEOUT = 1000,
    GWMS_EVENT_GATEWAY_KA_TIMEOUT                = 1001,
    GWMS_EVENT_TRY_ADD_GATEWAY_TIMEOUT           = 1002,
    GWMS_EVENT_HASH_TIMEOUT                      = 1000000,

    GCMS_EVENT_TRANS_GROUP       = 1,
    GCMS_EVENT_TRANS_OVER        = 2,
    GCMS_EVENT_ACC_STATE         = 3,
    GCMS_EVENT_LOCK_RESULT       = 4,
   
    GCMS_EVENT_INT_START         = 5,
    GCMS_EVENT_INT_WORK          = 6,

    GCMS_EVENT_TIMER_TYPE_TRY_START_WORK_AGAIN   = 1000,     //尝试1s定时器
    GCMS_EVENT_TIMER_TYPE_QUEUE_TIMEOUT          = 1001,     //排队超时定时器
    GCMS_EVENT_TIMER_TYPE_LOCK_TIMEOUT           = 1002,     //锁定超时定时器
    GCMS_EVENT_TIMER_TYPE_TRANS_TIMEOUT          = 1003,     //转接超时定时器
    GCMS_EVENT_TIMER_TYPE_SEAT_STATE_INIT        = 1004,     //初始化状态超时定时器   
    GCMS_EVENT_TIMER_TYPE_SEAT_STATE_LOCK        = 1005,     //锁定状态超时定时器
    GCMS_EVENT_HASH_TIMEOUT                      = 1000000,

    
    CAP_EVENT_CL_CI                               = 1,   /* 外线呼入 */
    CAP_EVENT_SM_CO                               = 2,   /* 账号消息请求呼出 (MsgCall)*/
    CAP_EVENT_SD_CO                               = 3,   /* 账号设备呼入     (SipCall)*/
    CAP_EVENT_CL_CO                               = 4,   /* 客户呼出 (批量外呼、语音通知) */
      
    CAP_EVENT_SM_RX                               = 5,   /* 账号消息请求振铃 */
    CAP_EVENT_SM_HC                               = 6,   /* 账号消息请求挂断 */
    CAP_EVENT_SM_CF                               = 7,   /* 账号消息请求流转 */
    CAP_EVENT_SM_CT                               = 8,   /* 账号消息请求超时 */
    CAP_EVENT_SM_AW                               = 9,   /* 账号消息请求接听 */
    
    CAP_EVENT_SD_RX                               = 10,   /* 账号设备振铃 */
    CAP_EVENT_SD_HU                               = 11,   /* 账号设备挂断 */
    CAP_EVENT_SD_AW                               = 12,   /* 账号设备接通 */
    CAP_EVENT_SD_CM                               = 13,   /* 账号设备超时未接 */

    CAP_EVENT_CL_RX                               = 14,   /* 外线振铃 */
    CAP_EVENT_CL_HU                               = 15,   /* 外线挂断 */
    CAP_EVENT_CL_AW                               = 16,   /* 外线接通 */
    CAP_EVENT_CL_CM                               = 17,   /* 外线超时未接 */

    CAP_EVENT_CL_IP                               = 18,   /* 呼叫外线进入预处理 */
    CAP_EVENT_SL_IP                               = 19,   /* 账号呼出进入预处理 */
    CAP_EVENT_CI_IP                               = 20,   /* 外线呼入进入预处理 */

    CAP_EVENT_CI_IA                               = 21,   /* 外线呼入预处理成功进入接听阶段 */
    CAP_EVENT_SL_IA                               = 22,   /* 账号呼叫预处理成功进入接听阶段 */
    CAP_EVENT_SL_IB                               = 23,   /* 账号呼出预处理成功进入回拨阶段 */
    
    CAP_EVENT_CL_IL                               = 24,   /* 呼叫外线预处理成功进入呼叫外线阶段 */
    CAP_EVENT_SL_IL                               = 25,   /* 账号呼出进入呼叫外线阶段 */
    CAP_EVENT_SL_IN                               = 26,   /* 账号呼出进入呼叫账号阶段 */  
    CAP_EVENT_CI_IN                               = 27,   /* 外线呼入进入菜单前处理 */

    CAP_EVENT_CL_IM                               = 28,   /* 呼叫外线进入菜单处理 */
    CAP_EVENT_CI_IM                               = 29,   /* 外线呼入进入菜单处理 */



    CAP_EVENT_SL_IS                               = 40,   /* 账号呼叫预处理成功进入 AI阶段 */


    CAP_EVENT_IN_ED                               = 999,  /* 进入结束阶段 */
    
    CAP_EVENT_common_DtmfNotify                            = 1069999,
    CAP_EVENT_common_PlayOverNotify                        = 1079999,
    CAP_EVENT_common_MediaState                            = 1089999,
    
    CAP_EVENT_SYS_TimeOut                                  = 9999999,                                /* 超时 */ 
}FX_EVENT;

typedef enum
{
    MSG_TYPE_Null,       // 返回专属通道

    MSG_TYPE_Calling,    // 呼出              CP   <-- CAP
    MSG_TYPE_Incoming,   // 呼入 外线、客户端 CP   --> CAP
    MSG_TYPE_Ring,       // 呼出              CP   --> CAP
    MSG_TYPE_Connecting, // 暂无
    MSG_TYPE_confirm,    // 接通              CP  --> CAP
    MSG_TYPE_Disconnect, // 呼叫结束          CP  --> CAP
    MSG_TYPE_Answer,     // 接听              CP  <-- CAP
    MSG_TYPE_Bye,        // 挂机              CP  <-- CAP

    MSG_TYPE_MediaState,     //        --> CAP
    MSG_TYPE_MediaConnect,   //        --< CAP
    MSG_TYPE_MediaDisconnect,//        --< CAP

    MSG_TYPE_DtmfNotify,     // 按键通知  --> CAP
    MSG_TYPE_CollectDtmf,    //           --< CAP
    MSG_TYPE_StopCollectDtmf,//           --< CAP

    MSG_TYPE_PlayOverNotify, // 播放结束通知  --> CAP
    MSG_TYPE_Play,           //               --< CAP
    MSG_TYPE_StopPlay,       //               --< CAP


    MSG_TYPE_AsrRecord,        //  录音及ASR    --< CAP

    MSG_TYPE_RecordOverNotify, // 录音结束通知
    MSG_TYPE_StartRecord,      //           --< CAP
    MSG_TYPE_StopRecord,       //           --< CAP
    
    MSG_TYPE_StartAsr,         //             --< CAP
    MSG_TYPE_StopAsr,          //             --< CAP


    
    MSG_TYPE_Max,
}FXMsgType;

/*
API对接模式 呼出： 0 -> 2/3/12 -> 4 -> 8 -> 9 -> 10 -> 11 -> 12 -> 13 ->14/1/2/3
API对接模式 呼入： 1/2 -> 3 -> 4 -> 5 -> 6 -> 8 -> 9 -> 10 -> 13 ->14/1/2/3
SIP对接模式 呼出： 0 -> 3 -> 4 -> 7 -> 11 -> 9 -> 12 -> 10 -> 13 -> 3
SIP对接模式 呼入： 0 -> 3 -> 4 -> 8 -> 9 -> 10 -> 13 -> 3 
*/
typedef enum{
    ACC_STATE_Offline           = 0,     // 离线/下线
    ACC_STATE_Online            = 1,     // 上线
    ACC_STATE_Onbusy            = 2,     // 忙碌
    ACC_STATE_Free              = 3,     // 空闲
    ACC_STATE_CallLock          = 4,     // 通话锁定
    ACC_STATE_ApiCallBackCallin = 5,     // api回调呼入 （企业未配置ApiCallBackCallinURL,不需要5和6）
    ACC_STATE_ApiRespAnswer     = 6,     // api响应接通 （企业未配置ApiCallBackCallinURL,不需要5和6）
    ACC_STATE_SelfCallin        = 7,     // 设备呼入
    ACC_STATE_SelfCallout       = 8,     // 呼叫设备
    ACC_STATE_SelfRing          = 9,     // 设备振铃
    ACC_STATE_SelfAnswer        = 10,    // 设备接通
    ACC_STATE_CalledRing        = 11,    // 被叫振铃
    ACC_STATE_CalledAnswer      = 12,    // 被叫接通
    ACC_STATE_InCall            = 13,    // 通话中
    ACC_STATE_InEval            = 14,    // 话后评价
}FXAccountState;

/*
*
*初始化到通话中阶段：
*                   CIPH(呼入预处理)    --->   CIAH(呼入接听处理)  ---> PNMU(菜单前处理)      --->|               IMCI(菜单呼叫账号)      ---> PINC(通话前即播放中)                 ---> INCH(通话中)
*INIT(初始化)    --->   |                                                                 INMU(在菜单中)  --->     |
*                   COPH(呼出预处理)          --->           COCL(呼叫客户)                  --->|          IMCA(菜单呼叫AI机器人)  ---> ISWH(话术处理 AI与客户进行通话阶段)  ---> ICTH(请求转接阶段)  ---> INCH(通话中)                      
*                        |--->     COAH(呼出接听处理)      --->|                             ISWH(话术处理 AI与客户进行通话阶段)  ---> ICTH(请求转接阶段)  ---> INCH(通话中)
*                        |--->     COCB(呼出回拨)          --->|
*                                                        COIN(呼叫账号)  --->  INCH(通话中)
*
*通话中到结束阶段：
*                  ICTH(请求转接阶段)      ---> INCH(通话中) 
*INCH(通话中)      --->   |
*                  SEVL(满意度评价处理) ---> CEND(通话结束)
*
*/
typedef enum
{
    CCMS_CALL_STAGE_INIT,                               /* 通话初始化（init），通话初始化阶段 */
        
    CCMS_CALL_STAGE_COPH,                               /* 呼出预处理阶段 */
    CCMS_CALL_STAGE_COCB,                               /* 呼出回拨阶段 */
    CCMS_CALL_STAGE_COCL,                               /* 呼叫客户阶段 */
    CCMS_CALL_STAGE_COIN = 4,                               /* 呼叫账号阶段 */

    CCMS_CALL_STAGE_CIPH = 5,                               /* 呼入预处理阶段 */
    CCMS_CALL_STAGE_CIAH,                               /* 呼入接听处理阶段 */
    CCMS_CALL_STAGE_PNMU,                               /* 菜单前处理阶段 */
    CCMS_CALL_STAGE_INMU,                               /* 在菜单中阶段 */
    CCMS_CALL_STAGE_IMCI,                               /* 菜单呼叫账号阶段 */
    CCMS_CALL_STAGE_PINC = 10,                               /* 通话前即播放中阶段 */    
    CCMS_CALL_STAGE_IMCA,                               /* 菜单呼叫AI阶段 */

    CCMS_CALL_STAGE_ISWH,                               /* 话术处理阶段 */
    CCMS_CALL_STAGE_INCH,                               /* 通话中阶段 */
    
    CCMS_CALL_STAGE_ICTH,                               /* 转接请求处理阶段 */    
    CCMS_CALL_STAGE_SEVL = 15,                               /* 满意度评价处理阶段 */

    CCMS_CALL_STAGE_CEND,                               /* 结束（call over），即通话正准备结束 */
} CCMSCallStage;

typedef enum
{
    CCMS_SESSION_SCENCE_CALLIN              = 1,                //  呼入
    CCMS_SESSION_SCENCE_CALLOUT             = 2,                //  呼出
    CCMS_SESSION_SCENCE_CALLINTER           = 3,                //  呼叫内线
    CCMS_SESSION_SCENCE_PREDICTIVE_CALLOUT  = 4,                //  预测式外呼
    CCMS_SESSION_SCENCE_PREVIEW_CALLOUT     = 5,                //  预览式外呼
    CCMS_SESSION_SCENCE_MEETING             = 6,                //  会议
    
    CCMS_SESSION_SCENCE_TRANSFER_GROUP      = 10,               //  转接技能组
    CCMS_SESSION_SCENCE_TRANSFER_ACCOUNT    = 11,               //  转接账号
    CCMS_SESSION_SCENCE_TRANSFER_OUTLINE    = 12,               //  转接外线
    CCMS_SESSION_SCENCE_MONITOR_LISTEN      = 13,               //  组长监听
    CCMS_SESSION_SCENCE_MONITOR_INSERT      = 14,               //  组长强插
    CCMS_SESSION_SCENCE_MONITOR_BREAK       = 15,               //  组长强拆
    CCMS_SESSION_SCENCE_MONITOR_REPLACE     = 16,               //  组长拦截
    CCMS_SESSION_SCENCE_MAX,
} CCMSSessionScene;

typedef enum
{
    CCMS_ASR_RECORD_ACT_CLOSE          = 0,
    CCMS_ASR_RECORD_ACT_RECORD         = 1,
    CCMS_ASR_RECORD_ACT_ASR            = 2,  
    CCMS_ASR_RECORD_ACT_ASR_RECORD     = 3, 
} CCMSAsrRecordAct;



typedef enum
{
    CCMS_CHANNEL_UA_STATE_INIT              = 0,

    CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY     = 1,  // 呼出请求
    CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY_RSP = 2,  // 呼出请求响应, 等待sip incoming

    CCMS_CHANNEL_UA_STATE_CALLIN_QUERY      = 3,  // 消息请求
    CCMS_CHANNEL_UA_STATE_CALLIN_QRING      = 4,  // 请求振铃      （暂时不用）
    CCMS_CHANNEL_UA_STATE_CALLIN_REFUSE     = 5,  // 请求拒绝      （暂时不用）
    CCMS_CHANNEL_UA_STATE_CALLIN_ANSWER     = 6,  // 请求接听
    
    CCMS_CHANNEL_UA_STATE_CALLING           = 7,  // SIP INVITE
    CCMS_CHANNEL_UA_STATE_INCOMING          = 8,  // SIP INCOMING  
    CCMS_CHANNEL_UA_STATE_RING              = 9,  // SIP RING
    CCMS_CHANNEL_UA_STATE_CONFIRM           = 10, // SIP CONFRIM
    
    CCMS_CHANNEL_UA_STATE_CALLED            = 11, /* 结束通话 */
    CCMS_CHANNEL_UA_STATE_DISCONNECT        = 12, /* 通话挂断 */            
} CCMSChannelUaState;

typedef enum
{
    CCMS_CHANNEL_UA_TYPE_CallinCustomer      = 1,  
    CCMS_CHANNEL_UA_TYPE_CalloutCustomer     = 2,
    CCMS_CHANNEL_UA_TYPE_Account_Caller      = 3,
    CCMS_CHANNEL_UA_TYPE_Account_Callee      = 4,
    CCMS_CHANNEL_UA_TYPE_Account_Transfer    = 5,
    CCMS_CHANNEL_UA_TYPE_Account_Monitor     = 6,  
    CCMS_CHANNEL_UA_TYPE_Account_Robot       = 7,
} CCMSChannelUaType;

typedef struct fx_msg_body_calling_pubacc_s
{    
    int  charge_flag;         //是否计费
    int  display_flag;        //是否改号
    char area_code[16];       //总机区号
    char display_number[32];  //配合display_flag使用,displayname
    char callout_callee[32];  //被叫裸号(无前缀)
    char callee_areacode[16]; //被叫区号
    int  callee_format;       //号码格式 0-不限制， 1-手机号，2-固话，3-物联网卡， 4- 400 800 号码，5-特殊号码110，119
    int  callee_attribution;  //号码归属地  0-不限制， 1-本地，2-本省，3-异省
    char pub_number[32];      // 所使用总机号码
    int  delayCallTime;       // 延时呼叫
} fx_msg_body_calling_pubacc_t;

typedef struct fx_msg_body_calling_regs_s
{    
    char callinCaller[64];                // 被叫来显
    char callinCallee[64];                //被叫,To字段
    char callinDisplayname[64];
    char contact[256];                    // regs binding
    char callin_regsinfo[64];             // callin regs info 
} fx_msg_body_calling_regs_t;

typedef struct fx_msg_body_calling_s
{    
    int callingType; // 0 regs  1 pubacc
    
    union
    {
        fx_msg_body_calling_regs_t   regsData;
        fx_msg_body_calling_pubacc_t pubaccData;
    }data;

    int noRspTime;
} fx_msg_body_calling_t;

typedef struct fx_msg_body_incoming_s
{    
    int  isPubNumber;
    char pubNumber[ACC_ATTR_LEN];          // 外线呼入号码
    char called[MAX_LEN_COLUMN_VALUE];     // 客户端呼叫被叫、conf       
} fx_msg_body_incoming_t;

typedef struct fx_msg_body_hangup_s
{    
    int     error_code;
} fx_msg_body_hangup_t;

typedef struct fx_msg_body_media_s
{    
    int     media_state;

} fx_msg_body_media_t;

typedef struct fx_msg_body_AsrRecord_s
{   
    int   act;           // 0 结束  1 单轨开始录音  2 Asr  3 录音及 Asr
    char  fName[128];    // Session-Channel.wav
} fx_msg_body_AsrRecord_t;

typedef struct fx_msg_body_answer_s
{    
    int     action;  // 1
} fx_msg_body_answer_t;

typedef struct FX_MSG_TYPE_TO_FS_call_s
{  
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char inviteContact[256];
    char inviteFromUri[256];    
    char inviteFromDisplay[64];
    char inviteRouteUri[256];  
} FX_MSG_TYPE_TO_FS_call_t;

typedef struct FX_MSG_TYPE_FS_SD_call_state_s
{  
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char callId[256];
    char callState[64];
    char destinationNumber[64];
} FX_MSG_TYPE_FS_SD_call_state_t;

typedef struct FX_MSG_TYPE_TO_FS_call_control_s
{    
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char controlAct[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_FS_call_control_t;

typedef struct FX_MSG_TYPE_TO_FS_media_control_s
{
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char          controlAct[MAX_LEN_COLUMN_VALUE]; 
    char          mixUuid[MAX_BUF_LENGTH_1024]; 
} FX_MSG_TYPE_TO_FS_media_control_t;

typedef struct FX_MSG_TYPE_TO_FS_play_control_s
{
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char controlAct[MAX_LEN_COLUMN_VALUE]; 
    char fileName[MAX_URI_BUF_LENGTH]; 
} FX_MSG_TYPE_TO_FS_play_control_t;

typedef struct FX_MSG_TYPE_TO_FS_dtmf_control_s
{
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char controlAct[MAX_LEN_COLUMN_VALUE];     
    char time_duration[MAX_LEN_COLUMN_VALUE]; 
    char digit_num[MAX_LEN_COLUMN_VALUE]; 
    char digit_termitator[MAX_LEN_COLUMN_VALUE]; 
} FX_MSG_TYPE_TO_FS_dtmf_control_t;

typedef struct FX_MSG_TYPE_TO_FS_asr_control_s
{
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char controlAct[MAX_LEN_COLUMN_VALUE]; 
    char fileName[MAX_URI_BUF_LENGTH]; 
    char time_duration[MAX_LEN_COLUMN_VALUE]; 

    char streamUrl[MAX_URI_BUF_LENGTH];
    char streamAction[MAX_LEN_COLUMN_VALUE];
    char metadata[MAX_URI_BUF_LENGTH];    /* 2026-09-03 new: bot metadata JSON (sessionId/channelNumber) */
} FX_MSG_TYPE_TO_FS_asr_control_t;

typedef struct FX_MSG_TYPE_TO_FS_record_control_s
{
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char controlAct[MAX_LEN_COLUMN_VALUE]; 
    char readFilename[MAX_URI_BUF_LENGTH];     
    char writeFilename[MAX_URI_BUF_LENGTH]; 
} FX_MSG_TYPE_TO_FS_record_control_t;

typedef struct FX_MSG_TYPE_TO_FS_callin_rsp_s
{    
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char session_id[MAX_LEN_COLUMN_VALUE]; 
} FX_MSG_TYPE_TO_FS_callin_rsp_t;

typedef struct FX_MSG_TYPE_TO_FS_gateway_control_s
{    
    int nodeCnt;
    
    char action[MAX_BUF_LENGTH_16];            // AddGateway / DelGateway / KaGateway
    char eid[MAX_BUF_LENGTH_16];
    char name[MAX_LEN_COLUMN_VALUE];
    char username[MAX_LEN_COLUMN_VALUE];
    char password[MAX_LEN_COLUMN_VALUE];
    char realm[MAX_LEN_COLUMN_VALUE];
    char from_user[MAX_LEN_COLUMN_VALUE];
    char from_domain[MAX_LEN_COLUMN_VALUE];
    char proxy[MAX_LEN_COLUMN_VALUE];
    char register1[MAX_BUF_LENGTH_16];
    char register_transport[MAX_BUF_LENGTH_16];
    char expire_seconds[MAX_BUF_LENGTH_16];
    char retry_seconds[MAX_BUF_LENGTH_16];
    char extension_in_contact[MAX_BUF_LENGTH_16];
} FX_MSG_TYPE_TO_FS_gateway_control_t;

typedef struct FX_MSG_TYPE_FS_SD_gateway_state_s
{    
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char          eid[MAX_LEN_COLUMN_VALUE]; 
    char          name[MAX_LEN_COLUMN_VALUE]; 
    char          state[MAX_LEN_COLUMN_VALUE]; 
    char          expires[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_FS_SD_gateway_state_t;

typedef struct FX_MSG_TYPE_FS_SD_state_data_s
{
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char stateData[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_FS_SD_state_data_t;

typedef struct FX_MSG_TYPE_FS_SD_speech_data_s
{
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char speechData[MAX_BUF_LENGTH_512];
} FX_MSG_TYPE_FS_SD_speech_data_t;

typedef struct FX_MSG_TYPE_FS_SD_dtmf_data_s
{
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char dtmfData[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_FS_SD_dtmf_data_t;

typedef struct FX_MSG_TYPE_FS_SD_media_codec_s
{
    char          msgChannelName[MAX_LEN_COLUMN_VALUE];
    char          msgChannelId[MAX_LEN_COLUMN_VALUE];

    char codecName[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_FS_SD_media_codec_t;

typedef struct FX_MSG_TYPE_RCMS_TO_PCMS_REGS_SUCCESS_s
{    
    char callid[MAX_URI_BUF_LENGTH];
    char contact[MAX_URI_BUF_LENGTH];    
    char regsAddr[MAX_URI_BUF_LENGTH];
	char userAgent[MAX_URI_BUF_LENGTH];	
    int  expires;
} FX_MSG_TYPE_RCMS_TO_PCMS_REGS_SUCCESS_t;

typedef struct FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS_s
{    
    char callid[MAX_URI_BUF_LENGTH];
    char contact[MAX_URI_BUF_LENGTH];    
    char regsAddr[MAX_URI_BUF_LENGTH];
	char userAgent[MAX_URI_BUF_LENGTH];	
    int  expires;
} FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS_t;

typedef struct FX_MSG_TYPE_TO_RCMS_GMQ_RSP_s
{  
    char msgChannelId[MAX_LEN_COLUMN_VALUE]; 
} FX_MSG_TYPE_TO_RCMS_GMQ_RSP_t;

typedef struct FX_MSG_TYPE_TO_ACMS_regs_s
{    
    char callid[MAX_URI_BUF_LENGTH];
    char contact[MAX_URI_BUF_LENGTH];    
    char regsAddr[MAX_URI_BUF_LENGTH];
	char userAgent[MAX_URI_BUF_LENGTH];	
    int  expires;
} FX_MSG_TYPE_TO_ACMS_regs_t;

typedef struct FX_MSG_TYPE_TO_ACMS_invite_call_s
{    
    char callid[MAX_URI_BUF_LENGTH];    
    char destinationNumber[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_ACMS_invite_call_t;

typedef struct FX_MSG_TYPE_TO_ACMS_callout_callin_s
{  
    char session_id[MAX_BUF_LENGTH_64];    
    char called[MAX_BUF_LENGTH_32];    
} FX_MSG_TYPE_TO_ACMS_callout_callin_t;

typedef struct FX_MSG_TYPE_TO_ACMS_callout_callin_cancel_s
{    
    char session_id[MAX_BUF_LENGTH_64];   
    char called[MAX_BUF_LENGTH_32];
} FX_MSG_TYPE_TO_ACMS_callout_callin_cancel_t;

typedef struct FX_MSG_TYPE_TO_CCMS_callout_callin_s
{   
    int  acc_index;
    char acc_number[MAX_LEN_COLUMN_VALUE];

    char mccp_addr[MAX_URI_BUF_LENGTH];
    char channel_id[MAX_URI_BUF_LENGTH];	
} FX_MSG_TYPE_TO_CCMS_callout_callin_t;

typedef struct FX_MSG_TYPE_TO_CCMS_callout_s
{    
    int  acc_index;
    char acc_number[MAX_LEN_COLUMN_VALUE];
    
    int  answer_type;
    char client_addr[MAX_URI_BUF_LENGTH];    
    char regs_route_uri[MAX_URI_BUF_LENGTH];
    char device_number[MAX_BUF_LENGTH_64];
    char mobile[MAX_BUF_LENGTH_64];    

    int  isRobotCallout;
    char calloutNumber[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_CCMS_callout_t;

typedef struct FX_MSG_TYPE_TO_ACMS_callout_rsp_s
{    
    int  acc_index;    
    char session_id[MAX_LEN_COLUMN_VALUE];
    
    int  rsp_code;
} FX_MSG_TYPE_TO_ACMS_callout_rsp_t;

typedef struct FX_MSG_TYPE_TO_ACMS_state_notify_s
{    
    int  acc_index;    
    char session_id[MAX_LEN_COLUMN_VALUE];

    char callState[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_ACMS_state_notify_t;

typedef struct FX_MSG_TYPE_TO_ACMS_called_state_notify_s
{    
    int  acc_index;    
    char session_id[MAX_LEN_COLUMN_VALUE];

    char callState[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_ACMS_called_state_notify_t;

typedef struct FX_MSG_TYPE_TO_CCMS_call_control_s
{    
    int  acc_index;
    char acc_number[MAX_LEN_COLUMN_VALUE];
    char call_control[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_CCMS_call_control_t;

typedef struct FX_MSG_TYPE_TO_ACMS_callcontrol_rsp_s
{    
    int  acc_index;    
    char session_id[MAX_LEN_COLUMN_VALUE];

    int  rsp_code;
    int  fail_reason;
} FX_MSG_TYPE_TO_ACMS_callcontrol_rsp_t;

typedef struct FX_MSG_TYPE_TO_ACMS_callin_account_s
{    
    int  acc_index;    
    char session_id[MAX_LEN_COLUMN_VALUE];

    int  callin_type;
    char customer_number[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_ACMS_callin_account_t;

typedef struct FX_MSG_TYPE_TO_CCMS_callin_account_rsp_s
{    
    int  acc_index;
    char acc_number[MAX_LEN_COLUMN_VALUE];
    
    int  answer_type;
    char client_addr[MAX_URI_BUF_LENGTH];    
    char regs_route_uri[MAX_URI_BUF_LENGTH];
    char device_number[MAX_BUF_LENGTH_64];
    char mobile[MAX_BUF_LENGTH_64];  
    
    int  rsp_code;
    int  fail_reason;
} FX_MSG_TYPE_TO_CCMS_callin_account_rsp_t;

typedef struct FX_MSG_TYPE_TO_CIMS_callout_callin_rsp_s
{    
    int  rsp_code;

    char new_session_id[MAX_LEN_COLUMN_VALUE];
    char new_ccms_addr[MAX_URI_BUF_LENGTH];
} FX_MSG_TYPE_TO_CIMS_callout_callin_rsp_t;

typedef struct FX_MSG_TYPE_TO_ACMS_callin_account_cancel_s
{    
    int  acc_index;
    char session_id[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_ACMS_callin_account_cancel_t;

typedef struct FX_MSG_TYPE_TO_VCMS_enter_ivr_s
{    
    char session_id[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_VCMS_enter_ivr_t;

typedef struct FX_MSG_TYPE_TO_VCMS_out_ivr_s
{    
    char session_id[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_VCMS_out_ivr_t;

typedef struct FX_MSG_TYPE_TO_VCMS_state_data_s
{    
    char session_id[MAX_LEN_COLUMN_VALUE];
    char state_data[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_VCMS_state_data_t;

typedef struct FX_MSG_TYPE_TO_VCMS_dtmf_data_s
{    
    char session_id[MAX_LEN_COLUMN_VALUE];
    char dtmf_data[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_TO_VCMS_dtmf_data_t;

typedef struct FX_MSG_TYPE_TO_VCMS_speech_data_s
{    
    char session_id[MAX_LEN_COLUMN_VALUE];    
    char speech_data[MAX_BUF_LENGTH_512];
} FX_MSG_TYPE_TO_VCMS_speech_data_t;

typedef struct FX_MSG_TYPE_TO_CCMS_start_play_s
{    
    char file_name[MAX_URI_BUF_LENGTH];
    int  is_allow_digit;
    int  is_allow_say;
} FX_MSG_TYPE_TO_CCMS_start_play_t;

typedef struct FX_MSG_TYPE_TO_CCMS_stop_play_s
{
} FX_MSG_TYPE_TO_CCMS_stop_play_t;

typedef struct FX_MSG_TYPE_TO_CCMS_start_digit_s
{    
    int  time_duration;
    int  digit_num;
    int  is_end_key;
} FX_MSG_TYPE_TO_CCMS_start_digit_t;

typedef struct FX_MSG_TYPE_TO_CCMS_stop_digit_s
{
} FX_MSG_TYPE_TO_CCMS_stop_digit_t;

typedef struct FX_MSG_TYPE_TO_CCMS_start_say_s
{    
    int  time_duration;
} FX_MSG_TYPE_TO_CCMS_start_say_t;

typedef struct FX_MSG_TYPE_TO_CCMS_stop_say_s
{    
} FX_MSG_TYPE_TO_CCMS_stop_say_t;

typedef struct FX_MSG_TYPE_TO_CCMS_trans_group_s
{    
    unsigned long gid;
    int           queueTime;
    int           refuseNum;
    int           refuseTime;
} FX_MSG_TYPE_TO_CCMS_trans_group_t;

typedef struct FX_MSG_TYPE_TO_CCMS_trans_seat_s
{    
    unsigned long uid;
    int           queueTime;
} FX_MSG_TYPE_TO_CCMS_trans_seat_t;

typedef struct FX_MSG_TYPE_TO_CCMS_ivr_over_s
{
} FX_MSG_TYPE_TO_CCMS_ivr_over_t;

typedef struct FX_MSG_TYPE_CCMS_TO_GWMS_query_gateway_s
{
    int  index;                            // uaIndex
    char number[MAX_BUF_LENGTH_32];        // channelNumber

    char sessionId[MAX_LEN_COLUMN_VALUE];  // sessionId  
} FX_MSG_TYPE_CCMS_TO_GWMS_query_gateway_t;

typedef struct FX_MSG_TYPE_GWMS_TO_CCMS_query_gateway_rsp_s
{
    int  index;                            // uaIndex
    char number[MAX_BUF_LENGTH_32];        // channelNumber

    char domain[MAX_URI_BUF_LENGTH];       // cc-jskf02-cr-test-sp.emic.com.cn:9500
    char name[MAX_LEN_COLUMN_VALUE];       // gateway name g243n1065
    char proxy[MAX_LEN_COLUMN_VALUE];      // proxy addr 47.100.96.231:9996 
} FX_MSG_TYPE_GWMS_TO_CCMS_query_gateway_rsp_t;

typedef struct FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_s
{
    char sessionId[MAX_LEN_COLUMN_VALUE];       // sessionId  
    char customerNumber[MAX_LEN_COLUMN_VALUE];  // customerNumber  
    int  queueTime;      // 排队时长 
    int  refuseNum;      // 流转次数    
    int  refuseTime;     // 流程超时时间
    int  refuseCurNum;   // 流转实际次数 
    char refuseAccList[MAX_BUF_LENGTH_256];
} FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_t;

typedef struct FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify_s
{
} FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify_t;

typedef struct FX_MSG_TYPE_GCMS_TO_CCMS_trans_result_s
{
    char resultData[MAX_LEN_COLUMN_VALUE];  // QueueTimout 排队超时
} FX_MSG_TYPE_GCMS_TO_CCMS_trans_result_t;

typedef struct FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat_s
{
    char number[MAX_LEN_COLUMN_VALUE];       // 分机号  
    int  refuseNum;                          // 流转次数    
    int  refuseTime;                         // 流程超时时间
} FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat_t;

typedef struct FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_s
{
    char sessionId[MAX_LEN_COLUMN_VALUE];       // sessionId  
    char customerNumber[MAX_LEN_COLUMN_VALUE];  // customerNumber  
    char reasonStr[MAX_LEN_COLUMN_VALUE];       // 转接结束原因 "TransSeatAnswer"// CustomerHangup、refuseOutNum
} FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t;

typedef struct FX_MSG_TYPE_GCMS_TO_ACMS_group_load_s
{
    char groupId[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_GCMS_TO_ACMS_group_load_t;

typedef struct FX_MSG_TYPE_ACMS_TO_GCMS_acc_state_s
{
    char number[MAX_LEN_COLUMN_VALUE];       // 分机号  
    int  state;                              // 状态    
    char sessionId[MAX_LEN_COLUMN_VALUE];    // sessionId  
} FX_MSG_TYPE_ACMS_TO_GCMS_acc_state_t;

typedef struct FX_MSG_TYPE_GCMS_TO_ACMS_lock_query_s
{
    char groupId[MAX_LEN_COLUMN_VALUE];
    char sessionId[MAX_LEN_COLUMN_VALUE];       // sessionId  
} FX_MSG_TYPE_GCMS_TO_ACMS_lock_query_t;

typedef struct FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query_s
{
    char groupId[MAX_LEN_COLUMN_VALUE];
    char sessionId[MAX_LEN_COLUMN_VALUE];       // sessionId  
} FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query_t;

typedef struct FX_MSG_TYPE_ACMS_TO_GCMS_lock_result_s
{
    char groupId[MAX_LEN_COLUMN_VALUE];
    char GCMSMqAddr[MAX_BUF_LENGTH_128];
    
    char number[MAX_LEN_COLUMN_VALUE];       // 分机号  
    int  resultCode;                         // 锁定结果
} FX_MSG_TYPE_ACMS_TO_GCMS_lock_result_t;

typedef struct FX_MSG_TYPE_GCMS_TO_ACMS_group_unload_s
{
    char groupId[MAX_LEN_COLUMN_VALUE];
} FX_MSG_TYPE_GCMS_TO_ACMS_group_unload_t;

typedef struct FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus_s
{    
    char request_uuid[MAX_BUF_LENGTH_64];

    int status;
} FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus_t;

typedef struct FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus_s
{    
    char request_uuid[MAX_BUF_LENGTH_64];

    int status;
} FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus_t;

typedef struct FX_MSG_TYPE_TO_ACMS_login_seat_s
{    
    char request_uuid[MAX_BUF_LENGTH_64];

    int  state;
    int  answer_type;
    
    char mobile[MAX_BUF_LENGTH_32]; 

    int  is_device_number;
    char device_number[MAX_BUF_LENGTH_32]; 

    int  is_callout_group;
    char callout_group[MAX_LEN_COLUMN_VALUE];

    int  is_callin_group;
    char callin_group[MAX_BUF_LENGTH_512];
} FX_MSG_TYPE_TO_ACMS_login_seat_t;

typedef struct FX_MSG_TYPE_TO_ACMS_seat_callout_s
{    
    char request_uuid[MAX_BUF_LENGTH_64];

    char callinter_number[MAX_BUF_LENGTH_32]; //内部号码分机号
    char callout_number[MAX_BUF_LENGTH_32]; 
    unsigned long cid;
    char callout_group[MAX_BUF_LENGTH_64]; 
} FX_MSG_TYPE_TO_ACMS_seat_callout_t;

typedef struct FX_MSG_TYPE_TO_ACMS_seat_answer_s
{ 
    char request_uuid[MAX_BUF_LENGTH_64];

    char session_id[MAX_BUF_LENGTH_64];
} FX_MSG_TYPE_TO_ACMS_seat_answer_t;

typedef struct FX_MSG_TYPE_TO_ACMS_seat_hangup_s
{
    char request_uuid[MAX_BUF_LENGTH_64];
    
    char session_id[MAX_BUF_LENGTH_64];
} FX_MSG_TYPE_TO_ACMS_seat_hangup_t;

typedef struct FX_MSG_TYPE_TO_ACMS_robot_callout_s
{    
    char request_uuid[MAX_BUF_LENGTH_64];
    char callout_number[MAX_BUF_LENGTH_32]; 
} FX_MSG_TYPE_TO_ACMS_robot_callout_t;

typedef struct FX_MSG_TYPE_API_TO_ACMS_staffControl_s
{    
    char request_uuid[MAX_BUF_LENGTH_64];

    char workNumber[MAX_BUF_LENGTH_32];
    int  state;
    int  subState;
    int  mode;
    int  deviceType;
    char device_number[MAX_BUF_LENGTH_32];
} FX_MSG_TYPE_API_TO_ACMS_staffControl_t;

typedef struct FX_MSG_TYPE_API_TO_ACMS_staffCallout_s
{    
    char request_uuid[MAX_BUF_LENGTH_64];

    char workNumber[MAX_BUF_LENGTH_32];    
    char called[MAX_BUF_LENGTH_32];    
    char userField[MAX_BUF_LENGTH_32];
} FX_MSG_TYPE_API_TO_ACMS_staffCallout_t;

typedef struct FX_MSG_TYPE_API_TO_ACMS_staffAnswer_s
{    
    char request_uuid[MAX_BUF_LENGTH_64];

    char workNumber[MAX_BUF_LENGTH_32];    
} FX_MSG_TYPE_API_TO_ACMS_staffAnswer_t;

typedef struct FX_MSG_TYPE_API_TO_ACMS_staffRefuse_s
{    
    char request_uuid[MAX_BUF_LENGTH_64];

    char workNumber[MAX_BUF_LENGTH_32];    
} FX_MSG_TYPE_API_TO_ACMS_staffRefuse_t;

typedef struct FX_MSG_TYPE_API_TO_ACMS_staffHangup_s
{    
    char request_uuid[MAX_BUF_LENGTH_64];

    char workNumber[MAX_BUF_LENGTH_32];    
} FX_MSG_TYPE_API_TO_ACMS_staffHangup_t;

typedef struct fx_msg_body_s
{
    union
    {
        FX_MSG_TYPE_TO_FS_call_t           callData;        
        FX_MSG_TYPE_FS_SD_call_state_t     fsCallStateData;
        FX_MSG_TYPE_TO_FS_call_control_t   callControlData;
        FX_MSG_TYPE_TO_FS_media_control_t  mediaControlData;
        FX_MSG_TYPE_TO_FS_asr_control_t    asrControlData;
        FX_MSG_TYPE_TO_FS_play_control_t   playControlData;
        FX_MSG_TYPE_TO_FS_record_control_t recordControlData;
        FX_MSG_TYPE_TO_FS_dtmf_control_t   dtmfControlData;
        FX_MSG_TYPE_FS_SD_state_data_t     fsStateData;
        FX_MSG_TYPE_FS_SD_dtmf_data_t      fsDtmfData;
        FX_MSG_TYPE_FS_SD_speech_data_t    fsSpeechData;
        FX_MSG_TYPE_TO_FS_callin_rsp_t     fsCallinRspData;
        FX_MSG_TYPE_FS_SD_media_codec_t    fsMediaCodecData;

        
        /* MCCP<->GWMS消息交互 */   
        FX_MSG_TYPE_TO_FS_gateway_control_t gatewayControlData;          //GWMS      --> MCCP/FS
        FX_MSG_TYPE_FS_SD_gateway_state_t   fsGatewayStateData;          //MCCP/FS   --> GWMS

        FX_MSG_TYPE_TO_RCMS_GMQ_RSP_t      gmqRspData;
        FX_MSG_TYPE_TO_ACMS_regs_t         regsData;        

        FX_MSG_TYPE_RCMS_TO_PCMS_REGS_SUCCESS_t RCMSToPCMSRegsData;
        FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS_t PCMSToACMSRegsData;


		FX_MSG_TYPE_TO_ACMS_invite_call_t  inviteCallData;

        FX_MSG_TYPE_TO_ACMS_callout_rsp_t            calloutRspData;          //CCMS --> ACMS
        FX_MSG_TYPE_TO_ACMS_state_notify_t           stateNotifyData;         //CCMS --> ACMS
        FX_MSG_TYPE_TO_ACMS_called_state_notify_t    calledStateNotifyData;   //CCMS --> ACMS
        FX_MSG_TYPE_TO_ACMS_callcontrol_rsp_t        callControlRspData;      //CCMS --> ACMS
        FX_MSG_TYPE_TO_ACMS_callin_account_t         callinAccountData;       //CCMS --> ACMS
        FX_MSG_TYPE_TO_ACMS_callin_account_cancel_t  callinAccountCancelData; //CCMS --> ACMS   
        FX_MSG_TYPE_TO_CCMS_callout_t                calloutData;             //ACMS --> CCMS
        FX_MSG_TYPE_TO_CCMS_call_control_t           ccmsCallControlData;     //ACMS --> CCMS
        FX_MSG_TYPE_TO_CCMS_callin_account_rsp_t     callinAccountRspData;    //ACMS --> CCMS
         
        FX_MSG_TYPE_TO_ACMS_callout_callin_t         calloutCallinData;       //CIMS --> ACMS  
        FX_MSG_TYPE_TO_ACMS_callout_callin_cancel_t  calloutCallinCancelData; //CIMS --> ACMS
        FX_MSG_TYPE_TO_CIMS_callout_callin_rsp_t     calloutCallinRspData;    //ACMS --> CIMS

        FX_MSG_TYPE_TO_VCMS_enter_ivr_t              enterIvrData;    //CCMS --> VCMS
        FX_MSG_TYPE_TO_VCMS_out_ivr_t                outIvrData;      //CCMS --> VCMS
        FX_MSG_TYPE_TO_VCMS_state_data_t             stateData;       //CCMS --> VCMS
        FX_MSG_TYPE_TO_VCMS_dtmf_data_t              dtmfData;        //CCMS --> VCMS
        FX_MSG_TYPE_TO_VCMS_speech_data_t            speechData;      //CCMS --> VCMS
        FX_MSG_TYPE_TO_CCMS_start_play_t             startPlayData;   //VCMS --> CCMS
        FX_MSG_TYPE_TO_CCMS_stop_play_t              stopPlayData;    //VCMS --> CCMS
        FX_MSG_TYPE_TO_CCMS_start_digit_t            startDigitData;  //VCMS --> CCMS
        FX_MSG_TYPE_TO_CCMS_stop_digit_t             stopDigitData;   //VCMS --> CCMS
        FX_MSG_TYPE_TO_CCMS_start_say_t              startSayData;    //VCMS --> CCMS
        FX_MSG_TYPE_TO_CCMS_stop_say_t               stopSayData;     //VCMS --> CCMS
        FX_MSG_TYPE_TO_CCMS_trans_group_t            transGroupData;  //VCMS --> CCMS
        FX_MSG_TYPE_TO_CCMS_trans_seat_t             transSeatData;   //VCMS --> CCMS
        FX_MSG_TYPE_TO_CCMS_ivr_over_t               ivrOverData;     //VCMS --> CCMS

        /* CCMS<->GWMS消息交互 */  
        FX_MSG_TYPE_CCMS_TO_GWMS_query_gateway_t     queryGatewayData;      //CCMS   --> GWMS
        FX_MSG_TYPE_GWMS_TO_CCMS_query_gateway_rsp_t queryGatewayRspData;   //GWMS   --> CCMS


        /* GCMS<->CCMS消息交互 */ 
        FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_t       tsGroupData;       //CCMS   --> GCMS
        FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify_t      queueNotifyData;   //GCMS   --> CCMS
        FX_MSG_TYPE_GCMS_TO_CCMS_trans_result_t      tsResultData;      //GCMS   --> CCMS
        FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat_t        tsSeatData;        //GCMS   --> CCMS
        FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t        tsOverData;        //CCMS   --> GCMS
        
        /* GCMS<->ACMS消息交互 */ 
        FX_MSG_TYPE_GCMS_TO_ACMS_group_load_t        groupLoadData;     //GCMS   --> ACMS
        FX_MSG_TYPE_ACMS_TO_GCMS_acc_state_t         accStateData;      //ACMS   --> GCMS
        FX_MSG_TYPE_GCMS_TO_ACMS_lock_query_t        lockQueryData;     //GCMS   --> ACMS
        FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query_t      unlockQueryData;   //GCMS   --> ACMS
        FX_MSG_TYPE_ACMS_TO_GCMS_lock_result_t       lockResultData;    //ACMS   --> GCMS
        FX_MSG_TYPE_GCMS_TO_ACMS_group_unload_t      groupUnloadData;   //GCMS   --> ACMS

        /* API --> ECMS */
        FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus_t updSuperEnterpriseStatusData;
        FX_MSG_TYPE_API_TO_ECMS_UpdEnterpriseStatus_t      updEnterpriseStatusData;

        /* API --> ACMS */
        FX_MSG_TYPE_TO_ACMS_login_seat_t   loginSeatData;     // API --> ACMS
        FX_MSG_TYPE_TO_ACMS_seat_callout_t seatCalloutData;   // API --> ACMS
        FX_MSG_TYPE_TO_ACMS_seat_answer_t  seatAnswerData;    // API --> ACMS
        FX_MSG_TYPE_TO_ACMS_seat_hangup_t  seatHangupData;    // API --> ACMS
        FX_MSG_TYPE_TO_ACMS_robot_callout_t robotCalloutData; // API --> ACMS


        FX_MSG_TYPE_API_TO_ACMS_staffControl_t       staffControlData;
        FX_MSG_TYPE_API_TO_ACMS_staffCallout_t       staffCalloutData;
        FX_MSG_TYPE_API_TO_ACMS_staffAnswer_t        staffAnswerData;        
        FX_MSG_TYPE_API_TO_ACMS_staffRefuse_t        staffRefuseData;
        FX_MSG_TYPE_API_TO_ACMS_staffHangup_t        staffHangupData;


        /* 不使用 */        
        fx_msg_body_calling_t        callingData;
        fx_msg_body_incoming_t       incomingData;

        fx_msg_body_hangup_t         hangupData;

        fx_msg_body_media_t          mediaData;

        fx_msg_body_AsrRecord_t      asrRecordData;

        fx_msg_body_answer_t         answerData;        
    }data;
} fx_msg_body_t;

/*
{ "seid": 1, "eid":1, "msgAddr":"SI_ACMS_0:SI_ACMS_0_1000000", "msgId":"1_20210709_162403_callout_513_n073gyYI", "msgName": { } }
*/
typedef struct fx_msg_s
{
    /*
     *  msgkey： Acc-Number  格式：eid_number
     *  msgkey： Call-Conf  格式：conf_timestamp
     *  msgkey： "Group-Id":"n-eid-gid"  // n-eid-gid 普通技能组、a-eid-uid 账号个人组
     *  msgkey：GatewayId 格式     gw-seid
     */
    char          msgKey[MAX_BUF_LENGTH_64]; 
    char          msgAddr[MAX_BUF_LENGTH_128];     // 对方的MQ的地址
    char          msgRecvAddr[MAX_BUF_LENGTH_128]; // 收到的MQ的地址
    char          msgName[MAX_BUF_LENGTH_64];
    int           msgType;
    unsigned long seid;
    unsigned long eid;
    
    int           event;
    union
    {        
        fx_msg_body_t msg_body;
        char          msg_buf[MAX_BUF_LENGTH_4096];
    }data;
} fx_msg_t;

typedef struct fx_task_data_s
{
    int           taskType; // 0 外部消息； 1 外部解析事件； 2 内部event    
    char          msgKey[MAX_BUF_LENGTH_64]; 
    int           event;
    fx_msg_t     *msg;
} fx_task_data_t;


/***********************************************************************************/
/**************************************常用函数接口**************************/
/***********************************************************************************/

static inline int FxGetMqServerId()
{
    return 1;
}

static inline char *FX_strncpy(char *dest, const char *src, int len)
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

static inline void FX_random_string(struct timeval *tv, char *randomStr, int len)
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

/* [eid]_20200821_134500_[calltype]_1212_scsdcsaa */
static inline void FX_create_session_id(CCMSSessionScene session_scene, unsigned long eid, char *session_id, int len)
{
    struct timeval tv;    
    struct tm * timeinfo;
    char randomStr[9] = {0};
    
    gettimeofday(&tv,NULL);    
    timeinfo = localtime (&tv.tv_sec);

    FX_random_string(&tv,randomStr,8);

    switch(session_scene)
    {
        case CCMS_SESSION_SCENCE_CALLIN:
            snprintf(session_id,len, "%lu_%d%.2d%.2d_%.2d%.2d%.2d_callin_%ld_%s", eid, 
            1900+timeinfo->tm_year, 1+timeinfo->tm_mon, 
            timeinfo->tm_mday, timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec, 
            tv.tv_usec/1000, randomStr);
            break;
        case CCMS_SESSION_SCENCE_CALLOUT:
            snprintf(session_id,len, "%lu_%d%.2d%.2d_%.2d%.2d%.2d_callout_%ld_%s", eid, 
            1900+timeinfo->tm_year, 1+timeinfo->tm_mon, 
            timeinfo->tm_mday, timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec, 
            tv.tv_usec/1000, randomStr);
            break;
        case CCMS_SESSION_SCENCE_PREDICTIVE_CALLOUT:
            snprintf(session_id,len, "%lu_%d%.2d%.2d_%.2d%.2d%.2d_predictive_%ld_%s", eid, 
            1900+timeinfo->tm_year, 1+timeinfo->tm_mon, 
            timeinfo->tm_mday, timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec, 
            tv.tv_usec/1000, randomStr);
            break;
        case CCMS_SESSION_SCENCE_PREVIEW_CALLOUT:
            snprintf(session_id,len, "%lu_%d%.2d%.2d_%.2d%.2d%.2d_preveiw_%ld_%s", eid, 
            1900+timeinfo->tm_year, 1+timeinfo->tm_mon, 
            timeinfo->tm_mday, timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec, 
            tv.tv_usec/1000, randomStr);
            break;
        default:
            snprintf(session_id,len, "%lu_%d%.2d%.2d_%.2d%.2d%.2d_callinter_%ld_%s", eid, 
            1900+timeinfo->tm_year, 1+timeinfo->tm_mon, 
            timeinfo->tm_mday, timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec, 
            tv.tv_usec/1000, randomStr);
            break;  
    }
}

/***********************************************************************************************/
/*************************************call reason *********************************************/
/***********************************************************************************************/
typedef enum
{
    CALL_REASON_CUSTOMER_CALL_FAILED = 1,                   /* value :  1, 呼叫客户失败     */
    CALL_REASON_CUSTOMER_MISSED,                            /* value :  2, 客户未接 */    

    CALL_REASON_ACCOUNT_CALL_FAILED,                        /* value :  3, 呼叫坐席失败*/  
    CALL_REASON_ACCOUNT_BEFORE_CALL_ESTABLISHED,            /* value :  4, 呼出放弃    */    
    CALL_REASON_ACCOUNT_CUSTOMER_DURING_RINGING,            /* value :  5, 呼出振铃放弃  */

    CALL_REASON_CUSTOMER_CALLIN_FAILED,                     /* value :  6, 客户呼入失败     */
    CALL_REASON_CUSTOMER_BEFORE_IVR,                        /* value :  7, 客户放弃语音导航 */
    CALL_REASON_CUSTOMER_IVR_OVER,                          /* value :  8, 客户放弃语音导航 */
    CALL_REASON_CUSTOMER_BEFORE_IN_QUEUE,                   /* value :  9, 客户放弃排队  */
    CALL_REASON_CUSTOMER_BEFORE_TO_ACCOUNT,                 /* value :  10, 客户放弃转坐席 */
    CALL_REASON_CUSTOMER_BEFORE_TO_ACCOUNT_DURING_RINGING,  /* value :  11, 客户振铃放弃(坐席已经振铃) */
   
    CALL_REASON_CUSTOMER_IN_CALL,                           /* value :  12, 客户挂断 通话中 */
    CALL_REASON_ACCOUNT_IN_CALL,                            /* value :  13, 坐席挂断 通话中 */ 
    CALL_REASON_OUTLINE_IN_CALL,                            /* value :  14, 外线挂断 通话中 */   
    CALL_REASON_ROBOT_IN_CALL,                              /* value :  15, 机器人挂断 通话中 */ 
}FxCallReason;

/***********************************************************************************************/
/*************************************call detail reason **************************************/
/***********************************************************************************************/
typedef enum
{
    CALL_DETAIL_REASON_ACCOUNT_DISABLE = 1000,                     /* value : 1000, 坐席停用 */
    CALL_DETAIL_REASON_ACCOUNT_MISSED,                             /* value : 1001, 坐席未接 */
    CALL_DETAIL_REASON_ACCOUNT_REFUSED,                            /* value : 1002, 坐席拒绝 */
    CALL_DETAIL_REASON_ACCOUNT_OFFLINE,                            /* value : 1003, 坐席离线 */
    CALL_DETAIL_REASON_ACCOUNT_BUSY,                               /* value : 1004, 坐席忙碌 */

    CALL_DETAIL_REASON_CUSTOMER_NUMBER_ILLEGAL,                    /* value : 1005, 客户号码非法，号码不正确 */

    CALL_DETAIL_REASON_WORK_TIME_LIMITATION = 1,                   /* value : 1001, 工作时间限制 */
    CALL_DETAIL_REASON_WHITE_LIST_LIMITATION,                      /* value : 1002, 白名单限制 */
    CALL_DETAIL_REASON_BLACK_LIST_LIMITATION,                      /* value : 1003, 黑名单限制*/
    CALL_DETAIL_REASON_CALL_LIMITATION,                            /* value : 1004, 防骚扰限制 */
    
    CALL_DETAIL_REASON_GWACCOUNT_DISABLED = 5,                     /* value : 1005, 落地号码停用 */  
    CALL_DETAIL_REASON_GWACCOUNT_SHUTDOWN,                         /* value : 1006, 落地号码停机 */
    CALL_DETAIL_REASON_GWACCOUNT_PERMISSION,                       /* value : 1007, 落地号码权限*/


    CALL_DETAIL_REASON_GROUP_NO_ACCOUNT,                           /* value : 2000, 呼叫的组无空闲坐席   */
    CALL_DETAIL_REASON_GROUP_WORK_TIME_LIMITATION,                 /* value : 2001, 呼叫的组工作时间限制 */
    CALL_DETAIL_REASON_GROUP_NO_ANSWER,                            /* value : 2002, 呼叫的组无人接听     */

    CALL_DETAIL_REASON_OUTLINE_CALL_FAILED,                        /* value : 300, 呼叫外线失败          */
    CALL_DETAIL_REASON_OUTLINE_MISSED,                             /* value : 301, 外线未接              */

    CALL_DETAIL_REASON_MONITOR_KICK_OFF,                           /* value : 400,班长拦截 */
    CALL_DETAIL_REASON_AFTER_CALL_TRANSFERED,                      /* value : 401,转接挂断 */


}FxCallDetailReason;

typedef enum
{
    FX_RESPONSE_CODE_NO_ERROR       = 0,                  /* 响应成功 */

    FX_RESPONSE_CODE_NO_FAIL        = 1,                  /* 响应失败 */
    FX_RESPONSE_CODE_HANDLE_TIMEOUT = 2,                  /* 响应超时 */

    FX_RESPONSE_CODE_CALLOUT_NUMBER_ILLEGAL   = 3,        /* 被叫号码非法 */
    FX_RESPONSE_CODE_CALLOUT_CALLER_OFFLINE   = 4,        /* 主叫坐席离线 */
    FX_RESPONSE_CODE_CALLOUT_CALLER_INCALL    = 5,        /* 主叫坐席在通话过程中 */

    FX_RESPONSE_CODE_CALLEE_OFFLINE           = 6,        /* 被叫离线 */
    FX_RESPONSE_CODE_CALLEE_BUSY              = 7,        /* 被叫忙碌 */
    FX_RESPONSE_CODE_CALLEE_INCALL            = 8,        /* 被叫在通话过程中 */
    FX_RESPONSE_CODE_CALLEE_INEVAL            = 9,        /* 被叫在话后处理中 */
    FX_RESPONSE_CODE_CALLEE_DISABLED          = 10,       /* 被叫停用 */

    FX_RESPONSE_CODE_WORK_TIME_LIMITATION     = 11,       /* 工作时间限制 */
    FX_RESPONSE_CODE_WHITE_LIST_LIMITATION    = 12,       /* 白名单限制 */
    FX_RESPONSE_CODE_BLACK_LIST_LIMITATION    = 13,       /* 黑名单限制 */


}FxRspCode;

typedef struct __fx_rsp_code_data_{
    int                    rsp_code;
    char                   rsp_name[64];
}FX_RSP_CODE_DATA;

static FX_RSP_CODE_DATA g_rsp_code[] =
{
    {FX_RESPONSE_CODE_NO_ERROR,                 "响应成功"},
    {FX_RESPONSE_CODE_NO_FAIL,                  "响应成功"},
    {FX_RESPONSE_CODE_HANDLE_TIMEOUT,           "响应成功"},
    {FX_RESPONSE_CODE_CALLOUT_NUMBER_ILLEGAL,   "响应成功"},
    {FX_RESPONSE_CODE_CALLOUT_CALLER_OFFLINE,   "响应成功"},
    {FX_RESPONSE_CODE_CALLOUT_CALLER_INCALL,    "响应成功"},
    {FX_RESPONSE_CODE_CALLEE_OFFLINE,           "响应成功"},
    {FX_RESPONSE_CODE_CALLEE_BUSY,              "响应成功"},
    {FX_RESPONSE_CODE_CALLEE_INCALL,            "响应成功"},
    {FX_RESPONSE_CODE_CALLEE_INEVAL,            "响应成功"},   
    {FX_RESPONSE_CODE_CALLEE_DISABLED,          "响应成功"},
    {FX_RESPONSE_CODE_WORK_TIME_LIMITATION,     "响应成功"},
    {FX_RESPONSE_CODE_WHITE_LIST_LIMITATION,    "响应成功"},
    {FX_RESPONSE_CODE_BLACK_LIST_LIMITATION,    "响应成功"},
};

#endif
