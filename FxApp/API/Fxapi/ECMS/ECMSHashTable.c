#include "ECMSHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"
#include "redis_api.h"

#define ECMS_DATA_HASH_BIT      16
#define ECMS_DATA_HASH_VALUE    (1<<ECMS_DATA_HASH_BIT)
#define ECMSHashTableAgingTime       (3600*18)
#define ECMSHashTablePollTime        60
#define ECMSHashTableInitTimeout     12
#define ECMSHashTableKATimeout       1800

static int ECMSHashTableIndex = -1;

static int ECMSHashValue(char *key)
{
    ECMSThreadInfoHashKey *HashKey = (ECMSThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, ECMS_DATA_HASH_VALUE);
}

static int ECMSDataMatch(char *data, char *index_data)
{
    ECMSThreadInfoHashKey *IndexData = (ECMSThreadInfoHashKey *)index_data;
    ECMSThreadInfoHashData *HashData = (ECMSThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return ECMSHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int ECMSDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    ECMSThreadInfoHashData *HashData = (ECMSThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = ECMSHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case ECMSHashQueryIndex:
            {
                ECMSThreadInfoStoreData *rData = (ECMSThreadInfoStoreData *)response;
                rData->pECMSControl = HashData->data.pECMSControl;
            }
            break;
        default:
            ret = ECMSHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int ECMSDataModify(char *data, int modify_id, char *modify_data)
{
    ECMSThreadInfoHashData *HashData = (ECMSThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return ECMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case ECMS_hash_index_modify_t_index:
        {
            ECMS_hash_modify_t_index_data *m_data = (ECMS_hash_modify_t_index_data *)modify_data;
            HashData->data.pECMSControl->t_index = m_data->t_index;
            break;
        }      
        case ECMS_hash_index_reset_t_index:
        {
            ECMS_hash_modify_t_index_data *m_data = (ECMS_hash_modify_t_index_data *)modify_data;
            if(m_data->t_index < 0 || HashData->data.pECMSControl->t_index == m_data->t_index)
            {
                /* 输入t_index<0时，强制reset，否则，如果t_index不匹配，则不重置 */
                HashData->data.pECMSControl->t_index = -1;
            }
            break;
        }
        default:
            return ECMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int ECMSDataModifyAndGetFunc(char *data, int modify_id, char *modify_data, char *response)
{
    ECMSThreadInfoHashData *HashData = (ECMSThreadInfoHashData *)data;
    ECMSThreadInfoStoreData *mData = (ECMSThreadInfoStoreData *)modify_data;

    if (NULL == data || NULL == modify_data)
        return ECMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case ECMS_hash_index_inc_count_and_get_t_index :
        {
            ECMS_hash_get_t_index_data *resp = (ECMS_hash_get_t_index_data *)response;
            resp->t_index = HashData->data.pECMSControl->t_index;
            HashData->data.pECMSControl->count++;
            break;
        }

        default:
            return ECMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int ECMSDataTimeout(char *data)
{
    ECMSThreadInfoHashData *HashData = (ECMSThreadInfoHashData *)data; 
    ECMSControl *pECMSControl = HashData->data.pECMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pECMSControl=%p, Timeout hash.", 
              pECMSControl);

    if(pECMSControl->useful)
    {
        return ECMSDistributeThreadWithLock(TASK_TYPE_TimerEvent,pECMSControl->ecId,ECMS_EVENT_HASH_TIMEOUT,NULL);
    }

    return -1;
}

static void ECMSDataFree(char *data)
{
    ECMSThreadInfoHashData *HashData = (ECMSThreadInfoHashData *)data;     
    ECMSControl *pECMSControl = HashData->data.pECMSControl;
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: pECMSControl=%p, Free hash.", 
          HashData->data.pECMSControl);

    // 删除redis信息
    fxRedisCacheChannelDataRemove(REDIS_DB_ECMS_MQ, pECMSControl->ecId);
    
    FX_FREE(HashData->data.pECMSControl);    
    return;
}

/* Initialize */
int InitECMSThreadInfoHashTable()
{
    HashEntryCallBack ECMSHashCallBack;
    int ret = HashTableNoError;

    ECMSHashCallBack.hash_value_func = &ECMSHashValue;
    ECMSHashCallBack.data_match_func = &ECMSDataMatch;
    ECMSHashCallBack.data_free_func = &ECMSDataFree;
    ECMSHashCallBack.data_query_func = &ECMSDataQuery;
    ECMSHashCallBack.data_modify_func = &ECMSDataModify;
    ECMSHashCallBack.modify_and_get_func = &ECMSDataModifyAndGetFunc;
    ECMSHashCallBack.timer_func = &ECMSDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&ECMSHashCallBack, ECMS_DATA_HASH_BIT,
                           sizeof(ECMSThreadInfoHashData), ECMSHashTableAgingTime,
                           &ECMSHashTableIndex, ECMSHashTablePollTime);

    return ret;
}

/* CRUD */
int ECMS_hash_insert(char *msgKey, int t_index)
{
    ECMSThreadInfoHashData Data;

    if (NULL == msgKey)
        return ECMSHashTableInvalidArgument;

    if (ECMSHashTableIndex < 0)
        return ECMSHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pECMSControl = (ECMSControl *)malloc(sizeof(ECMSControl));
    memset(Data.data.pECMSControl, 0x0, sizeof(ECMSControl));
    Data.data.pECMSControl->t_index = t_index;
    Data.data.pECMSControl->count = 1;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "Insert Hash: use pECMSControl=%p, Insert hash.", 
          Data.data.pECMSControl);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(ECMSHashTableIndex,
                                               (char *)&Data.key, 
                                               ECMSHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int ECMS_hash_delete(char *msgKey)
{
    ECMSThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(ECMSHashTableIndex, (char *)&key, (char *)&key);
}

int ECMS_hash_get_data(char *msgKey, ECMSThreadInfoStoreData *data)
{
    int ret = 0;
    ECMSThreadInfoHashKey HashKey;
    ECMSThreadInfoStoreData response;

    if (ECMSHashTableIndex < 0)
        return ECMSHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return ECMSHashTableInvalidArgument;

    memset(data, 0, sizeof(ECMSThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(ECMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, ECMSHashTableKATimeout,
                                    ECMSHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(ECMSThreadInfoStoreData));
    }
    return ret;
}

int ECMS_hash_get_t_index(char *msgKey, int *t_index)
{
    ECMS_hash_get_t_index_data response = {0};
    ECMSThreadInfoHashKey HashKey;
    int ret;

    if (ECMSHashTableIndex < 0)
        return ECMSHashTableNotInitialized;
    if(NULL == t_index)
        return ECMSHashTableInvalidArgument;

    strcpy(HashKey.msgKey, msgKey);
    response.t_index = -1;

    ret = ModifyHashTableAndGet(ECMSHashTableIndex,
                                (char *)&HashKey, (char *)&HashKey,
                                ECMS_hash_index_inc_count_and_get_t_index,
                                (char *)&HashKey, (char *)&response);

    if(ret == HashTableNoError)
    {
        *t_index = response.t_index;
    }

    return ret;
}

int ECMS_hash_update_t_index(char *msgKey, int t_index)
{
    ECMSThreadInfoHashKey HashKey;
    ECMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(ECMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               ECMS_hash_index_modify_t_index, (char *)&m_data);
    
}

int ECMS_hash_reset_t_index(char *msgKey, int t_index)
{
    ECMSThreadInfoHashKey HashKey;
    ECMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(ECMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               ECMS_hash_index_reset_t_index, (char *)&m_data);
}

int ECMS_hash_update_KA_TimerInterval(char *msgKey)
{
    ECMSThreadInfoHashKey HashKey;

    strcpy(HashKey.msgKey, msgKey);
    return ModifyTimerInterval(ECMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, ECMSHashTableKATimeout);
}

