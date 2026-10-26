#include "redis_api.h"
#include "fxRedisCacheApiPushState.h"
#include "LogApi.h"

#define REDIS_CACHE_API_PUSH_STATE "CacheApiPushState"

/* 插入状态 0 2时，需要调用 */
int fxRedisCacheApiPushStateAdd(int group_type, unsigned long ccgeid, char *cc_number, char *key_number,int state)
{
    int  ret = REDIS_SUCCESS;    
    redisReply reply;
    
    ret = fxRedisPipeWr2(REDIS_DB_CCM_API_PUSH_STATE, &reply, "HSET %s:%d:%d %lu-%s-%s %d", 
                          REDIS_CACHE_API_PUSH_STATE, group_type, process_index, 
                          ccgeid, cc_number, key_number, state);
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
    FxDevLog(LOG_LEVEL_DEBUG, cc_number, "CacheApiPushState: add key_number=%s ret=%d.", key_number,ret);
    return ret;
}

/* 插入状态 1 3时，需要调用 */
int fxRedisCacheApiPushDataDel(int group_type, unsigned long ccgeid, char *cc_number, char *key_number) 
{
   int  ret = REDIS_SUCCESS;    
   redisReply reply;
   
   ret = fxRedisPipeWr2(REDIS_DB_CCM_API_PUSH_STATE, &reply, "HDEL %s:%d:%d %lu-%s-%s", 
                         REDIS_CACHE_API_PUSH_STATE, group_type, process_index, 
                         ccgeid, cc_number, key_number);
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
   FxDevLog(LOG_LEVEL_DEBUG, cc_number, "CacheApiPushState: del key_number=%s ret=%d.", key_number, ret);
   return ret;
}

int fxRedisCacheApiPushStateDataGet(int group_type, unsigned long ccgeid, char *cc_number, RedisCacheApiPushStateData *stateData, int count)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0, i = 0, len = 0;
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;

    len = snprintf(sql_buf,sizeof(sql_buf),"HMGET %s:%d:%d", 
                   REDIS_CACHE_API_PUSH_STATE, group_type, process_index);

    for(;i < count; i++)
    {
        if(len > REDIS_CMD_LEN-128)
        {
            break;
        }
        len += snprintf(sql_buf+len,sizeof(sql_buf)-len," %lu-%s-%s", ccgeid, cc_number, stateData[i].key_number);
    }
    
    FxDevLog(LOG_LEVEL_DEBUG, cc_number, "CacheApiPushState: %s.", sql_buf);
    ret = fxRedisPipeRd(REDIS_DB_CCM_API_PUSH_STATE, sql_buf, &bulks);   
    if ( RDS_SUCCESS == ret )
    {
        int count = bulks.nfields;
        if(count > 0)
        { 
            bulk_value = bulks.bulks; 
            for (i = 0; i < bulks.nfields; i ++)
            {
                 strncpy(stateData[i].state_value, bulk_value[i].value, sizeof(stateData[i].state_value));
            }
        }   
    }
    else
    {
        ret = REDIS_FAILURE;
    }

    redis_free_reply_bulks(&bulks);
    return ret;
}

int fxRedisCacheApiPushStateGetAll(int group_type, RedisCacheApiPushStateKeyNumber **keyData, int *count)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;

    snprintf(sql_buf,sizeof(sql_buf),"HGETALL %s:%d:%d", 
             REDIS_CACHE_API_PUSH_STATE, group_type, process_index);
    
    ret = fxRedisPipeRd(REDIS_DB_CCM_API_PUSH_STATE, sql_buf, &bulks);   
    if ( RDS_SUCCESS == ret )
    {
        int cnt = bulks.nfields/2, i = 0, j = 0;
        RedisCacheApiPushStateKeyNumber *tmpKeyNumber = NULL;

        if(cnt > 0)
        {
            tmpKeyNumber = (RedisCacheApiPushStateKeyNumber *)FxMalloc(sizeof(RedisCacheApiPushStateKeyNumber) * cnt);
            memset(tmpKeyNumber,0,sizeof(RedisCacheApiPushStateKeyNumber) * cnt);
            
            bulk_value = bulks.bulks; 
            while(j < cnt)
            {
                 sscanf(bulk_value[i].value, "%[^-]-%[^-]-%[^-]", tmpKeyNumber[j].ccgeid, tmpKeyNumber[j].cc_number, tmpKeyNumber[j].key_number);
                 i++;
                 strncpy(tmpKeyNumber[j].state_value, bulk_value[i].value, sizeof(tmpKeyNumber[j].state_value));
                 i++;
                 
                 j++;
            }
            
            *keyData = tmpKeyNumber;
            *count = cnt;
        }   
    }
    else
    {
        ret = REDIS_FAILURE;
    }

    redis_free_reply_bulks(&bulks);
    return ret;
}

