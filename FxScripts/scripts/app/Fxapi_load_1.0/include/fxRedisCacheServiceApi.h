#ifndef __fx_REDIS_CACHE_SERVICE_API_H__
#define __fx_REDIS_CACHE_SERVICE_API_H__

#include "fxRedisCommon.h"
//#include "FxapiBaseDefinition.h"

typedef struct __redis_cache_service_data_s__
{
    char        cacheServiceData[RDS_MAX_LEN_COLUMN]; 
}RedisCacheServiceData;

int fxRedisCacheServiceDataAdd(int db_index, int group_type, int pIndex, char *data);

int fxRedisCacheServiceDataDel(int db_index, int group_type, int pIndex, char *data);

int fxRedisCacheServiceDataGet(int db_index, int group_type, int pIndex, RedisCacheServiceData **serviceData, int *serviceDataCount);

#endif /* __fx_REDIS_CACHE_SERVICE_API_H__ */
