#include "PXMSIpPortHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"

#define PXMSIpPort_DATA_HASH_BIT      16
#define PXMSIpPort_DATA_HASH_VALUE    (1<<PXMSIpPort_DATA_HASH_BIT)
#define PXMSIpPortHashTableAgingTime       (3600*18)
#define PXMSIpPortHashTablePollTime        60
#define PXMSIpPortHashTableInitTimeout     32

static int PXMSIpPortHashTableIndex = -1;

static int PXMSIpPortHashValue(char *key)
{
    PXMSIpPortThreadInfoHashKey *HashKey = (PXMSIpPortThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, PXMSIpPort_DATA_HASH_VALUE);
}

static int PXMSIpPortDataMatch(char *data, char *index_data)
{
    PXMSIpPortThreadInfoHashKey *IndexData = (PXMSIpPortThreadInfoHashKey *)index_data;
    PXMSIpPortThreadInfoHashData *HashData = (PXMSIpPortThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return PXMSIpPortHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int PXMSIpPortDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    PXMSIpPortThreadInfoHashData *HashData = (PXMSIpPortThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = PXMSIpPortHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case PXMSIpPortHashQueryIndex:
            {
                PXMSIpPortThreadInfoStoreData *rData = (PXMSIpPortThreadInfoStoreData *)response;
                strcpy(rData->callid, HashData->data.callid);
            }
            break;
        default:
            ret = PXMSIpPortHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}


static int PXMSIpPortDataTimeout(char *data)
{
    PXMSIpPortThreadInfoHashData *HashData = (PXMSIpPortThreadInfoHashData *)data; 
    return -1;
}

static void PXMSIpPortDataFree(char *data)
{
    PXMSIpPortThreadInfoHashData *HashData = (PXMSIpPortThreadInfoHashData *)data;  
   FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: callid=%s, Free hash.", 
          HashData->data.callid);
    return;
}

/* Initialize */
int InitPXMSIpPortThreadInfoHashTable()
{
    HashEntryCallBack PXMSIpPortHashCallBack;
    int ret = HashTableNoError;

    PXMSIpPortHashCallBack.hash_value_func = &PXMSIpPortHashValue;
    PXMSIpPortHashCallBack.data_match_func = &PXMSIpPortDataMatch;
    PXMSIpPortHashCallBack.data_free_func = &PXMSIpPortDataFree;
    PXMSIpPortHashCallBack.data_query_func = &PXMSIpPortDataQuery;
    PXMSIpPortHashCallBack.timer_func = &PXMSIpPortDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&PXMSIpPortHashCallBack, PXMSIpPort_DATA_HASH_BIT,
                           sizeof(PXMSIpPortThreadInfoHashData), PXMSIpPortHashTableAgingTime,
                           &PXMSIpPortHashTableIndex, PXMSIpPortHashTablePollTime);

    return ret;
}

/* CRUD */
int PXMSIpPort_hash_insert(char *user, char *msgKey, char *callid, int kaTimeout)
{
    PXMSIpPortThreadInfoHashData Data;

    if (NULL == user || NULL == msgKey || NULL == callid)
        return PXMSIpPortHashTableInvalidArgument;

    if (PXMSIpPortHashTableIndex < 0)
        return PXMSIpPortHashTableNotInitialized;

    snprintf(Data.key.msgKey, sizeof(Data.key.msgKey), "%s@%s", user, msgKey);
    Fx_strncpy(Data.data.callid, callid, MAX_BUF_LENGTH_128);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(PXMSIpPortHashTableIndex,
                                               (char *)&Data.key, 
                                               kaTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int PXMSIpPort_hash_delete(char *user, char *msgKey)
{
    PXMSIpPortThreadInfoHashKey key;

    if (NULL == user || NULL == msgKey)
        return PXMSIpPortHashTableInvalidArgument;
  
    snprintf(key.msgKey, sizeof(key.msgKey), "%s@%s", user, msgKey);
    return DeleteEntryFromHashTable(PXMSIpPortHashTableIndex, (char *)&key, (char *)&key);
}

int PXMSIpPort_hash_get_data(char *user, char *msgKey, PXMSIpPortThreadInfoStoreData *data)
{
    int ret = 0;
    PXMSIpPortThreadInfoHashKey HashKey;
    PXMSIpPortThreadInfoStoreData response;

    if (PXMSIpPortHashTableIndex < 0)
        return PXMSIpPortHashTableNotInitialized;
    if (NULL == user || NULL == msgKey || NULL == data)
        return PXMSIpPortHashTableInvalidArgument;

    memset(data, 0, sizeof(PXMSIpPortThreadInfoStoreData));
    snprintf(HashKey.msgKey, sizeof(HashKey.msgKey), "%s@%s", user, msgKey);
    ret = QueryDataFromHashTable(PXMSIpPortHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                                    PXMSIpPortHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(PXMSIpPortThreadInfoStoreData));
    }
    return ret;
}

int PXMSIpPort_hash_update_KA_TimerInterval(char *user, char *msgKey, int kaTimeout)
{
    int ret = 0;
    PXMSIpPortThreadInfoHashKey HashKey;
    PXMSIpPortThreadInfoStoreData response;

    if (PXMSIpPortHashTableIndex < 0)
        return PXMSIpPortHashTableNotInitialized;
    if (NULL == user || NULL == msgKey)
        return PXMSIpPortHashTableInvalidArgument;

    snprintf(HashKey.msgKey, sizeof(HashKey.msgKey), "%s@%s", user, msgKey);
    return QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(PXMSIpPortHashTableIndex, (char *)&HashKey, (char *)&HashKey, kaTimeout, 
                                    PXMSIpPortHashQueryIndex, NULL, (char *)&response);
}

