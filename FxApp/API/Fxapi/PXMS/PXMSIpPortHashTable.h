#ifndef __INCLUDE_PXMSIpPort_HASHTABLE_H__
#define __INCLUDE_PXMSIpPort_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"

/* Hash Key */
typedef struct __PXMSIpPort_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_128];
} PXMSIpPortThreadInfoHashKey;

/* Hash Value */
typedef struct __PXMSIpPort_thread_info_storedata__
{
    char callid[MAX_BUF_LENGTH_128];
} PXMSIpPortThreadInfoStoreData;

typedef struct __PXMSIpPort_thread_info_hashdata__
{
    PXMSIpPortThreadInfoHashKey   key;
    PXMSIpPortThreadInfoStoreData data;
} PXMSIpPortThreadInfoHashData;

enum
{
    PXMSIpPortHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    PXMSIpPortHashTableInvalidArgument,
    PXMSIpPortHashTableInvalidQueryIndex,
    PXMSIpPortHashTableInvalidModifyIndex,
};

enum
{
    PXMSIpPortHashQueryIndex = 1,

    PXMSIpPortHashDataModifyIndex1 = 10,
    PXMSIpPortHashDataModifyIndex2,
    
    PXMSIpPortHashResetDataIndex,

    PXMSIpPort_hash_index_inc_count_and_get_t_index,
    
    PXMSIpPort_hash_index_modify_t_index,
    PXMSIpPort_hash_index_reset_t_index
};

/* Initialize */
int InitPXMSIpPortThreadInfoHashTable();


int PXMSIpPort_hash_insert(char *user, char *msgKey, char *callid, int kaTimeout);

int PXMSIpPort_hash_delete(char *user, char *msgKey);

int PXMSIpPort_hash_get_data(char *user, char *msgKey, PXMSIpPortThreadInfoStoreData *data);

int PXMSIpPort_hash_update_KA_TimerInterval(char *user, char *msgKey, int kaTimeout);

#endif
