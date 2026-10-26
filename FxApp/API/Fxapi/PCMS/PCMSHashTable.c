#include "PCMSHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"
#include "redis_api.h"

#define PCMS_DATA_HASH_BIT      16
#define PCMS_DATA_HASH_VALUE    (1<<PCMS_DATA_HASH_BIT)
#define PCMSHashTableAgingTime       (3600*18)
#define PCMSHashTablePollTime        60
#define PCMSHashTableInitTimeout     12
#define PCMSHashTableKATimeout       1800

static int PCMSHashTableIndex = -1;

static int PCMSHashValue(char *key)
{
    PCMSThreadInfoHashKey *HashKey = (PCMSThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, PCMS_DATA_HASH_VALUE);
}

static int PCMSDataMatch(char *data, char *index_data)
{
    PCMSThreadInfoHashKey *IndexData = (PCMSThreadInfoHashKey *)index_data;
    PCMSThreadInfoHashData *HashData = (PCMSThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return PCMSHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int PCMSDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    PCMSThreadInfoHashData *HashData = (PCMSThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = PCMSHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case PCMSHashQueryIndex:
            {
                PCMSThreadInfoStoreData *rData = (PCMSThreadInfoStoreData *)response;
                rData->pPCMSControl = HashData->data.pPCMSControl;
            }
            break;
        default:
            ret = PCMSHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int PCMSDataModify(char *data, int modify_id, char *modify_data)
{
    PCMSThreadInfoHashData *HashData = (PCMSThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return PCMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case PCMS_hash_index_modify_t_index:
        {
            PCMS_hash_modify_t_index_data *m_data = (PCMS_hash_modify_t_index_data *)modify_data;
            HashData->data.pPCMSControl->t_index = m_data->t_index;
            break;
        }      
        case PCMS_hash_index_reset_t_index:
        {
            PCMS_hash_modify_t_index_data *m_data = (PCMS_hash_modify_t_index_data *)modify_data;
            if(m_data->t_index < 0 || HashData->data.pPCMSControl->t_index == m_data->t_index)
            {
                /* 输入t_index<0时，强制reset，否则，如果t_index不匹配，则不重置 */
                HashData->data.pPCMSControl->t_index = -1;
            }
            break;
        }
        default:
            return PCMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int PCMSDataModifyAndGetFunc(char *data, int modify_id, char *modify_data, char *response)
{
    PCMSThreadInfoHashData *HashData = (PCMSThreadInfoHashData *)data;
    PCMSThreadInfoStoreData *mData = (PCMSThreadInfoStoreData *)modify_data;

    if (NULL == data || NULL == modify_data)
        return PCMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case PCMS_hash_index_inc_count_and_get_t_index :
        {
            PCMS_hash_get_t_index_data *resp = (PCMS_hash_get_t_index_data *)response;
            resp->t_index = HashData->data.pPCMSControl->t_index;
            HashData->data.pPCMSControl->count++;
            break;
        }

        default:
            return PCMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int PCMSDataTimeout(char *data)
{
    PCMSThreadInfoHashData *HashData = (PCMSThreadInfoHashData *)data; 
    PCMSControl *pPCMSControl = HashData->data.pPCMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pPCMSControl=%p, Timeout hash.", 
              pPCMSControl);

    if(pPCMSControl->useful)
    {
        return PCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent,pPCMSControl->accNumber,PCMS_EVENT_HASH_TIMEOUT,NULL);
    }

    return -1;
}

static void PCMSDataFree(char *data)
{
    PCMSThreadInfoHashData *HashData = (PCMSThreadInfoHashData *)data;    
    PCMSControl *pPCMSControl = HashData->data.pPCMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: pPCMSControl=%p, Free hash.", 
          HashData->data.pPCMSControl);

    // 閲婃斁娉ㄥ唽
    FX_FREE(pPCMSControl->regsData);

    // 鍒犻櫎redis淇℃伅
    fxRedisCacheChannelDataRemove(REDIS_DB_PCMS_MQ, pPCMSControl->accNumber);
  
    FX_FREE(HashData->data.pPCMSControl);  
    return;
}

/* Initialize */
int InitPCMSThreadInfoHashTable()
{
    HashEntryCallBack PCMSHashCallBack;
    int ret = HashTableNoError;

    PCMSHashCallBack.hash_value_func = &PCMSHashValue;
    PCMSHashCallBack.data_match_func = &PCMSDataMatch;
    PCMSHashCallBack.data_free_func = &PCMSDataFree;
    PCMSHashCallBack.data_query_func = &PCMSDataQuery;
    PCMSHashCallBack.data_modify_func = &PCMSDataModify;
    PCMSHashCallBack.modify_and_get_func = &PCMSDataModifyAndGetFunc;
    PCMSHashCallBack.timer_func = &PCMSDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&PCMSHashCallBack, PCMS_DATA_HASH_BIT,
                           sizeof(PCMSThreadInfoHashData), PCMSHashTableAgingTime,
                           &PCMSHashTableIndex, PCMSHashTablePollTime);

    return ret;
}

/* CRUD */
int PCMS_hash_insert(char *msgKey, int t_index)
{
    PCMSThreadInfoHashData Data;

    if (NULL == msgKey)
        return PCMSHashTableInvalidArgument;

    if (PCMSHashTableIndex < 0)
        return PCMSHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pPCMSControl = (PCMSControl *)malloc(sizeof(PCMSControl));
    memset(Data.data.pPCMSControl, 0x0, sizeof(PCMSControl));
    Data.data.pPCMSControl->t_index = t_index;
    Data.data.pPCMSControl->count = 1;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "Insert Hash: use pPCMSControl=%p, Insert hash.", 
          Data.data.pPCMSControl);
          
    return InsertNewEntryWithTimerIntoHashTable(PCMSHashTableIndex,
                                               (char *)&Data.key, 
                                               PCMSHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int PCMS_hash_delete(char *msgKey)
{
    PCMSThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(PCMSHashTableIndex, (char *)&key, (char *)&key);
}

int PCMS_hash_get_data(char *msgKey, PCMSThreadInfoStoreData *data)
{
    int ret = 0;
    PCMSThreadInfoHashKey HashKey;
    PCMSThreadInfoStoreData response;

    if (PCMSHashTableIndex < 0)
        return PCMSHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return PCMSHashTableInvalidArgument;

    memset(data, 0, sizeof(PCMSThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(PCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, PCMSHashTableKATimeout,
                                    PCMSHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(PCMSThreadInfoStoreData));
    }
    return ret;
}

int PCMS_hash_get_t_index(char *msgKey, int *t_index)
{
    PCMS_hash_get_t_index_data response = {0};
    PCMSThreadInfoHashKey HashKey;
    int ret;

    if (PCMSHashTableIndex < 0)
        return PCMSHashTableNotInitialized;
    if(NULL == t_index)
        return PCMSHashTableInvalidArgument;

    strcpy(HashKey.msgKey, msgKey);
    response.t_index = -1;

    ret = ModifyHashTableAndGet(PCMSHashTableIndex,
                                (char *)&HashKey, (char *)&HashKey,
                                PCMS_hash_index_inc_count_and_get_t_index,
                                (char *)&HashKey, (char *)&response);

    if(ret == HashTableNoError)
    {
        *t_index = response.t_index;
    }

    return ret;
}

int PCMS_hash_update_t_index(char *msgKey, int t_index)
{
    PCMSThreadInfoHashKey HashKey;
    PCMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(PCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               PCMS_hash_index_modify_t_index, (char *)&m_data);
    
}

int PCMS_hash_reset_t_index(char *msgKey, int t_index)
{
    PCMSThreadInfoHashKey HashKey;
    PCMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(PCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               PCMS_hash_index_reset_t_index, (char *)&m_data);
}

int PCMS_hash_update_KA_TimerInterval(char *msgKey)
{
    PCMSThreadInfoHashKey HashKey;

    strcpy(HashKey.msgKey, msgKey);
    return ModifyTimerInterval(PCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, PCMSHashTableKATimeout);
}

