#include "PXMSHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"

#define PXMS_DATA_HASH_BIT      16
#define PXMS_DATA_HASH_VALUE    (1<<PXMS_DATA_HASH_BIT)
#define PXMSHashTableAgingTime       (3600*18)
#define PXMSHashTablePollTime        60
#define PXMSHashTableInitTimeout     32

static int PXMSHashTableIndex = -1;

static int PXMSHashValue(char *key)
{
    PXMSThreadInfoHashKey *HashKey = (PXMSThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, PXMS_DATA_HASH_VALUE);
}

static int PXMSDataMatch(char *data, char *index_data)
{
    PXMSThreadInfoHashKey *IndexData = (PXMSThreadInfoHashKey *)index_data;
    PXMSThreadInfoHashData *HashData = (PXMSThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return PXMSHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int PXMSDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    PXMSThreadInfoHashData *HashData = (PXMSThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = PXMSHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case PXMSHashQueryIndex:
            {
                PXMSThreadInfoStoreData *rData = (PXMSThreadInfoStoreData *)response;
                rData->pPXMSControl = HashData->data.pPXMSControl;
            }
            break;
        default:
            ret = PXMSHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int PXMSDataModify(char *data, int modify_id, char *modify_data)
{
    PXMSThreadInfoHashData *HashData = (PXMSThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return PXMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case PXMS_hash_index_modify_t_index:
        {
            PXMS_hash_modify_t_index_data *m_data = (PXMS_hash_modify_t_index_data *)modify_data;
            HashData->data.pPXMSControl->t_index = m_data->t_index;
            break;
        }      
        case PXMS_hash_index_reset_t_index:
        {
            PXMS_hash_modify_t_index_data *m_data = (PXMS_hash_modify_t_index_data *)modify_data;
            if(m_data->t_index < 0 || HashData->data.pPXMSControl->t_index == m_data->t_index)
            {
                /* 输入t_index<0时，强制reset，否则，如果t_index不匹配，则不重置 */
                HashData->data.pPXMSControl->t_index = -1;
            }
            break;
        }
        default:
            return PXMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int PXMSDataModifyAndGetFunc(char *data, int modify_id, char *modify_data, char *response)
{
    PXMSThreadInfoHashData *HashData = (PXMSThreadInfoHashData *)data;
    PXMSThreadInfoStoreData *mData = (PXMSThreadInfoStoreData *)modify_data;

    if (NULL == data || NULL == modify_data)
        return PXMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case PXMS_hash_index_inc_count_and_get_t_index :
        {
            PXMS_hash_get_t_index_data *resp = (PXMS_hash_get_t_index_data *)response;
            resp->t_index = HashData->data.pPXMSControl->t_index;
            HashData->data.pPXMSControl->count++;
            break;
        }

        default:
            return PXMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int PXMSDataTimeout(char *data)
{
    PXMSThreadInfoHashData *HashData = (PXMSThreadInfoHashData *)data; 
    PXMSControl *pPXMSControl = HashData->data.pPXMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pPXMSControl=%p, Timeout hash.", 
              pPXMSControl);
    return -1;
}

static void PXMSDataFree(char *data)
{
    PXMSThreadInfoHashData *HashData = (PXMSThreadInfoHashData *)data; 
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: pPXMSControl=%p, Free hash.", 
          HashData->data.pPXMSControl);
    FX_FREE(HashData->data.pPXMSControl);  
    return;
}

/* Initialize */
int InitPXMSThreadInfoHashTable()
{
    HashEntryCallBack PXMSHashCallBack;
    int ret = HashTableNoError;

    PXMSHashCallBack.hash_value_func = &PXMSHashValue;
    PXMSHashCallBack.data_match_func = &PXMSDataMatch;
    PXMSHashCallBack.data_free_func = &PXMSDataFree;
    PXMSHashCallBack.data_query_func = &PXMSDataQuery;
    PXMSHashCallBack.data_modify_func = &PXMSDataModify;
    PXMSHashCallBack.modify_and_get_func = &PXMSDataModifyAndGetFunc;
    PXMSHashCallBack.timer_func = &PXMSDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&PXMSHashCallBack, PXMS_DATA_HASH_BIT,
                           sizeof(PXMSThreadInfoHashData), PXMSHashTableAgingTime,
                           &PXMSHashTableIndex, PXMSHashTablePollTime);

    return ret;
}

/* CRUD */
int PXMS_hash_insert(char *msgKey, int t_index)
{
    PXMSThreadInfoHashData Data;

    if (NULL == msgKey)
        return PXMSHashTableInvalidArgument;

    if (PXMSHashTableIndex < 0)
        return PXMSHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pPXMSControl = (PXMSControl *)malloc(sizeof(PXMSControl));
    memset(Data.data.pPXMSControl, 0x0, sizeof(PXMSControl));
    Data.data.pPXMSControl->t_index = t_index;
    Data.data.pPXMSControl->count = 1;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "Insert Hash: use pPXMSControl=%p, Insert hash.", 
          Data.data.pPXMSControl);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(PXMSHashTableIndex,
                                               (char *)&Data.key, 
                                               PXMSHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int PXMS_hash_delete(char *msgKey)
{
    PXMSThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(PXMSHashTableIndex, (char *)&key, (char *)&key);
}

int PXMS_hash_get_data(char *msgKey, PXMSThreadInfoStoreData *data)
{
    int ret = 0;
    PXMSThreadInfoHashKey HashKey;
    PXMSThreadInfoStoreData response;

    if (PXMSHashTableIndex < 0)
        return PXMSHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return PXMSHashTableInvalidArgument;

    memset(data, 0, sizeof(PXMSThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeFromHashTable(PXMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                                                    PXMSHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(PXMSThreadInfoStoreData));
    }
    return ret;
}

int PXMS_hash_get_t_index(char *msgKey, int *t_index)
{
    PXMS_hash_get_t_index_data response = {0};
    PXMSThreadInfoHashKey HashKey;
    int ret;

    if (PXMSHashTableIndex < 0)
        return PXMSHashTableNotInitialized;
    if(NULL == t_index)
        return PXMSHashTableInvalidArgument;

    strcpy(HashKey.msgKey, msgKey);
    response.t_index = -1;

    ret = ModifyHashTableAndGet(PXMSHashTableIndex,
                                (char *)&HashKey, (char *)&HashKey,
                                PXMS_hash_index_inc_count_and_get_t_index,
                                (char *)&HashKey, (char *)&response);

    if(ret == HashTableNoError)
    {
        *t_index = response.t_index;
    }

    return ret;
}

int PXMS_hash_update_t_index(char *msgKey, int t_index)
{
    PXMSThreadInfoHashKey HashKey;
    PXMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(PXMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               PXMS_hash_index_modify_t_index, (char *)&m_data);
    
}

int PXMS_hash_reset_t_index(char *msgKey, int t_index)
{
    PXMSThreadInfoHashKey HashKey;
    PXMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(PXMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               PXMS_hash_index_reset_t_index, (char *)&m_data);
}

int PXMS_hash_update_KA_TimerInterval(char *msgKey, int kaTimeout)
{
    int ret = 0;
    PXMSThreadInfoHashKey HashKey;
    PXMSThreadInfoStoreData response;

    if (PXMSHashTableIndex < 0)
        return PXMSHashTableNotInitialized;
    if (NULL == msgKey)
        return PXMSHashTableInvalidArgument;

    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(PXMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, kaTimeout,
                                                    PXMSHashQueryIndex, NULL, (char *)&response);
}

int PXMS_hash_update_InitTimeout(char *msgKey)
{
    int ret = 0;
    PXMSThreadInfoHashKey HashKey;
    PXMSThreadInfoStoreData response;

    if (PXMSHashTableIndex < 0)
        return PXMSHashTableNotInitialized;
    if (NULL == msgKey)
        return PXMSHashTableInvalidArgument;

    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(PXMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, PXMSHashTableInitTimeout,
                                                    PXMSHashQueryIndex, NULL, (char *)&response);  
}

