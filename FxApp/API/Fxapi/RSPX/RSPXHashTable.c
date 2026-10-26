#include "RSPXHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"

#define RSPX_DATA_HASH_BIT      16
#define RSPX_DATA_HASH_VALUE    (1<<RSPX_DATA_HASH_BIT)
#define RSPXHashTableAgingTime       (3600*18)
#define RSPXHashTablePollTime        60
#define RSPXHashTableInitTimeout     32
#define RSPXHashTableKATimeout       1800

static int RSPXHashTableIndex = -1;

static int RSPXHashValue(char *key)
{
    RSPXThreadInfoHashKey *HashKey = (RSPXThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, RSPX_DATA_HASH_VALUE);
}

static int RSPXDataMatch(char *data, char *index_data)
{
    RSPXThreadInfoHashKey *IndexData = (RSPXThreadInfoHashKey *)index_data;
    RSPXThreadInfoHashData *HashData = (RSPXThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return RSPXHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int RSPXDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    RSPXThreadInfoHashData *HashData = (RSPXThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = RSPXHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case RSPXHashQueryIndex:
            {
                RSPXThreadInfoStoreData *rData = (RSPXThreadInfoStoreData *)response;
                rData->pRSPXControl = HashData->data.pRSPXControl;
            }
            break;
        default:
            ret = RSPXHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int RSPXDataModify(char *data, int modify_id, char *modify_data)
{
    RSPXThreadInfoHashData *HashData = (RSPXThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return RSPXHashTableInvalidArgument;

    switch(modify_id)
    {
        case RSPX_hash_index_modify_t_index:
        {
            RSPX_hash_modify_t_index_data *m_data = (RSPX_hash_modify_t_index_data *)modify_data;
            HashData->data.pRSPXControl->t_index = m_data->t_index;
            break;
        }      
        case RSPX_hash_index_reset_t_index:
        {
            RSPX_hash_modify_t_index_data *m_data = (RSPX_hash_modify_t_index_data *)modify_data;
            if(m_data->t_index < 0 || HashData->data.pRSPXControl->t_index == m_data->t_index)
            {
                /* 输入t_index<0时，强制reset，否则，如果t_index不匹配，则不重置 */
                HashData->data.pRSPXControl->t_index = -1;
            }
            break;
        }
        default:
            return RSPXHashTableInvalidModifyIndex;
    }
    return 0;
}

static int RSPXDataModifyAndGetFunc(char *data, int modify_id, char *modify_data, char *response)
{
    RSPXThreadInfoHashData *HashData = (RSPXThreadInfoHashData *)data;
    RSPXThreadInfoStoreData *mData = (RSPXThreadInfoStoreData *)modify_data;

    if (NULL == data || NULL == modify_data)
        return RSPXHashTableInvalidArgument;

    switch(modify_id)
    {
        case RSPX_hash_index_inc_count_and_get_t_index :
        {
            RSPX_hash_get_t_index_data *resp = (RSPX_hash_get_t_index_data *)response;
            resp->t_index = HashData->data.pRSPXControl->t_index;
            HashData->data.pRSPXControl->count++;
            break;
        }

        default:
            return RSPXHashTableInvalidModifyIndex;
    }
    return 0;
}

static int RSPXDataTimeout(char *data)
{
    RSPXThreadInfoHashData *HashData = (RSPXThreadInfoHashData *)data; 
    RSPXControl *pRSPXControl = HashData->data.pRSPXControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pRSPXControl=%p, Timeout hash.", 
              pRSPXControl);
    return -1;
}

static void RSPXDataFree(char *data)
{
    RSPXThreadInfoHashData *HashData = (RSPXThreadInfoHashData *)data; 
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: pRSPXControl=%p, Free hash.", 
          HashData->data.pRSPXControl);
    FX_FREE(HashData->data.pRSPXControl);  
    return;
}

/* Initialize */
int InitRSPXThreadInfoHashTable()
{
    HashEntryCallBack RSPXHashCallBack;
    int ret = HashTableNoError;

    RSPXHashCallBack.hash_value_func = &RSPXHashValue;
    RSPXHashCallBack.data_match_func = &RSPXDataMatch;
    RSPXHashCallBack.data_free_func = &RSPXDataFree;
    RSPXHashCallBack.data_query_func = &RSPXDataQuery;
    RSPXHashCallBack.data_modify_func = &RSPXDataModify;
    RSPXHashCallBack.modify_and_get_func = &RSPXDataModifyAndGetFunc;
    RSPXHashCallBack.timer_func = &RSPXDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&RSPXHashCallBack, RSPX_DATA_HASH_BIT,
                           sizeof(RSPXThreadInfoHashData), RSPXHashTableAgingTime,
                           &RSPXHashTableIndex, RSPXHashTablePollTime);

    return ret;
}

/* CRUD */
int RSPX_hash_insert(char *msgKey, int t_index)
{
    RSPXThreadInfoHashData Data;

    if (NULL == msgKey)
        return RSPXHashTableInvalidArgument;

    if (RSPXHashTableIndex < 0)
        return RSPXHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pRSPXControl = (RSPXControl *)malloc(sizeof(RSPXControl));
    memset(Data.data.pRSPXControl, 0x0, sizeof(RSPXControl));
    Data.data.pRSPXControl->t_index = t_index;
    Data.data.pRSPXControl->count = 1;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "Insert Hash: use pRSPXControl=%p, Insert hash.", 
          Data.data.pRSPXControl);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(RSPXHashTableIndex,
                                               (char *)&Data.key, 
                                               RSPXHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int RSPX_hash_delete(char *msgKey)
{
    RSPXThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(RSPXHashTableIndex, (char *)&key, (char *)&key);
}

int RSPX_hash_get_data(char *msgKey, RSPXThreadInfoStoreData *data)
{
    int ret = 0;
    RSPXThreadInfoHashKey HashKey;
    RSPXThreadInfoStoreData response;

    if (RSPXHashTableIndex < 0)
        return RSPXHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return RSPXHashTableInvalidArgument;

    memset(data, 0, sizeof(RSPXThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeFromHashTable(RSPXHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                                                    RSPXHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(RSPXThreadInfoStoreData));
    }
    return ret;
}

int RSPX_hash_get_t_index(char *msgKey, int *t_index)
{
    RSPX_hash_get_t_index_data response = {0};
    RSPXThreadInfoHashKey HashKey;
    int ret;

    if (RSPXHashTableIndex < 0)
        return RSPXHashTableNotInitialized;
    if(NULL == t_index)
        return RSPXHashTableInvalidArgument;

    strcpy(HashKey.msgKey, msgKey);
    response.t_index = -1;

    ret = ModifyHashTableAndGet(RSPXHashTableIndex,
                                (char *)&HashKey, (char *)&HashKey,
                                RSPX_hash_index_inc_count_and_get_t_index,
                                (char *)&HashKey, (char *)&response);

    if(ret == HashTableNoError)
    {
        *t_index = response.t_index;
    }

    return ret;
}

int RSPX_hash_update_t_index(char *msgKey, int t_index)
{
    RSPXThreadInfoHashKey HashKey;
    RSPX_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(RSPXHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               RSPX_hash_index_modify_t_index, (char *)&m_data);
    
}

int RSPX_hash_reset_t_index(char *msgKey, int t_index)
{
    RSPXThreadInfoHashKey HashKey;
    RSPX_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(RSPXHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               RSPX_hash_index_reset_t_index, (char *)&m_data);
}

int RSPX_hash_update_KA_TimerInterval(char *msgKey)
{
    int ret = 0;
    RSPXThreadInfoHashKey HashKey;
    RSPXThreadInfoStoreData response;

    if (RSPXHashTableIndex < 0)
        return RSPXHashTableNotInitialized;
    if (NULL == msgKey)
        return RSPXHashTableInvalidArgument;

    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(RSPXHashTableIndex, (char *)&HashKey, (char *)&HashKey, RSPXHashTableKATimeout,
                                                    RSPXHashQueryIndex, NULL, (char *)&response);
}

int RSPX_hash_update_InitTimeout(char *msgKey)
{
    int ret = 0;
    RSPXThreadInfoHashKey HashKey;
    RSPXThreadInfoStoreData response;

    if (RSPXHashTableIndex < 0)
        return RSPXHashTableNotInitialized;
    if (NULL == msgKey)
        return RSPXHashTableInvalidArgument;

    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(RSPXHashTableIndex, (char *)&HashKey, (char *)&HashKey, RSPXHashTableInitTimeout,
                                                    RSPXHashQueryIndex, NULL, (char *)&response);  
}

