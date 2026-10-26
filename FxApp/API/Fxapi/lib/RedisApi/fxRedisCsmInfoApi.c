#include "redis_api.h"
#include "fxRedisCommon.h"
#include "fxRedisCsmInfoApi.h"
#include "../../../common/include/MemoryAllocFunctionDefinition.h"

#define TIMEOUT 3600

int fxRedisCsmSpecAdd(
    char *key,
    char *channel)
{
    int  ret = REDIS_SUCCESS;
    char sql_buf[1024] = { 0 };

    if(key == NULL || channel == NULL)
    {
        return REDIS_EINVAL;
    }

    snprintf(sql_buf, sizeof(sql_buf), "HMSET %s specIntId '%s' | expire %s %d", key, channel, key, TIMEOUT);
    ret = fxRedisPipeWr(REDIS_DB_CSM_MQ, sql_buf);

    return ret;
}


int fxRedisCsmSpecGet(
    char *key,
    char *channel)
{
    int  ret = REDIS_SUCCESS;
    redis_reply_bulks bulks;
    char sql_buf[REDIS_CMD_LEN] = {0};

    if(key == NULL || channel == NULL)
    {
        return REDIS_EINVAL;
    }

    memset(&bulks,0,sizeof(redis_reply_bulks));
    snprintf(sql_buf,sizeof(sql_buf),"hmget %s specIntId", key);
    ret = fxRedisPipeRd(REDIS_DB_CSM_MQ, sql_buf, &bulks);
    if(RDS_SUCCESS == ret)
    {
        rds_bulk *bulk_value = bulks.bulks;
        strcpy(channel, bulk_value->value);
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
    return ret;
}

int fxRedisCsmCcgeidAdd(unsigned long ccgeid)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    redisReply reply;
    unsigned long score = 0;

    score = time(NULL);
    snprintf(sql_buf,sizeof(sql_buf),"zadd %%s %%lu %%lu |expire %s %d",  CSM_CLEAN_TASK, TIMEOUT*8);
    ret = fxRedisPipeWr2(REDIS_DB_CCGEID_SET, &reply, sql_buf, CSM_CLEAN_TASK, score, ccgeid);   
    if ( RDS_SUCCESS != ret )
    {
        return REDIS_FAILURE;
    }
    else
    {
        if(REDIS_REPLY_INTEGER == reply.type)
        {
            if(0 == reply.integer)
            {
                ret = REDIS_FAILURE;
            }
            else
            {
                ret = REDIS_SUCCESS;
            }
        }
    }

    return ret;
}

int fxRedisCsmCcgeidCountGet(int *count, int interval)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;
    int i = 0;
    unsigned long now = 0;
    now = time(NULL);
    snprintf(sql_buf,sizeof(sql_buf),"zcount %s %lu %lu", CSM_CLEAN_TASK, now - interval, now);
    ret = fxRedisPipeRd(REDIS_DB_CCGEID_SET, sql_buf, &bulks);   
    if ( RDS_SUCCESS == ret )
    {
       bulk_value = bulks.bulks; 
       *count = atoi(bulk_value->value);
    }
    else
    {
        return REDIS_FAILURE;
    }

    redis_free_reply_bulks(&bulks);
    return fxRedisLog(ret, sql_buf);

}


int fxRedisCsmCcgeidClean(int count)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    
    memset(sql_buf,0,sizeof(sql_buf));
    snprintf(sql_buf,sizeof(sql_buf),"zremrangebyrank %s %lu %lu", CSM_CLEAN_TASK, 0, 500);
    ret = fxRedisPipeWr(REDIS_DB_CCGEID_SET, sql_buf);   

    return ret;
}
