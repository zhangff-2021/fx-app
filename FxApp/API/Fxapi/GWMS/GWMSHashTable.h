#ifndef __INCLUDE_GWMS_HASHTABLE_H__
#define __INCLUDE_GWMS_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"
#include "GWMSCommon.h"
#include "GWMSCallList.h"

/* Hash Key */
typedef struct __GWMS_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64];              /* f_eid_flowId */
} GWMSThreadInfoHashKey;

/* Hash Value */
typedef struct __GWMS_thread_info_storedata__
{
    GWMSControl *pGWMSControl;
} GWMSThreadInfoStoreData;

typedef struct __GWMS_thread_info_hashdata__
{
    GWMSThreadInfoHashKey   key;
    GWMSThreadInfoStoreData data;
} GWMSThreadInfoHashData;

enum
{
    GWMSHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    GWMSHashTableInvalidArgument,
    GWMSHashTableInvalidQueryIndex,
    GWMSHashTableInvalidModifyIndex,
};

enum
{
    GWMSHashQueryIndex = 1,

    GWMSHashDataModifyIndex1 = 10,
    GWMSHashDataModifyIndex2,
    
    GWMSHashResetDataIndex,

    GWMS_hash_index_inc_count_and_get_t_index,
    
    GWMS_hash_index_modify_t_index,
    GWMS_hash_index_reset_t_index
};

typedef struct __GWMS_hash_get_base_t_index_data__
{
    int t_index;
} GWMS_hash_get_t_index_data;

typedef struct __GWMS_hash_get_task_count__
{
    int count;
} GWMS_hash_get_task_count;

typedef struct __GWMS_hash_modify_t_index_data__
{
    int t_index;
} GWMS_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} GWMS_hash_modify_task_count;

/* Initialize */
int InitGWMSThreadInfoHashTable();

int GWMS_hash_insert(char *msgKey, int t_index);

int GWMS_hash_delete(char *msgKey);

int GWMS_hash_get_data(char *msgKey, GWMSThreadInfoStoreData *data);

int GWMS_hash_get_t_index(char *msgKey, int *t_index);

int GWMS_hash_update_t_index(char *msgKey, int t_index);

int GWMS_hash_reset_t_index(char *msgKey, int t_index);

int GWMS_hash_update_KA_TimerInterval(char *msgKey);

#endif
