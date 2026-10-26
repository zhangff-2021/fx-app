#include "RSPXIpPortHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"

#define RSPXIpPort_DATA_HASH_BIT      16
#define RSPXIpPort_DATA_HASH_VALUE    (1<<RSPXIpPort_DATA_HASH_BIT)
#define RSPXIpPortHashTableAgingTime       (3600*18)
#define RSPXIpPortHashTablePollTime        60
#define RSPXIpPortHashTableInitTimeout     32
#define RSPXIpPortHashTableKATimeout       1800

static int RSPXIpPortHashTableIndex = -1;

static int RSPXIpPortHashValue(char *key)
{
    RSPXIpPortThreadInfoHashKey *HashKey = (RSPXIpPortThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, RSPXIpPort_DATA_HASH_VALUE);
}

static int RSPXIpPortDataMatch(char *data, char *index_data)
{
    RSPXIpPortThreadInfoHashKey *IndexData = (RSPXIpPortThreadInfoHashKey *)index_data;
    RSPXIpPortThreadInfoHashData *HashData = (RSPXIpPortThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return RSPXIpPortHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int RSPXIpPortDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    RSPXIpPortThreadInfoHashData *HashData = (RSPXIpPortThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = RSPXIpPortHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case RSPXIpPortHashQueryIndex:
            {
                RSPXIpPortThreadInfoStoreData *rData = (RSPXIpPortThreadInfoStoreData *)response;
                strcpy(rData->callid, HashData->data.callid);
            }
            break;
        default:
            ret = RSPXIpPortHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}


static int RSPXIpPortDataTimeout(char *data)
{
    RSPXIpPortThreadInfoHashData *HashData = (RSPXIpPortThreadInfoHashData *)data; 
    return -1;
}

static void RSPXIpPortDataFree(char *data)
{
    RSPXIpPortThreadInfoHashData *HashData = (RSPXIpPortThreadInfoHashData *)data;  
   FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: callid=%s, Free hash.", 
          HashData->data.callid);
    return;
}

/* Initialize */
int InitRSPXIpPortThreadInfoHashTable()
{
    HashEntryCallBack RSPXIpPortHashCallBack;
    int ret = HashTableNoError;

    RSPXIpPortHashCallBack.hash_value_func = &RSPXIpPortHashValue;
    RSPXIpPortHashCallBack.data_match_func = &RSPXIpPortDataMatch;
    RSPXIpPortHashCallBack.data_free_func = &RSPXIpPortDataFree;
    RSPXIpPortHashCallBack.data_query_func = &RSPXIpPortDataQuery;
    RSPXIpPortHashCallBack.timer_func = &RSPXIpPortDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&RSPXIpPortHashCallBack, RSPXIpPort_DATA_HASH_BIT,
                           sizeof(RSPXIpPortThreadInfoHashData), RSPXIpPortHashTableAgingTime,
                           &RSPXIpPortHashTableIndex, RSPXIpPortHashTablePollTime);

    return ret;
}

/* CRUD */
int RSPXIpPort_hash_insert(char *msgKey, char *callid)
{
    RSPXIpPortThreadInfoHashData Data;

    if (NULL == msgKey)
        return RSPXIpPortHashTableInvalidArgument;

    if (RSPXIpPortHashTableIndex < 0)
        return RSPXIpPortHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Fx_strncpy(Data.data.callid, callid, MAX_BUF_LENGTH_128);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(RSPXIpPortHashTableIndex,
                                               (char *)&Data.key, 
                                               RSPXIpPortHashTableKATimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int RSPXIpPort_hash_delete(char *msgKey)
{
    RSPXIpPortThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(RSPXIpPortHashTableIndex, (char *)&key, (char *)&key);
}

int RSPXIpPort_hash_get_data(char *msgKey, RSPXIpPortThreadInfoStoreData *data)
{
    int ret = 0;
    RSPXIpPortThreadInfoHashKey HashKey;
    RSPXIpPortThreadInfoStoreData response;

    if (RSPXIpPortHashTableIndex < 0)
        return RSPXIpPortHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return RSPXIpPortHashTableInvalidArgument;

    memset(data, 0, sizeof(RSPXIpPortThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataFromHashTable(RSPXIpPortHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                                    RSPXIpPortHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(RSPXIpPortThreadInfoStoreData));
    }
    return ret;
}

int RSPXIpPort_hash_update_KA_TimerInterval(char *msgKey)
{
    int ret = 0;
    RSPXIpPortThreadInfoHashKey HashKey;
    RSPXIpPortThreadInfoStoreData response;

    if (RSPXIpPortHashTableIndex < 0)
        return RSPXIpPortHashTableNotInitialized;
    if (NULL == msgKey)
        return RSPXIpPortHashTableInvalidArgument;

    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(RSPXIpPortHashTableIndex, (char *)&HashKey, (char *)&HashKey,RSPXIpPortHashTableKATimeout, 
                                    RSPXIpPortHashQueryIndex, NULL, (char *)&response);
}

