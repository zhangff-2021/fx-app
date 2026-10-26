#include "redis_api.h"
#include "fxRedisCacheChannelApi.h"
#include "LogApi.h"
#include "fxRedisCommon.h"

int fxRedisCacheChannelDataFlushdb(int db_index)
{
    int  ret = REDIS_SUCCESS;
    char sql_buf[1024] = { 0 };

    snprintf(sql_buf, sizeof(sql_buf), "flushdb");
    ret = fxRedisPipeWr(db_index, sql_buf);
    return ret;
}

int fxRedisCacheChannelDataRemove(int db_index, char *key)
{
    int  ret = REDIS_SUCCESS;
    ret = fxRedisPipeWr(db_index, "DEL %s",key); 
    FxDevLog(LOG_LEVEL_DEBUG,  key, "CacheChannel: remove, ret=%d.", ret);
    return ret;
}

int fxRedisCacheChannelDataExpireTime(int db_index, char *key, int timeout)
{
    int  ret = REDIS_SUCCESS;
    redisReply reply;

    ret = fxRedisPipeWr2(db_index, &reply, "EXPIRE %s %d", key, timeout);
    if ( REDIS_SUCCESS == ret )
    {
        if(REDIS_REPLY_INTEGER == reply.type)
        {
            if(reply.integer > 0)
            {
                ret = REDIS_SUCCESS;
            }
            else
            {
                ret = REDIS_FAILURE;
                goto on_return;
            }
        }
        else
        {
            ret = REDIS_FAILURE;            
            goto on_return;
        }
    }

on_return:    
    FxDevLog(LOG_LEVEL_DEBUG, key, "CacheChannel: expire=%d, ret=%d.", timeout, ret);
    return ret;
}

int fxRedisCacheChannelDataAdd(int db_index, char *key, char *specIntId, int timeout)
{   
    int  ret = REDIS_SUCCESS;
    redisReply *reply = NULL;

    /* 原子性的给key设置value并加上key超时时间timeout nx-如果已经存在在不设置 */
    ret = emicRedisPipeWr3(db_index, &reply, "set %s '%s' ex %d nx", key, specIntId, timeout);
    if ( REDIS_SUCCESS == ret )
    {
        if( REDIS_REPLY_STRING == reply->type || 
            REDIS_REPLY_STATUS == reply->type ||
            REDIS_REPLY_ERROR == reply->type )
        {
            if( 0 == strcmp(reply->str, "OK"))
            {
                ret = REDIS_SUCCESS;
            }
            else
            {
                ret = REDIS_FAILURE;
                //FxDevLog(LOG_LEVEL_DEBUG, key, "CacheChannel: add, ret=%d, str:%s.", ret, reply->str);
                goto on_return;
            }
        }
        else
        {
            ret = REDIS_FAILURE;  
            //FxDevLog(LOG_LEVEL_DEBUG, key, "CacheChannel: add, ret=%d, type:%d.", ret, reply->type);
            goto on_return;
        }
    }

on_return:
    FxDevLog(LOG_LEVEL_DEBUG, key, "CacheChannel: add, ret=%d.", ret);
    if(reply)
    {
        freeReplyObject(reply);
        reply = NULL;
    }
    return ret;
#if 0
    int  ret = REDIS_SUCCESS;
    redisReply reply;

    ret = fxRedisPipeWr2(db_index, &reply, "SETNX %s '%s'", key, specIntId);
    if ( REDIS_SUCCESS == ret )
    {
        if(REDIS_REPLY_INTEGER == reply.type)
        {
            if(reply.integer > 0)
            {
                ret = REDIS_SUCCESS;
            }
            else
            {
                ret = REDIS_FAILURE;
                goto on_return;
            }
        }
        else
        {
            ret = REDIS_FAILURE;            
            goto on_return;
        }

        fxRedisCacheChannelDataExpireTime(db_index, key, timeout);
    }

on_return:    
    FxDevLog(LOG_LEVEL_DEBUG, key, "CacheChannel: add, ret=%d.", ret);
    return ret;
#endif
}

int fxRedisCacheChannelDataGet(int db_index, char *key, char *specIntId)
{
    int  ret = REDIS_SUCCESS;
    redis_reply_bulks bulks;
    char sql_buf[256] = {0};

    memset(&bulks,0,sizeof(redis_reply_bulks));
    snprintf(sql_buf,sizeof(sql_buf),"GET %s", key);
    ret = fxRedisPipeRd(db_index, sql_buf, &bulks);
    if(RDS_SUCCESS == ret)
    {
       rds_bulk *bulk_value = bulks.bulks;
       strcpy(specIntId, bulk_value->value);
    }
    else if(RDS_NO_LINE == ret)
    {
       ret = REDIS_NO_LINE;
    }
    else
    {
       ret = REDIS_FAILURE;
    }
    redis_free_reply_bulks(&bulks);    
    FxDevLog(LOG_LEVEL_DEBUG,  key, "CacheChannel: get specIntId=%s, ret=%d.", specIntId, ret);
    return ret;
}
