#ifndef __fx_REDIS_CSM_INFO_API_H__
#define __fx_REDIS_CSM_INFO_API_H__

#define CSM_CLEAN_TASK "CsmCleanTaskCcgeidSet"

int fxRedisCsmSpecAdd(
    char *key,
    char *channel);

int fxRedisCsmSpecGet(
    char *key,
    char *channel);

int fxRedisCsmCcgeidAdd(
    unsigned long ccgeid);













#endif
