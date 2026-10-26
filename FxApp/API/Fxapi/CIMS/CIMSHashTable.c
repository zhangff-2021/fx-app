#include "CIMSHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"
#include "redis_api.h"

#define CIMS_DATA_HASH_BIT      16
#define CIMS_DATA_HASH_VALUE    (1<<CIMS_DATA_HASH_BIT)
#define CIMSHashTableAgingTime       (3600*18)
#define CIMSHashTablePollTime        60
#define CIMSHashTableInitTimeout     12
#define CIMSHashTableKATimeout       1800

static int CIMSHashTableIndex = -1;

static int CIMSHashValue(char *key)
{
    CIMSThreadInfoHashKey *HashKey = (CIMSThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, CIMS_DATA_HASH_VALUE);
}

static int CIMSDataMatch(char *data, char *index_data)
{
    CIMSThreadInfoHashKey *IndexData = (CIMSThreadInfoHashKey *)index_data;
    CIMSThreadInfoHashData *HashData = (CIMSThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return CIMSHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int CIMSDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    CIMSThreadInfoHashData *HashData = (CIMSThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = CIMSHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case CIMSHashQueryIndex:
            {
                CIMSThreadInfoStoreData *rData = (CIMSThreadInfoStoreData *)response;
                rData->pCIMSControl = HashData->data.pCIMSControl;
            }
            break;
        default:
            ret = CIMSHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int CIMSDataModify(char *data, int modify_id, char *modify_data)
{
    CIMSThreadInfoHashData *HashData = (CIMSThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return CIMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case CIMS_hash_index_modify_t_index:
        {
            CIMS_hash_modify_t_index_data *m_data = (CIMS_hash_modify_t_index_data *)modify_data;
            HashData->data.pCIMSControl->t_index = m_data->t_index;
            break;
        }      
        case CIMS_hash_index_reset_t_index:
        {
            CIMS_hash_modify_t_index_data *m_data = (CIMS_hash_modify_t_index_data *)modify_data;
            if(m_data->t_index < 0 || HashData->data.pCIMSControl->t_index == m_data->t_index)
            {
                /* 输入t_index<0时，强制reset，否则，如果t_index不匹配，则不重置 */
                HashData->data.pCIMSControl->t_index = -1;
            }
            break;
        }
        default:
            return CIMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int CIMSDataModifyAndGetFunc(char *data, int modify_id, char *modify_data, char *response)
{
    CIMSThreadInfoHashData *HashData = (CIMSThreadInfoHashData *)data;
    CIMSThreadInfoStoreData *mData = (CIMSThreadInfoStoreData *)modify_data;

    if (NULL == data || NULL == modify_data)
        return CIMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case CIMS_hash_index_inc_count_and_get_t_index :
        {
            CIMS_hash_get_t_index_data *resp = (CIMS_hash_get_t_index_data *)response;
            resp->t_index = HashData->data.pCIMSControl->t_index;
            HashData->data.pCIMSControl->count++;
            break;
        }

        default:
            return CIMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int CIMSDataTimeout(char *data)
{
    CIMSThreadInfoHashData *HashData = (CIMSThreadInfoHashData *)data; 
    CIMSControl *pCIMSControl = HashData->data.pCIMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pCIMSControl=%p, Timeout hash.", 
              pCIMSControl);

    if(pCIMSControl->useful)
    {
        return CIMSDistributeThreadWithLock(TASK_TYPE_TimerEvent,pCIMSControl->sessionId,CIMS_EVENT_HASH_TIMEOUT,NULL);
    }

    return -1;
}

static void CIMSDataFree(char *data)
{
    CIMSThreadInfoHashData *HashData = (CIMSThreadInfoHashData *)data;     
    CIMSControl *pCIMSControl = HashData->data.pCIMSControl;
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: pCIMSControl=%p, Free hash.", 
          HashData->data.pCIMSControl);

    // 删除redis信息
    fxRedisCacheChannelDataRemove(REDIS_DB_CIMS_MQ, pCIMSControl->sessionId);
    
    FX_FREE(HashData->data.pCIMSControl);    
    return;
}

/* Initialize */
int InitCIMSThreadInfoHashTable()
{
    HashEntryCallBack CIMSHashCallBack;
    int ret = HashTableNoError;

    CIMSHashCallBack.hash_value_func = &CIMSHashValue;
    CIMSHashCallBack.data_match_func = &CIMSDataMatch;
    CIMSHashCallBack.data_free_func = &CIMSDataFree;
    CIMSHashCallBack.data_query_func = &CIMSDataQuery;
    CIMSHashCallBack.data_modify_func = &CIMSDataModify;
    CIMSHashCallBack.modify_and_get_func = &CIMSDataModifyAndGetFunc;
    CIMSHashCallBack.timer_func = &CIMSDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&CIMSHashCallBack, CIMS_DATA_HASH_BIT,
                           sizeof(CIMSThreadInfoHashData), CIMSHashTableAgingTime,
                           &CIMSHashTableIndex, CIMSHashTablePollTime);

    return ret;
}

/* CRUD */
int CIMS_hash_insert(char *msgKey, int t_index)
{
    CIMSThreadInfoHashData Data;

    if (NULL == msgKey)
        return CIMSHashTableInvalidArgument;

    if (CIMSHashTableIndex < 0)
        return CIMSHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pCIMSControl = (CIMSControl *)malloc(sizeof(CIMSControl));
    memset(Data.data.pCIMSControl, 0x0, sizeof(CIMSControl));
    Data.data.pCIMSControl->t_index = t_index;
    Data.data.pCIMSControl->count = 1;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "Insert Hash: use pCIMSControl=%p, Insert hash.", 
          Data.data.pCIMSControl);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(CIMSHashTableIndex,
                                               (char *)&Data.key, 
                                               CIMSHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int CIMS_hash_delete(char *msgKey)
{
    CIMSThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(CIMSHashTableIndex, (char *)&key, (char *)&key);
}

int CIMS_hash_get_data(char *msgKey, CIMSThreadInfoStoreData *data)
{
    int ret = 0;
    CIMSThreadInfoHashKey HashKey;
    CIMSThreadInfoStoreData response;

    if (CIMSHashTableIndex < 0)
        return CIMSHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return CIMSHashTableInvalidArgument;

    memset(data, 0, sizeof(CIMSThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(CIMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, CIMSHashTableKATimeout,
                                    CIMSHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(CIMSThreadInfoStoreData));
    }
    return ret;
}

int CIMS_hash_get_t_index(char *msgKey, int *t_index)
{
    CIMS_hash_get_t_index_data response = {0};
    CIMSThreadInfoHashKey HashKey;
    int ret;

    if (CIMSHashTableIndex < 0)
        return CIMSHashTableNotInitialized;
    if(NULL == t_index)
        return CIMSHashTableInvalidArgument;

    strcpy(HashKey.msgKey, msgKey);
    response.t_index = -1;

    ret = ModifyHashTableAndGet(CIMSHashTableIndex,
                                (char *)&HashKey, (char *)&HashKey,
                                CIMS_hash_index_inc_count_and_get_t_index,
                                (char *)&HashKey, (char *)&response);

    if(ret == HashTableNoError)
    {
        *t_index = response.t_index;
    }

    return ret;
}

int CIMS_hash_update_t_index(char *msgKey, int t_index)
{
    CIMSThreadInfoHashKey HashKey;
    CIMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(CIMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               CIMS_hash_index_modify_t_index, (char *)&m_data);
    
}

int CIMS_hash_reset_t_index(char *msgKey, int t_index)
{
    CIMSThreadInfoHashKey HashKey;
    CIMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(CIMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               CIMS_hash_index_reset_t_index, (char *)&m_data);
}

int CIMS_hash_update_KA_TimerInterval(char *msgKey)
{
    CIMSThreadInfoHashKey HashKey;

    strcpy(HashKey.msgKey, msgKey);
    return ModifyTimerInterval(CIMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, CIMSHashTableKATimeout);
}

