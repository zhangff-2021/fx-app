#ifndef __fx_REDIS_IPCS_API_H__
#define __fx_REDIS_IPCS_API_H__

#include "fxRedisCommon.h"
//#include "FxapiBaseDefinition.h"

#define IPINFO_TIMEOUT     910
#define BINDIPINFO_TIMEOUT 3600

int fxRedisCRUIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state);

int fxRedisSSUIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state);

int fxRedisCSPIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state);

int fxRedisCCSIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state);

int fxRedisSPUIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state);

int fxRedisBindCRUIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port );

int fxRedisBindSSUIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port );

int fxRedisBindCSPIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port );

int fxRedisBindASPIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port );

int fxRedisBindCCSIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port );

int fxRedisBindSPUIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port );

int fxRedisCommonFlushdb(int db_index);

#endif
