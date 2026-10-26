#ifndef __REDIS_COMMON_H__
#define __REDIS_COMMON_H__

#include "hiredis.h"
#include "redis_api.h"

#define RDS_MAX_LEN_URI        256
#define RDS_MAX_LEN_PUSH_TOKEN 256
#define RDS_MAX_LEN_AC_NUMBER  128
#define RDS_MAX_LEN_COLUMN     128
#define RDS_MAX_LEN_EID        32
#define RDS_MAX_LEN_SID        32
#define RDS_MAX_LEN_GID        32

#define RDS_MAX_LEN_32         32
#define RDS_MAX_LEN_64         64
#define RDS_MAX_LEN_128        128
#define RDS_MAX_LEN_256        256

#define REDIS_FAILURE       -1
#define REDIS_SUCCESS        0
#define REDIS_EINVAL         1
#define REDIS_NO_LINE        3

typedef struct redis_value_s
{
    char value[RDS_MAX_LEN_COLUMN];
} redis_value_t;
typedef struct api_reg_value_s
{
    int isInit;
    int isRegs;
    int callValue;
    char gid[RDS_MAX_LEN_GID];
    char sipPhone[RDS_MAX_LEN_COLUMN];
    char callbackPhone[RDS_MAX_LEN_COLUMN];
    int action;
    char msgKey[RDS_MAX_LEN_COLUMN];
}ApiRegsValue;
typedef struct __redis_reg_Record_data_s__
{
    char        callid[RDS_MAX_LEN_128];
    char        specRecordRPMqId[RDS_MAX_LEN_COLUMN]; 
}RedisRegsRecordData;

typedef struct __redis_reg_Record_s__
{
    int                 regsCnt;
    RedisRegsRecordData regsData[8];
}RedisRegsRecord;

typedef struct __redis_seat_data_s__
{
    char accNumber[64]; // eid_number
    
    int  exist;
    int  answer_type;   // 接听方式 ACMS_ANSWERTYPE_VOIP
    char mobile[64];
    char device_number[64];
    
    char regs_contact[256];
    char regs_addr[64];
    char user_agent[256];
    unsigned long regs_time;
    int regs_expires;

    int state;  
    unsigned long state_time;

    char session_id[64];
    unsigned long session_time;
}RedisSeatData;

int fxRedisWr2(int db_index, char *fmt, ...);
int fxRedisWr(int db_index, char *fmt, ...);
int fxRedisRd(int db_index, char *sql_buf, redisReply **reply);

int fxRedisEvalWr(int db_index, char *sql_buf);
int fxRedisEvalRd(int db_index, char *sql_buf, redis_reply_bulks *bulks);

int fxRedisPipeWr(int db_index, char * fmt,...);
int fxRedisPipeRd(int db_index, char *sql_buf, redis_reply_bulks *bulks);


int fxRedisPipeScanRd(int db_index, char *sql_buf, redis_reply_bulks *bulks);
int fxRedisPipeExtRd(int db_index, char *sql_buf, redis_reply_bulks *bulks);

void fxRedisIntValueConvert(int *dst,redisReply *r,int *count);

void fxRedisStrValueConvert(char * dst,int dst_len,redisReply *r,int *count);

void fxRedisInit(char *redisHost,char *redisUsername,char *redisPassword,int redisPort);

int fxRedisLog(int ret, char *redisBuf);

#endif
