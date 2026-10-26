#include "RAMSHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"
#include "redis_api.h"
#include "Fxapi_respCode.h"

#define RAMS_DATA_HASH_BIT      16
#define RAMS_DATA_HASH_VALUE    (1<<RAMS_DATA_HASH_BIT)
#define RAMSHashTableAgingTime       (3600)
#define RAMSHashTablePollTime        1
#define RAMSHashTableInitTimeout     3

static int RAMSHashTableIndex = -1;

static int RAMSHashValue(char *key)
{
    RAMSThreadInfoHashKey *HashKey = (RAMSThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, RAMS_DATA_HASH_VALUE);
}

static int RAMSDataMatch(char *data, char *index_data)
{
    RAMSThreadInfoHashKey *IndexData = (RAMSThreadInfoHashKey *)index_data;
    RAMSThreadInfoHashData *HashData = (RAMSThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return RAMSHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int RAMSDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    RAMSThreadInfoHashData *HashData = (RAMSThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = RAMSHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case RAMSHashQueryIndex:
            {
                RAMSThreadInfoStoreData *rData = (RAMSThreadInfoStoreData *)response;
                rData->pRAMSControl = HashData->data.pRAMSControl;
            }
            break;
        default:
            ret = RAMSHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int RAMSDataModify(char *data, int modify_id, char *modify_data)
{
    RAMSThreadInfoHashData *HashData = (RAMSThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return RAMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case RAMS_hash_index_modify_t_index:
        {
            break;
        }      
        case RAMS_hash_index_reset_t_index:
        {
            break;
        }
        default:
            return RAMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int RAMSDataTimeout(char *data)
{
    RAMSThreadInfoHashData *HashData = (RAMSThreadInfoHashData *)data; 
    RAMSControl *pRAMSControl = HashData->data.pRAMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pRAMSControl=%p, Timeout hash.", 
              pRAMSControl);
    char *rsp_content = NULL;

    RAMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_HANDLE_TIMEOUT, NULL, &rsp_content);

    ApiBaseCommChannelAsyncWriteBack(pRAMSControl->server_fd, pRAMSControl->conn_fd, 
                                     rsp_content, strlen(rsp_content));
    if(rsp_content)
    { 
        free(rsp_content);
        rsp_content = NULL;
    }
    return -1;
}

static void RAMSDataFree(char *data)
{
    RAMSThreadInfoHashData *HashData = (RAMSThreadInfoHashData *)data;    
    RAMSControl *pRAMSControl = HashData->data.pRAMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: pRAMSControl=%p, Free hash.", 
          HashData->data.pRAMSControl);
    FX_FREE(HashData->data.pRAMSControl);  
    return;
}

/* Initialize */
int InitRAMSThreadInfoHashTable()
{
    HashEntryCallBack RAMSHashCallBack;
    int ret = HashTableNoError;

    RAMSHashCallBack.hash_value_func = &RAMSHashValue;
    RAMSHashCallBack.data_match_func = &RAMSDataMatch;
    RAMSHashCallBack.data_free_func = &RAMSDataFree;
    RAMSHashCallBack.data_query_func = &RAMSDataQuery;
    RAMSHashCallBack.data_modify_func = &RAMSDataModify;
    RAMSHashCallBack.timer_func = &RAMSDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&RAMSHashCallBack, RAMS_DATA_HASH_BIT,
                           sizeof(RAMSThreadInfoHashData), RAMSHashTableAgingTime,
                           &RAMSHashTableIndex, RAMSHashTablePollTime);

    return ret;
}

/* CRUD */
int RAMS_hash_insert(char *msgKey, int server_fd, int conn_fd)
{
    RAMSThreadInfoHashData Data;

    if (NULL == msgKey)
        return RAMSHashTableInvalidArgument;

    if (RAMSHashTableIndex < 0)
        return RAMSHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pRAMSControl = (RAMSControl *)malloc(sizeof(RAMSControl));
    memset(Data.data.pRAMSControl, 0x0, sizeof(RAMSControl));
    Data.data.pRAMSControl->server_fd = server_fd;
    Data.data.pRAMSControl->conn_fd = conn_fd;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "Insert Hash: use pRAMSControl=%p, Insert hash.", 
          Data.data.pRAMSControl);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(RAMSHashTableIndex,
                                               (char *)&Data.key, 
                                               RAMSHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int RAMS_hash_delete(char *msgKey)
{
    RAMSThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(RAMSHashTableIndex, (char *)&key, (char *)&key);
}

int RAMS_hash_get_data(char *msgKey, RAMSThreadInfoStoreData *data)
{
    int ret = 0;
    RAMSThreadInfoHashKey HashKey;
    RAMSThreadInfoStoreData response;

    if (RAMSHashTableIndex < 0)
        return RAMSHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return RAMSHashTableInvalidArgument;

    memset(data, 0, sizeof(RAMSThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(RAMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, RAMSHashTableInitTimeout,
                                    RAMSHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(RAMSThreadInfoStoreData));
    }
    return ret;
}
