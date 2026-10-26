#ifndef __INCLUDE_GCMS_HASHTABLE_H__
#define __INCLUDE_GCMS_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"
#include "GCMSCommon.h"
#include "GCMSCallList.h"

/* Hash Key */
typedef struct __GCMS_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64];              /* f_eid_flowId */
} GCMSThreadInfoHashKey;

/* Hash Value */
typedef struct __GCMS_thread_info_storedata__
{
    GCMSControl *pGCMSControl;
} GCMSThreadInfoStoreData;

typedef struct __GCMS_thread_info_hashdata__
{
    GCMSThreadInfoHashKey   key;
    GCMSThreadInfoStoreData data;
} GCMSThreadInfoHashData;

enum
{
    GCMSHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    GCMSHashTableInvalidArgument,
    GCMSHashTableInvalidQueryIndex,
    GCMSHashTableInvalidModifyIndex,
};

enum
{
    GCMSHashQueryIndex = 1,

    GCMSHashDataModifyIndex1 = 10,
    GCMSHashDataModifyIndex2,
    
    GCMSHashResetDataIndex,

    GCMS_hash_index_inc_count_and_get_t_index,
    
    GCMS_hash_index_modify_t_index,
    GCMS_hash_index_reset_t_index
};

typedef struct __GCMS_hash_get_base_t_index_data__
{
    int t_index;
} GCMS_hash_get_t_index_data;

typedef struct __GCMS_hash_get_task_count__
{
    int count;
} GCMS_hash_get_task_count;

typedef struct __GCMS_hash_modify_t_index_data__
{
    int t_index;
} GCMS_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} GCMS_hash_modify_task_count;

/* Initialize */
int InitGCMSThreadInfoHashTable();

int GCMS_hash_insert(char *msgKey, int t_index);

int GCMS_hash_delete(char *msgKey);

int GCMS_hash_get_data(char *msgKey, GCMSThreadInfoStoreData *data);

int GCMS_hash_get_t_index(char *msgKey, int *t_index);

int GCMS_hash_update_t_index(char *msgKey, int t_index);

int GCMS_hash_reset_t_index(char *msgKey, int t_index);

int GCMS_hash_update_KA_TimerInterval(char *msgKey);

#endif
