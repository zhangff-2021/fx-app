#ifndef __INCLUDE_VCMS_HASHTABLE_H__
#define __INCLUDE_VCMS_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"
#include "VCMSCommon.h"
#include "VCMSCallList.h"

/* Hash Key */
typedef struct __VCMS_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64];              /* f_eid_flowId */
} VCMSThreadInfoHashKey;

/* Hash Value */
typedef struct __VCMS_thread_info_storedata__
{
    VCMSControl *pVCMSControl;
} VCMSThreadInfoStoreData;

typedef struct __VCMS_thread_info_hashdata__
{
    VCMSThreadInfoHashKey   key;
    VCMSThreadInfoStoreData data;
} VCMSThreadInfoHashData;

enum
{
    VCMSHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    VCMSHashTableInvalidArgument,
    VCMSHashTableInvalidQueryIndex,
    VCMSHashTableInvalidModifyIndex,
};

enum
{
    VCMSHashQueryIndex = 1,

    VCMSHashDataModifyIndex1 = 10,
    VCMSHashDataModifyIndex2,
    
    VCMSHashResetDataIndex,

    VCMS_hash_index_inc_count_and_get_t_index,
    
    VCMS_hash_index_modify_t_index,
    VCMS_hash_index_reset_t_index
};

typedef struct __VCMS_hash_get_base_t_index_data__
{
    int t_index;
} VCMS_hash_get_t_index_data;

typedef struct __VCMS_hash_get_task_count__
{
    int count;
} VCMS_hash_get_task_count;

typedef struct __VCMS_hash_modify_t_index_data__
{
    int t_index;
} VCMS_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} VCMS_hash_modify_task_count;

/* Initialize */
int InitVCMSThreadInfoHashTable();

int VCMS_hash_insert(char *msgKey, int t_index);

int VCMS_hash_delete(char *msgKey);

int VCMS_hash_get_data(char *msgKey, VCMSThreadInfoStoreData *data);

int VCMS_hash_get_t_index(char *msgKey, int *t_index);

int VCMS_hash_update_t_index(char *msgKey, int t_index);

int VCMS_hash_reset_t_index(char *msgKey, int t_index);

int VCMS_hash_update_KA_TimerInterval(char *msgKey);

#endif
