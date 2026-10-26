#include "VCMSHashTable.h"
#include "FxapiBaseDefinition.h"
#include "LogApi.h"
#include "redis_api.h"

#define VCMS_DATA_HASH_BIT      16
#define VCMS_DATA_HASH_VALUE    (1<<VCMS_DATA_HASH_BIT)
#define VCMSHashTableAgingTime       (3600*18)
#define VCMSHashTablePollTime        60
#define VCMSHashTableInitTimeout     12
#define VCMSHashTableKATimeout       1800

static int VCMSHashTableIndex = -1;

static int VCMSHashValue(char *key)
{
    VCMSThreadInfoHashKey *HashKey = (VCMSThreadInfoHashKey *)key;
    if (NULL == key)
    {
        return -1;
    }

    return HashString(HashKey->msgKey, VCMS_DATA_HASH_VALUE);
}

static int VCMSDataMatch(char *data, char *index_data)
{
    VCMSThreadInfoHashKey *IndexData = (VCMSThreadInfoHashKey *)index_data;
    VCMSThreadInfoHashData *HashData = (VCMSThreadInfoHashData *)data;

    if (NULL == data || NULL == index_data)
        return VCMSHashTableInvalidArgument;

    if (!strcmp(HashData->key.msgKey, IndexData->msgKey))
        return 0;
    return 1;
}

static int VCMSDataQuery(char *data, int query_id, char *cond, char *response)
{
    int ret = HashTableNoError;
    VCMSThreadInfoHashData *HashData = (VCMSThreadInfoHashData *)data;
    if (NULL == data || NULL == response)
    {
        ret = VCMSHashTableInvalidArgument;
        goto __exit;
    }

    switch(query_id)
    {
        case VCMSHashQueryIndex:
            {
                VCMSThreadInfoStoreData *rData = (VCMSThreadInfoStoreData *)response;
                rData->pVCMSControl = HashData->data.pVCMSControl;
            }
            break;
        default:
            ret = VCMSHashTableInvalidQueryIndex;
            break;
    }
__exit:
    return ret;
}

static int VCMSDataModify(char *data, int modify_id, char *modify_data)
{
    VCMSThreadInfoHashData *HashData = (VCMSThreadInfoHashData *)data;

    if (NULL == data || NULL == modify_data)
        return VCMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case VCMS_hash_index_modify_t_index:
        {
            VCMS_hash_modify_t_index_data *m_data = (VCMS_hash_modify_t_index_data *)modify_data;
            HashData->data.pVCMSControl->t_index = m_data->t_index;
            break;
        }      
        case VCMS_hash_index_reset_t_index:
        {
            VCMS_hash_modify_t_index_data *m_data = (VCMS_hash_modify_t_index_data *)modify_data;
            if(m_data->t_index < 0 || HashData->data.pVCMSControl->t_index == m_data->t_index)
            {
                /* 输入t_index<0时，强制reset，否则，如果t_index不匹配，则不重置 */
                HashData->data.pVCMSControl->t_index = -1;
            }
            break;
        }
        default:
            return VCMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int VCMSDataModifyAndGetFunc(char *data, int modify_id, char *modify_data, char *response)
{
    VCMSThreadInfoHashData *HashData = (VCMSThreadInfoHashData *)data;
    VCMSThreadInfoStoreData *mData = (VCMSThreadInfoStoreData *)modify_data;

    if (NULL == data || NULL == modify_data)
        return VCMSHashTableInvalidArgument;

    switch(modify_id)
    {
        case VCMS_hash_index_inc_count_and_get_t_index :
        {
            VCMS_hash_get_t_index_data *resp = (VCMS_hash_get_t_index_data *)response;
            resp->t_index = HashData->data.pVCMSControl->t_index;
            HashData->data.pVCMSControl->count++;
            break;
        }

        default:
            return VCMSHashTableInvalidModifyIndex;
    }
    return 0;
}

static int VCMSDataTimeout(char *data)
{
    VCMSThreadInfoHashData *HashData = (VCMSThreadInfoHashData *)data; 
    VCMSControl *pVCMSControl = HashData->data.pVCMSControl;
    
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Timeout Hash: pVCMSControl=%p, Timeout hash.", 
              pVCMSControl);

    if(pVCMSControl->useful)
    {
        return VCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent,pVCMSControl->ivrFlowId,VCMS_EVENT_HASH_TIMEOUT,NULL);
    }

    return -1;
}

static void VCMSDataFree(char *data)
{
    VCMSThreadInfoHashData *HashData = (VCMSThreadInfoHashData *)data;     
    VCMSControl *pVCMSControl = HashData->data.pVCMSControl;
    FxLog(LOG_LEVEL_DEBUG, HashData->key.msgKey, "Free Hash: pVCMSControl=%p, Free hash.", 
          HashData->data.pVCMSControl);

    //1. 释放 通话
    VCMSCallListRelease(&pVCMSControl->callList);
    
    // 2. 释放 ivr流程
    VCMSCommonIvrFlowRelease(pVCMSControl);

    // 删除redis信息
    fxRedisCacheChannelDataRemove(REDIS_DB_VCMS_MQ, pVCMSControl->ivrFlowId);
    
    FX_FREE(HashData->data.pVCMSControl);    
    return;
}

/* Initialize */
int InitVCMSThreadInfoHashTable()
{
    HashEntryCallBack VCMSHashCallBack;
    int ret = HashTableNoError;

    VCMSHashCallBack.hash_value_func = &VCMSHashValue;
    VCMSHashCallBack.data_match_func = &VCMSDataMatch;
    VCMSHashCallBack.data_free_func = &VCMSDataFree;
    VCMSHashCallBack.data_query_func = &VCMSDataQuery;
    VCMSHashCallBack.data_modify_func = &VCMSDataModify;
    VCMSHashCallBack.modify_and_get_func = &VCMSDataModifyAndGetFunc;
    VCMSHashCallBack.timer_func = &VCMSDataTimeout;
    
    ret = GetNewHashTableWithPollTime(&VCMSHashCallBack, VCMS_DATA_HASH_BIT,
                           sizeof(VCMSThreadInfoHashData), VCMSHashTableAgingTime,
                           &VCMSHashTableIndex, VCMSHashTablePollTime);

    return ret;
}

/* CRUD */
int VCMS_hash_insert(char *msgKey, int t_index)
{
    VCMSThreadInfoHashData Data;

    if (NULL == msgKey)
        return VCMSHashTableInvalidArgument;

    if (VCMSHashTableIndex < 0)
        return VCMSHashTableNotInitialized;

    Fx_strncpy(Data.key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    Data.data.pVCMSControl = (VCMSControl *)malloc(sizeof(VCMSControl));
    memset(Data.data.pVCMSControl, 0x0, sizeof(VCMSControl));
    Data.data.pVCMSControl->t_index = t_index;
    Data.data.pVCMSControl->count = 1;

    FxLog(LOG_LEVEL_DEBUG, Data.key.msgKey, "Insert Hash: use pVCMSControl=%p, Insert hash.", 
          Data.data.pVCMSControl);

    /*
     *  将数据(hash_data)插入Hash表，以ccgeid为hash key和匹配参数(key)，
     *  本hash表不启动定时器。
     */
    return InsertNewEntryWithTimerIntoHashTable(VCMSHashTableIndex,
                                               (char *)&Data.key, 
                                               VCMSHashTableInitTimeout,
                                               (char *)&Data.key,
                                               (char *)&Data);
}

int VCMS_hash_delete(char *msgKey)
{
    VCMSThreadInfoHashKey key;
    Fx_strncpy(key.msgKey, msgKey, MAX_BUF_LENGTH_64);
    return DeleteEntryFromHashTable(VCMSHashTableIndex, (char *)&key, (char *)&key);
}

int VCMS_hash_get_data(char *msgKey, VCMSThreadInfoStoreData *data)
{
    int ret = 0;
    VCMSThreadInfoHashKey HashKey;
    VCMSThreadInfoStoreData response;

    if (VCMSHashTableIndex < 0)
        return VCMSHashTableNotInitialized;
    if (NULL == msgKey || NULL == data)
        return VCMSHashTableInvalidArgument;

    memset(data, 0, sizeof(VCMSThreadInfoStoreData));
    Fx_strncpy(HashKey.msgKey, msgKey, MAX_BUF_LENGTH_64);
    ret = QueryDataAndRefreshTouchTimeAndBaseTimeFromHashTable(VCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, VCMSHashTableKATimeout,
                                    VCMSHashQueryIndex, NULL, (char *)&response);
    if (0 == ret)
    {
        memcpy(data, &response, sizeof(VCMSThreadInfoStoreData));
    }
    return ret;
}

int VCMS_hash_get_t_index(char *msgKey, int *t_index)
{
    VCMS_hash_get_t_index_data response = {0};
    VCMSThreadInfoHashKey HashKey;
    int ret;

    if (VCMSHashTableIndex < 0)
        return VCMSHashTableNotInitialized;
    if(NULL == t_index)
        return VCMSHashTableInvalidArgument;

    strcpy(HashKey.msgKey, msgKey);
    response.t_index = -1;

    ret = ModifyHashTableAndGet(VCMSHashTableIndex,
                                (char *)&HashKey, (char *)&HashKey,
                                VCMS_hash_index_inc_count_and_get_t_index,
                                (char *)&HashKey, (char *)&response);

    if(ret == HashTableNoError)
    {
        *t_index = response.t_index;
    }

    return ret;
}

int VCMS_hash_update_t_index(char *msgKey, int t_index)
{
    VCMSThreadInfoHashKey HashKey;
    VCMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(VCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               VCMS_hash_index_modify_t_index, (char *)&m_data);
    
}

int VCMS_hash_reset_t_index(char *msgKey, int t_index)
{
    VCMSThreadInfoHashKey HashKey;
    VCMS_hash_modify_t_index_data m_data = {0};
    
    strcpy(HashKey.msgKey, msgKey);
    m_data.t_index = t_index;
    return ModifyHashTableData(VCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey,
                               VCMS_hash_index_reset_t_index, (char *)&m_data);
}

int VCMS_hash_update_KA_TimerInterval(char *msgKey)
{
    VCMSThreadInfoHashKey HashKey;

    strcpy(HashKey.msgKey, msgKey);
    return ModifyTimerInterval(VCMSHashTableIndex, (char *)&HashKey, (char *)&HashKey, VCMSHashTableKATimeout);
}

