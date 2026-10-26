#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "redis_api.h"
#include "fxRedisCommon.h"
#include "../../../common/include/MemoryAllocFunctionDefinition.h"

#if 0

int fxRedisRegsGwGet(char *gwKey, char *contact, char *pub_ip, char *route_ip, char *route_port)
{
   int status = REDIS_SUCCESS, ret = REDIS_SUCCESS;
   char sql_buf[1024] = {0};
   char *p = NULL;
   redis_reply_bulks bulks;
   rds_bulk         *bulk_value = NULL;
   
   memset(&bulks,0,sizeof(redis_reply_bulks));
   snprintf(sql_buf,sizeof(sql_buf),"hmget %s contact rp_pubip rp_pvtip rp_port",gwKey);
   ret = fxRedisPipeRd(REDIS_DB_PUBACC, sql_buf, &bulks);
   if(RDS_SUCCESS == ret)
   {
       bulk_value = bulks.bulks; 
       strcpy(contact,bulk_value->value);
       bulk_value++; 
       strcpy(pub_ip,bulk_value->value);
       bulk_value++;
       strcpy(route_ip,bulk_value->value);
       bulk_value++;
       strcpy(route_port,bulk_value->value);
   }
   else if(RDS_NO_LINE == ret)
   {
       status = REDIS_NO_LINE;
   }
   else
   {
       status = REDIS_FAILURE;
   }

   redis_free_reply_bulks(&bulks);
   return fxRedisLog(status, sql_buf);
}

int fxRedisRegsGet(char *number, char *contact, char *pub_ip, char *route_ip, char *route_port)
{
   int status = REDIS_SUCCESS, ret = REDIS_SUCCESS;
   char sql_buf[1024] = {0};
   char *p = NULL;
   redis_reply_bulks bulks;
   rds_bulk         *bulk_value = NULL;
   
   memset(&bulks,0,sizeof(redis_reply_bulks));
   snprintf(sql_buf,sizeof(sql_buf),"hmget %s contact rp_pubip rp_pvtip rp_port",number);
   ret = fxRedisPipeRd(REDIS_DB_REGS, sql_buf, &bulks);
   if(RDS_SUCCESS == ret)
   {
       bulk_value = bulks.bulks; 
       strcpy(contact,bulk_value->value);
       bulk_value++; 
       strcpy(pub_ip,bulk_value->value);
       bulk_value++;
       strcpy(route_ip,bulk_value->value);
       bulk_value++;
       strcpy(route_port,bulk_value->value);
   }
   else if(RDS_NO_LINE == ret)
   {
       status = REDIS_NO_LINE;
   }
   else
   {
       status = REDIS_FAILURE;
   }

   redis_free_reply_bulks(&bulks);
   return fxRedisLog(status, sql_buf);
}

int fxRedisCallidCacheDataSet(char *callid,unsigned long seid,unsigned long eid,char *mq)
{   
    int  ret = REDIS_FAILURE;

    ret = fxRedisPipeWr(REDIS_DB_REGS, "HMSET %s seid '%lu' eid '%lu' mq '%s'|EXPIRE %s 10", 
                         callid, seid, eid, mq, callid);
	if ( RDS_SUCCESS != ret )
	{
		ret = REDIS_FAILURE;
		goto on_return;
	}

on_return:
    return ret;
}

int fxRedisCallidCacheDataGet(char *callid,unsigned long *seid,unsigned long *eid,char *mq)
{
    int status = REDIS_SUCCESS, ret = REDIS_SUCCESS;
    char sql_buf[512] = {0};
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;
    
    memset(&bulks,0,sizeof(redis_reply_bulks));
    snprintf(sql_buf,sizeof(sql_buf),"HMGET %s seid eid mq",callid);
    ret = fxRedisPipeRd(REDIS_DB_REGS, sql_buf, &bulks);
    if(RDS_SUCCESS == ret)
    {
        bulk_value = bulks.bulks; 
        *seid = atol(bulk_value->value);
        bulk_value++;
        *eid = atol(bulk_value->value);
        bulk_value++;
        strcpy(mq,bulk_value->value);
    }
    else if(RDS_NO_LINE == ret)
    {
        status = REDIS_NO_LINE;
    }
    else
    {
        status = REDIS_FAILURE;
    }
    
    redis_free_reply_bulks(&bulks);
    return status;
}

/*      
*  坐席具体信息 ACMS
*  hmset 1_1000 state state_time regs_contact regs_addr user_agent regs_time exprises
*/
int fxRedisSeatRegSet(char *accNumber,char *regs_contact,char *regs_addr,char *user_agent,int expires)
{   
    int  ret = REDIS_FAILURE;

    ret = fxRedisPipeWr(REDIS_DB_REGS, 
    "HMSET %s exist 1 regs_contact '%s' regs_addr '%s' user_agent '%s' regs_time '%lu' regs_expires '%d'|EXPIRE %s %d", 
    accNumber, regs_contact, regs_addr, user_agent, time(NULL), expires, accNumber, expires+30);
	if ( RDS_SUCCESS != ret )
	{
		ret = REDIS_FAILURE;
		goto on_return;
	}

on_return:
    return ret;
}

int fxRedisSeatAnswerTypeSet(char *accNumber,char *answerType,char *mobile,char *deviceNumber)
{
    int  ret = REDIS_FAILURE;

    ret = fxRedisPipeWr(REDIS_DB_REGS, 
    "HMSET %s exist 1 answer_type '%d' mobile '%s' device_number '%s'|EXPIRE %s 930", 
    accNumber, answerType, mobile, deviceNumber, accNumber);
    if ( RDS_SUCCESS != ret )
    {
        ret = REDIS_FAILURE;
        goto on_return;
    }

on_return:
    return ret;
}

int fxRedisSeatStateSet(char *accNumber,int state)
{
    int  ret = REDIS_FAILURE;

    ret = fxRedisPipeWr(REDIS_DB_REGS, 
    "HMSET %s exist 1 state '%d' state_time '%lu'|EXPIRE %s 930", 
    accNumber, state,  time(NULL), accNumber);
    if ( RDS_SUCCESS != ret )
    {
        ret = REDIS_FAILURE;
        goto on_return;
    }

on_return:
    return ret;
}

int fxRedisSeatDataGet(RedisSeatData *pSeatData)
{
    int status = REDIS_SUCCESS, ret = REDIS_SUCCESS;
    char sql_buf[512] = {0};
    redis_reply_bulks bulks;
    rds_bulk         *bulk_value = NULL;
    
    memset(&bulks,0,sizeof(redis_reply_bulks));
    snprintf(sql_buf,sizeof(sql_buf),"HMGET %s exist answer_type mobile device_number "\
    "regs_contact regs_addr user_agent regs_time regs_expires "\
    "state state_time session_id session_time",pSeatData->accNumber);
    ret = fxRedisPipeRd(REDIS_DB_REGS, sql_buf, &bulks);
    if(RDS_SUCCESS == ret)
    {
        bulk_value = bulks.bulks; 
        pSeatData->exist = atoi(bulk_value->value);
        bulk_value++;
        pSeatData->answer_type  = atoi(bulk_value->value);
        bulk_value++;
        strncpy(pSeatData->mobile, bulk_value->value, sizeof(pSeatData->mobile));
        bulk_value++;
        strncpy(pSeatData->device_number, bulk_value->value, sizeof(pSeatData->device_number));
        bulk_value++;
        strncpy(pSeatData->regs_contact, bulk_value->value, sizeof(pSeatData->regs_contact));
        bulk_value++;
        strncpy(pSeatData->regs_addr, bulk_value->value, sizeof(pSeatData->regs_addr));
        bulk_value++;
        strncpy(pSeatData->user_agent, bulk_value->value, sizeof(pSeatData->user_agent));
        bulk_value++;
        pSeatData->regs_time = atol(bulk_value->value);
        bulk_value++;
        pSeatData->regs_expires = atoi(bulk_value->value);
        bulk_value++;        
        pSeatData->state = atoi(bulk_value->value);
        bulk_value++;
        pSeatData->state_time = atol(bulk_value->value);
        bulk_value++;
        strncpy(pSeatData->session_id, bulk_value->value, sizeof(pSeatData->session_id));
        bulk_value++;
        pSeatData->session_time = atol(bulk_value->value);
    }
    else if(RDS_NO_LINE == ret)
    {
        status = REDIS_NO_LINE;
    }
    else
    {
        status = REDIS_FAILURE;
    }
    
    redis_free_reply_bulks(&bulks);
    return status;
}

#endif

