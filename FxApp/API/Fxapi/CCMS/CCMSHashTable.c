#include "CCMSHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"

#define CCMS_DATA_HASH_BIT      16
#define CCMS_DATA_HASH_VALUE    (1<<CCMS_DATA_HASH_BIT)
#define CCMSHashTableAgingTime       (3600*18)
#define CCMSHashTablePollTime        60
#define CCMSHashTableInitTimeout     12
#define CCMSHashTableKATimeout       1800

static int CCMSHashTableIndex = -1;

static int CCMSHashValue(char *key)
{
    CCMSThreadInfoHashKey *HashKey = (CCMSThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, CCMS_DATA_HASH_VALUE);
}

static int CCMSDataMatch(char *data, char *index_data)
{
    CCMSThreadInfoHashKey *IndexData = (CCMSThreadInfoHashKey *)index_data;
    CCMSThreadInfoHashData *HashData = (CCMSThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return CCMSHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int CCMSDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    CCMSThreadInfoHashData *HashData = (CCMSThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = CCMSHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case CCMSHashQueryIndex:
            {
                CCMSThreadInfoStoreData *rData = (CCMSThreadInfoStoreData *)response;
                rData->pCCMSControl = HashData->data.pCCMSControl;
            }
            break;
        default:
            ret = CCMSHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int CCMSDataModify(char *data, int modify_id, char *modify_data)
{
    CCMSThreadInfoHashData *HashData = (CCMSThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return CCMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case CCMS_hash_index_modify_t_index:
        {
            CCMS_hash_modify_t_index_data *m_data = (CCMS_hash_modify_t_index_data *)modify_data;
            HashData->data.pCCMSControl->t_index = m_data->t_index;
            break;
        }      
        case CCMS_hash_index_reset_t_index:
        {
            CCMS_hash_modify_t_index_data *m_data = (CCMS_hash_modify_t_index_data *)modify_data;
            if(m_data->t_index < 0 || HashData->data.pCCMSControl->t_index == m_data->t_index)
            {
                /* 输入t_index<0时，强制reset，否则，如果t_index不匹配，则不重置 */
                HashData->data.pCCMSControl->t_index = -1;
            }
            break;
        }
        default:
            return CCMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int CCMSDataModifyAndGetFunc(char *data, int modify_id, char *modify_data, char *response)
{
    CCMSThreadInfoHashData *HashData = (CCMSThreadInfoHashData *)data;
    CCMSThreadInfoStoreData *mData = (CCMSThreadInfoStoreData *)modify_data;

    if (NULL == data || NULL == modify_data)
        return CCMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case CCMS_hash_index_inc_count_and_get_t_index :
        {
            CCMS_hash_get_t_index_data *resp = (CCMS_hash_get_t_index_data *)response;
            resp->t_index = HashData->data.pCCMSControl->t_index;
            HashData->data.pCCMSControl->count++;
            break;
        }

        default:
            return CCMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int CCMSDataTimeout(char *data)
{
    CCMSThreadInfoHashData *HashData = (CCMSThreadInfoHashData *)data; 
    CCMSControl *pCCMSControl = HashData->data.pCCMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pCCMSControl=%p, Timeout hash.", 
              pCCMSControl);

    if(pCCMSControl->useful)
    {
        return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent,pCCMSControl->sessionId,CCMS_EVENT_HASH_TIMEOUT,NULL);
    }

    return -1;
}

static void CCMSDataFree(char *data)
{
    int i  = 0;
    CCMSThreadInfoHashData *HashData = (CCMSThreadInfoHashData *)data; 
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "******************** Destory SessionId:%s[%p] ******************** FreeHash.", 
          HashData->key.msgKey, HashData->data.pCCMSControl);
    for(;i<HashData->data.pCCMSControl->uaCnt;i++)
    {
        FX_FREE(HashData->data.pCCMSControl->ua[i]);
    }
    FX_FREE(HashData->data.pCCMSControl);  
    return;
}

/* Initialize */
int InitCCMSThreadInfoHashTable()
{
    HashEntryCallBack CCMSHashCallBack;
    int ret = HashTableNoError;

    CCMSHashCallBack.hash_value_func = &CCMSHashValue;
    CCMSHashCallBack.data_match_func = &CCMSDataMatch;
    CCMSHashCallBack.data_free_func = &CCMSDataFree;
    CCMSHashCallBack.data_query_func = &CCMSDataQuery;
    CCMSHashCallBack.data_modify_func = &CCMSDataModify;
    CCMSHashCallBack.modify_and_get_func = &CCMSDataModifyAndGetFunc;
    CCMSHashCallBack.timer_func = &CCMSDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&CCMSHashCallBack, CCMS_DATA_HASH_BIT,
                           sizeof(CCMSThreadInfoHashData), CCMSHashTableAgingTime,
                           &CCMSHashTableIndex, CCMSHashTablePollTime);

    return ret;
}

/* CRUD */
int CCMS_hash_insert(char *msgKey, int t_index)
{
    CCMSThreadInfoHashData Data;

    if (NULL == msgKey)
        return CCMSHashTableInvalidArgument;

    if (CCMSHashTableIndex < 0)
        return CCMSHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pCCMSControl = (CCMSControl *)malloc(sizeof(CCMSControl));
    memset(Data.data.pCCMSControl, 0x0, sizeof(CCMSControl));
    Data.data.pCCMSControl->t_index = t_index;
    Data.data.pCCMSControl->count = 1;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "#################### Create SessionId:%s[%p] #################### InsertHash.", 
          msgKey,Data.data.pCCMSControl);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(CCMSHashTableIndex,
                                               (char *)&Data.key, 
                                               CCMSHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int CCMS_hash_delete(char *msgKey)
{
    CCMSThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(CCMSHashTableIndex, (char *)&key, (char *)&key);
}

int CCMS_hash_get_data(char *msgKey, CCMSThreadInfoStoreData *data)
{
    int ret = 0;
    CCMSThreadInfoHashKey HashKey;
    CCMSThreadInfoStoreData response;

    if (CCMSHashTableIndex < 0)
        return CCMSHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return CCMSHashTableInvalidArgument;

    memset(data, 0, sizeof(CCMSThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(CCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, CCMSHashTableKATimeout,
                                    CCMSHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(CCMSThreadInfoStoreData));
    }
    return ret;
}

int CCMS_hash_get_t_index(char *msgKey, int *t_index)
{
    CCMS_hash_get_t_index_data response = {0};
    CCMSThreadInfoHashKey HashKey;
    int ret;

    if (CCMSHashTableIndex < 0)
        return CCMSHashTableNotInitialized;
    if(NULL == t_index)
        return CCMSHashTableInvalidArgument;

    strcpy(HashKey.msgKey, msgKey);
    response.t_index = -1;

    ret = ModifyHashTableAndGet(CCMSHashTableIndex,
                                (char *)&HashKey, (char *)&HashKey,
                                CCMS_hash_index_inc_count_and_get_t_index,
                                (char *)&HashKey, (char *)&response);

    if(ret == HashTableNoError)
    {
        *t_index = response.t_index;
    }

    return ret;
}

int CCMS_hash_update_t_index(char *msgKey, int t_index)
{
    CCMSThreadInfoHashKey HashKey;
    CCMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(CCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               CCMS_hash_index_modify_t_index, (char *)&m_data);
    
}

int CCMS_hash_reset_t_index(char *msgKey, int t_index)
{
    CCMSThreadInfoHashKey HashKey;
    CCMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(CCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               CCMS_hash_index_reset_t_index, (char *)&m_data);
}

int CCMS_hash_update_KA_TimerInterval(char *msgKey)
{
    CCMSThreadInfoHashKey HashKey;

    strcpy(HashKey.msgKey, msgKey);
    return ModifyTimerInterval(CCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, CCMSHashTableKATimeout);
}

