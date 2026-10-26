#ifndef __INCLUDE_RAMS_HASHTABLE_H__
#define __INCLUDE_RAMS_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"

/* Hash Key */
typedef struct __RAMS_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64];
} RAMSThreadInfoHashKey;

typedef struct __RAMS_control_t {
    int server_fd;
    int conn_fd;
} RAMSControl;

/* Hash Value */
typedef struct __RAMS_thread_info_storedata__
{
    RAMSControl *pRAMSControl;
} RAMSThreadInfoStoreData;

typedef struct __RAMS_thread_info_hashdata__
{
    RAMSThreadInfoHashKey   key;
    RAMSThreadInfoStoreData data;
} RAMSThreadInfoHashData;

enum
{
    RAMSHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    RAMSHashTableInvalidArgument,
    RAMSHashTableInvalidQueryIndex,
    RAMSHashTableInvalidModifyIndex,
};

enum
{
    RAMSHashQueryIndex = 1,

    RAMSHashDataModifyIndex1 = 10,
    RAMSHashDataModifyIndex2,
    
    RAMSHashResetDataIndex,

    RAMS_hash_index_inc_count_and_get_t_index,
    
    RAMS_hash_index_modify_t_index,
    RAMS_hash_index_reset_t_index
};

typedef struct __RAMS_hash_get_base_t_index_data__
{
    int t_index;
} RAMS_hash_get_t_index_data;

typedef struct __RAMS_hash_get_task_count__
{
    int count;
} RAMS_hash_get_task_count;

typedef struct __RAMS_hash_modify_t_index_data__
{
    int t_index;
} RAMS_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} RAMS_hash_modify_task_count;

/* Initialize */
int InitRAMSThreadInfoHashTable();

int RAMS_hash_insert(char *msgKey, int server_fd, int conn_fd);

int RAMS_hash_delete(char *msgKey);

int RAMS_hash_get_data(char *msgKey, RAMSThreadInfoStoreData *data);


#endif
