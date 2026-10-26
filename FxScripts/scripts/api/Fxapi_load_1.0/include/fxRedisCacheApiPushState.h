#ifndef __fx_REDIS_CACHE_API_PUSH_STATE__
#define __fx_REDIS_CACHE_API_PUSH_STATE__

#include "fxRedisCommon.h"
//#include "FxapiBaseDefinition.h"

typedef struct __redis_cache_api_push_state_data_s__
{
    char        key_number[RDS_MAX_LEN_64];
    char        state_value[RDS_MAX_LEN_64];
}RedisCacheApiPushStateData;

typedef struct __redis_cache_api_push_state_key_s__
{
    char        ccgeid[RDS_MAX_LEN_32];
    char        cc_number[RDS_MAX_LEN_64];
    char        key_number[RDS_MAX_LEN_64];
    char        state_value[RDS_MAX_LEN_64];
}RedisCacheApiPushStateKeyNumber;

int fxRedisCacheApiPushStateAdd(int group_type, unsigned long ccgeid, char *cc_number, char *key_number,int state);

int fxRedisCacheApiPushDataDel(int group_type, unsigned long ccgeid, char *cc_number, char *key_number) ;

int fxRedisCacheApiPushStateDataGet(int group_type, unsigned long ccgeid, char *cc_number, RedisCacheApiPushStateData *stateData, int count);

int fxRedisCacheApiPushStateGetAll(int group_type, RedisCacheApiPushStateKeyNumber **keyData, int *count);

#endif /* __fx_REDIS_CACHE_API_PUSH_STATE__ */
