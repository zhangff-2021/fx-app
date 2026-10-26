#include "ACMSHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"
#include "redis_api.h"

#define ACMS_DATA_HASH_BIT      16
#define ACMS_DATA_HASH_VALUE    (1<<ACMS_DATA_HASH_BIT)
#define ACMSHashTableAgingTime       (3600*18)
#define ACMSHashTablePollTime        60
#define ACMSHashTableInitTimeout     12
#define ACMSHashTableKATimeout       1800

static int ACMSHashTableIndex = -1;

static int ACMSHashValue(char *key)
{
    ACMSThreadInfoHashKey *HashKey = (ACMSThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, ACMS_DATA_HASH_VALUE);
}

static int ACMSDataMatch(char *data, char *index_data)
{
    ACMSThreadInfoHashKey *IndexData = (ACMSThreadInfoHashKey *)index_data;
    ACMSThreadInfoHashData *HashData = (ACMSThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return ACMSHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int ACMSDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    ACMSThreadInfoHashData *HashData = (ACMSThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = ACMSHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case ACMSHashQueryIndex:
            {
                ACMSThreadInfoStoreData *rData = (ACMSThreadInfoStoreData *)response;
                rData->pACMSControl = HashData->data.pACMSControl;
            }
            break;
        default:
            ret = ACMSHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int ACMSDataModify(char *data, int modify_id, char *modify_data)
{
    ACMSThreadInfoHashData *HashData = (ACMSThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return ACMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case ACMS_hash_index_modify_t_index:
        {
            ACMS_hash_modify_t_index_data *m_data = (ACMS_hash_modify_t_index_data *)modify_data;
            HashData->data.pACMSControl->t_index = m_data->t_index;
            break;
        }      
        case ACMS_hash_index_reset_t_index:
        {
            ACMS_hash_modify_t_index_data *m_data = (ACMS_hash_modify_t_index_data *)modify_data;
            if(m_data->t_index < 0 || HashData->data.pACMSControl->t_index == m_data->t_index)
            {
                /* 输入t_index<0时，强制reset，否则，如果t_index不匹配，则不重置 */
                HashData->data.pACMSControl->t_index = -1;
            }
            break;
        }
        default:
            return ACMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int ACMSDataModifyAndGetFunc(char *data, int modify_id, char *modify_data, char *response)
{
    ACMSThreadInfoHashData *HashData = (ACMSThreadInfoHashData *)data;
    ACMSThreadInfoStoreData *mData = (ACMSThreadInfoStoreData *)modify_data;

    if (NULL == data || NULL == modify_data)
        return ACMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case ACMS_hash_index_inc_count_and_get_t_index :
        {
            ACMS_hash_get_t_index_data *resp = (ACMS_hash_get_t_index_data *)response;
            resp->t_index = HashData->data.pACMSControl->t_index;
            HashData->data.pACMSControl->count++;
            break;
        }

        default:
            return ACMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int ACMSDataTimeout(char *data)
{
    ACMSThreadInfoHashData *HashData = (ACMSThreadInfoHashData *)data; 
    ACMSControl *pACMSControl = HashData->data.pACMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pACMSControl=%p, Timeout hash.", 
              pACMSControl);

    if(pACMSControl->useful)
    {
        return ACMSDistributeThreadWithLock(TASK_TYPE_TimerEvent,pACMSControl->accNumber,ACMS_EVENT_HASH_TIMEOUT,NULL);
    }

    return -1;
}

static void ACMSDataFree(char *data)
{
    ACMSThreadInfoHashData *HashData = (ACMSThreadInfoHashData *)data;    
    ACMSControl *pACMSControl = HashData->data.pACMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: pACMSControl=%p, Free hash.", 
          HashData->data.pACMSControl);

    // 閲婃斁娉ㄥ唽
    FX_FREE(pACMSControl->regsData);

    // 閲婃斁閫氳瘽
    FX_FREE(pACMSControl->callData);

    // 鍒犻櫎redis淇℃伅
    fxRedisCacheChannelDataRemove(REDIS_DB_ACMS_MQ, pACMSControl->accNumber);

    
    FX_FREE(HashData->data.pACMSControl);  
    return;
}

/* Initialize */
int InitACMSThreadInfoHashTable()
{
    HashEntryCallBack ACMSHashCallBack;
    int ret = HashTableNoError;

    ACMSHashCallBack.hash_value_func = &ACMSHashValue;
    ACMSHashCallBack.data_match_func = &ACMSDataMatch;
    ACMSHashCallBack.data_free_func = &ACMSDataFree;
    ACMSHashCallBack.data_query_func = &ACMSDataQuery;
    ACMSHashCallBack.data_modify_func = &ACMSDataModify;
    ACMSHashCallBack.modify_and_get_func = &ACMSDataModifyAndGetFunc;
    ACMSHashCallBack.timer_func = &ACMSDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&ACMSHashCallBack, ACMS_DATA_HASH_BIT,
                           sizeof(ACMSThreadInfoHashData), ACMSHashTableAgingTime,
                           &ACMSHashTableIndex, ACMSHashTablePollTime);

    return ret;
}

/* CRUD */
int ACMS_hash_insert(char *msgKey, int t_index)
{
    ACMSThreadInfoHashData Data;

    if (NULL == msgKey)
        return ACMSHashTableInvalidArgument;

    if (ACMSHashTableIndex < 0)
        return ACMSHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pACMSControl = (ACMSControl *)malloc(sizeof(ACMSControl));
    memset(Data.data.pACMSControl, 0x0, sizeof(ACMSControl));
    Data.data.pACMSControl->t_index = t_index;
    Data.data.pACMSControl->count = 1;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "Insert Hash: use pACMSControl=%p, Insert hash.", 
          Data.data.pACMSControl);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(ACMSHashTableIndex,
                                               (char *)&Data.key, 
                                               ACMSHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int ACMS_hash_delete(char *msgKey)
{
    ACMSThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(ACMSHashTableIndex, (char *)&key, (char *)&key);
}

int ACMS_hash_get_data(char *msgKey, ACMSThreadInfoStoreData *data)
{
    int ret = 0;
    ACMSThreadInfoHashKey HashKey;
    ACMSThreadInfoStoreData response;

    if (ACMSHashTableIndex < 0)
        return ACMSHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return ACMSHashTableInvalidArgument;

    memset(data, 0, sizeof(ACMSThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(ACMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, ACMSHashTableKATimeout,
                                    ACMSHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(ACMSThreadInfoStoreData));
    }
    return ret;
}

int ACMS_hash_get_t_index(char *msgKey, int *t_index)
{
    ACMS_hash_get_t_index_data response = {0};
    ACMSThreadInfoHashKey HashKey;
    int ret;

    if (ACMSHashTableIndex < 0)
        return ACMSHashTableNotInitialized;
    if(NULL == t_index)
        return ACMSHashTableInvalidArgument;

    strcpy(HashKey.msgKey, msgKey);
    response.t_index = -1;

    ret = ModifyHashTableAndGet(ACMSHashTableIndex,
                                (char *)&HashKey, (char *)&HashKey,
                                ACMS_hash_index_inc_count_and_get_t_index,
                                (char *)&HashKey, (char *)&response);

    if(ret == HashTableNoError)
    {
        *t_index = response.t_index;
    }

    return ret;
}

int ACMS_hash_update_t_index(char *msgKey, int t_index)
{
    ACMSThreadInfoHashKey HashKey;
    ACMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(ACMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               ACMS_hash_index_modify_t_index, (char *)&m_data);
    
}

int ACMS_hash_reset_t_index(char *msgKey, int t_index)
{
    ACMSThreadInfoHashKey HashKey;
    ACMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(ACMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               ACMS_hash_index_reset_t_index, (char *)&m_data);
}

int ACMS_hash_update_KA_TimerInterval(char *msgKey)
{
    ACMSThreadInfoHashKey HashKey;

    strcpy(HashKey.msgKey, msgKey);
    return ModifyTimerInterval(ACMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, ACMSHashTableKATimeout);
}

