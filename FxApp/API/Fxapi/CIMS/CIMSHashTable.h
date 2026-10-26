#ifndef __INCLUDE_CIMS_HASHTABLE_H__
#define __INCLUDE_CIMS_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"
#include "CIMSCommon.h"
//#include "CIMSCallList.h"

/* Hash Key */
typedef struct __CIMS_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64];              /* ec_seid */
} CIMSThreadInfoHashKey;

typedef struct __CIMS_control_t {
    int                      t_index;    
    int                      count;

    BOOL                     useful;
    unsigned long            seid;                           /* 超级企业id      通话记录中seid */
    unsigned long            eid;                            /* 企业id        通话记录中seid */
    char                     sessionId[MAX_BUF_LENGTH_64];   /* 会话标识        通话记录中session_id */

    char                     accNumber[MAX_BUF_LENGTH_64];   /* eid_number */
    char                     ACMSMqAddr[MAX_BUF_LENGTH_128]; /* 保存 ACMS MQ 地址 */

    char                     newSessionId[MAX_BUF_LENGTH_64];
    char                     CCMSMqAddr[MAX_BUF_LENGTH_128];
   
    char                     MCCPMqAddr[MAX_BUF_LENGTH_128]; /* 保存 MCCP MQ 地址 */
    char                     channelName[MAX_BUF_LENGTH_128];
    char                     channelId[MAX_BUF_LENGTH_128];
    char                     callId[MAX_BUF_LENGTH_128];    
    char                     destinationNumber[MAX_BUF_LENGTH_64];
    char                     callState[MAX_BUF_LENGTH_64];
} CIMSControl;

/* Hash Value */
typedef struct __CIMS_thread_info_storedata__
{
    CIMSControl *pCIMSControl;
} CIMSThreadInfoStoreData;

typedef struct __CIMS_thread_info_hashdata__
{
    CIMSThreadInfoHashKey   key;
    CIMSThreadInfoStoreData data;
} CIMSThreadInfoHashData;

enum
{
    CIMSHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    CIMSHashTableInvalidArgument,
    CIMSHashTableInvalidQueryIndex,
    CIMSHashTableInvalidModifyIndex,
};

enum
{
    CIMSHashQueryIndex = 1,

    CIMSHashDataModifyIndex1 = 10,
    CIMSHashDataModifyIndex2,
    
    CIMSHashResetDataIndex,

    CIMS_hash_index_inc_count_and_get_t_index,
    
    CIMS_hash_index_modify_t_index,
    CIMS_hash_index_reset_t_index
};

typedef struct __CIMS_hash_get_base_t_index_data__
{
    int t_index;
} CIMS_hash_get_t_index_data;

typedef struct __CIMS_hash_get_task_count__
{
    int count;
} CIMS_hash_get_task_count;

typedef struct __CIMS_hash_modify_t_index_data__
{
    int t_index;
} CIMS_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} CIMS_hash_modify_task_count;

/* Initialize */
int InitCIMSThreadInfoHashTable();

int CIMS_hash_insert(char *msgKey, int t_index);

int CIMS_hash_delete(char *msgKey);

int CIMS_hash_get_data(char *msgKey, CIMSThreadInfoStoreData *data);

int CIMS_hash_get_t_index(char *msgKey, int *t_index);

int CIMS_hash_update_t_index(char *msgKey, int t_index);

int CIMS_hash_reset_t_index(char *msgKey, int t_index);

int CIMS_hash_update_KA_TimerInterval(char *msgKey);

#endif
