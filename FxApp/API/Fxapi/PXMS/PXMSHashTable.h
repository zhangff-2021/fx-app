#ifndef __INCLUDE_PXMS_HASHTABLE_H__
#define __INCLUDE_PXMS_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"

/* Hash Key */
typedef struct __PXMS_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64]; //CALLID
} PXMSThreadInfoHashKey;

enum
{
    PXMS_CALLID_TYPE_REGS          = 0,   /* 蛁聊 */
    PXMS_CALLID_TYPE_INVITE        = 1,   /* 網請 */
    PXMS_CALLID_TYPE_OTHER         = 2,   /* む坻 */
};

typedef struct __PXMS_control_t {
    int           t_index;
    int           count;

    BOOL          useful;

    BOOL               isTcp;
    
    char               callid[MAX_BUF_LENGTH_128];
    int                sockfd;
    
    int                callid_type;    //0: PXMS_CALLID_TYPE_REGS ; 1: PXMS_CALLID_TYPE_INVITE; 2:  PXMS_CALLID_TYPE_OTHER
    
    BOOL               isOutDirection; // FALSE : from out, DIRECTION_INBOUND ; TRUE: from fx, DIRECTION_OUTBOUND
   
    char               contactUser[MAX_BUF_LENGTH_64];
    
    char               FxAddr[MAX_BUF_LENGTH_128];     // MRCP 華硊 MCCP華硊
    struct sockaddr_in FxSocketAddr;
    int                FxSocketAddrLen;
    int                evFxIndex;
    
    char               ClientAddr[MAX_BUF_LENGTH_128];  
    struct sockaddr_in ClientSocketAddr;
    int                ClientSocketAddrLen;
    char               ClientHost[MAX_URI_BUF_LENGTH];  
    char               ClientContactHostAddr[MAX_BUF_LENGTH_128];
    int                evClientIndex;
} PXMSControl;

/* Hash Value */
typedef struct __PXMS_thread_info_storedata__
{
    PXMSControl *pPXMSControl;
} PXMSThreadInfoStoreData;

typedef struct __PXMS_thread_info_hashdata__
{
    PXMSThreadInfoHashKey   key;
    PXMSThreadInfoStoreData data;
} PXMSThreadInfoHashData;

enum
{
    PXMSHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    PXMSHashTableInvalidArgument,
    PXMSHashTableInvalidQueryIndex,
    PXMSHashTableInvalidModifyIndex,
};

enum
{
    PXMSHashQueryIndex = 1,

    PXMSHashDataModifyIndex1 = 10,
    PXMSHashDataModifyIndex2,
    
    PXMSHashResetDataIndex,

    PXMS_hash_index_inc_count_and_get_t_index,
    
    PXMS_hash_index_modify_t_index,
    PXMS_hash_index_reset_t_index
};

typedef struct __PXMS_hash_get_base_t_index_data__
{
    int t_index;
} PXMS_hash_get_t_index_data;

typedef struct __PXMS_hash_get_task_count__
{
    int count;
} PXMS_hash_get_task_count;

typedef struct __PXMS_hash_modify_t_index_data__
{
    int t_index;
} PXMS_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} PXMS_hash_modify_task_count;

/* Initialize */
int InitPXMSThreadInfoHashTable();

int PXMS_hash_insert(char *msgKey, int t_index);

int PXMS_hash_delete(char *msgKey);

int PXMS_hash_get_data(char *msgKey, PXMSThreadInfoStoreData *data);

int PXMS_hash_get_t_index(char *msgKey, int *t_index);

int PXMS_hash_update_t_index(char *msgKey, int t_index);

int PXMS_hash_reset_t_index(char *msgKey, int t_index);

int PXMS_hash_update_KA_TimerInterval(char *msgKey, int kaTimeout);

#endif
