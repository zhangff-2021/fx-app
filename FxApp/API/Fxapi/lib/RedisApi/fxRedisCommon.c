#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hiredis.h"
#include "redis_api.h"
#include "fxRedisCommon.h"
#include "LogApi.h"

#define fx_REDIS_API     "RedisApi"

redis_info_t redis_db_local;

redis_info_t *fxRedisInfoIdxGet(int index)
{
    return &redis_db_local;
}


void fxRedisStrValueConvert(char * dst,int dst_len,redisReply *r,int *count)
{
     if(REDIS_REPLY_STRING == r->type || REDIS_REPLY_STATUS == r->type || REDIS_REPLY_ERROR == r->type)
     {  
        snprintf(dst,dst_len,"%.*s",r->len,r->str);
     }
     else if(REDIS_REPLY_INTEGER == r->type)
     {
         snprintf(dst,dst_len,"%lld",r->integer);
     }
     else if(REDIS_REPLY_NIL == r->type)
     {
         strcpy(dst,"");
         (*count)++;
     }
     else
     {
         strcpy(dst,"");
     }
}

void fxRedisIntValueConvert(int *dst,redisReply *r,int *count)
{
     if(REDIS_REPLY_STRING == r->type)
     {
         char tmp_buf[RDS_MAX_LEN_COLUMN] = {0};
         snprintf(tmp_buf,RDS_MAX_LEN_COLUMN,"%.*s",r->len,r->str);
         *dst = atoi(tmp_buf);
     }
     else if(REDIS_REPLY_INTEGER == r->type )
     {
         *dst = r->integer;
     }
     else if(REDIS_REPLY_NIL == r->type)
     {
         *dst = -1;
         (*count)++;
     }
     else
     {
         *dst = -1;
     }
}

int fxRedisWr(int db_index, char *fmt, ...)
{
    int ret = REDIS_EINVAL;    
    va_list ap;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);
    
    ret = redis_open(rds_info);
    if( RDS_SUCCESS != ret )
    {
        goto on_return;
    }

    va_start(ap,fmt);
    ret = redis_exec_wr(rds_info, db_index, fmt, ap);
    if ( RDS_SUCCESS != ret )
    {
        goto on_return;
    }

on_return:    
	va_end(ap);
    return ret;
}

int fxRedisWr2(int db_index, char *fmt, ...)
{
    int ret = REDIS_EINVAL;    
    va_list ap;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);
    
    ret = redis_open(rds_info);
    if( RDS_SUCCESS != ret )
    {
        goto on_return;
    }

    va_start(ap,fmt);
    ret = redis_exec_wr2(rds_info, db_index, fmt, ap);
    if ( RDS_SUCCESS != ret )
    {
        goto on_return;
    }

on_return:    
	va_end(ap);
    return ret;
}


int fxRedisRd(int db_index, char *sql_buf, redisReply **reply)
{
    int ret = REDIS_EINVAL;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);

    if ( 0 == strlen(sql_buf) )
    {
        *reply = NULL;
		goto on_return;
    }
    
    ret = redis_open(rds_info);
    if ( RDS_SUCCESS != ret )
    {
        *reply = NULL;
		goto on_return;
    }

    ret = redis_exec_rd(rds_info, db_index, sql_buf, reply);
	if ( RDS_SUCCESS != ret )
	{
		*reply = NULL;
	}

on_return:
	return ret;
}

int fxRedisEvalWr(int db_index, char *sql_buf)
{
    int ret = REDIS_EINVAL;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);

	if ( 0 == strlen(sql_buf) )
	{
		goto on_return;
	}
	
    ret = redis_open(rds_info);
    if( RDS_SUCCESS != ret )
    {
		goto on_return;
    }

    ret = redis_wr_eval(rds_info, sql_buf);
	if ( RDS_SUCCESS != ret )
	{
		goto on_return;
	}

on_return:
	return ret;
}


int fxRedisEvalRd(int db_index, char *sql_buf, redis_reply_bulks *bulks)
{
    int ret = REDIS_EINVAL;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);

    memset(bulks, 0, sizeof(redis_reply_bulks));
    if ( 0 == strlen(sql_buf) )
    {
		goto on_return;
    }
    
    ret = redis_open(rds_info);
    if ( RDS_SUCCESS != ret )
    {
		goto on_return;
    }

    ret = redis_rd_eval(rds_info, sql_buf, bulks);

on_return:
	return ret;
}


int fxRedisPipeWr(int db_index, char * fmt,...)
{
    int ret = REDIS_EINVAL;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);
	va_list ap;
	
    ret = redis_open(rds_info);
    if( RDS_SUCCESS != ret )
    {
		goto on_return;
    }

	va_start(ap,fmt);
    ret = redis_wr_pipe(rds_info, db_index, fmt, ap);
	if ( RDS_SUCCESS != ret )
	{
		goto on_return;
	}

on_return:    
	va_end(ap);
	return ret;
}

int fxRedisPipeWr2(int db_index, redisReply * reply, char * fmt,...)
{
    int ret = REDIS_EINVAL;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);
	va_list ap;
	
    ret = redis_open(rds_info);
    if( RDS_SUCCESS != ret )
    {
		goto on_return;
    }

	va_start(ap,fmt);
    ret = redis_wr_pipe2(reply, rds_info, db_index, fmt, ap);
	if ( RDS_SUCCESS != ret )
	{
		goto on_return;
	}

on_return:    
	va_end(ap);
	return ret;
}

int emicRedisPipeWr3(int db_index, redisReply ** reply, char * fmt,...)
{
    int ret = REDIS_EINVAL;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);
	va_list ap;
	
    ret = redis_open(rds_info);
    if( RDS_SUCCESS != ret )
    {
		goto on_return;
    }

	va_start(ap,fmt);
    ret = redis_wr_pipe3(reply, rds_info, db_index, fmt, ap);
	if ( RDS_SUCCESS != ret )
	{
		goto on_return;
	}

on_return:    
	va_end(ap);
	return ret;
}

int fxRedisPipeRd(int db_index, char *sql_buf, redis_reply_bulks *bulks)
{
    int ret = REDIS_EINVAL;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);

    memset(bulks, 0, sizeof(redis_reply_bulks));
    if ( 0 == strlen(sql_buf) )
    {
		goto on_return;
    }
    
    ret = redis_open(rds_info);
    if ( RDS_SUCCESS != ret )
    {
		goto on_return;
    }

    ret = redis_rd_pipe(rds_info, db_index, sql_buf, bulks);

on_return:
	return ret;
}

int fxRedisPipeScanRd(int db_index, char *sql_buf, redis_reply_bulks *bulks)
{
    int ret = REDIS_EINVAL;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);

    memset(bulks, 0, sizeof(redis_reply_bulks));
    if ( 0 == strlen(sql_buf) )
    {
		goto on_return;
    }
    
    ret = redis_open(rds_info);
    if ( RDS_SUCCESS != ret )
    {
		goto on_return;
    }

    ret = redis_scan_rd_pipe(rds_info, db_index, sql_buf, bulks);

on_return:
	return ret;
}


int fxRedisPipeExtRd(int db_index, char *sql_buf, redis_reply_bulks *bulks)
{
    int ret = REDIS_EINVAL;
    redis_info_t *rds_info = fxRedisInfoIdxGet(db_index);

    if ( 0 == strlen(sql_buf) )
    {
		goto on_return;
    }
    
    ret = redis_open(rds_info);
    if ( RDS_SUCCESS != ret )
    {
		goto on_return;
    }

    ret = redis_ext_rd_pipe(rds_info, db_index, sql_buf, bulks);

on_return:
	return ret;
}

void fxRedisInit(char *redisHost,char *redisUsername,char *redisPassword,int redisPort)
{
    redis_init_mutex(&redis_db_local);
	//redis_init_instance(&redis_db_local, 0, "localhost", 6379);

    /*init db local*/
    redis_db_local.type = 0;
    redis_db_local.redis = NULL;
    strcpy(redis_db_local.ip, redisHost);
    //strcpy(redis_db_local.ip, "10.54.36.15");	/* FIXME */
    
    redis_db_local.port = redisPort;

    redis_db_local.db_count = 0;
	redis_db_local.db_idx = 0;

    strcpy(redis_db_local.user, redisUsername);
    strcpy(redis_db_local.pswd, redisPassword);
    //strcpy(redis_db_local.pswd, "r3dis");		/* FIXME */
}

int fxRedisLog(int ret, char *redisBuf)
{
    if(RDS_SUCCESS != ret)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, fx_REDIS_API,"redisError[%d]: %s",ret, redisBuf);
    }
    else
    {
        FxDev_sys_log(LOG_LEVEL_DEBUG, fx_REDIS_API,"redisSuccess: %s", redisBuf);
    }
    return ret;
}

