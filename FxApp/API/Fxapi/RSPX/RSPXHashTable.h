#ifndef __INCLUDE_RSPX_HASHTABLE_H__
#define __INCLUDE_RSPX_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"

/* Hash Key */
typedef struct __RSPX_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64]; //CALLID
} RSPXThreadInfoHashKey;

enum
{
    RSPX_CALLID_TYPE_REGS          = 0,   /* 蛁聊 */
    RSPX_CALLID_TYPE_INVITE        = 1,   /* 網請 */
    RSPX_CALLID_TYPE_OTHER         = 2,   /* む坻 */
};

typedef struct __RSPX_control_t {
    int           t_index;
    int           count;

    BOOL          useful;

    BOOL          isTcp;
    int           evIndex;
    
    char               callid[MAX_BUF_LENGTH_128];
    int                sockfd;
    
    int                callid_type;
    
    char               FxAddr[MAX_BUF_LENGTH_128];     // MRCP 華硊 MCCP華硊
    struct sockaddr_in FxSocketAddr;
    int                FxSocketAddrLen;
    
    char               ClientAddr[MAX_BUF_LENGTH_128];  
    struct sockaddr_in ClientSocketAddr;
    int                ClientSocketAddrLen;
} RSPXControl;

/* Hash Value */
typedef struct __RSPX_thread_info_storedata__
{
    RSPXControl *pRSPXControl;
} RSPXThreadInfoStoreData;

typedef struct __RSPX_thread_info_hashdata__
{
    RSPXThreadInfoHashKey   key;
    RSPXThreadInfoStoreData data;
} RSPXThreadInfoHashData;

enum
{
    RSPXHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    RSPXHashTableInvalidArgument,
    RSPXHashTableInvalidQueryIndex,
    RSPXHashTableInvalidModifyIndex,
};

enum
{
    RSPXHashQueryIndex = 1,

    RSPXHashDataModifyIndex1 = 10,
    RSPXHashDataModifyIndex2,
    
    RSPXHashResetDataIndex,

    RSPX_hash_index_inc_count_and_get_t_index,
    
    RSPX_hash_index_modify_t_index,
    RSPX_hash_index_reset_t_index
};

typedef struct __RSPX_hash_get_base_t_index_data__
{
    int t_index;
} RSPX_hash_get_t_index_data;

typedef struct __RSPX_hash_get_task_count__
{
    int count;
} RSPX_hash_get_task_count;

typedef struct __RSPX_hash_modify_t_index_data__
{
    int t_index;
} RSPX_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} RSPX_hash_modify_task_count;

/* Initialize */
int InitRSPXThreadInfoHashTable();

int RSPX_hash_insert(char *msgKey, int t_index);

int RSPX_hash_delete(char *msgKey);

int RSPX_hash_get_data(char *msgKey, RSPXThreadInfoStoreData *data);

int RSPX_hash_get_t_index(char *msgKey, int *t_index);

int RSPX_hash_update_t_index(char *msgKey, int t_index);

int RSPX_hash_reset_t_index(char *msgKey, int t_index);

int RSPX_hash_update_KA_TimerInterval(char *msgKey);

#endif
