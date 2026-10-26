#include "GWMSHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"
#include "redis_api.h"

#define GWMS_DATA_HASH_BIT      16
#define GWMS_DATA_HASH_VALUE    (1<<GWMS_DATA_HASH_BIT)
#define GWMSHashTableAgingTime       (3600*18)
#define GWMSHashTablePollTime        60
#define GWMSHashTableInitTimeout     12
#define GWMSHashTableKATimeout       1800

static int GWMSHashTableIndex = -1;

static int GWMSHashValue(char *key)
{
    GWMSThreadInfoHashKey *HashKey = (GWMSThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, GWMS_DATA_HASH_VALUE);
}

static int GWMSDataMatch(char *data, char *index_data)
{
    GWMSThreadInfoHashKey *IndexData = (GWMSThreadInfoHashKey *)index_data;
    GWMSThreadInfoHashData *HashData = (GWMSThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return GWMSHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int GWMSDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    GWMSThreadInfoHashData *HashData = (GWMSThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = GWMSHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case GWMSHashQueryIndex:
            {
                GWMSThreadInfoStoreData *rData = (GWMSThreadInfoStoreData *)response;
                rData->pGWMSControl = HashData->data.pGWMSControl;
            }
            break;
        default:
            ret = GWMSHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int GWMSDataModify(char *data, int modify_id, char *modify_data)
{
    GWMSThreadInfoHashData *HashData = (GWMSThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return GWMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case GWMS_hash_index_modify_t_index:
        {
            GWMS_hash_modify_t_index_data *m_data = (GWMS_hash_modify_t_index_data *)modify_data;
            HashData->data.pGWMSControl->t_index = m_data->t_index;
            break;
        }      
        case GWMS_hash_index_reset_t_index:
        {
            GWMS_hash_modify_t_index_data *m_data = (GWMS_hash_modify_t_index_data *)modify_data;
            if(m_data->t_index < 0 || HashData->data.pGWMSControl->t_index == m_data->t_index)
            {
                /* 输入t_index<0时，强制reset，否则，如果t_index不匹配，则不重置 */
                HashData->data.pGWMSControl->t_index = -1;
            }
            break;
        }
        default:
            return GWMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int GWMSDataModifyAndGetFunc(char *data, int modify_id, char *modify_data, char *response)
{
    GWMSThreadInfoHashData *HashData = (GWMSThreadInfoHashData *)data;
    GWMSThreadInfoStoreData *mData = (GWMSThreadInfoStoreData *)modify_data;

    if (NULL == data || NULL == modify_data)
        return GWMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case GWMS_hash_index_inc_count_and_get_t_index :
        {
            GWMS_hash_get_t_index_data *resp = (GWMS_hash_get_t_index_data *)response;
            resp->t_index = HashData->data.pGWMSControl->t_index;
            HashData->data.pGWMSControl->count++;
            break;
        }

        default:
            return GWMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int GWMSDataTimeout(char *data)
{
    GWMSThreadInfoHashData *HashData = (GWMSThreadInfoHashData *)data; 
    GWMSControl *pGWMSControl = HashData->data.pGWMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pGWMSControl=%p, Timeout hash.", 
              pGWMSControl);

    if(pGWMSControl->useful)
    {
        return GWMSDistributeThreadWithLock(TASK_TYPE_TimerEvent,pGWMSControl->gatewayId,GWMS_EVENT_HASH_TIMEOUT,NULL);
    }

    return -1;
}

static void GWMSDataFree(char *data)
{
    GWMSThreadInfoHashData *HashData = (GWMSThreadInfoHashData *)data;     
    GWMSControl *pGWMSControl = HashData->data.pGWMSControl;
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: pGWMSControl=%p, Free hash.", 
          HashData->data.pGWMSControl);

    //1. 释放 通话
    GWMSCallListRelease(&pGWMSControl->callData.callList);

    // 删除redis信息
    fxRedisCacheChannelDataRemove(REDIS_DB_GWMS_MQ, pGWMSControl->gatewayId);
    
    FX_FREE(HashData->data.pGWMSControl);    
    return;
}

/* Initialize */
int InitGWMSThreadInfoHashTable()
{
    HashEntryCallBack GWMSHashCallBack;
    int ret = HashTableNoError;

    GWMSHashCallBack.hash_value_func = &GWMSHashValue;
    GWMSHashCallBack.data_match_func = &GWMSDataMatch;
    GWMSHashCallBack.data_free_func = &GWMSDataFree;
    GWMSHashCallBack.data_query_func = &GWMSDataQuery;
    GWMSHashCallBack.data_modify_func = &GWMSDataModify;
    GWMSHashCallBack.modify_and_get_func = &GWMSDataModifyAndGetFunc;
    GWMSHashCallBack.timer_func = &GWMSDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&GWMSHashCallBack, GWMS_DATA_HASH_BIT,
                           sizeof(GWMSThreadInfoHashData), GWMSHashTableAgingTime,
                           &GWMSHashTableIndex, GWMSHashTablePollTime);

    return ret;
}

/* CRUD */
int GWMS_hash_insert(char *msgKey, int t_index)
{
    GWMSThreadInfoHashData Data;

    if (NULL == msgKey)
        return GWMSHashTableInvalidArgument;

    if (GWMSHashTableIndex < 0)
        return GWMSHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pGWMSControl = (GWMSControl *)malloc(sizeof(GWMSControl));
    memset(Data.data.pGWMSControl, 0x0, sizeof(GWMSControl));
    Data.data.pGWMSControl->t_index = t_index;
    Data.data.pGWMSControl->count = 1;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "Insert Hash: use pGWMSControl=%p, Insert hash.", 
          Data.data.pGWMSControl);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(GWMSHashTableIndex,
                                               (char *)&Data.key, 
                                               GWMSHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int GWMS_hash_delete(char *msgKey)
{
    GWMSThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(GWMSHashTableIndex, (char *)&key, (char *)&key);
}

int GWMS_hash_get_data(char *msgKey, GWMSThreadInfoStoreData *data)
{
    int ret = 0;
    GWMSThreadInfoHashKey HashKey;
    GWMSThreadInfoStoreData response;

    if (GWMSHashTableIndex < 0)
        return GWMSHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return GWMSHashTableInvalidArgument;

    memset(data, 0, sizeof(GWMSThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(GWMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, GWMSHashTableKATimeout,
                                    GWMSHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(GWMSThreadInfoStoreData));
    }
    return ret;
}

int GWMS_hash_get_t_index(char *msgKey, int *t_index)
{
    GWMS_hash_get_t_index_data response = {0};
    GWMSThreadInfoHashKey HashKey;
    int ret;

    if (GWMSHashTableIndex < 0)
        return GWMSHashTableNotInitialized;
    if(NULL == t_index)
        return GWMSHashTableInvalidArgument;

    strcpy(HashKey.msgKey, msgKey);
    response.t_index = -1;

    ret = ModifyHashTableAndGet(GWMSHashTableIndex,
                                (char *)&HashKey, (char *)&HashKey,
                                GWMS_hash_index_inc_count_and_get_t_index,
                                (char *)&HashKey, (char *)&response);

    if(ret == HashTableNoError)
    {
        *t_index = response.t_index;
    }

    return ret;
}

int GWMS_hash_update_t_index(char *msgKey, int t_index)
{
    GWMSThreadInfoHashKey HashKey;
    GWMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(GWMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               GWMS_hash_index_modify_t_index, (char *)&m_data);
    
}

int GWMS_hash_reset_t_index(char *msgKey, int t_index)
{
    GWMSThreadInfoHashKey HashKey;
    GWMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(GWMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               GWMS_hash_index_reset_t_index, (char *)&m_data);
}

int GWMS_hash_update_KA_TimerInterval(char *msgKey)
{
    GWMSThreadInfoHashKey HashKey;

    strcpy(HashKey.msgKey, msgKey);
    return ModifyTimerInterval(GWMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, GWMSHashTableKATimeout);
}

