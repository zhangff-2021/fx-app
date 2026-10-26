#ifndef __INCLUDE_ECMS_HASHTABLE_H__
#define __INCLUDE_ECMS_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"
#include "ECMSCommon.h"
//#include "ECMSCallList.h"

/* Hash Key */
typedef struct __ECMS_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64];              /* ec_seid */
} ECMSThreadInfoHashKey;

/* Hash Value */
typedef struct __ECMS_thread_info_storedata__
{
    ECMSControl *pECMSControl;
} ECMSThreadInfoStoreData;

typedef struct __ECMS_thread_info_hashdata__
{
    ECMSThreadInfoHashKey   key;
    ECMSThreadInfoStoreData data;
} ECMSThreadInfoHashData;

enum
{
    ECMSHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    ECMSHashTableInvalidArgument,
    ECMSHashTableInvalidQueryIndex,
    ECMSHashTableInvalidModifyIndex,
};

enum
{
    ECMSHashQueryIndex = 1,

    ECMSHashDataModifyIndex1 = 10,
    ECMSHashDataModifyIndex2,
    
    ECMSHashResetDataIndex,

    ECMS_hash_index_inc_count_and_get_t_index,
    
    ECMS_hash_index_modify_t_index,
    ECMS_hash_index_reset_t_index
};

typedef struct __ECMS_hash_get_base_t_index_data__
{
    int t_index;
} ECMS_hash_get_t_index_data;

typedef struct __ECMS_hash_get_task_count__
{
    int count;
} ECMS_hash_get_task_count;

typedef struct __ECMS_hash_modify_t_index_data__
{
    int t_index;
} ECMS_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} ECMS_hash_modify_task_count;

/* Initialize */
int InitECMSThreadInfoHashTable();

int ECMS_hash_insert(char *msgKey, int t_index);

int ECMS_hash_delete(char *msgKey);

int ECMS_hash_get_data(char *msgKey, ECMSThreadInfoStoreData *data);

int ECMS_hash_get_t_index(char *msgKey, int *t_index);

int ECMS_hash_update_t_index(char *msgKey, int t_index);

int ECMS_hash_reset_t_index(char *msgKey, int t_index);

int ECMS_hash_update_KA_TimerInterval(char *msgKey);

#endif
