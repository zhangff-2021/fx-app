#ifndef __INCLUDE_PCMS_HASHTABLE_H__
#define __INCLUDE_PCMS_HASHTABLE_H__

#include "hash_table.h"
#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"

/* Hash Key */
typedef struct __PCMS_thread_info_hashkey__
{
    char msgKey[MAX_BUF_LENGTH_64];
} PCMSThreadInfoHashKey;

typedef struct __PCMS_Regs_Data_t {
    char contact[MAX_URI_BUF_LENGTH];    
    char regsAddr[MAX_URI_BUF_LENGTH];
	char userAgent[MAX_URI_BUF_LENGTH];	
    int  expires;
    char RMSMqAddr[MAX_BUF_LENGTH_128];
    char regsExpiresTimer[MAX_BUF_LENGTH_32];
} PCMSRegsData;

typedef struct __PCMS_control_t {
    int           t_index;
    int           count;

    BOOL          useful;
    unsigned long seid;
    unsigned long eid;
    char          accNumber[MAX_BUF_LENGTH_64];       /* eid_number */
    char          number[MAX_BUF_LENGTH_64];          /* number */

    unsigned long bind_uid;
    char          bindAccNumber[MAX_BUF_LENGTH_64];   /* eid_number */   
    char          bindNumber[MAX_BUF_LENGTH_64];      /* number */   
    int           mode;
    int           deviceType;
    int           disabled;
    
    char          ACMSMqAddr[MAX_BUF_LENGTH_128];
    PCMSRegsData *regsData;
} PCMSControl;

/* Hash Value */
typedef struct __PCMS_thread_info_storedata__
{
    PCMSControl *pPCMSControl;
} PCMSThreadInfoStoreData;

typedef struct __PCMS_thread_info_hashdata__
{
    PCMSThreadInfoHashKey   key;
    PCMSThreadInfoStoreData data;
} PCMSThreadInfoHashData;

enum
{
    PCMSHashTableNotInitialized = HashTableUserDefinedBaseErrorCode+50,
    PCMSHashTableInvalidArgument,
    PCMSHashTableInvalidQueryIndex,
    PCMSHashTableInvalidModifyIndex,
};

enum
{
    PCMSHashQueryIndex = 1,

    PCMSHashDataModifyIndex1 = 10,
    PCMSHashDataModifyIndex2,
    
    PCMSHashResetDataIndex,

    PCMS_hash_index_inc_count_and_get_t_index,
    
    PCMS_hash_index_modify_t_index,
    PCMS_hash_index_reset_t_index
};

typedef struct __PCMS_hash_get_base_t_index_data__
{
    int t_index;
} PCMS_hash_get_t_index_data;

typedef struct __PCMS_hash_get_task_count__
{
    int count;
} PCMS_hash_get_task_count;

typedef struct __PCMS_hash_modify_t_index_data__
{
    int t_index;
} PCMS_hash_modify_t_index_data;

typedef struct __cru_hash_modify_task_count__
{
    int count;
} PCMS_hash_modify_task_count;

/* Initialize */
int InitPCMSThreadInfoHashTable();

int PCMS_hash_insert(char *msgKey, int t_index);

int PCMS_hash_delete(char *msgKey);

int PCMS_hash_get_data(char *msgKey, PCMSThreadInfoStoreData *data);

int PCMS_hash_get_t_index(char *msgKey, int *t_index);

int PCMS_hash_update_t_index(char *msgKey, int t_index);

int PCMS_hash_reset_t_index(char *msgKey, int t_index);

int PCMS_hash_update_KA_TimerInterval(char *msgKey);

#endif
