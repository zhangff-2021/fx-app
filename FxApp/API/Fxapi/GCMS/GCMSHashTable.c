#include "GCMSHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"
#include "redis_api.h"

#define GCMS_DATA_HASH_BIT      16
#define GCMS_DATA_HASH_VALUE    (1<<GCMS_DATA_HASH_BIT)
#define GCMSHashTableAgingTime       (3600*18)
#define GCMSHashTablePollTime        60
#define GCMSHashTableInitTimeout     12
#define GCMSHashTableKATimeout       1800

static int GCMSHashTableIndex = -1;

static int GCMSHashValue(char *key)
{
    GCMSThreadInfoHashKey *HashKey = (GCMSThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, GCMS_DATA_HASH_VALUE);
}

static int GCMSDataMatch(char *data, char *index_data)
{
    GCMSThreadInfoHashKey *IndexData = (GCMSThreadInfoHashKey *)index_data;
    GCMSThreadInfoHashData *HashData = (GCMSThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return GCMSHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int GCMSDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    GCMSThreadInfoHashData *HashData = (GCMSThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = GCMSHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case GCMSHashQueryIndex:
            {
                GCMSThreadInfoStoreData *rData = (GCMSThreadInfoStoreData *)response;
                rData->pGCMSControl = HashData->data.pGCMSControl;
            }
            break;
        default:
            ret = GCMSHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int GCMSDataModify(char *data, int modify_id, char *modify_data)
{
    GCMSThreadInfoHashData *HashData = (GCMSThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return GCMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case GCMS_hash_index_modify_t_index:
        {
            GCMS_hash_modify_t_index_data *m_data = (GCMS_hash_modify_t_index_data *)modify_data;
            HashData->data.pGCMSControl->t_index = m_data->t_index;
            break;
        }      
        case GCMS_hash_index_reset_t_index:
        {
            GCMS_hash_modify_t_index_data *m_data = (GCMS_hash_modify_t_index_data *)modify_data;
            if(m_data->t_index < 0 || HashData->data.pGCMSControl->t_index == m_data->t_index)
            {
                /* 输入t_index<0时，强制reset，否则，如果t_index不匹配，则不重置 */
                HashData->data.pGCMSControl->t_index = -1;
            }
            break;
        }
        default:
            return GCMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int GCMSDataModifyAndGetFunc(char *data, int modify_id, char *modify_data, char *response)
{
    GCMSThreadInfoHashData *HashData = (GCMSThreadInfoHashData *)data;
    GCMSThreadInfoStoreData *mData = (GCMSThreadInfoStoreData *)modify_data;

    if (NULL == data || NULL == modify_data)
        return GCMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case GCMS_hash_index_inc_count_and_get_t_index :
        {
            GCMS_hash_get_t_index_data *resp = (GCMS_hash_get_t_index_data *)response;
            resp->t_index = HashData->data.pGCMSControl->t_index;
            HashData->data.pGCMSControl->count++;
            break;
        }

        default:
            return GCMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int GCMSDataTimeout(char *data)
{
    GCMSThreadInfoHashData *HashData = (GCMSThreadInfoHashData *)data; 
    GCMSControl *pGCMSControl = HashData->data.pGCMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pGCMSControl=%p, Timeout hash.", 
              pGCMSControl);

    if(pGCMSControl->useful)
    {
        return GCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent,pGCMSControl->groupId,GCMS_EVENT_HASH_TIMEOUT,NULL);
    }

    return -1;
}

static void GCMSDataFree(char *data)
{
    GCMSThreadInfoHashData *HashData = (GCMSThreadInfoHashData *)data;     
    GCMSControl *pGCMSControl = HashData->data.pGCMSControl;
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: pGCMSControl=%p, Free hash.", 
          HashData->data.pGCMSControl);

    //1. 释放 通话
    GCMSCallListRelease(pGCMSControl, &pGCMSControl->callData.startList);
    GCMSCallListRelease(pGCMSControl, &pGCMSControl->callData.abnormalQueueList);
    GCMSCallListRelease(pGCMSControl, &pGCMSControl->callData.vipQueueList);
    GCMSCallListRelease(pGCMSControl, &pGCMSControl->callData.normalQueueList);
    GCMSCallListRelease(pGCMSControl, &pGCMSControl->callData.transSeatLockList);
    GCMSCallListRelease(pGCMSControl, &pGCMSControl->callData.transSeatList);

    GCMSSeatListRelease(pGCMSControl, &pGCMSControl->groupData.initList);
    GCMSSeatListRelease(pGCMSControl, &pGCMSControl->groupData.freeList);
    GCMSSeatListRelease(pGCMSControl, &pGCMSControl->groupData.doLockingList);
    GCMSSeatListRelease(pGCMSControl, &pGCMSControl->groupData.notFreeList);

    // 删除redis信息
    fxRedisCacheChannelDataRemove(REDIS_DB_GCMS_MQ, pGCMSControl->groupId);
    
    FX_FREE(HashData->data.pGCMSControl);    
    return;
}

/* Initialize */
int InitGCMSThreadInfoHashTable()
{
    HashEntryCallBack GCMSHashCallBack;
    int ret = HashTableNoError;

    GCMSHashCallBack.hash_value_func = &GCMSHashValue;
    GCMSHashCallBack.data_match_func = &GCMSDataMatch;
    GCMSHashCallBack.data_free_func = &GCMSDataFree;
    GCMSHashCallBack.data_query_func = &GCMSDataQuery;
    GCMSHashCallBack.data_modify_func = &GCMSDataModify;
    GCMSHashCallBack.modify_and_get_func = &GCMSDataModifyAndGetFunc;
    GCMSHashCallBack.timer_func = &GCMSDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&GCMSHashCallBack, GCMS_DATA_HASH_BIT,
                           sizeof(GCMSThreadInfoHashData), GCMSHashTableAgingTime,
                           &GCMSHashTableIndex, GCMSHashTablePollTime);

    return ret;
}

/* CRUD */
int GCMS_hash_insert(char *msgKey, int t_index)
{
    GCMSThreadInfoHashData Data;

    if (NULL == msgKey)
        return GCMSHashTableInvalidArgument;

    if (GCMSHashTableIndex < 0)
        return GCMSHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pGCMSControl = (GCMSControl *)malloc(sizeof(GCMSControl));
    memset(Data.data.pGCMSControl, 0x0, sizeof(GCMSControl));
    Data.data.pGCMSControl->t_index = t_index;
    Data.data.pGCMSControl->count = 1;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "Insert Hash: use pGCMSControl=%p, Insert hash.", 
          Data.data.pGCMSControl);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(GCMSHashTableIndex,
                                               (char *)&Data.key, 
                                               GCMSHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int GCMS_hash_delete(char *msgKey)
{
    GCMSThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(GCMSHashTableIndex, (char *)&key, (char *)&key);
}

int GCMS_hash_get_data(char *msgKey, GCMSThreadInfoStoreData *data)
{
    int ret = 0;
    GCMSThreadInfoHashKey HashKey;
    GCMSThreadInfoStoreData response;

    if (GCMSHashTableIndex < 0)
        return GCMSHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return GCMSHashTableInvalidArgument;

    memset(data, 0, sizeof(GCMSThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(GCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, GCMSHashTableKATimeout,
                                    GCMSHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(GCMSThreadInfoStoreData));
    }
    return ret;
}

int GCMS_hash_get_t_index(char *msgKey, int *t_index)
{
    GCMS_hash_get_t_index_data response = {0};
    GCMSThreadInfoHashKey HashKey;
    int ret;

    if (GCMSHashTableIndex < 0)
        return GCMSHashTableNotInitialized;
    if(NULL == t_index)
        return GCMSHashTableInvalidArgument;

    strcpy(HashKey.msgKey, msgKey);
    response.t_index = -1;

    ret = ModifyHashTableAndGet(GCMSHashTableIndex,
                                (char *)&HashKey, (char *)&HashKey,
                                GCMS_hash_index_inc_count_and_get_t_index,
                                (char *)&HashKey, (char *)&response);

    if(ret == HashTableNoError)
    {
        *t_index = response.t_index;
    }

    return ret;
}

int GCMS_hash_update_t_index(char *msgKey, int t_index)
{
    GCMSThreadInfoHashKey HashKey;
    GCMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(GCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               GCMS_hash_index_modify_t_index, (char *)&m_data);
    
}

int GCMS_hash_reset_t_index(char *msgKey, int t_index)
{
    GCMSThreadInfoHashKey HashKey;
    GCMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(GCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               GCMS_hash_index_reset_t_index, (char *)&m_data);
}

int GCMS_hash_update_KA_TimerInterval(char *msgKey)
{
    GCMSThreadInfoHashKey HashKey;

    strcpy(HashKey.msgKey, msgKey);
    return ModifyTimerInterval(GCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, GCMSHashTableKATimeout);
}

