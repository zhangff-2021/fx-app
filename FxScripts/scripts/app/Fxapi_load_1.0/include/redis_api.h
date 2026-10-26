#ifndef _REDIS_API_H_
#define _REDIS_API_H_

#include <pthread.h>

#include "hiredis.h"

/*
 * some constants.
 *
 * 'RDS' below means 'Redis', just to be different from their counterparts
 * (if any) defined by Redis or hiRedis.
 */
#define RDS_NO_LINE	-2
#define RDS_FAILED 	-1
#define RDS_SUCCESS	0
#define RDS_TRUE 	1
#define RDS_FALSE 	0

#define REDIS_CMD_LEN	1024	/* max length of a Redis command string */
#define RDS_CMD_LEN 	512
#define RDS_FLD_WIDTH	256		/* FIXME: is this size large enough ? */
#define RDS_INT_WIDTH	16		/* max number of digits in a Redis integer */
#define RDS_LEN_WIDTH	64		/* max number of digits in a Redis */
#define RDS_NIL			"nil"	/* placeholder for empty value inserted into Redis */
#define RDS_STR_NIL		"nil"	/* for compatibility */

/* Redis 数据库编号 */
typedef enum
{
    /* own work useful
     *  企业用户注册信息
     *  key格式 :  分机号:client_type
     *  存储方式 : 哈希 
     *  域 :  值名称
     *  值 :  '值'


     坐席具体信息 ACMS
     hmset 1_1000 exist answer_type mobile device_number regs_contact regs_addr user_agent regs_time exprise state 
     state_time session_id session_time

     
     */
    REDIS_DB_REGS = 0,           // 注册信息 


    /*
     *  企业外线信息
     *  key格式 :  外线号码 02566699474
     *  存储方式 : 哈希 
     *  域 :  值名称
     *  值 :  '值'
     *
     *  全企业外线信息
     *  key格式 :  pubacc:eid
     *  存储方式 : 集合 
     *  集合成员 : 外线号:outside_type
     *  
     *  key格式 :  pubcvt:省市 ( 通过物理号码找逻辑号码 )
     *  存储方式 : 哈希 
     *  域 :  值名称  (物理号码)  
     *  值 :  '值'    (逻辑号码)
     *  第1个域值 : lstate 1 (存在)
     */
    REDIS_DB_PUBACC = 1,         // 外线信息



    /*
     * 存放任务和MQ通道的对应关系
     */
    REDIS_DB_ACMS_MQ = 10,
    REDIS_DB_CCMS_MQ = 11,
    REDIS_DB_GCMS_MQ = 12,
    REDIS_DB_BCMS_MQ = 13,
    REDIS_DB_VCMS_MQ = 14,
    REDIS_DB_GWMS_MQ = 15,
    REDIS_DB_ECMS_MQ = 16,
    REDIS_DB_PCMS_MQ = 17,
    REDIS_DB_CIMS_MQ = 18,



    
    /*
     *  坐席信息
     *  key格式 :  ccgeid_1000_00010078
     *  存储方式 :  哈希
     *  值域 : seatNumber '1000' ccgeid '100' eid '00010078' regsFlag '1' callMode '%d' seatState '1' kpTimestamp '123122121' 
               clientType '2' contact '1008_00010078@ip:port' expires '3600' regsInfo 'rp:ip:port' frTimestamp '123122121' reRegsNum '0'
               specExtMqId 'smm_extspec_$groupType_$hostname_$px_$wpid' specIntMqId 'smm_Intspec_$groupType_$hostname_$px_$wpid'
     *  字段说明 :
     *     regsFlag : 坐席是否注册 '1' 表示注册  '0'表示未注册 (移动坐席)
     *     specMqLd  :  处理专属消息队列
     *     frTimestamp  : 初始化注册的时间戳
     *     reRegsNum : 续注册次数
     *     kpTimestamp : keep alive 时间戳
     *     regsInfo : 坐席注册的地址
     */
    REDIS_DB_SEAT_INFO = 1,
    REDIS_DB_SEAT_STATE_DATA = 2,

    /*
     *  通话信息
     *  key格式 :  ccNumber
     *  存储方式 :  哈希
     *  值域 : ccgeid '100' eid '00010078' 
               specExtMqId 'ccm_extspec_$groupType_$hostname_$px_$wpid' specIntMqId 'ccm_Intspec_$groupType_$hostname_$px_$wpid'
     *  字段说明 :
    */
    REDIS_DB_CC_DATA = 3,

    /*
     *  技能组-信息
     *  key格式 :  groupId、ccgeid_1000_00010078
     *  存储方式 :  哈希
     *  值域 : ccgeid '100' eid '00010078' gcType '0'
               specIntMqId 'ccm_Intspec_$groupType_$hostname_$px_$wpid'
     *  字段说明 :
     */
    REDIS_DB_GROUP_DATA = 4,
 
    REDIS_DB_CC = 5,
    REDIS_DB_UA = 6,

     /*
      * 上传进程的IP和Port信息
      *  key格式: cr_record_upload_128.8.8.9_1234
      *  存储方式: 哈希
      *  值域: ip_port '128.8.8.9_1234'
      *  
      *  上传进程的IP和Port信息与ccgeid关系信息
      *
      *  
      */
    REDIS_DB_RECORD_UPLOAD = 7,


    REDIS_DB_CCM_API_PUSH_STATE = 9,

    REDIS_DB_CALL_RECORD_STATISTICS = 10,

    /*
     * 存放任务和MQ通道的对应关系
     */
    REDIS_DB_CCM_MQ = 11,
    REDIS_DB_SCM_MQ = 12,
    REDIS_DB_GCM_MQ = 13,
    REDIS_DB_BCM_MQ = 14,
    REDIS_DB_CSM_MQ = 15,

    REDIS_DB_SEAT_ONLINE =20,

    REDIS_DB_CCGEID_SET = 30,
    /*
     * 存放 CRU/SSU/SPU/CSP/ASP/CCS 模块对应关系容器ip和端口 
     * key hash：cru:10000  ip:port:hostname timestamp
                 ssu:10000  ip:port:hostname timestamp
                 spu:10000  ip:port:hostname timestamp
                 csp:10000  ip:port:hostname timestamp
                 ccs:10000  ip:port:hostname timestamp
             cm: pss           score(timstamp) ip:port:hostname
                 pss:pIndex:1  score(timstamp)  seid_ccgeid_moduleType
                 pss:workload  score(pss:pIndex:1) pss:pIndex:1
     */
    REDIS_DB_IPCS_DATA = 200,

    /*
     * 存放 CRU/SSU/SPU/CSP/CCS 模块对应企业关系信息 
     * key：  ccgeid
     * value：ip:port:hostname
     * set    ccgeid ip:port:f21a62491a3a-emiccr-csp-1 | EXPIRE ip:port 3600
     * 无缓存 : 需要重启查询一下容器ip和端口表的value 如果是 0 再次查找 1 直接绑定 2 再次查找随机最多3次
     */
    REDIS_DB_CRU_BIND = 201,
    REDIS_DB_SSU_BIND = 202,
    REDIS_DB_SPU_BIND = 203,
    REDIS_DB_CSP_BIND = 204,   
    REDIS_DB_CCS_BIND = 205,
    REDIS_DB_SSS_BIND = 206, // CM
    REDIS_DB_CSS_BIND = 207, // CM
    REDIS_DB_PSS_BIND = 208, // CM
    REDIS_DB_ASP_BIND = 209,


    /*
     *  内部专属通道信息
     *  key格式 :  smm_spec_mq  ; gmm_spec_mq ; esm_spec_mq
     *  存储方式 :  集合
     *  值 : 专属 MQ ID...
     */
    REDIS_DB_SPEC_MQ_NFO = 255,
} redis_db_index;	

/* info of a redis instance */
typedef struct redis_info{
    int          type;		/* 0: local; 1: remote */
    redisContext *redis;	/* the Redis connection */
    char         ip[RDS_LEN_WIDTH];       /* IP of the Redis server */
    int          port;		/* port of the Redis server to connect with */
    int          db_count;  /* total number of Redis databases in this redis instance */
	int          db_idx;	/* current database index in this redis instance */
    char         user[RDS_LEN_WIDTH];		/* Redis user's name */
    char         pswd[RDS_LEN_WIDTH];		/* Redis user's password */

    pthread_mutex_t lock;	/* mutex of current Redis instance */
} redis_info_t;

/* A bulk in an array of a Redis reply */
typedef struct redis_reply_bulk {
	char  value[RDS_FLD_WIDTH];                    /* str value */
} rds_bulk;

/* bulks list of a Redis reply */
typedef struct redis_reply_bulks {
	int nfields;				/* number of fields parsed from a redis Reply */
	rds_bulk *bulks;			/* the reply bulks list */
} redis_reply_bulks;


int redis_open(redis_info_t * rds_info);
void redis_close(redis_info_t *rds_info);
int redis_select_db(redis_info_t *rds_info, int index);
int redis_exec_wr(redis_info_t *rds_info, int index, char *format, va_list ap);
int redis_exec_wr2(redis_info_t *rds_info, int index, char *format, va_list ap);
int redis_exec_rd(redis_info_t *rds_info, int index, char *buf, redisReply **reply);
int redis_wr_eval(redis_info_t *rds_info, char *buf);
int redis_rd_eval(redis_info_t *rds_info, char *buf, redis_reply_bulks *bulks);
int redis_wr_pipe(redis_info_t *rds_info, int index, char *format, va_list ap);
int redis_wr_pipe2(redisReply *reply, redis_info_t *rds_info, int index, char *format, va_list ap);
int redis_wr_pipe3(redisReply **dataReply, redis_info_t *rds_info, int index, char *format, va_list ap);
int redis_rd_pipe(redis_info_t *rds_info, int index, char *buf, redis_reply_bulks *bulks);
int redis_ext_rd_pipe(redis_info_t *rds_info, int index, char *buf, redis_reply_bulks *bulks);
void redis_init_mutex(redis_info_t *rds_info);
void redis_init_instance(redis_info_t *rds_info, int remote, char *host, int port);
int redis_reply_get_value(redisReply *reply, redis_reply_bulks *bulks);
int redis_scan_reply_get_value(redisReply *father_reply, redis_reply_bulks *bulks);
void redis_free_reply_bulks(redis_reply_bulks *bulks);
int redis_scan_rd_pipe(redis_info_t *rds_info, int index, char *buf, redis_reply_bulks *bulks);



#endif		/* _REDIS_API_H_ */
