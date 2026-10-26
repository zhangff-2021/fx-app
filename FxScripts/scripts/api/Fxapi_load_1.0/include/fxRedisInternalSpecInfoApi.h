#ifndef __fx_REDIS_INTERNAL_SPEC_API_H__
#define __fx_REDIS_INTERNAL_SPEC_API_H__

#include "fxRedisCommon.h"
//#include "FxapiBaseDefinition.h"
//#include "callcentermq.h"

int fxRedisSmmInternalSpecInfoAdd(int groupType,char *channel_name);

int fxRedisGmmInternalSpecInfoAdd(int groupType,char *channel_name);

int fxRedisEsmInternalSpecInfoAdd(int groupType,char *channel_name);

int fxRedisCcmInternalSpecInfoAdd(int groupType,char *channel_name);

#endif

