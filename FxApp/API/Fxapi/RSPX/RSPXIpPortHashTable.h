#ifndef __INCLUDE_RSPXIpPort_HASHTABLE_H__
#define __INCLUDE_RSPXIpPort_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"

/* Hash Key */
typedef struct __RSPXIpPort_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64];
} RSPXIpPortThreadInfoHashKey;

/* Hash Value */
typedef struct __RSPXIpPort_thread_info_storedata__
{
    char callid[MAX_BUF_LENGTH_128];
} RSPXIpPortThreadInfoStoreData;

typedef struct __RSPXIpPort_thread_info_hashdata__
{
    RSPXIpPortThreadInfoHashKey   key;
    RSPXIpPortThreadInfoStoreData data;
} RSPXIpPortThreadInfoHashData;

enum
{
    RSPXIpPortHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    RSPXIpPortHashTableInvalidArgument,
    RSPXIpPortHashTableInvalidQueryIndex,
    RSPXIpPortHashTableInvalidModifyIndex,
};

enum
{
    RSPXIpPortHashQueryIndex = 1,

    RSPXIpPortHashDataModifyIndex1 = 10,
    RSPXIpPortHashDataModifyIndex2,
    
    RSPXIpPortHashResetDataIndex,

    RSPXIpPort_hash_index_inc_count_and_get_t_index,
    
    RSPXIpPort_hash_index_modify_t_index,
    RSPXIpPort_hash_index_reset_t_index
};

/* Initialize */
int InitRSPXIpPortThreadInfoHashTable();


int RSPXIpPort_hash_insert(char *msgKey, char *callid);

int RSPXIpPort_hash_delete(char *msgKey);

int RSPXIpPort_hash_get_data(char *msgKey, RSPXIpPortThreadInfoStoreData *data);

int RSPXIpPort_hash_update_KA_TimerInterval(char *msgKey);

#endif
