#include "redis_api.h"
#include "fxRedisCacheServiceApi.h"
#include "LogApi.h"

#define REDIS_CACHE_SERVICE "CacheServiceData"

int fxRedisCacheServiceDataAdd(int db_index, int group_type, int pIndex, char *data)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(db_index, "ZADD %s:%d:%d %lu %s", 
                          REDIS_CACHE_SERVICE, group_type, pIndex, 
                          time(NULL), data);
    FxDevLog(LOG_LEVEL_DEBUG, data, "CacheServiceData: add, ret=%d.", ret);
    return ret;
}

int fxRedisCacheServiceDataDel(int db_index, int group_type, int pIndex, char *data)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(db_index, "ZREM %s:%d:%d %s", REDIS_CACHE_SERVICE, group_type, pIndex, data);   
    FxDevLog(LOG_LEVEL_DEBUG, data, "CacheServiceData: del, ret=%d.", ret);
    return ret;
}

int fxRedisCacheServiceDataGet(int db_index, int group_type, int pIndex, RedisCacheServiceData **serviceData, int *serviceDataCount)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;
    unsigned long now = time(NULL);
    snprintf(sql_buf,sizeof(sql_buf),"ZREVRANGEBYSCORE %s:%d:%d %lu %lu", 
             REDIS_CACHE_SERVICE, group_type, pIndex, now, now - 16*3600);
    ret = fxRedisPipeRd(db_index, sql_buf, &bulks);   
    if ( RDS_SUCCESS == ret )
    {
        int count = bulks.nfields, i = 0;
        RedisCacheServiceData *tmpServiceData = NULL;

        if(count > 0)
        {
            tmpServiceData = (RedisCacheServiceData *)FxMalloc(sizeof(RedisCacheServiceData) * count);
            memset(tmpServiceData,0,sizeof(RedisCacheServiceData) * count);
            
            bulk_value = bulks.bulks; 
            for (i = 0; i < bulks.nfields; i ++)
            {
                 strncpy(tmpServiceData[i].cacheServiceData, bulk_value[i].value, sizeof(tmpServiceData[i].cacheServiceData));
            }
            *serviceData = tmpServiceData;
            *serviceDataCount = bulks.nfields;
        }   
    }
    else
    {
        ret = REDIS_FAILURE;
    }

    redis_free_reply_bulks(&bulks);
    return ret;
}

