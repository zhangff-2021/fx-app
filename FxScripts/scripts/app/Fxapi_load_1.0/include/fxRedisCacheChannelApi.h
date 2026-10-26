#ifndef __fx_REDIS_CACHE_CHANNEL_API_H__
#define __fx_REDIS_CACHE_CHANNEL_API_H__

#include "fxRedisCommon.h"
//#include "FxapiBaseDefinition.h"

int fxRedisCacheChannelDataRemove(int db_index, char *key);

int fxRedisCacheChannelDataExpireTime(int db_index, char *key, int timeout);

int fxRedisCacheChannelDataAdd(int db_index, char *key, char *specIntId, int timeout);

int fxRedisCacheChannelDataGet(int db_index, char *key, char *specIntId);

#endif /* __fx_REDIS_CACHE_CHANNEL_API_H__ */
