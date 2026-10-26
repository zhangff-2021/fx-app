#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 700
#endif

#include <stdio.h>  
#include <stdlib.h>   
#include <string.h>  
#include <unistd.h>
#include <sys/time.h>
#include <pthread.h>


#include "hiredis.h"
#include "redis_api.h"
#include "MemoryAllocFunctionDefinition.h"

pthread_mutex_t database_lock;

int redis_auth_db(redis_info_t *rds_info);


int db_lock(pthread_mutex_t *database_lock)
{
    return pthread_mutex_lock(database_lock);
}

int db_unlock(pthread_mutex_t *database_lock)
{
	return pthread_mutex_unlock(database_lock);
}


/* Á¬½Ó Redis Êý¾Ý¿â */
int redis_open(redis_info_t * rds_info)
{
	int ret = RDS_FAILED;
    //redisReply *reply = NULL;

	if ( NULL == rds_info )
	{
		return RDS_FAILED;
	}

    db_lock(&rds_info->lock);
    if ( NULL != rds_info->redis )			/* connection already exist */
    {
        ret = RDS_SUCCESS;
		goto on_return;
    }

    rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
    if ( (NULL == rds_info->redis) ||		/* unlikely */
         (NULL != rds_info->redis && rds_info->redis->err) )  
    {  
        if (rds_info->redis)
        {
            redisFree(rds_info->redis);
            rds_info->redis = NULL;
        }

        ret = RDS_FAILED;
        goto on_return;
    }
    else
    {
        redis_auth_db(rds_info);
    	ret = RDS_SUCCESS;
		goto on_return;		/* on purpose */
    }

on_return:
	db_unlock(&rds_info->lock);
	return ret;
}

/* ¹Ø±ÕÓë Redis ·þÎñÆ÷µÄÁ¬½Ó */
void redis_close(redis_info_t *rds_info)
{
    db_lock(&rds_info->lock);

    if ( NULL == rds_info->redis )
    {
        db_unlock(&rds_info->lock);
        return;
    }
    redisFree(rds_info->redis);
    rds_info->redis = NULL;
    
    db_unlock(&rds_info->lock);
}

/* ¸ù¾ÝË÷ÒýÑ¡Ôñ redis "Êý¾Ý¿â" */
int redis_select_db(redis_info_t *rds_info, int index)
{
    char sql_buf[64] = {0};
    redisReply *reply = NULL;

	if ( NULL == rds_info )
	{
		return RDS_FAILED;
	}

    snprintf(sql_buf, sizeof(sql_buf), "SELECT %d", index);
    reply = (redisReply*) redisCommand(rds_info->redis, sql_buf);
	if ( NULL == reply ||(reply->type == REDIS_REPLY_ERROR))
	{
        if(reply)
        {
            freeReplyObject(reply);
            reply = NULL;
        }
        
        //ÖØÁ¬redis
        if(3 == rds_info->redis->err)
        {
            redisFree(rds_info->redis);
            rds_info->redis = NULL;

            rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
            if ( (NULL == rds_info->redis) || 0 != rds_info->redis->err)
            {
                redisFree(rds_info->redis);
                return RDS_FAILED;
            }
            else
            {
                redis_auth_db(rds_info);
            }

            reply = (redisReply*) redisCommand(rds_info->redis, sql_buf);
            if (NULL == reply ||(reply->type == REDIS_REPLY_ERROR) )
            {
                return RDS_FAILED;
            }
        }
        else
        {
            return RDS_FAILED;
        }
    }

	rds_info->db_idx = index;		/* update current database index */

    if(NULL != reply)
    {
        freeReplyObject(reply);
    }
    return RDS_SUCCESS;
}


int redis_auth_db(redis_info_t *rds_info)
{
    char sql_buf[64] = {0};
    redisReply *reply = NULL;

	if ( NULL == rds_info )
	{
		return RDS_FAILED;
	}

    snprintf(sql_buf, sizeof(sql_buf), "auth %s", rds_info->pswd);
    reply = (redisReply*) redisCommand(rds_info->redis, sql_buf);
	if ( (NULL != reply) && (reply->type == REDIS_REPLY_ERROR) )
	{
       freeReplyObject(reply);
       return RDS_FAILED;
    }

    if(NULL != reply)
    {
        freeReplyObject(reply);
    }
    return RDS_SUCCESS;
}


/*
 * ÔÚ±àºÅÎª index µÄ Redis Êý¾Ý¿âÉÏÖ´ÐÐÃüÁî buf.
 *
 * == ×¢Òâ ==
 * ¸Ã½Ó¿Ú½öÓÃÓÚÖ´ÐÐ_ÐÞ¸Ä_ÀàÃüÁî(Èç SQL ÖÐµÄ 'INSERT', 'UPDATE' µÈ),
 * ÒòÎª¸Ã½Ó¿Ú²¢²»½âÎö Redis µÄ·µ»Ø½á¹û. Èç¹ûÓÃ»§Ï£ÍûÖ´ÐÐµÄÊÇ²éÑ¯Àà
 * ÃüÁî, ¿ÉÒÔÊ¹ÓÃ½Ó¿Ú redis_exec_rd().
 */
int redis_exec_wr(redis_info_t *rds_info, int index, char *format, va_list ap)
{
	int        ret = RDS_FAILED, ret_count = 0;
	redisReply *reply = NULL;
    
	db_lock(&rds_info->lock);
	
	if ( NULL == rds_info )
	{
		ret = RDS_FAILED;	/* on purpose */
		goto on_return;
	}

    if ( NULL == format || '\0' == format[0] )
    {
        ret = RDS_FAILED;
        goto on_return;
    }

loop:
	if ( NULL == rds_info->redis || (NULL != rds_info->redis && 0 != rds_info->redis->err))		/* new connection */
	{
		rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
		if ( NULL != rds_info->redis && rds_info->redis->err )
		{
			ret = RDS_FAILED;
			goto on_return;
		}
        else
        {
            redis_auth_db(rds_info);
        }
	}

	ret = redis_select_db(rds_info, index);
	if ( RDS_SUCCESS != ret )
	{
		goto on_return;
	}
    
	reply = (redisReply *) redisvCommand(rds_info->redis, format, ap);
	if ( (NULL == reply) || (REDIS_REPLY_ERROR == reply->type))
	{
        if(reply)
        {
            freeReplyObject(reply);
            reply = NULL;
        }

        //ÖØÁ¬redisÒ»´Î
        if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)
        {
            ret_count++;
            goto loop;
        }
        else
        {
            ret= RDS_FAILED;
            goto on_return;	/* on purpose */
        }
	}

on_return:
	if ( NULL != reply )
	{
		freeReplyObject(reply);
	}
	db_unlock(&rds_info->lock);
	return ret;
}

int redis_exec_wr2(redis_info_t *rds_info, int index, char *format, va_list ap)
{
	int        ret = RDS_FAILED, ret_count = 0;
	redisReply *reply = NULL;
    
	db_lock(&rds_info->lock);
	
	if ( NULL == rds_info )
	{
		ret = RDS_FAILED;	/* on purpose */
		goto on_return;
	}

    if ( NULL == format || '\0' == format[0] )
    {
        ret = RDS_FAILED;
        goto on_return;
    }

loop:
	if ( NULL == rds_info->redis || (NULL != rds_info->redis && 0 != rds_info->redis->err))		/* new connection */
	{
		rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
		if ( NULL != rds_info->redis && rds_info->redis->err )
		{
			ret = RDS_FAILED;
			goto on_return;
		}
        else
        {
            redis_auth_db(rds_info);
        }
	}

	ret = redis_select_db(rds_info, index);
	if ( RDS_SUCCESS != ret )
	{
		goto on_return;
	}
    
	reply = (redisReply *) redisvCommand(rds_info->redis, format, ap);
	if ( (NULL == reply) || (REDIS_REPLY_ERROR == reply->type))
	{
        if(reply)
        {
            freeReplyObject(reply);
            reply = NULL;
        }

        //ÖØÁ¬redisÒ»´Î
        if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)
        {
            ret_count++;
            goto loop;
        }
        else
        {
            ret= RDS_FAILED;
            goto on_return;	/* on purpose */
        }
	}

    if(REDIS_REPLY_INTEGER == reply->type)
    {
        if( 0 == reply->integer )
        {
            ret= RDS_SUCCESS;
            goto on_return;	/* on purpose */
        }
        else
        {
            ret= RDS_FALSE;
            goto on_return;	/* on purpose */
        }
    }

on_return:
	if ( NULL != reply )
	{
		freeReplyObject(reply);
	}
	db_unlock(&rds_info->lock);
	return ret;
}


/*
 * ÔÚ±àºÅÎª index µÄ Redis Êý¾Ý¿âÉÏÖ´ÐÐÃüÁî buf.
 *
 * == ×¢Òâ ==
 * ¸Ã½Ó¿Ú½öÓÃÓÚÖ´ÐÐ_²éÑ¯_ÀàÃüÁî, ¾ÍÊÇËµÈÎºÎ»áÐÞ¸Ä Redis Êý¾Ý¿âµÄ
 * Redis ÃüÁî¶¼²»½¨ÒéÊ¹ÓÃ¸Ã½Ó¿Ú, ¿ÉÒÔ¿¼ÂÇÊ¹ÓÃ½Ó¿Ú redis_exec_wr.
 *     ¿¼ÂÇµ½²éÑ¯½á¹ûµÄ¸´ÔÓÐÔ, ¸Ã½Ó¿Ú²»½âÎö Redis µÄ·µ»Ø½á¹û(ÓÐÒ»
 * ¸öÀýÍâ: µ± Redis ·µ»Ø REDIS_REPLY_ERROR Ê±, ¸Ã½Ó¿ÚÖ±½Ó·µ»Ø³ö´í),
 * ½öÊÇÔ­·â²»¶¯µØ½« Redis µÄ·µ»Ø½á¹û (redisReply ½á¹¹Ìå) ÉÏ´«¸øµ÷
 * ÓÃÕß; 
 *     µ÷ÓÃ¸Ã½Ó¿ÚµÄº¯ÊýÐèÒªÊÖ¶¯µ÷ÓÃº¯Êý freeReplyObject() ÊÍ·Å¸Ã
 * ½á¹¹Ìå !!
 */
int redis_exec_rd(redis_info_t *rds_info, int index, char *buf, redisReply **reply)
{
	int        ret = RDS_FAILED, ret_count = 0;
	redisReply *tmp_reply = NULL;

	db_lock(&rds_info->lock);

	if ( NULL == rds_info )
	{
		ret = RDS_FAILED;		/* on purpose */
		goto on_return;
	}

	if ( NULL == buf || '\0' == buf[0] )
	{
		ret = RDS_FAILED;
		goto on_return;
	}

loop:
	if ( NULL == rds_info->redis || (NULL != rds_info->redis && 0 != rds_info->redis->err))		/* new connection */
	{
		rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
		if ( NULL != rds_info->redis && rds_info->redis->err )
		{
			ret = RDS_FAILED;
			goto on_return;
		}
        else
        {
            redis_auth_db(rds_info);
        }
	}

	ret = redis_select_db(rds_info, index);
	if ( ret != RDS_SUCCESS )
	{
		ret = RDS_FAILED;
		goto on_return;
	}
   
	tmp_reply = (redisReply *) redisCommand(rds_info->redis, buf);
	if(NULL == tmp_reply && 3 == rds_info->redis->err && 0 == ret_count)
    {
        ret_count++;
        goto loop;
    }
    else if ( NULL == tmp_reply )	/* unlikely */
	{
		ret = RDS_FAILED;
		goto on_return;
	}
	else if ( tmp_reply->type == REDIS_REPLY_ERROR )
	{
		freeReplyObject(tmp_reply);
		tmp_reply = NULL;
		ret = RDS_FAILED;
		goto on_return;
	}

	ret = RDS_SUCCESS;
	
on_return:
	*reply = tmp_reply;
	db_unlock(&rds_info->lock);
	return ret;
}

/*
 * ÔÚ±àºÅÎª index µÄ Redis Êý¾Ý¿âÉÏÖ´ÐÐÃüÁî buf.
 *
 * == ×¢Òâ ==
 * ¸Ã½Ó¿Ú½öÓÃÓÚÖ´ÐÐ_ÐÞ¸Ä_ÀàÃüÁî(Èç SQL ÖÐµÄ 'INSERT', 'UPDATE' µÈ),
 * ÒòÎª¸Ã½Ó¿Ú²¢²»½âÎö Redis µÄ·µ»Ø½á¹û. Èç¹ûÓÃ»§Ï£ÍûÖ´ÐÐµÄÊÇ²éÑ¯Àà
 * ÃüÁî, ¿ÉÒÔÊ¹ÓÃ½Ó¿Ú redis_wr_eval().
 */
int redis_wr_eval(redis_info_t *rds_info, char *buf)
{
	int        ret = RDS_FAILED;
	redisReply *reply = NULL;

	db_lock(&rds_info->lock);
	
	if ( NULL == rds_info )
	{
		ret = RDS_FAILED;	/* on purpose */
		goto on_return;
	}

	if ( NULL == rds_info->redis )		/* new connection */
	{
		rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
		if ( NULL != rds_info->redis && rds_info->redis->err )
		{
			ret = RDS_FAILED;
			goto on_return;
		}
	}
    
	reply = (redisReply *) redisCommand(rds_info->redis, buf);
	if ( (NULL != reply) && (REDIS_REPLY_ERROR == reply->type) )
	{
		ret= RDS_FAILED;
		goto on_return;	/* on purpose */
	}

    ret = RDS_SUCCESS;

on_return:
	if ( NULL != reply )
	{
		freeReplyObject(reply);
	}
	db_unlock(&rds_info->lock);
	return ret;
}


int redis_rd_eval(redis_info_t *rds_info, char *buf, redis_reply_bulks *bulks)
{
	int        ret = RDS_FAILED;
	redisReply *reply = NULL;

	db_lock(&rds_info->lock);
	
	if ( NULL == rds_info )
	{
		ret = RDS_FAILED;	/* on purpose */
		goto on_return;
	}

	if ( NULL == rds_info->redis )		/* new connection */
	{
		rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
		if ( NULL != rds_info->redis && rds_info->redis->err )
		{
			ret = RDS_FAILED;
			goto on_return;
		}
	}
    
	reply = (redisReply *) redisCommand(rds_info->redis, buf);
	if (NULL == reply)
	{
		ret= RDS_FAILED;
		goto on_return;	/* on purpose */
	}

    /* ½«reply×ª»»Îªbulks */
    ret = redis_reply_get_value(reply,bulks);;

on_return:
	db_unlock(&rds_info->lock);
	return ret;
}

int redis_wr_pipe(redis_info_t *rds_info, int index, char *format, va_list ap)
{
	int        ret = RDS_FAILED, ret_count = 0, sql_cnt = 0;
	void      *reply = NULL;
    char *delim = "|";
    char *psql_buf = NULL;    
    char *p_save = NULL;
    char tmp_buf[1024] = {0};
    
	db_lock(&rds_info->lock);

	if ( NULL == rds_info )
	{
		ret = RDS_FAILED;	/* on purpose */
		goto on_return;
	}

    if ( NULL == format || '\0' == format[0] )
    {
        ret = RDS_FAILED;
        goto on_return;
    }

loop:
	if ( NULL == rds_info->redis || (NULL != rds_info->redis && 0 != rds_info->redis->err))		/* new connection */
	{
		rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
		if ( NULL != rds_info->redis && rds_info->redis->err )
		{
			ret = RDS_FAILED;
			goto on_return;
		}
        else
        {
            ret = redisAppendCommand(rds_info->redis,"auth %s",rds_info->pswd);
            if ( REDIS_OK  != ret )
            {
                ret= RDS_FAILED;
                goto on_error;
            }
            sql_cnt++;
        }
	}

	ret = redisAppendCommand(rds_info->redis,"select %d",index);
	if ( REDIS_OK  != ret )
	{
        ret= RDS_FAILED;
		goto on_error;
	}
    sql_cnt++;
    
    strcpy(tmp_buf,format);
    
    psql_buf = strtok_r(tmp_buf,delim,&p_save);    
    if(psql_buf)
    {
        ret = redisvAppendCommand(rds_info->redis, psql_buf, ap);
        if ( RDS_SUCCESS != ret )
        {
            ret= RDS_FAILED;
            goto on_error;
        }
        sql_cnt++;
        psql_buf = strtok_r(NULL,delim,&p_save);        
        if(psql_buf)
        {
            ret = redisAppendCommand(rds_info->redis, psql_buf);
            if ( RDS_SUCCESS != ret )
            {
                ret= RDS_FAILED;
                goto on_error;
            }
            sql_cnt++;
        }
    }

    while(sql_cnt--)
    {
        redisGetReply(rds_info->redis,&reply);
        if ( NULL != reply )
        {
            if(REDIS_REPLY_NIL == ((redisReply *)reply)->type || REDIS_REPLY_ERROR == ((redisReply *)reply)->type)
            {
                ret= RDS_FAILED;
                goto on_error;
            }

            freeReplyObject(reply);
            reply = NULL;
        }
        else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÁ¬½Ó
        {
            redisFree(rds_info->redis);
            rds_info->redis = NULL;
            sql_cnt = 0;
            ret_count++;

            goto loop;
        }
        else
        {
            ret= RDS_FAILED;
            goto on_return;
        }
    }
    goto on_return;
    
on_error:
    redisFree(rds_info->redis);
    rds_info->redis = NULL;
    
on_return:	  
    db_unlock(&rds_info->lock);
	return ret;
}

int redis_wr_pipe2(redisReply *dataReply, redis_info_t *rds_info, int index, char *format, va_list ap)
{
	int        ret = RDS_FAILED, ret_count = 0, sql_cnt = 0;
	void      *reply = NULL;
    char *delim = "|";
    char *psql_buf = NULL;    
    char *p_save = NULL;
    char tmp_buf[1024] = {0};
    
	db_lock(&rds_info->lock);

	if ( NULL == rds_info )
	{
		ret = RDS_FAILED;	/* on purpose */
		goto on_return;
	}

    if ( NULL == format || '\0' == format[0] )
    {
        ret = RDS_FAILED;
        goto on_return;
    }

loop:
	if ( NULL == rds_info->redis || (NULL != rds_info->redis && 0 != rds_info->redis->err))		/* new connection */
	{
		rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
		if ( NULL != rds_info->redis && rds_info->redis->err )
		{
			ret = RDS_FAILED;
			goto on_return;
		}
        else
        {
            ret = redisAppendCommand(rds_info->redis,"auth %s",rds_info->pswd);
            if ( REDIS_OK  != ret )
            {
                ret= RDS_FAILED;
                goto on_error;
            }
            sql_cnt++;
        }
	}

	ret = redisAppendCommand(rds_info->redis,"select %d",index);
	if ( REDIS_OK  != ret )
	{
        ret= RDS_FAILED;
		goto on_error;
	}
    sql_cnt++;
    
    strcpy(tmp_buf,format);
    
    psql_buf = strtok_r(tmp_buf,delim,&p_save);    
    if(psql_buf)
    {
        ret = redisvAppendCommand(rds_info->redis, psql_buf, ap);
        if ( RDS_SUCCESS != ret )
        {
            ret= RDS_FAILED;
            goto on_error;
        }
        sql_cnt++;
        psql_buf = strtok_r(NULL,delim,&p_save);        
        if(psql_buf)
        {
            ret = redisAppendCommand(rds_info->redis, psql_buf);
            if ( RDS_SUCCESS != ret )
            {
                ret= RDS_FAILED;
                goto on_error;
            }
            sql_cnt++;
        }
    }

    while(sql_cnt--)
    {
        redisGetReply(rds_info->redis,&reply);
        if ( NULL != reply )
        {
            if(NULL == dataReply)
            {
                dataReply = (redisReply *)malloc(sizeof(redisReply));
            }
            memset(dataReply, 0, sizeof(redisReply));
            memcpy(dataReply, (redisReply *)reply, sizeof(redisReply));
            if(REDIS_REPLY_NIL == ((redisReply *)reply)->type || REDIS_REPLY_ERROR == ((redisReply *)reply)->type)
            {
                ret= RDS_FAILED;
                goto on_error;
            }

            freeReplyObject(reply);
            reply = NULL;
        }
        else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÁ¬½Ó
        {
            redisFree(rds_info->redis);
            rds_info->redis = NULL;
            sql_cnt = 0;
            ret_count++;

            goto loop;
        }
        else
        {
            ret= RDS_FAILED;
            goto on_return;
        }
    }
    goto on_return;
    
on_error:
    redisFree(rds_info->redis);
    rds_info->redis = NULL;
    
on_return:	  
    db_unlock(&rds_info->lock);
	return ret;
}

int redis_wr_pipe3(redisReply **dataReply, redis_info_t *rds_info, int index, char *format, va_list ap)
{
    int ret = RDS_FAILED, ret_count = 0, sql_cnt = 0;
    void *reply = NULL;
    char *delim = "|";
    char *psql_buf = NULL;
    char *p_save = NULL;
    char tmp_buf[1024] = {0};

    db_lock(&rds_info->lock);

    if (NULL == rds_info)
    {
        ret = RDS_FAILED; /* on purpose */
        goto on_return;
    }

    if (NULL == format || '\0' == format[0])
    {
        ret = RDS_FAILED;
        goto on_return;
    }

loop:
    if (NULL == rds_info->redis || (NULL != rds_info->redis && 0 != rds_info->redis->err)) /* new connection */
    {
        rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
        if (NULL != rds_info->redis && rds_info->redis->err)
        {
            ret = RDS_FAILED;
            goto on_return;
        }
        else
        {
            ret = redisAppendCommand(rds_info->redis, "auth %s", rds_info->pswd);
            if (REDIS_OK != ret)
            {
                ret = RDS_FAILED;
                goto on_error;
            }
            sql_cnt++;
        }
    }

    ret = redisAppendCommand(rds_info->redis, "select %d", index);
    if (REDIS_OK != ret)
    {
        ret = RDS_FAILED;
        goto on_error;
    }
    sql_cnt++;

    strcpy(tmp_buf, format);

    psql_buf = strtok_r(tmp_buf, delim, &p_save);
    if (psql_buf)
    {
        ret = redisvAppendCommand(rds_info->redis, psql_buf, ap);
        if (RDS_SUCCESS != ret)
        {
            ret = RDS_FAILED;
            goto on_error;
        }
        sql_cnt++;
        psql_buf = strtok_r(NULL, delim, &p_save);
        if (psql_buf)
        {
            ret = redisAppendCommand(rds_info->redis, psql_buf);
            if (RDS_SUCCESS != ret)
            {
                ret = RDS_FAILED;
                goto on_error;
            }
            sql_cnt++;
        }
    }

    while (sql_cnt--)
    {
        redisGetReply(rds_info->redis, &reply);
        if (NULL != reply)
        {
            if (REDIS_REPLY_NIL == ((redisReply *)reply)->type || REDIS_REPLY_ERROR == ((redisReply *)reply)->type)
            {
                ret = RDS_FAILED;
                goto on_error;
            }

            if (dataReply && sql_cnt == 0)
            {
                *dataReply = reply;
            }
            else
            {
                freeReplyObject(reply);
                reply = NULL;
            }
        }
        else if (NULL == reply && 3 == rds_info->redis->err && 0 == ret_count) //redisæ–­å¼€,å°è¯•ä¸€æ¬¡è¿žæŽ¥
        {
            redisFree(rds_info->redis);
            rds_info->redis = NULL;
            sql_cnt = 0;
            ret_count++;

            goto loop;
        }
        else
        {
            ret = RDS_FAILED;
            goto on_return;
        }
    }
    goto on_return;

on_error:
    redisFree(rds_info->redis);
    rds_info->redis = NULL;

on_return:
    db_unlock(&rds_info->lock);
    return ret;
}

/*
 * ÔÚ±àºÅÎª index µÄ Redis Êý¾Ý¿âÉÏÖ´ÐÐÃüÁî buf.
 *
 * == ×¢Òâ ==
 * ¸Ã½Ó¿Ú½öÓÃÓÚÖ´ÐÐ_²éÑ¯_ÀàÃüÁî, ¾ÍÊÇËµÈÎºÎ»áÐÞ¸Ä Redis Êý¾Ý¿âµÄ
 * Redis ÃüÁî¶¼²»½¨ÒéÊ¹ÓÃ¸Ã½Ó¿Ú, ¿ÉÒÔ¿¼ÂÇÊ¹ÓÃ½Ó¿Ú redis_exec_wr.
 *     ¿¼ÂÇµ½²éÑ¯½á¹ûµÄ¸´ÔÓÐÔ, ¸Ã½Ó¿Ú²»½âÎö Redis µÄ·µ»Ø½á¹û(ÓÐÒ»
 * ¸öÀýÍâ: µ± Redis ·µ»Ø REDIS_REPLY_ERROR Ê±, ¸Ã½Ó¿ÚÖ±½Ó·µ»Ø³ö´í),
 * ½öÊÇÔ­·â²»¶¯µØ½« Redis µÄ·µ»Ø½á¹û (redisReply ½á¹¹Ìå) ÉÏ´«¸øµ÷
 * ÓÃÕß; 
 *     µ÷ÓÃ¸Ã½Ó¿ÚµÄº¯ÊýÐèÒªÊÖ¶¯µ÷ÓÃº¯Êý freeReplyObject() ÊÍ·Å¸Ã
 * ½á¹¹Ìå !!
 */
int redis_rd_pipe(redis_info_t *rds_info, int index, char *buf, redis_reply_bulks *bulks)
{
    int        ret = RDS_FAILED, is_auth = 0, ret_count = 0;
    void      *reply = NULL;

    db_lock(&rds_info->lock);
    
    if ( NULL == rds_info )
    {
        ret = RDS_FAILED;   /* on purpose */
        goto on_return;
    }

    if ( NULL == buf || '\0' == buf[0] )
    {
        ret = RDS_FAILED;
        goto on_return;
    }

loop:
	if ( NULL == rds_info->redis || (NULL != rds_info->redis && 0 != rds_info->redis->err))		/* new connection */
	{
		rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
		if ( NULL != rds_info->redis && rds_info->redis->err )
		{
			ret = RDS_FAILED;
			goto on_return;
		}
        else
        {
            ret = redisAppendCommand(rds_info->redis,"auth %s",rds_info->pswd);
            if ( REDIS_OK  != ret )
            {
                ret= RDS_FAILED;
                goto on_error;
            }
            is_auth=1;
        }
	}

    ret = redisAppendCommand(rds_info->redis,"select %d",index);
    if ( REDIS_OK  != ret )
    {
        ret= RDS_FAILED;
        goto on_error;
    }
    
    ret = redisAppendCommand(rds_info->redis, buf);
    if ( RDS_SUCCESS != ret )
    {
        ret= RDS_FAILED;
        goto on_error;  /* on purpose */
    }

    if( 1 == is_auth )
    {
        redisGetReply(rds_info->redis,&reply);
        if ( NULL != reply )
        {
            freeReplyObject(reply);
            reply = NULL;
        }
        else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÖØÁ¬
        {
            redisFree(rds_info->redis);
            rds_info->redis = NULL;
            ret_count++;
            goto loop;
        }
        else
        {
            ret= RDS_FAILED;
            goto on_return;
        }
    }

    redisGetReply(rds_info->redis,&reply);
    if ( NULL != reply )
    {
        freeReplyObject(reply);
        reply = NULL;
    }
    else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÖØÁ¬
    {
        redisFree(rds_info->redis);
        rds_info->redis = NULL;
        ret_count++;
        goto loop;
    }
    else
    {
        ret= RDS_FAILED;
        goto on_return;
    }

    redisGetReply(rds_info->redis,&reply);
    if ( NULL != reply )
    {
        /* ½«reply×ª»»Îªbulks */
        ret = redis_reply_get_value(reply,bulks);
        reply = NULL;
    }
    else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÖØÁ¬
    {
        redisFree(rds_info->redis);
        rds_info->redis = NULL;
        ret_count++;
        goto loop;
    }
    else
    {
        ret= RDS_FAILED;   
    }
    goto on_return;
    
on_error:
    redisFree(rds_info->redis);
    rds_info->redis = NULL;
    
on_return:  
    db_unlock(&rds_info->lock);
    return ret;
}

int redis_scan_rd_pipe(redis_info_t *rds_info, int index, char *buf, redis_reply_bulks *bulks)
{
    int        ret = RDS_FAILED, is_auth = 0, ret_count = 0;
    void      *reply = NULL;

    db_lock(&rds_info->lock);
    
    if ( NULL == rds_info )
    {
        ret = RDS_FAILED;   /* on purpose */
        goto on_return;
    }

    if ( NULL == buf || '\0' == buf[0] )
    {
        ret = RDS_FAILED;
        goto on_return;
    }

loop:
    if ( NULL == rds_info->redis || (NULL != rds_info->redis && 0 != rds_info->redis->err))     /* new connection */
    {
        rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
        if ( NULL != rds_info->redis && rds_info->redis->err )
        {
            ret = RDS_FAILED;
            goto on_return;
        }
        else
        {
            ret = redisAppendCommand(rds_info->redis,"auth %s",rds_info->pswd);
            if ( REDIS_OK  != ret )
            {
                ret= RDS_FAILED;
                goto on_error;
            }
            is_auth=1;
        }
    }

    ret = redisAppendCommand(rds_info->redis,"select %d",index);
    if ( REDIS_OK  != ret )
    {
        ret= RDS_FAILED;
        goto on_error;
    }
    
    ret = redisAppendCommand(rds_info->redis, buf);
    if ( RDS_SUCCESS != ret )
    {
        ret= RDS_FAILED;
        goto on_error;  /* on purpose */
    }

    if( 1 == is_auth )
    {
        redisGetReply(rds_info->redis,&reply);
        if ( NULL != reply )
        {
            freeReplyObject(reply);
            reply = NULL;
        }
        else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÖØÁ¬
        {
            redisFree(rds_info->redis);
            rds_info->redis = NULL;
            ret_count++;
            goto loop;
        }
        else
        {
            ret= RDS_FAILED;
            goto on_return;
        }
    }

    redisGetReply(rds_info->redis,&reply);
    if ( NULL != reply )
    {
        freeReplyObject(reply);
        reply = NULL;
    }
    else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÖØÁ¬
    {
        redisFree(rds_info->redis);
        rds_info->redis = NULL;
        ret_count++;
        goto loop;
    }
    else
    {
        ret= RDS_FAILED;
        goto on_return;
    }

    redisGetReply(rds_info->redis,&reply);
    if ( NULL != reply )
    {
        /* ½«reply×ª»»Îªbulks */
        ret = redis_scan_reply_get_value(reply,bulks);
        reply = NULL;
    }
    else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÖØÁ¬
    {
        redisFree(rds_info->redis);
        rds_info->redis = NULL;
        ret_count++;
        goto loop;
    }
    else
    {
        ret= RDS_FAILED;   
    }
    goto on_return;
    
on_error:
    redisFree(rds_info->redis);
    rds_info->redis = NULL;
    
on_return:  
    db_unlock(&rds_info->lock);
    return ret;
}


int redis_ext_rd_pipe(redis_info_t *rds_info, int index, char *buf, redis_reply_bulks *bulks)
{
    int        ret = RDS_FAILED, is_auth = 0, ret_count = 0, sql_cnt = 0, i = 0;
    void      *reply = NULL;
    char *delim = "|";
    char *psql_buf = NULL;
    char *p_save = NULL;

    db_lock(&rds_info->lock);
    
    if ( NULL == rds_info )
    {
        ret = RDS_FAILED;   /* on purpose */
        goto on_return;
    }

    if ( NULL == buf || '\0' == buf[0] )
    {
        ret = RDS_FAILED;
        goto on_return;
    }

loop:
    if ( NULL == rds_info->redis || (NULL != rds_info->redis && 0 != rds_info->redis->err))     /* new connection */
    {
        rds_info->redis = redisConnect(rds_info->ip, rds_info->port);
        if ( NULL != rds_info->redis && rds_info->redis->err )
        {
            ret = RDS_FAILED;
            goto on_return;
        }
        else
        {
            ret = redisAppendCommand(rds_info->redis,"auth %s",rds_info->pswd);
            if ( REDIS_OK  != ret )
            {
                ret= RDS_FAILED;
                goto on_error;
            }
            is_auth=1;
        }
    }

    ret = redisAppendCommand(rds_info->redis,"select %d",index);
    if ( REDIS_OK  != ret )
    {
        ret= RDS_FAILED;
        goto on_error;
    }
    
    psql_buf = strtok_r(buf,delim, &p_save);
    while(NULL != psql_buf)
    {
        ret = redisAppendCommand(rds_info->redis, psql_buf);
        if ( RDS_SUCCESS != ret )
        {
            ret= RDS_FAILED;
            goto on_error;
        }
        sql_cnt++;
        psql_buf = strtok_r(NULL,delim, &p_save);
    }

    if( 1 == is_auth )
    {
        redisGetReply(rds_info->redis,&reply);
        if ( NULL != reply )
        {
            freeReplyObject(reply);
            reply = NULL;
        }
        else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÖØÁ¬
        {
            redisFree(rds_info->redis);
            rds_info->redis = NULL;
            ret_count++;
            goto loop;
        }
        else
        {
            ret= RDS_FAILED;
            goto on_return;
        }
    }

    redisGetReply(rds_info->redis,&reply);
    if ( NULL != reply )
    {
        freeReplyObject(reply);
        reply = NULL;
    }
    else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÖØÁ¬
    {
        redisFree(rds_info->redis);
        rds_info->redis = NULL;
        ret_count++;
        goto loop;
    }
    else
    {
        ret= RDS_FAILED;
        goto on_return;
    }

    while(sql_cnt--)
    {
        redisGetReply(rds_info->redis,&reply);
        if ( NULL != reply )
        {
            redis_reply_get_value(reply,&bulks[i]);
            reply = NULL;
        }
        else if(NULL == reply && 3 == rds_info->redis->err && 0 == ret_count)//redis¶Ï¿ª,³¢ÊÔÒ»´ÎÖØÁ¬
        {
            redisFree(rds_info->redis);
            rds_info->redis = NULL;
            ret_count++;
            sql_cnt = 0;
            i = 0;
            goto loop;
        }
        else
        {
            ret= RDS_FAILED;
            goto on_return;
        }
        i++;
    }
    goto on_return;
    
on_error:
    redisFree(rds_info->redis);
    rds_info->redis = NULL;
    
on_return:  
    db_unlock(&rds_info->lock);
    return ret;
}


/* ³õÊ¼»¯ Redis µÄ»¥³âËø */
void redis_init_mutex(redis_info_t *rds_info)
{
    memset(rds_info, 0, sizeof(redis_info_t));
    
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE_NP);
    pthread_mutex_init(&rds_info->lock, &attr);
    pthread_mutexattr_destroy(&attr);
    
    return;
}

/* ³õÊ¼»¯Ò»¸ö Redis ÊµÀý. (not used for now)
 *
 * TODO
 * ====
 * Maybe we should extend the arguments number to this interface so that
 * the redis instance here can be customized during initialization.
 */
void redis_init_instance(redis_info_t *rds_info, int remote, char *host, int port)
{
    (void)rds_info;
    (void)remote;
    (void)host;
    (void)port;
#if 0
	if ( NULL == rds_info )
	{
		return;
	}

    /*init db local*/
    rds_info->type = remote;
    rds_info->redis = NULL;
	rds_info->ip = (char *) malloc(128);
	if ( NULL == rds_info->ip )
	{
		return;
	}
    strcpy(rds_info->ip, "localhost");
    
    rds_info->port = port;

    rds_info->db_count = 0;
	rds_info->db_idx = 0;

	rds_info->user = (char *) malloc(128);
	if ( NULL == rds_info->user )
	{
		return;
	}
    strcpy(rds_info->user, db_username);
    
	rds_info->pswd = (char *) malloc(128);
	if ( NULL == rds_info->pswd )
	{
		return;
	}
    strcpy(rds_info->pswd, db_password);
#endif
}


/* ÊÍ·Å´Ó redisReply ½âÎö¶øÀ´µÄ¸÷¸öÓ¦´ð¿éËùÕ¼ÓÃµÄÄÚ´æ */
void redis_free_reply_bulks(redis_reply_bulks *bulks)
{
	if ( NULL == bulks )
	{
		return;
	}

	if ( 0 == bulks->nfields || NULL == bulks->bulks )
	{
		return;
	}

/*	int      i = 0;
	rds_bulk *the_bulk = NULL, *p = NULL;

    the_bulk = bulks->bulks; 
	for ( i = 0; i < bulks->nfields; i++ )
	{
        if( NULL != the_bulk->value)
        {
            free(the_bulk->value);
        }
        the_bulk++;
	}*/
    FxFree(bulks->bulks);
    return;
}


/*
 * ½âÎö reply, Ìî³äµ½ bulks. bulks->nfields Îª½âÎöµ½µÄÓ¦´ð¿éµÄ¸öÊý.
 *
 * ·µ»ØÖµ: 
 *   - RDS_SUCCESS, Èô³É¹¦;
 *   - RDS_FAILED,  ÈôÊ§°Ü, »ò reply º¬ÓÐÇ¶Ì× array;
 *   - RDS_NO_LINE, Èô reply ¸÷×Ö¶ÎÈ«Îª¿Õ.
 *
 * ×¢Òâ:
 *   o. ¸Ã½Ó¿Ú²»ÄÜ½âÎöÇ¶Ì×µÄ reply (¶ÔÓÚÇ¶Ì×µÄ reply, »á¼òµ¥µØ¸ø³ö½âÎö³ö´í);
 *   o. ¼ÇµÃÔÚÉÏ²ãÊÍ·Å bulks->bulks;
 *   o. ÓÉÓÚ¸Ã½Ó¿Ú»áÊÍ·Å redisReply ¶ÔÏó, ¹Êµ÷ÓÃ¸Ã½Ó¿ÚÖ®ºóÓÃ»§ÎÞÐè(²»µÃ)ÔÙ´Î
 *      ÊÍ·Å¸Ã¶ÔÏóÁË.
 */
int redis_reply_get_value(redisReply *reply, redis_reply_bulks *bulks)
{
	if ( NULL == reply || NULL == bulks )
	{
		return RDS_FAILED;
	}

	int ret = RDS_SUCCESS;

	if ( REDIS_REPLY_ERROR == reply->type )
	{
		ret = RDS_FAILED;
		goto on_return;
	}
	else if ( REDIS_REPLY_ARRAY == reply->type )
	{
		int i, nil_cnt = 0;
		redisReply *sub_reply = NULL;
        rds_bulk *the_bulk = NULL;

        for ( i = 0; i < (int)reply->elements; i++ )
        {
            sub_reply = reply->element[i];
            switch (sub_reply->type) {
            case REDIS_REPLY_INTEGER:
                break;
            case REDIS_REPLY_STRING:
                if( 0 == strncmp(RDS_STR_NIL,sub_reply->str, sub_reply->len))
                {
                    nil_cnt++;                        
                }
                break;
            case REDIS_REPLY_NIL:
                nil_cnt++;
                break;
            default:                // REDIS_REPLY_NIL
                ret = RDS_FAILED;
                break;              /* for consistency */
            }
        }

        if( RDS_FAILED == ret)
        {
            goto on_return;   
        }

        if( (int)reply->elements == nil_cnt)
        {
			ret = RDS_NO_LINE;
			goto on_return;
        }

    	the_bulk = (rds_bulk *) FxMalloc(sizeof(rds_bulk)*reply->elements);
		if ( NULL == the_bulk )
		{
            ret = RDS_FAILED;
            goto on_return;
		}
		memset(the_bulk, 0, sizeof(rds_bulk)*reply->elements);
        bulks->nfields = reply->elements;
        bulks->bulks = the_bulk;
        
		for ( i = 0; i < (int)reply->elements; i++ )
		{
            sub_reply = reply->element[i];
            switch (sub_reply->type) {
            case REDIS_REPLY_INTEGER: 
                //the_bulk->value = (char *)malloc(RDS_INT_WIDTH);
                snprintf(the_bulk->value,RDS_FLD_WIDTH,"%lld",sub_reply->integer);
                break;
            case REDIS_REPLY_STRING:
                if( 0 != strncmp(RDS_STR_NIL, sub_reply->str, sub_reply->len))
                {
                    //the_bulk->value = (char *)malloc(sub_reply->len+1);
                    if( 0 == strncmp(sub_reply->str, "'", 1) && sub_reply->len >= 2)
                    {
                        snprintf(the_bulk->value,RDS_FLD_WIDTH,"%.*s",sub_reply->len-2,sub_reply->str+1);
                    }
                    else
                    {
                        snprintf(the_bulk->value,RDS_FLD_WIDTH,"%.*s",sub_reply->len,sub_reply->str);
                    }
                    break;
                }
            default:                // REDIS_REPLY_NIL
                //the_bulk->value = (char *)malloc(1);
                the_bulk->value[0] = '\0';
                break;              /* for consistency */
            }
            the_bulk++;
		}
	}
	else	/* REDIS_REPLY_NIL or
	           REDIS_REPLY_STATUS or
	           REDIS_REPLY_INTEGER or
	           REDIS_REPLY_STRING */
	{
		switch (reply->type) {
		case REDIS_REPLY_INTEGER:
			break;   
		case REDIS_REPLY_STRING:
            if( 0 == strncmp(RDS_STR_NIL,reply->str, reply->len))
            {
                ret = RDS_NO_LINE;    
            }
			break;
        case REDIS_REPLY_NIL:
            ret = RDS_NO_LINE; 
            break;
		default:                // REDIS_REPLY_NIL
			ret = RDS_FAILED;
			bulks->nfields = 0;
			bulks->bulks = NULL;
			break;				/* for consistency */
		}

        if( RDS_SUCCESS == ret)
        {
    		rds_bulk *the_bulk = (rds_bulk *) FxMalloc(sizeof(rds_bulk));
    		if ( NULL == the_bulk )
    		{
    			ret = RDS_FAILED;
    			goto on_return;
    		}
    		memset(the_bulk, 0, sizeof(rds_bulk));

            if(reply->type == REDIS_REPLY_INTEGER )
            {
                snprintf(the_bulk->value,RDS_FLD_WIDTH,"%lld",reply->integer);
            }
            else
            {
                if( 0 == strncmp(reply->str, "'", 1) && reply->len >= 2)
                {
                    snprintf(the_bulk->value,RDS_FLD_WIDTH,"%.*s",reply->len-2,reply->str+1);
                }
                else
                {
                    snprintf(the_bulk->value,RDS_FLD_WIDTH,"%.*s",reply->len,reply->str);
                }
            }

            /* output */
            bulks->nfields = 1;
            bulks->bulks = the_bulk;
        }
        else
        {
            goto on_return;
        }
	}

on_return:
	freeReplyObject(reply);
	return ret;
}

/* cursor store at bulks.bulks[0].value */
int redis_scan_reply_get_value(redisReply *father_reply, redis_reply_bulks *bulks)
{
	if ( NULL == father_reply || NULL == bulks )
	{
		return RDS_FAILED;
	}

	int ret = RDS_SUCCESS;
    redisReply *reply = NULL, *reply_cursor = NULL;

    if( REDIS_REPLY_ARRAY == father_reply->type && 2 == father_reply->elements)
    {
        reply_cursor = father_reply->element[0];
        reply = father_reply->element[1];
        if( NULL == reply)
        {
            ret = RDS_FAILED;
            goto on_return;
        }
    }
    else
    {
		ret = RDS_FAILED;
		goto on_return;       
    }

	if ( REDIS_REPLY_ERROR == reply->type )
	{
		ret = RDS_FAILED;
		goto on_return;
	}
	else if ( REDIS_REPLY_ARRAY == reply->type )
	{
		int i, nil_cnt = 0;
		redisReply *sub_reply = NULL;
        rds_bulk *the_bulk = NULL;

        for ( i = 0; i < (int)reply->elements; i++ )
        {
            sub_reply = reply->element[i];
            switch (sub_reply->type) {
            case REDIS_REPLY_INTEGER: 
                break;  
            case REDIS_REPLY_STRING:
                if( 0 == strncmp(RDS_STR_NIL,sub_reply->str, sub_reply->len))
                {
                    nil_cnt++;                        
                }
                break;
            case REDIS_REPLY_NIL:
                nil_cnt++;
                break;
            default:                // REDIS_REPLY_NIL
                ret = RDS_FAILED;
                break;              /* for consistency */
            }
        }

        if( RDS_FAILED == ret)
        {
            goto on_return;   
        }

        if( (int)reply->elements == nil_cnt)
        {
			ret = RDS_NO_LINE;
			goto on_return;
        }

        bulks->nfields = (reply->elements + 1); //+1 for store cursor
    	the_bulk = (rds_bulk *) FxMalloc(bulks->nfields * sizeof(rds_bulk));
		if ( NULL == the_bulk )
		{
            ret = RDS_FAILED;
            goto on_return;
		}
        
		memset(the_bulk, 0, bulks->nfields * sizeof(rds_bulk));
        bulks->bulks = the_bulk;

        /* get cursor, cursor store at bulks.bulks[0].value */
        if (reply_cursor->type == REDIS_REPLY_STRING && 
            0 != strncmp(RDS_STR_NIL, reply_cursor->str, reply_cursor->len))
        {
            if( 0 == strncmp(reply_cursor->str, "'", 1) && reply_cursor->len >= 2)
            {
                snprintf(the_bulk->value,RDS_FLD_WIDTH,"%.*s",reply_cursor->len-2,reply_cursor->str+1);
            }
            else
            {
                snprintf(the_bulk->value,RDS_FLD_WIDTH,"%.*s",reply_cursor->len,reply_cursor->str);
            }
            the_bulk++;
        }
        
		for ( i = 0; i < (int)reply->elements; i++ )
		{
            sub_reply = reply->element[i];
            switch (sub_reply->type) {
            case REDIS_REPLY_INTEGER: 
                //the_bulk->value = (char *)malloc(RDS_INT_WIDTH);
                snprintf(the_bulk->value,RDS_FLD_WIDTH,"%lld",sub_reply->integer);
                break;
            case REDIS_REPLY_STRING:
                if( 0 != strncmp(RDS_STR_NIL, sub_reply->str, sub_reply->len))
                {
                    //the_bulk->value = (char *)malloc(sub_reply->len+1);
                    if( 0 == strncmp(sub_reply->str, "'", 1) && sub_reply->len >= 2)
                    {
                        snprintf(the_bulk->value,RDS_FLD_WIDTH,"%.*s",sub_reply->len-2,sub_reply->str+1);
                    }
                    else
                    {
                        snprintf(the_bulk->value,RDS_FLD_WIDTH,"%.*s",sub_reply->len,sub_reply->str);
                    }
                    break;
                }
            default:                // REDIS_REPLY_NIL
                //the_bulk->value = (char *)malloc(1);
                the_bulk->value[0] = '\0';
                break;              /* for consistency */
            }
            the_bulk++;
		}
	}
	else	/* REDIS_REPLY_NIL or
	           REDIS_REPLY_STATUS or
	           REDIS_REPLY_INTEGER or
	           REDIS_REPLY_STRING */
	{
		switch (reply->type) {
		case REDIS_REPLY_INTEGER:
			break;   
		case REDIS_REPLY_STRING:
            if( 0 == strncmp(RDS_STR_NIL,reply->str, reply->len))
            {
                ret = RDS_NO_LINE;    
            }
			break;
        case REDIS_REPLY_NIL:
            ret = RDS_NO_LINE; 
            break;
		default:                // REDIS_REPLY_NIL
			ret = RDS_FAILED;
			bulks->nfields = 0;
			bulks->bulks = NULL;
			break;				/* for consistency */
		}

        if( RDS_SUCCESS == ret)
        {
    		rds_bulk *the_bulk = (rds_bulk *) FxMalloc(sizeof(rds_bulk));
    		if ( NULL == the_bulk )
    		{
    			ret = RDS_FAILED;
    			goto on_return;
    		}
    		memset(the_bulk, 0, sizeof(rds_bulk));

            if(reply->type == REDIS_REPLY_INTEGER )
            {
                //the_bulk->value = (char *)malloc(RDS_INT_WIDTH);
                snprintf(the_bulk->value,RDS_FLD_WIDTH,"%lld",reply->integer);
            }
            else
            {
                //the_bulk->value = (char *)malloc(reply->len+1);
                if( 0 == strncmp(reply->str, "'", 1) && reply->len >= 2)
                {
                    snprintf(the_bulk->value,RDS_FLD_WIDTH,"%.*s",reply->len-2,reply->str+1);
                }
                else
                {
                    snprintf(the_bulk->value,RDS_FLD_WIDTH,"%.*s",reply->len,reply->str);
                }
            }

            /* output */
            bulks->nfields = 1;
            bulks->bulks = the_bulk;
        }
        else
        {
            goto on_return;
        }
	}

on_return:
	freeReplyObject(father_reply);
	return ret;
}

