
#include "redis_api.h"
#include "fxRedisIpcsApi.h"
#include "../../../common/include/MemoryAllocFunctionDefinition.h"


#define DIFFF_TIME_MAX  (24*3600)

/* 计算当前时间到凌晨0点的时间长度，用与ccgeid绑定发送ip的redis超时时长 */
static unsigned long fxRedisCalcTimeLenByAM0()
{
    unsigned long    action_time = 0;
    unsigned long    am0_time = 0;
    unsigned long    diff_time = 0;
    struct   tm      ctime;
    struct   tm      cam0;

    action_time = time(NULL);
    localtime_r((time_t *)&action_time, &ctime);

    ctime.tm_sec = 0;
    ctime.tm_min = 0;
    ctime.tm_hour = 0;
        
    ctime.tm_hour += 24;
    am0_time = (unsigned long)mktime(&ctime);

    diff_time = am0_time - action_time;
    if(diff_time > DIFFF_TIME_MAX)
    {
        diff_time = DIFFF_TIME_MAX;
    }

    return diff_time; 
}

int fxRedisCRUIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZADD cru:%d %lu %s:%d:%s", 
                          groupType, time(NULL), ip, port, hostname);
    return ret;
}

int fxRedisSSUIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZADD ssu:%d %lu %s:%d:%s", 
                          groupType, time(NULL), ip, port, hostname);
    return ret;
}

int fxRedisSPUIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZADD spu:%d %lu %s:%d:%s", 
                          groupType, time(NULL), ip, port, hostname);
    return ret;
}

int fxRedisCSPIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZADD csp:%d %lu %s:%d:%s", 
                          groupType, time(NULL), ip, port, hostname);
    return ret;
}

int fxRedisASPIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZADD asp:%d %lu %s:%d:%s", 
                          groupType, time(NULL), ip, port, hostname);
    return ret;
}

int fxRedisCCSIpInfoAdd(
    char *ip,int port,char *hostname,int groupType,int state)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZADD ccs:%d %lu %s:%d:%s", 
                                       groupType, time(NULL), ip, port, hostname);
    return ret;
}

static int fxRedisCRUIpInfoDel(int groupType,char *key)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZREM cru:%d %s",groupType, key);
    return ret;
}

static int fxRedisSSUIpInfoDel(int groupType,char *key)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZREM ssu:%d %s",groupType, key);
    return ret;
}

static int fxRedisSPUIpInfoDel(int groupType,char *key)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZREM spu:%d %s",groupType, key);
    return ret;
}

static int fxRedisCSPIpInfoDel(int groupType,char *key)
{
    int  ret = REDIS_SUCCESS;
    char sql_buf[1024] = { 0 };

    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZREM csp:%d %s",groupType, key);
    return ret;
}

static int fxRedisCCSIpInfoDel(int groupType,char *key)
{
    int  ret = REDIS_SUCCESS;
    
    ret = fxRedisPipeWr(REDIS_DB_IPCS_DATA, "ZREM ccs:%d %s",groupType, key);
    return ret;
}

static int fxRedisCRUIpInfoGet(int groupType,char *ipInfo)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;
    unsigned long now = time(NULL);
    snprintf(sql_buf,sizeof(sql_buf),"ZREVRANGEBYSCORE cru:%d %lu %lu",groupType, now, now - IPINFO_TIMEOUT);
    ret = fxRedisPipeRd(REDIS_DB_IPCS_DATA, sql_buf, &bulks);   
    if ( RDS_SUCCESS == ret )
    {
        int count = bulks.nfields;
        int index = rand() % count, i = 0;   
        char ip[64] = {0}, port[16] = {0}, process_name[64] = {0}, tmp_buf[256] = {0};
        char value_ip[64] = {64}, value_port[64] = {0}, value_process_name[64] = {0};

        bulk_value = bulks.bulks + index;
        strcpy(tmp_buf, bulk_value->value);
        sscanf(tmp_buf, "%[^:]:%[^:]:%[^:]", ip, port, process_name);

        for( i = 0; i < count; i++)
        {     
            bulk_value = bulks.bulks + i;
            sscanf(bulk_value->value, "%[^:]:%[^:]:%[^:]", value_ip, value_port, value_process_name);
            if(0 == strcmp(value_process_name, process_name))
            {
                strcpy(ipInfo, bulk_value->value);
                break;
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

static int fxRedisSSUIpInfoGet(int groupType,char *ipInfo)
{   
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;
    unsigned long now = time(NULL);
    snprintf(sql_buf,sizeof(sql_buf),"ZREVRANGEBYSCORE ssu:%d %lu %lu",groupType, now, now - IPINFO_TIMEOUT);
    ret = fxRedisPipeRd(REDIS_DB_IPCS_DATA, sql_buf, &bulks);   
    if ( RDS_SUCCESS == ret )
    {
        int count = bulks.nfields;
        int index = rand() % count, i = 0;   
        char ip[64] = {0}, port[16] = {0}, process_name[64] = {0}, tmp_buf[256] = {0};
        char value_ip[64] = {64}, value_port[64] = {0}, value_process_name[64] = {0};

        bulk_value = bulks.bulks + index;
        strcpy(tmp_buf, bulk_value->value);
        sscanf(tmp_buf, "%[^:]:%[^:]:%[^:]", ip, port, process_name);

        for( i = 0; i < count; i++)
        {     
            bulk_value = bulks.bulks + i;
            sscanf(bulk_value->value, "%[^:]:%[^:]:%[^:]", value_ip, value_port, value_process_name);
            if(0 == strcmp(value_process_name, process_name))
            {
                strcpy(ipInfo, bulk_value->value);
                break;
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

static int fxRedisSPUIpInfoGet(int groupType,char *ipInfo)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;
    unsigned long now = time(NULL);
    snprintf(sql_buf,sizeof(sql_buf),"ZREVRANGEBYSCORE spu:%d %lu %lu",groupType, now, now - IPINFO_TIMEOUT);
    ret = fxRedisPipeRd(REDIS_DB_IPCS_DATA, sql_buf, &bulks);   
    if ( RDS_SUCCESS == ret )
    {
        int count = bulks.nfields;
        int index = rand() % count, i = 0;   
        char ip[64] = {0}, port[16] = {0}, process_name[64] = {0}, tmp_buf[256] = {0};
        char value_ip[64] = {64}, value_port[64] = {0}, value_process_name[64] = {0};

        bulk_value = bulks.bulks + index;
        strcpy(tmp_buf, bulk_value->value);
        sscanf(tmp_buf, "%[^:]:%[^:]:%[^:]", ip, port, process_name);

        for( i = 0; i < count; i++)
        {     
            bulk_value = bulks.bulks + i;
            sscanf(bulk_value->value, "%[^:]:%[^:]:%[^:]", value_ip, value_port, value_process_name);
            if(0 == strcmp(value_process_name, process_name))   
            {
                strcpy(ipInfo, bulk_value->value);
                break;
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

static int fxRedisCSPIpInfoGet(int groupType,char *ipInfo)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;
    unsigned long now = time(NULL);
    snprintf(sql_buf,sizeof(sql_buf),"ZREVRANGEBYSCORE csp:%d %lu %lu",groupType, now, now - IPINFO_TIMEOUT);
    ret = fxRedisPipeRd(REDIS_DB_IPCS_DATA, sql_buf, &bulks);   
    if ( RDS_SUCCESS == ret )
    {
        int count = bulks.nfields;
        int index = rand() % count, i = 0;   
        char ip[64] = {0}, port[16] = {0}, process_name[64] = {0}, tmp_buf[256] = {0};
        char value_ip[64] = {64}, value_port[64] = {0}, value_process_name[64] = {0};
        
        bulk_value = bulks.bulks + index;
        strcpy(tmp_buf, bulk_value->value);
        sscanf(tmp_buf, "%[^:]:%[^:]:%[^:]", ip, port, process_name);

        for( i = 0; i < count; i++)
        {     
            bulk_value = bulks.bulks + i;
            sscanf(bulk_value->value, "%[^:]:%[^:]:%[^:]", value_ip, value_port, value_process_name);
            if(0 == strcmp(value_process_name, process_name))
            {
                strcpy(ipInfo, bulk_value->value);
                break;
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

static int fxRedisASPIpInfoGet(int groupType,char *ipInfo)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;
    unsigned long now = time(NULL);
    snprintf(sql_buf,sizeof(sql_buf),"ZREVRANGEBYSCORE asp:%d %lu %lu",groupType, now, now - IPINFO_TIMEOUT);
    ret = fxRedisPipeRd(REDIS_DB_IPCS_DATA, sql_buf, &bulks);   
    if ( RDS_SUCCESS == ret )
    {
        int count = bulks.nfields;
        int index = rand() % count, i = 0;   
        char ip[64] = {0}, port[16] = {0}, process_name[64] = {0}, tmp_buf[256] = {0};

        bulk_value = bulks.bulks + index;
        strcpy(tmp_buf, bulk_value->value);
        sscanf(tmp_buf, "%[^:]:%[^:]:%[^:]", ip, port, process_name);

        for( i = 0; i < count; i++)
        {     
            bulk_value = bulks.bulks + i;
            if( NULL != strstr(bulk_value->value, process_name) )
            {
                strcpy(ipInfo, bulk_value->value);
                break;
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

static int fxRedisCCSIpInfoGet(int groupType,char *ipInfo)
{
    char sql_buf[REDIS_CMD_LEN] = {0};
    int ret = 0;
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;
    unsigned long now = time(NULL);
    snprintf(sql_buf,sizeof(sql_buf),"ZREVRANGEBYSCORE ccs:%d %lu %lu",groupType, now, now - IPINFO_TIMEOUT);
    ret = fxRedisPipeRd(REDIS_DB_IPCS_DATA, sql_buf, &bulks);   
    if ( RDS_SUCCESS == ret )
    {
        int count = bulks.nfields;
        int index = rand() % count, i = 0;   
        char ip[64] = {0}, port[16] = {0}, process_name[64] = {0}, tmp_buf[256] = {0};
        char value_ip[64] = {64}, value_port[64] = {0}, value_process_name[64] = {0};

        bulk_value = bulks.bulks + index;
        strcpy(tmp_buf, bulk_value->value);
        sscanf(tmp_buf, "%[^:]:%[^:]:%[^:]", ip, port, process_name);

        for( i = 0; i < count; i++)
        {     
            bulk_value = bulks.bulks + i;
            sscanf(bulk_value->value, "%[^:]:%[^:]:%[^:]", value_ip, value_port, value_process_name);
            if(0 == strcmp(value_process_name, process_name))
            {
                strcpy(ipInfo, bulk_value->value);
                break;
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

static int fxRedisBindCRUIpInfoAdd( unsigned long ccgeid, char *ipInfo )
{
    int  ret = REDIS_SUCCESS;
    char sql_buf[1024] = { 0 };

    snprintf(sql_buf, sizeof(sql_buf), "SET %%lu %%s |EXPIRE %lu %d", 
                                       ccgeid, fxRedisCalcTimeLenByAM0());
    ret = fxRedisPipeWr(REDIS_DB_CRU_BIND, sql_buf, ccgeid, ipInfo);
    return ret;
}

static int fxRedisBindSSUIpInfoAdd( unsigned long ccgeid, char *ipInfo )
{
    int  ret = REDIS_SUCCESS;
    char sql_buf[1024] = { 0 };

    snprintf(sql_buf, sizeof(sql_buf), "SET %%lu %%s |EXPIRE %lu %d", 
                                       ccgeid, fxRedisCalcTimeLenByAM0());
    ret = fxRedisPipeWr(REDIS_DB_SSU_BIND, sql_buf, ccgeid, ipInfo);
    return ret;
}

static int fxRedisBindCSPIpInfoAdd( unsigned long ccgeid, char *ipInfo )
{
    int  ret = REDIS_SUCCESS;
    char sql_buf[1024] = { 0 };

    snprintf(sql_buf, sizeof(sql_buf), "SET %%lu %%s |EXPIRE %lu %d",
                                       ccgeid, fxRedisCalcTimeLenByAM0());
    ret = fxRedisPipeWr(REDIS_DB_CSP_BIND, sql_buf, ccgeid, ipInfo);
    return ret;
}

static int fxRedisBindASPIpInfoAdd( unsigned long ccgeid, char *ipInfo )
{
    int  ret = REDIS_SUCCESS;
    char sql_buf[1024] = { 0 };

    snprintf(sql_buf, sizeof(sql_buf), "SET %%lu %%s |EXPIRE %lu %d",
                                       ccgeid, fxRedisCalcTimeLenByAM0());
    ret = fxRedisPipeWr(REDIS_DB_ASP_BIND, sql_buf, ccgeid, ipInfo);
    return ret;
}

static int fxRedisBindCCSIpInfoAdd( unsigned long ccgeid, char *ipInfo )
{
    int  ret = REDIS_SUCCESS;
    char sql_buf[1024] = { 0 };

    snprintf(sql_buf, sizeof(sql_buf), "SET %%lu %%s |EXPIRE %lu %d",
                                       ccgeid, fxRedisCalcTimeLenByAM0());
    ret = fxRedisPipeWr(REDIS_DB_CCS_BIND, sql_buf, ccgeid, ipInfo);
    return ret;
}

static int fxRedisBindSPUIpInfoAdd( unsigned long ccgeid, char *ipInfo )
{
    int  ret = REDIS_SUCCESS;
    char sql_buf[1024] = { 0 };

    snprintf(sql_buf, sizeof(sql_buf), "SET %%lu %%s |EXPIRE %lu %d",
                                       ccgeid, fxRedisCalcTimeLenByAM0());
    ret = fxRedisPipeWr(REDIS_DB_SPU_BIND, sql_buf, ccgeid, ipInfo);
    return ret;
}

static int fxRedisBindCRUIpInfoGet( unsigned long ccgeid, char *ip, char *port )
{
    int ret = REDIS_SUCCESS;
    redis_reply_bulks bulks;
    char sql_buf[1024] = { 0 };

    memset(&bulks,0,sizeof(redis_reply_bulks));
    snprintf(sql_buf, sizeof(sql_buf), "get %lu", ccgeid);
    ret = fxRedisPipeRd(REDIS_DB_CRU_BIND, sql_buf, &bulks);
    if(RDS_SUCCESS == ret)
    {
        rds_bulk *bulk_value = bulks.bulks;
        sscanf(bulk_value->value, "%[^:]:%[^:]", ip, port);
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

static int fxRedisBindSSUIpInfoGet( unsigned long ccgeid, char *ip, char *port )
{
    int ret = REDIS_SUCCESS;
    redis_reply_bulks bulks;
    char sql_buf[1024] = { 0 };

    memset(&bulks,0,sizeof(redis_reply_bulks));
    snprintf(sql_buf, sizeof(sql_buf), "get %lu", ccgeid);
    ret = fxRedisPipeRd(REDIS_DB_SSU_BIND, sql_buf, &bulks);
    if(RDS_SUCCESS == ret)
    {
        rds_bulk *bulk_value = bulks.bulks;
        sscanf(bulk_value->value, "%[^:]:%[^:]", ip, port);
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

static int fxRedisBindCSPIpInfoGet( unsigned long ccgeid, char *ip, char *port )
{
    int ret = REDIS_SUCCESS;
    redis_reply_bulks bulks;
    char sql_buf[1024] = { 0 };

    memset(&bulks,0,sizeof(redis_reply_bulks));
    snprintf(sql_buf, sizeof(sql_buf), "get %lu", ccgeid);
    ret = fxRedisPipeRd(REDIS_DB_CSP_BIND, sql_buf, &bulks);
    if(RDS_SUCCESS == ret)
    {
        rds_bulk *bulk_value = bulks.bulks;
        sscanf(bulk_value->value, "%[^:]:%[^:]", ip, port);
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

static int fxRedisBindASPIpInfoGet( unsigned long ccgeid, char *ip, char *port )
{
    int ret = REDIS_SUCCESS;
    redis_reply_bulks bulks;
    char sql_buf[1024] = { 0 };

    memset(&bulks,0,sizeof(redis_reply_bulks));
    snprintf(sql_buf, sizeof(sql_buf), "get %lu", ccgeid);
    ret = fxRedisPipeRd(REDIS_DB_ASP_BIND, sql_buf, &bulks);
    if(RDS_SUCCESS == ret)
    {
        rds_bulk *bulk_value = bulks.bulks;
        sscanf(bulk_value->value, "%[^:]:%[^:]", ip, port);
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

static int fxRedisBindCCSIpInfoGet( unsigned long ccgeid, char *ip, char *port )
{
    int ret = REDIS_SUCCESS;
    redis_reply_bulks bulks;
    char sql_buf[1024] = { 0 };

    memset(&bulks,0,sizeof(redis_reply_bulks));
    snprintf(sql_buf, sizeof(sql_buf), "get %lu", ccgeid);
    ret = fxRedisPipeRd(REDIS_DB_CCS_BIND, sql_buf, &bulks);
    if(RDS_SUCCESS == ret)
    {
        rds_bulk *bulk_value = bulks.bulks;
        sscanf(bulk_value->value, "%[^:]:%[^:]", ip, port);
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

static int fxRedisBindSPUIpInfoGet( unsigned long ccgeid, char *ip, char *port )
{
    int ret = REDIS_SUCCESS;
    redis_reply_bulks bulks;
    char sql_buf[1024] = { 0 };

    memset(&bulks,0,sizeof(redis_reply_bulks));
    snprintf(sql_buf, sizeof(sql_buf), "get %lu", ccgeid);
    ret = fxRedisPipeRd(REDIS_DB_SPU_BIND, sql_buf, &bulks);
    if(RDS_SUCCESS == ret)
    {
        rds_bulk *bulk_value = bulks.bulks;
        sscanf(bulk_value->value, "%[^:]:%[^:]", ip, port);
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

int fxRedisBindCRUIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port )
{
    char bugIpInfo[256] = {0};
    int  ret            = REDIS_FAILURE;

    ret = fxRedisBindCRUIpInfoGet(ccgeid, ip, port);
    if( 0 != ret)
    {
        ret = fxRedisCRUIpInfoGet(groupType, bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        ret = fxRedisBindCRUIpInfoAdd(ccgeid, bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        sscanf(bugIpInfo, "%[^:]:%[^:]", ip, port);
    }     
    return ret;
}

int fxRedisBindSSUIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port )
{
    char bugIpInfo[256] = {0};
    int  ret            = REDIS_FAILURE;

    ret = fxRedisBindSSUIpInfoGet(ccgeid, ip, port);
    if( 0 != ret)
    {
        ret = fxRedisSSUIpInfoGet(groupType,bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        ret = fxRedisBindSSUIpInfoAdd(ccgeid, bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        sscanf(bugIpInfo, "%[^:]:%[^:]", ip, port);
    }     
    return ret;
}

int fxRedisBindCSPIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port )
{
    char bugIpInfo[256] = {0};
    int  ret            = REDIS_FAILURE;

    ret = fxRedisBindCSPIpInfoGet(ccgeid, ip, port);
    if( 0 != ret)
    {
        ret = fxRedisCSPIpInfoGet(groupType,bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        ret = fxRedisBindCSPIpInfoAdd(ccgeid, bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        sscanf(bugIpInfo, "%[^:]:%[^:]", ip, port);
    }     
    return ret;
}

int fxRedisBindASPIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port )
{
    char bugIpInfo[256] = {0};
    int  ret            = REDIS_FAILURE;

    ret = fxRedisBindASPIpInfoGet(ccgeid, ip, port);
    if( 0 != ret)
    {
        ret = fxRedisASPIpInfoGet(groupType,bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        ret = fxRedisBindASPIpInfoAdd(ccgeid, bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        sscanf(bugIpInfo, "%[^:]:%[^:]", ip, port);
    }     
    return ret;
}

int fxRedisBindCCSIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port )
{
    char bugIpInfo[256] = {0};
    int  ret            = REDIS_FAILURE;

    ret = fxRedisBindCCSIpInfoGet(ccgeid, ip, port);
    if( 0 != ret)
    {
        ret = fxRedisCCSIpInfoGet(groupType,bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        ret = fxRedisBindCCSIpInfoAdd(ccgeid, bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        sscanf(bugIpInfo, "%[^:]:%[^:]", ip, port);
    }     
    return ret;
}

int fxRedisBindSPUIpInfoCommonGet( unsigned long ccgeid, int groupType, char *ip, char *port )
{
    char bugIpInfo[256] = {0};
    int  ret            = REDIS_FAILURE;

    ret = fxRedisBindSPUIpInfoGet(ccgeid, ip, port);
    if( 0 != ret)
    {
        ret = fxRedisSPUIpInfoGet(groupType,bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        ret = fxRedisBindSPUIpInfoAdd(ccgeid, bugIpInfo);
        if(REDIS_SUCCESS != ret)
        {
            return ret;
        }
        sscanf(bugIpInfo, "%[^:]:%[^:]", ip, port);
    }     
    return ret;
}

int fxRedisCommonFlushdb(int db_index)
{
    int  ret = REDIS_SUCCESS;
    char sql_buf[1024] = { 0 };

    snprintf(sql_buf, sizeof(sql_buf), "flushdb");
    ret = fxRedisPipeWr(db_index, sql_buf);
    return ret;
}

