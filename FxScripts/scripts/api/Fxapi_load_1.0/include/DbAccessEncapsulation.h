/*
 *  DbAccessEncapsulation.h
 */
#ifndef __INCLUDE_DB_ACCESS_ENCAPSULATION_H__
#define __INCLUDE_DB_ACCESS_ENCAPSULATION_H__

#include "FxapiBaseDefinition.h"
#include "DbAccessBaseControlEncapsulation.h"
#include "db_api.h"
#include "LogApi.h"

/*
#include "DbAccessCcTalkCommonCallModeEncapsulation.h"
#include "DbAccessCcTalkCommonSceneRuleEncapsulation.h"
#include "DbAccessCcTalkSpecialSceneRuleEncapsulation.h"
#include "DbAccessCcTallCallRecordByCcgeidEncapsulation.h"
#include "DbAccessCcTalkCallDetailByCcNumberEncapsulation.h"
#include "DbAccessCcTalkCallIvrPathByCcNumberEncapsulation.h"
#include "DbAccessCcTalkEnterpriseUserCStateRecordEncapsulation.h"
#include "DbAccessCmCallRecordEncapsulation.h"
#include "DbAccessCmCallDetailEncapsulation.h"
#include "DbAccessCmTalkStatisticEpEncapsulation.h"
#include "DbAccessCmTalkStatisticGroupEncapsulation.h"
#include "DbAccessCmTalkStatisticSipMemberEncapsulation.h"
#include "DbAccessCmStatisticMessageRecordEncapsulation.h"
#include "DbAccessCcTalkApiPushDataEncapsulation.h"
#include "DbAccessCcTalkEpEncapsulation.h"
#include "DbAccessCmStatisticsEncapsulation.h"
#include "DbAccessCcTalkIvrVoiceEncapsulation.h"
#include "DbAccessCcTalkPubAccountEncapsulation.h"
#include "DbAccessCcTalkEnterpriseConfigEncapsulation.h"
#include "DbAccessCcTalkConfigEncapsulation.h"
#include "DBAccessEnterpriseGroupUserEncapsulation.h"
#include "DbAccessCcTalkIvrNodeEventEncapsulation.h"
#include "DbAccessIvrNodeParamEncapsulation.h"
#include "DbAccessIvrNodeEncapsulation.h"
#include "DbAccessCcTalkDayWorkTimeEncapsulation.h"
#include "DbAccessCcTalkWeekWorkTimeEncapsulation.h"
#include "DbAccessCcTalkWhitelistOutcallEncapsulation.h"
#include "DbAccessCcTalkBlacklistOutcallEncapsulation.h"
#include "DbAccessCcTalkWhitelistIncallEncapsulation.h"
#include "DbAccessCcTalkCalledStatisticsEncapsulation.h"
#include "DbAccessCcTalkBlacklistIncallEncapsulation.h"
#include "DbAccessCcTalkBatchCallSeatEncapsulation.h"
#include "DbAccessBatchCallCustomerEncapsulation.h"
#include "DbAccessBatchCallTaskEncapsulation.h"
#include "DbAccessCcTalkCallConStatisEncapsulation.h"
*/


//#pragma pack(push)
//#pragma pack(4)

int CrCreatServerId(int index, char* serverid, int len, BOOL refresh_path);

#define DB_ACCESS_ENCAPSULATION_CLIENT "DbAccessEncapsulationClient"

#include <sys/types.h>
#include <unistd.h>
static time_t last_r_time = 0;
static pid_t current_pid = 0;
static inline int Get_DB_Index_Quick()
{
    int index;
    time_t current_time = time(NULL);
    if(current_time - last_r_time > 5)
    {
        unsigned int seed = 0;
        if(current_pid == 0)
            current_pid = getpid();
        seed = hash_value(current_pid, current_time, 32);
        srand(seed);
        last_r_time = current_time;
    }
    index = rand() % DB_ACCESS_THREAD_QUICK_QUERY_NUM;
    return index;
}

static inline int Get_DB_Index_Slow()
{
    int index;
    time_t current_time = time(NULL); 
    if(current_time - last_r_time > 5)
    {
        unsigned int seed = 0;
        if(current_pid == 0)
            current_pid = getpid();
        seed = hash_value(current_pid, current_time, 32);
        srand(seed);
        last_r_time = current_time;
    }
    index = rand() % DB_ACCESS_THREAD_SLOW_QUERY_NUM;
    index += DB_ACCESS_THREAD_QUICK_QUERY_NUM;
    return index;
}

#define DB_ACCESS_BASE_ERROR_CODE   DB_ERROR_CODE_BASE_MAX_CODE
enum
{
    DB_ACCESS_ERROR_CODE_CONNECT_TO_SERVER_FAILED = DB_ACCESS_BASE_ERROR_CODE,
    DB_ACCESS_ERROR_CODE_REQUEST_PARAM_INVALID,
    DB_ACCESS_ERROR_CODE_BASE_CHANNEL_ARG_INVALID,
    DB_ACCESS_ERROR_CODE_DB_ACCESS_SERVER_ABNORMAL,
    DB_ACCESS_ERROR_CODE_REQUEST_DATA_LEN_ABNORMAL,
    DB_ACCESS_ERROR_COCE_REQUEST_TYPE_ERROR,
    DB_ACCESS_ERROR_COCE_NO_PARSE_FUNCION_DEFINED,
    
    DB_ACCESS_ERROR_CODE_CREATE_REQUEST_JSON_FAILED,
    DB_ACCESS_ERROR_CODE_REQUEST_JSON_INVALID,
    DB_ACCESS_ERROR_CODE_REQUEST_NO_ACCOUNTSID,
    
    DB_ACCESS_ERROR_CODE_RET_DATA_ABNORMAL,
    DB_ACCESS_ERROR_CODE_CREATE_RESPONSE_JSON_FAILED,
    DB_ACCESS_ERROR_CODE_NO_RESPONSE_DATA,
    DB_ACCESS_ERROR_CODE_ENTERPRISE_BE_USED,
    DB_ACCESS_ERROR_CODE_RESPONSE_JSON_INVALID,
    DB_ACCESS_ERROR_CODE_RESPONSE_JSON_NO_COUNT,
    DB_ACCESS_ERROR_CODE_RESPONSE_JSON_NO_ARRAY,
    DB_ACCESS_ERROR_CODE_RESPONSE_JSON_TYPE_ERROR,
    DB_ACCESS_ERROR_CODE_RESPONSE_JSON_ARRAYLEN_ERROR,
    DB_ACCESS_ERROR_CODE_RESPONSE_JSON_NO_EI,
    DB_ACCESS_ERROR_CODE_UN_RECOGNIZED_ACTION_TYPE,
};

typedef enum
{
    DB_ACCESS_READ_TYPE_BASE = 0,

    DB_ACCESS_WRITE_TYPE_BASE = 1000,
    DB_ACCESS_TYPE_CcTalkCcNumber,
    DB_ACCESS_TYPE_CcTalkCommonCallMode,
    DB_ACCESS_TYPE_CcTalkCommonSceneRule,
    DB_ACCESS_TYPE_CcTalkSpecialSceneRule,
    DB_ACCESS_TYPE_CcTallCallRecordByCcgeid,
    DB_ACCESS_TYPE_CcTalkCallDetailByCcNumber,
    DB_ACCESS_TYPE_CcTalkCallIvrPathByCcNumber,
    DB_ACCESS_TYPE_CcTalkEnterpriseUserCStateRecord,
    DB_ACCESS_TYPE_CcTalkSipNumberStateRecord,
    DB_ACCESS_TYPE_IVRNODE,
    DB_ACCESS_TYPE_IVRNODEEVENT,
    DB_ACCESS_TYPE_IVRNODEPARAM,
    DB_ACCESS_TYPE_IVRNODEVERSION,
    DB_ACCESS_TYPE_CcTalkPubAccount,

    DB_ACCESS_TYPE_CcTalkEp,
    DB_ACCESS_TYPE_CcTalkEpUser,
    DB_ACCESS_TYPE_CcTalkIvrVoice,
    DB_ACCESS_TYPE_CcTalkEpGroup,
    DB_ACCESS_TYPE_CcTalkEpGroupUser,
    DB_ACCESS_TYPE_ENTERPRISEGROUP_DELETE,
    DB_ACCESS_TYPE_ENTERPRISEGROUPUSER_DELETE,
    DB_ACCESS_TYPE_ENTERPRISEUSERSTATE,
    DB_ACCESS_TYPE_CmCallRecord,
    DB_ACCESS_TYPE_CmCallDetail,
    DB_ACCESS_TYPE_CmTalkStatisticEp,
    DB_ACCESS_TYPE_CmTalkStatisticGroup,
    DB_ACCESS_TYPE_CmTalkStatisticSipMember,
    DB_ACCESS_TYPE_CmStatisticMessageRecord,
    DB_ACCESS_TYPE_CmStatistics,
    DB_ACCESS_TYPE_CcTalkApiPushData,
    DB_ACCESS_TYPE_CcTalkEnterpriseConfig,
    DB_ACCESS_TYPE_CcTalkConfig,
    DB_ACCESS_TYPE_CcTalkDayWorkTime,
    DB_ACCESS_TYPE_CcTalkWeekWorkTime,
    DB_ACCESS_TYPE_CcTalkWhitelistOutcall,
    DB_ACCESS_TYPE_CcTalkBlacklistOutcall,
    DB_ACCESS_TYPE_CcTalkWhitelistIncall,
    DB_ACCESS_TYPE_CcTalkCalledStatistics,
    DB_ACCESS_TYPE_CcTalkBlacklistIncall,
    DB_ACCESS_TYPE_CcTalkBatchCallSeat,
    DB_ACCESS_TYPE_BatchCallCustomer,
    DB_ACCESS_TYPE_BatchCallTask,
    DB_ACCESS_TYPE_CcTalkConStatis,
    DB_ACCESS_TYPE_CcTalkSystemIvrVoice,
    DB_ACCESS_TYPE_BatchCallTaskJob,
    DB_ACCESS_TYPE_BatchCallStatJob,
    DB_ACCESS_TYPE_BatchCallStatSeat,
    DB_ACCESS_TYPE_CmConStatis,
    DB_ACCESS_TYPE_CcTalkCusSeatRecord,
    DB_ACCESS_TYPE_UPDATE,      //更新
    DB_ACCESS_TYPE_DELTE,       //删除
    DB_ACCESS_TYPE_CcTalkIvrVariable,
    DB_ACCESS_TYPE_CcTalkIvrSetVariable,
    DB_ACCESS_TYPE_CcTalkIvrFlow,
    DB_ACCESS_TYPE_CcTalkGroupSetting,
    /* FX 基本语句 */
    DB_ACCESS_TYPE_BaseControl,
} DB_ACCESS_REQUEST_TYPE;

typedef enum
{
    DB_ACCESS_ACTION_GET_CCTALK_BY_CCNUMBER = 1,
    DB_ACCESS_ACTION_GET_IVRNODE,
    DB_ACCESS_ACTION_GET_IVRNODEEVENT,
    DB_ACCESS_ACTION_GET_IVRNODEEVENT_LIST,
    DB_ACCESS_ACTION_GET_IVRNODEPARAM,
    DB_ACCESS_ACTION_GET_IVRNODEPARAM_LIST,
    DB_ACCESS_ACTION_IVRNODEVERSION,
    DB_ACCESS_ACTION_UPDATE_CCTALK_EP_CALLLOGID,
    DB_ACCESS_ACTION_GET_EP_USER_BY_UID,
    DB_ACCESS_ACTION_GET_EP_USER_BY_WORKNUM, //10
    DB_ACCESS_ACTION_GET_EP_USER_BY_NUMBER,
    DB_ACCESS_ACTION_GET_EP_USER_GIDS,
    DB_ACCESS_ACTION_GET_EP_USER_MONITOR_GIDS,
    DB_ACCESS_ACTION_GET_EP_USER_BELONG_MONITOR,
    DB_ACCESS_ACTION_DEL_EP_USER_BY_NUMBER,
    DB_ACCESS_ACTION_GET_EP_USER_SIP_NUMBER,
    DB_ACCESS_ACTION_GET_IVR_VOICE_BY_ID,
    DB_ACCESS_ACTION_GET_EP_GROUP,
    DB_ACCESS_ACTION_INSERT_EP_GROUP,
    DB_ACCESS_ACTION_GET_EP_GROUP_USER,  //20
    DB_ACCESS_ACTION_GET_EP_GROUP_USER_BY_CG,
    DB_ACCESS_ACTION_GET_EP_GROUP_USER_LIST,
    DB_ACCESS_ACTION_DEL_EP_GROUP_USER,
    DB_ACCESS_ACTION_DEL_EP_GROUP_USER_BY_CG,
    DB_ACCESS_ACTION_INSERT_EP_GROUP_USER,
    DB_ACCESS_ACTION_GET_EP_USER_CSR, //25
    DB_ACCESS_ACTION_GET_EP_USER_CSR_BY_UPDATE_TIME,
    DB_ACCESS_ACTION_INSERT_EP_USER_CSR,
    DB_ACCESS_ACTION_GET_PUB_ACC_IVR_INFO,
    DB_ACCESS_ACTION_GET_PUB_ACC_BY_TYPE,
    CC_TALK_ENTERPRISE_CONFIG_GET_BY_CCGEID,
    CC_TALK_ENTERPRISE_CONFIG_GET_BY_KEY,
    CC_TALK_ENTERPRISE_CONFIGLIST_GET_BY_KEYS,
    CC_TALK_ENTERPRISE_CONFIG_SET,
    DB_ACCESS_ACTION_GET_CONFIG_BY_KEY,
    DB_ACCESS_ACTION_GET_RU_CONFIG,
    DB_ACCESS_ACTION_INSERT_D_KEY_CONFIG,
    DB_ACCESS_ACTION_GET_SSU_CONFIG,
    DB_ACCESS_ACTION_GET_CCS_CONFIG,

    DB_ACCESS_ACTION_ENTERPRISEGROUP_DELETE,
    DB_ACCESS_ACTION_ENTERPRISEUSERSTATE_GET,
    DB_ACCESS_ACTION_ENTERPRISEUSERSTATE_DELETE,
    DB_ACCESS_ACTION_ENTERPRISEUSERSTATE_INSERT,

    DB_ACCESS_ACTION_COMMON_CALL_MODE_GET,
    DB_ACCESS_ACTION_COMMON_SCENE_RULE_GET,
    DB_ACCESS_ACTION_SPECIAL_SCENE_RULE_GET,
    DB_ACCESS_ACTION_ENTERPRISE_USER_C_STATE_RECORD_GET,
    DB_ACCESS_ACTION_CALLPUSHDATA,
    DB_ACCESS_ACTION_CCNUMBER_INSERT,
    DB_ACCESS_ACTION_ENTERPRISE_CONFIG_PUSHURL_GET,
    DB_ACCESS_ACTION_WORK_TIME_GET,
    DB_ACCESS_ACTION_DAY_TIME_GET_BY_CDT,
    DB_ACCESS_ACTION_DAY_TIME_GET_BY_CGDT,
    DB_ACCESS_ACTION_WEEK_WORK_TIME_GET,
    DB_ACCESS_ACTION_WEEK_WORK_TIME_GET_BY_CWT,
    DB_ACCESS_ACTION_WEEK_WORK_TIME_GET_BY_CGWT,
    DB_ACCESS_ACTION_GET_CCTALK_EP_SEID,
    CC_ACCESS_ACTION_WHITELIST_OUT_GET,
    CC_ACCESS_ACTION_BLACKLIST_OUT_GET,
    CC_ACCESS_ACTION_WHITELIST_IN_GET,
    CC_ACCESS_ACTION_BLACKLIST_IN_GET,
    DB_ACCESS_ACTION_GET_SINGLE_DATA,            //根据sql语句获取一条完整的数据

    DB_ACCESS_ACTION_BATCH_CALL_SEAT_GET,        // 获取批量外呼坐席
    DB_ACCESS_ACTION_BATCH_CALL_CUSTOMER_GET,    // 获取批量外呼客户
    DB_ACCESS_ACTION_BATCH_CALL_CUSTOMER_UPD,    // 更新批量外呼客户
    DB_ACCESS_ACTION_UPD_EP_USER_TASKID,

    DB_ACCESS_ACTION_BATCH_CALL_TASK_GET,        // 获取批量外呼任务信息
    DB_ACCESS_ACTION_BATCH_CALL_CUSTOMER_COUNT,  // 计算批量外呼客户数
    DB_ACCESS_ACTION_BATCH_CALL_CUSTOMER_GET_BYCTT,
    DB_ACCESS_ACTION_GET_SYSTEM_IVR_VOICE_BY_NAME,
    DB_ACCESS_ACTION_GET_ALL_SYSTEM_IVR_VOICE,
    DB_ACCESS_ACTION_BATCH_CALL_TASK_JOB_GET,
    DB_ACCESS_ACTION_BATCH_CALL_STAT_JOB_GET,
    DB_ACCESS_ACTION_BATCH_CALL_STAT_SEAT_GET,
    DB_ACCESS_ACTION_GET_EP_USER_BY_DIRECT_NUMBER,
    DB_ACCESS_ACTION_GET_PUB_ACCOUNT_BY_OUTLINE_NUMBER,
    DB_ACCESS_ACTION_GET_PUB_ACCOUNT_BYCT,
    DB_ACCESS_ACTION_GET_CUS_SEAT_RECORD_BYCCG,
  
    DB_ACCESS_ACTION_UPDATE_DATA,            // //sql语句可以调用这个，包含的动作:更新
    DB_ACCESS_ACTION_DELETE_DATA,            // //sql语句可以调用这个，包含的动作:删除

    DB_ACCESS_ACTION_GET_IVR_VOICE,          // 只通过id获取语音文件信息
    DB_ACCESS_ACTION_GET_CCTALK_EP_CCDID,
    DB_ACCESS_ACTION_GET_PUB_ACCOUNT_DISABLED, // 判断总机号能不能用
    DB_ACCESS_ACTION_GET_SIPPHONE_INFO_BY_SIP_NUMBER,//获取sip话机信息
    DB_ACCESS_ACTION_GET_IVR_FLOW_VARIABLE, // 获取IVR流程全局变量
    DB_ACCESS_ACTION_GET_IVR_SET_VARIABLE, // 获取IVR节点设置变量属性
    DB_ACCESS_ACTION_GET_IVR_NODE_BY_CFT,  // 根据ccgeid, flowid和node_type获取节点信息
    DB_ACCESS_ACTION_GET_EP_GROUP_BY_CN,   // 通过技能组名称获取技能组信息(id)
    DB_ACCESS_ACTION_GET_SWITCH_NUMBER_BY_CCGEID,
    DB_ACCESS_ACTION_INSERT_SIP_NUMBER_STATE,
    DB_ACCESS_ACTION_GET_IVR_FLOW_BY_CN,   // 通过流程名称获取流程id
    DB_ACCESS_ACTION_GET_GROUP_SETTING,    // 获取技能组配置信息
    DB_ACCESS_ACTION_BASE_CONTROL_INSERT = 1,    // 通用操作 插入数据表
    DB_ACCESS_ACTION_BASE_CONTROL_READ,          // 通用操作 读取数据表
    DB_ACCESS_ACTION_BASE_CONTROL_DELETE,        // 通用操作 删除数据表
    DB_ACCESS_ACTION_BASE_CONTROL_UPDATE,        // 通用操作 更新数据表    
    DB_ACCESS_ACTION_BASE_CONTROL_TRANSACTION,   // 通用操作 事务操作数据表
} DB_ACCESS_ACTION_TYPE;

typedef struct __db_access_request_data__
{
    unsigned long           total_len;
    DB_ACCESS_REQUEST_TYPE  db_type;
    unsigned char           request_data[0];
} DB_ACCESS_REQUEST_DATA;

typedef struct __db_access_response_data__
{
    unsigned long           total_len;
    int                     ret_code;
    unsigned char           response_data[0];
} DB_ACCESS_RESPONSE_DATA;

typedef struct __db_access_server_param__ 
{
    int (*CallBack)(int, DB_ACCESS_REQUEST_TYPE, char *, int, char **, int *);
} DB_ACCESS_SERVER_PARAM;
/*concrete DB access method, this is a database access collection;*/

int DbAccessServerMutexInit(); 
int DbAccessServerBootAndLoop(int index, DB_ACCESS_SERVER_PARAM *param);
int DbAccessServerStop(int index);

int DbChannelConnectToServer(int index, DB_ACCESS_REQUEST_TYPE db_type, char *rjson,
                             DB_ACCESS_RESPONSE_DATA **response, int *resp_len);

                            
#endif

