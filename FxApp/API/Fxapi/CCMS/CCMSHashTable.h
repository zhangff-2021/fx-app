#ifndef __INCLUDE_CCMS_HASHTABLE_H__
#define __INCLUDE_CCMS_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"

/* Hash Key */
typedef struct __CCMS_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64];
} CCMSThreadInfoHashKey;

typedef struct __CCMS_customer_data__
{
    unsigned long  customer_id;                                  /* 客户ID-cid */
    char           customer_name[MAX_BUF_LENGTH_64];             /* 客户姓名     */
    char           customer_number[MAX_BUF_LENGTH_32];           /* 客户号码 */
    char           customer_hide_number[MAX_BUF_LENGTH_32];      /* 隐藏号码 hide_number_rule : XXX****XXXX */
    char           customer_encrypte_number[MAX_BUF_LENGTH_64];  /* 客户号码的加密号码 */ 
}CCMSCustomerData;

typedef struct __CCMS_account_data__
{
    unsigned long  group_id;                              // 组的gid 
    char           group_name[MAX_BUF_LENGTH_64];         // 组的名称 
    unsigned long  enqueue_time;                          // 排队时间点 
    int            enqueue_time_duration;                 // 排队时长 

    FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_t *pTsGroupData; // 转接技能组、坐席处理信息

    unsigned long  account_uid;                           // 账号的uid                    通话记录中account_uid
    char           account_number[MAX_BUF_LENGTH_32];     // 账号分机号 4-32位               通话记录中account_name   
    char           account_name[MAX_BUF_LENGTH_128];      // 坐席名称 account_name         通话记录中account_name
    char           account_work_number[MAX_BUF_LENGTH_64];// 工号 account_work_number    通话记录中account_work_number

    int            mode;                                  /*0. sip对接模式，1 api对接模式，2 移动手机模式      AccountMode*/
    int            deviceType;                            /*0. voip话机 1 sip话机 2 pstn话机  AccountDeviceType*/   
    char           deviceNumber[MAX_BUF_LENGTH_32];       /*设备号码*/    
    char           mobile[MAX_BUF_LENGTH_32];             /*移动手机号码*/ 
    int            disabled;                              /* 账号是否可用 */

    int            account_hold_duration;                 // 坐席通话保持时长
    int            account_call_duration;                 // 坐席通话有效通话时长
  
    char           ACMSMqAddr[MAX_BUF_LENGTH_128];        // 保存ACMS mq 地址 
}CCMSAccountData;

typedef struct __CCMS_channel_ua__
{
    int           uaIndex;

    char          sessionId[MAX_BUF_LENGTH_64];        //  会话标识 
    
    char          channelNumber[MAX_BUF_LENGTH_64];    //  客户号码的裸号、坐席的分机号1000 
    char          ACMSMsgKey[MAX_BUF_LENGTH_64];       //  eid_1001  
    char          channelUaNumber[MAX_BUF_LENGTH_64];  //  1001@client_addr  
    char          channelId[MAX_BUF_LENGTH_64];        //  ua 的 uuid

    int           state;                          // 0 未使用 1 calling  3 ring 5 comfirm 6 disconnect    
    char          stateTimer[MAX_BUF_LENGTH_32];  // 定时器

    int           callReason;                     // 通话记录call_reason 通话结束原因   
    int           callDetailReason;               // 通话记录call_detail_reason 通话结束具体原因   

    unsigned long initTimestamp;                  // 初始化时间         通话记录中customer_initiate_time/account_initiate_time    
    unsigned long calloutQueryTimestamp;          // 消息呼出
    unsigned long callinQueryTimestamp;           // 请求呼入
    unsigned long callinQRingTimestamp;           // 消息振铃
    unsigned long callinRefuseTimestamp;          // 消息拒绝
    unsigned long callinAnswerTimestamp;          // 消息接听
    unsigned long callingOrIncomingTimestamp;     // 呼叫invite时间戳 或者 外呼 时间
    unsigned long ringTimestamp;                  // 振铃时间          通话记录中customer_ring_time/account_initiate_time
    unsigned long confirmTimestamp;               // 接通时间          通话记录中customer_answer_time/account_initiate_time
    unsigned long disconnectTimestamp;            // 挂断时间          通话记录中customer_disconnect_time/account_disconnect_time

    int           isIvrFlow;                      // 是否进入IVR流程
    unsigned long flow_id;                        // IVR流程id
    char          VCMSMqAddr[MAX_BUF_LENGTH_128]; // 保存VCMS mq 地址 


    char          GCMSMqAddr[MAX_BUF_LENGTH_128]; // 保存GCMS mq 地址 

    CCMSChannelUaType    uaType;
    union{
        CCMSAccountData  accountData;
        CCMSCustomerData customerData;   
    }data;  

    char invite_contact[256];     //   sip:1001@106.15.183.72:9990
    char invite_from_uri[256];    //   sip:1000@106.15.183.72:9990
    char invite_from_display[64]; //   FXPBX   (display)
    char invite_route_uri[256];   //   regs_route_uri (sip:172.19.244.10:9000) 

    unsigned long  gwid;                                        /* 所使用落地网关  */
    char           gwName[MAX_BUF_LENGTH_32];
    char           gwNumber[MAX_BUF_LENGTH_32];
    char           gwConcurrencyTimer[MAX_BUF_LENGTH_32];       // 刷新网关并发定时器  90/3 = 30s 刷新一次
}  CCMSChannelUa;

typedef struct __CCMS_control_t {
    int            t_index;
    int            count;

    BOOL           useful;
    unsigned long  seid;                         /* 超级企业id      通话记录中seid */
    unsigned long  eid;                          /* 企业id        通话记录中seid */
    char           sessionId[MAX_BUF_LENGTH_64]; /* 会话标识        通话记录中session_id */
    int            sessionScene;                 /* 会话场景        通话记录中session_type*/
    int            callStage;                    /* 会话阶段 */
    BOOL           isDelForce;
    
    char           MccpMqAddr[MAX_BUF_LENGTH_128]; /* 保存 MCCP MQ 地址 */

    int            uaCnt;
    CCMSChannelUa *ua[256];                      /* UA列表 */
} CCMSControl;

/* Hash Value */
typedef struct __CCMS_thread_info_storedata__
{
    CCMSControl *pCCMSControl;
} CCMSThreadInfoStoreData;

typedef struct __CCMS_thread_info_hashdata__
{
    CCMSThreadInfoHashKey   key;
    CCMSThreadInfoStoreData data;
} CCMSThreadInfoHashData;

enum
{
    CCMSHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    CCMSHashTableInvalidArgument,
    CCMSHashTableInvalidQueryIndex,
    CCMSHashTableInvalidModifyIndex,
};

enum
{
    CCMSHashQueryIndex = 1,

    CCMSHashDataModifyIndex1 = 10,
    CCMSHashDataModifyIndex2,
    
    CCMSHashResetDataIndex,

    CCMS_hash_index_inc_count_and_get_t_index,
    
    CCMS_hash_index_modify_t_index,
    CCMS_hash_index_reset_t_index
};

typedef struct __CCMS_hash_get_base_t_index_data__
{
    int t_index;
} CCMS_hash_get_t_index_data;

typedef struct __CCMS_hash_get_task_count__
{
    int count;
} CCMS_hash_get_task_count;

typedef struct __CCMS_hash_modify_t_index_data__
{
    int t_index;
} CCMS_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} CCMS_hash_modify_task_count;

/* Initialize */
int InitCCMSThreadInfoHashTable();

int CCMS_hash_insert(char *msgKey, int t_index);

int CCMS_hash_delete(char *msgKey);

int CCMS_hash_get_data(char *msgKey, CCMSThreadInfoStoreData *data);

int CCMS_hash_get_t_index(char *msgKey, int *t_index);

int CCMS_hash_update_t_index(char *msgKey, int t_index);

int CCMS_hash_reset_t_index(char *msgKey, int t_index);

int CCMS_hash_update_KA_TimerInterval(char *msgKey);

#endif
