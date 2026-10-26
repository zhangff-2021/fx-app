#ifndef __INCLUDE_ACMS_HASHTABLE_H__
#define __INCLUDE_ACMS_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"

/* Hash Key */
typedef struct __ACMS_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64];
} ACMSThreadInfoHashKey;

typedef struct __ACMS_Regs_Data_t {
    char contact[MAX_URI_BUF_LENGTH];    
    char regsAddr[MAX_URI_BUF_LENGTH];
	char userAgent[MAX_URI_BUF_LENGTH];	
    int  expires;
    char RMSMqAddr[MAX_BUF_LENGTH_128];          /* 保存RMS MQ 地址 */
    char regsExpiresTimer[MAX_BUF_LENGTH_32]; /* 注册超时定时器 expirse + 30 */ 
} ACMSRegsData;

typedef struct __ACMS_Sip_phone_Regs_Data_t {
    char contact[MAX_URI_BUF_LENGTH];    
    char regsAddr[MAX_URI_BUF_LENGTH];
	char userAgent[MAX_URI_BUF_LENGTH];	
    int  expires;
    char RMSMqAddr[MAX_BUF_LENGTH_128];          /* 保存RMS MQ 地址 */
    char regsExpiresTimer[MAX_BUF_LENGTH_32]; /* 注册超时定时器 expirse + 30 */ 
} ACMSSipPhoneRegsData;

enum
{
    ACMS_CALL_INITIATOR_SIP_CALLOUT        = 0,   /* sip对接坐席外呼 */
    ACMS_CALL_INITIATOR_API_CALLOUT        = 1,   /* api对接坐席外呼 */   
    ACMS_CALL_INITIATOR_CALLIN             = 2,   /* 呼入 */
};

typedef struct __ACMS_Call_Initator_Sip_Callout_t {  
    char called[MAX_BUF_LENGTH_32];
    char calloutCallinCIMSMqAddr[MAX_BUF_LENGTH_128];  /* 保存呼出设备呼入的CIMS MQ 地址 */
    char calloutCallinSessionId[MAX_BUF_LENGTH_64];    /* 保存呼出设备呼入的session id */   
} ACMSCallInitatorSipCallout;

typedef struct __ACMS_Call_Initator_Api_Callout_t {
    char called[MAX_BUF_LENGTH_32];
    long requestTime;                                  /* 请求时间 */
    char requestRAMSAddr[MAX_BUF_LENGTH_128];          /* 请求 rams地址 */
    char requestUuid[MAX_BUF_LENGTH_64];               /* 请求的uuid */ 
    char userField[MAX_BUF_LENGTH_32];
} ACMSCallInitatorApiCallout;

typedef struct __ACMS_Call_Data_t { 
    int  accIndex;
    char sessionId[MAX_BUF_LENGTH_64];                 // msgKey         
    char CCMSMqAddr[MAX_BUF_LENGTH_128];               /* 保存CCMS MQ 地址 */
    int  callInitiator;                                /* 通话初始者 ACMS_CALL_INITIATOR_SIP_CALLOUT */
    union
    {
        ACMSCallInitatorSipCallout sipCalloutData;
        ACMSCallInitatorApiCallout apiCalloutData;
    }data;
} ACMSCallData;

typedef struct __ACMS_Group_Id_Data_t {
    int  useful;
    char groupId[MAX_BUF_LENGTH_64]; 
    char GCMSMqAddr[MAX_BUF_LENGTH_128];
} ACMSGroupIdData;

typedef struct __ACMS_Group_Data_t {
    int             groupIdCnt;
    ACMSGroupIdData groupIdData[MAX_BUF_LENGTH_256];
} ACMSGroupData;

typedef struct __ACMS_control_t {
    int           t_index;
    int           count;

    BOOL          useful;
    unsigned long seid;
    unsigned long eid;    
    unsigned long uid;
    char          accNumber[MAX_BUF_LENGTH_64];   /* 格式: seid_eid_number */
    char          number[MAX_BUF_LENGTH_64];      /* 分机号 */
    char          mobile[MAX_BUF_LENGTH_32];    
    int           attribute;                      /*账号属性：0-普通账号 1-AI机器人 2-内线账号AccountAttribute*/
    int           mode;                           /*0. sip对接模式，1 api对接模式，2 移动手机模式      AccountMode*/
    int           deviceType;                     /*0. voip话机 1 sip话机 2 pstn话机  AccountDeviceType*/   
    char          deviceNumber[MAX_BUF_LENGTH_32];/*设备号码*/
    int           disabled;                       /* 账号是否可用 */

    BOOL          isPresetBusyState;
    int           state;                          /* 状态 FXAccountState*/
    int           subStateId;
    long          stateTime;
    char          stateTimer[MAX_BUF_LENGTH_32];  /* 状态定时器 */  

    ACMSRegsData         *regsData;                       /* 账号注册信息 */
    ACMSSipPhoneRegsData *sipPhoneRegsData;               /* sip话机注册信息 */
    ACMSCallData         *callData;                       /* callData */
    ACMSGroupData         groupData;                      /* groupData */
} ACMSControl;

/* Hash Value */
typedef struct __ACMS_thread_info_storedata__
{
    ACMSControl *pACMSControl;
} ACMSThreadInfoStoreData;

typedef struct __ACMS_thread_info_hashdata__
{
    ACMSThreadInfoHashKey   key;
    ACMSThreadInfoStoreData data;
} ACMSThreadInfoHashData;

enum
{
    ACMSHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    ACMSHashTableInvalidArgument,
    ACMSHashTableInvalidQueryIndex,
    ACMSHashTableInvalidModifyIndex,
};

enum
{
    ACMSHashQueryIndex = 1,

    ACMSHashDataModifyIndex1 = 10,
    ACMSHashDataModifyIndex2,
    
    ACMSHashResetDataIndex,

    ACMS_hash_index_inc_count_and_get_t_index,
    
    ACMS_hash_index_modify_t_index,
    ACMS_hash_index_reset_t_index
};

typedef struct __ACMS_hash_get_base_t_index_data__
{
    int t_index;
} ACMS_hash_get_t_index_data;

typedef struct __ACMS_hash_get_task_count__
{
    int count;
} ACMS_hash_get_task_count;

typedef struct __ACMS_hash_modify_t_index_data__
{
    int t_index;
} ACMS_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} ACMS_hash_modify_task_count;

/* Initialize */
int InitACMSThreadInfoHashTable();

int ACMS_hash_insert(char *msgKey, int t_index);

int ACMS_hash_delete(char *msgKey);

int ACMS_hash_get_data(char *msgKey, ACMSThreadInfoStoreData *data);

int ACMS_hash_get_t_index(char *msgKey, int *t_index);

int ACMS_hash_update_t_index(char *msgKey, int t_index);

int ACMS_hash_reset_t_index(char *msgKey, int t_index);

int ACMS_hash_update_KA_TimerInterval(char *msgKey);

#endif
