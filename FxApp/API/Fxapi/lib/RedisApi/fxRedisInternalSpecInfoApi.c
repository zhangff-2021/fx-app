#include "redis_api.h"
#include "fxRedisInternalSpecInfoApi.h"
#include "../../../common/include/MemoryAllocFunctionDefinition.h"

int fxRedisSmmInternalSpecInfoAdd(int groupType,char *channel_name)
{
    int ret = 0;

    ret = fxRedisPipeWr(REDIS_DB_SPEC_MQ_NFO, "sadd SmmSpecMq_%d %s",groupType,channel_name);   
    if ( RDS_SUCCESS != ret )
    {
        return REDIS_FAILURE;
    }

    return REDIS_SUCCESS;
}
int fxRedisSmmInternalSpecInfoRem(int groupType,char *channel_name)
{
    int ret = 0;

    ret = fxRedisPipeWr(REDIS_DB_SPEC_MQ_NFO, "srem SmmSpecMq_%d %s",groupType,channel_name);   
    if ( RDS_SUCCESS != ret )
    {
        return REDIS_FAILURE;
    }

    return REDIS_SUCCESS;
}

int fxRedisGmmInternalSpecInfoAdd(int groupType,char *channel_name)
{
    int ret = 0;

    ret = fxRedisPipeWr(REDIS_DB_SPEC_MQ_NFO, "sadd GmmSpecMq_%d '%s'",groupType,channel_name);   
    if ( RDS_SUCCESS != ret )
    {
        return REDIS_FAILURE;
    }

    return REDIS_SUCCESS;
}

int fxRedisEsmInternalSpecInfoAdd(int groupType,char *channel_name)
{
    int ret = 0;

    ret = fxRedisPipeWr(REDIS_DB_SPEC_MQ_NFO, "sadd EsmSpecMq_%d '%s'",groupType,channel_name);   
    if ( RDS_SUCCESS != ret )
    {
        return REDIS_FAILURE;
    }

    return REDIS_SUCCESS;
}

int fxRedisCcmInternalSpecInfoAdd(int groupType,char *channel_name)
{
    int ret = 0;

    ret = fxRedisPipeWr(REDIS_DB_SPEC_MQ_NFO, "sadd CcmSpecMq_%d '%s'",groupType,channel_name);   
    if ( RDS_SUCCESS != ret )
    {
        return REDIS_FAILURE;
    }

    return REDIS_SUCCESS;
}

