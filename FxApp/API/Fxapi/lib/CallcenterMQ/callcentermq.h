#ifndef __CALLCENTER_MQ_H_
#define __CALLCENTER_MQ_H_

#include <pthread.h>
#include "mq_interface.h"
#include "task_queue.h"

#define BIND_INFO_LENGTH (MQ_SMALL_STRING_LENGTH * 3)
#define CALLCENTER_MAX_SEND_THREAD 2

#define CALLCENTER_MQ_CANNEL_NAME_MAX (128)
#define HEARTBEAT_TRIGGER_COUNT 30

#ifndef TRUE
#define TRUE    1
#endif

#ifndef FALSE
#define FALSE   0
#endif

#ifndef BOOL
#define BOOL    int
#endif

typedef int (*callcenter_cb_t) (int mes_type, const void *mes_key, const void *mes, const char *from, 
    const char *to, const void *user_ptr);

typedef enum
{
    CHANNEL_STATE_INIT = 0,
    CHANNEL_STATE_NOTIFY_RUNNING,
    CHANNEL_STATE_RUNNING,
    CHANNEL_STATE_NOTIFY_STOP,
    CHANNEL_STATE_STOP,
} CALLCENTER_ENUM_STATE;

typedef struct {
    callcenter_cb_t func;
    char channel_name[CALLCENTER_MQ_CANNEL_NAME_MAX];
    void *user_ptr;
    int             running_state; // 0 init  1 notify running  2 running  3 notify stop  4 stop
    pthread_mutex_t stateMutex;    // ״̬��
} channel_func_t;


typedef struct {
    int server_id; //服务器标�?
    char host[MQ_HOST_NAME_LENGTH];
    unsigned short port;
    char username[MQ_SMALL_STRING_LENGTH];
    char password[MQ_SMALL_STRING_LENGTH];
    int auth_mode; //认证模式�?表示AMQP_SASL_METHOD_PLAIN（目前使用的方式），1为AMQP_SASL_METHOD_EXTERNAL
} mq_server_info_t;

typedef struct {
    int index;
    pthread_t thread;
    channel_func_t *channels;
    int n_ch;
    mq_server_info_t *server;
} thread_para_recv_t;

typedef struct {
    int index;
    pthread_t thread;
    msg_queue_t *task_queue;
    struct send_thread_pool_s *thr_pool;
} thread_para_send_t;

typedef struct {
    mq_server_info_t *servers;
    int server_num;
    BOOL initialize;
} mq_servers_t;

typedef struct send_thread_pool_s {
    thread_para_send_t *threads;
    pthread_mutex_t thread_mutex;
    int worker_num;
    int server_id;
    int n_running;
    mq_server_info_t *server;
} send_thread_pool_t;

typedef struct {
    send_thread_pool_t **pool_list;//send_thread_pool_t *array[]
    int send_pool_cnt;
} emic_mq_pool_s;


static inline void subtract_worker(send_thread_pool_t *thr_pool)
{
    pthread_mutex_lock(&thr_pool->thread_mutex);
    thr_pool->n_running--;
    pthread_mutex_unlock(&thr_pool->thread_mutex);
}

static inline void add_worker(send_thread_pool_t *thr_pool)
{
    pthread_mutex_lock(&thr_pool->thread_mutex);
    thr_pool->n_running++;
    pthread_mutex_unlock(&thr_pool->thread_mutex);
}

static inline BOOL conn_not_exist(emic_mq_pool_s *pools, int server_id)
{
    int i = 0;
    send_thread_pool_t *pool = NULL;

    if (pools->send_pool_cnt == 0)
        return TRUE;

    for (i = 0; i < pools->send_pool_cnt; i++)
    {
        pool = pools->pool_list[i];
        if (pool->server_id == server_id)
            return FALSE;
    }

    
    return TRUE;
}

static inline unsigned int MQHashString(const char *str)
{
    unsigned int seed = 131; // 31 131 1313 13131 131313 etc..
    unsigned int hash = 0;

    while (*str)
    {
        hash = hash * seed + (*str++);
    }

    return hash;
}


static inline char * cstring_dup(const char *buf, int len)
{
    char *str = NULL;
    if ((str = MQ_MALLOC(len + 1)) == NULL)
        return NULL;
    memcpy(str, buf, len);
    str[len] = '\0';
    return str;
}

static inline void cstring_free(char *str)
{
    MQ_FREE(str);
}

static inline void FSGlobalChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "G_FSC_%d:G_FSC_%d", 
             area_id, area_id);
}

static inline void MPGlobalChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "G_MP_%d:G_MP_%d", 
             area_id, area_id);
}

static inline void MPSpecChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "S_MP_%d:S_MP_%d_%d", 
             area_id, area_id, p_index);
}

static inline void RPGlobalChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "G_RP_%d:G_RP_%d", 
             area_id, area_id);
}

static inline void RPSpecChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "S_RP_%d:S_RP_%d_%d", 
             area_id, area_id, p_index);
}

static inline void CAPGlobalChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "G_CAP_%d:G_CAP_%d", 
             area_id, area_id);
}

static inline void CAPSpecChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "S_CAP_%d:S_CAP_%d_%d", 
             area_id, area_id, p_index);
}

static inline void CAPGlobalInsideChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "GI_CAP_%d:GI_CAP_%d", 
             area_id, area_id);
}

static inline void CAPSpecInsideChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "SI_CAP_%d:SI_CAP_%d_%d", 
             area_id, area_id, p_index);
}

static inline void RAMSSpecChannelGet(int area_id, char *res, int p_index, int s_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "S_RAMS_%d:S_RAMS_%d_%d", 
             area_id, area_id, p_index);
}

static inline void ACMSGlobalChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "G_ACMS_%d:G_ACMS_%d", 
             area_id, area_id);
}

static inline void ACMSSpecChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "S_ACMS_%d:S_ACMS_%d_%d", 
             area_id, area_id, p_index);
}

static inline void ACMSGlobalInsideChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "GI_ACMS_%d:GI_ACMS_%d", 
             area_id, area_id);
}

static inline void ACMSSpecInsideChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "SI_ACMS_%d:SI_ACMS_%d_%d", 
             area_id, area_id, p_index);
}

static inline void PCMSGlobalChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "G_PCMS_%d:G_PCMS_%d", 
             area_id, area_id);
}

static inline void PCMSSpecChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "S_PCMS_%d:S_PCMS_%d_%d", 
             area_id, area_id, p_index);
}

static inline void CIMSGlobalChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "G_CIMS_%d:G_CIMS_%d", 
             area_id, area_id);
}

static inline void CIMSSpecChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "S_CIMS_%d:S_CIMS_%d_%d", 
             area_id, area_id, p_index);
}

static inline void CCMSGlobalChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "G_CCMS_%d:G_CCMS_%d", 
             area_id, area_id);
}

static inline void CCMSSpecChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "S_CCMS_%d:S_CCMS_%d_%d", 
             area_id, area_id, p_index);
}

static inline void CCMSGlobalInsideChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "GI_CCMS_%d:GI_CCMS_%d", 
             area_id, area_id);
}

static inline void CCMSSpecInsideChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "SI_CCMS_%d:SI_CCMS_%d_%d", 
             area_id, area_id, p_index);
}

static inline void VCMSGlobalInsideChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "GI_VCMS_%d:GI_VCMS_%d", 
             area_id, area_id);
}

static inline void VCMSSpecInsideChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "SI_VCMS_%d:SI_VCMS_%d_%d", 
             area_id, area_id, p_index);
}

static inline void GWMSGlobalInsideChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "GI_GWMS_%d:GI_GWMS_%d", 
             area_id, area_id);
}

static inline void GWMSSpecInsideChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "SI_GWMS_%d:SI_GWMS_%d_%d", 
             area_id, area_id, p_index);
}

static inline void GCMSGlobalInsideChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "GI_GCMS_%d:GI_GCMS_%d", 
             area_id, area_id);
}

static inline void GCMSSpecInsideChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "SI_GCMS_%d:SI_GCMS_%d_%d", 
             area_id, area_id, p_index);
}

static inline void ECMSGlobalInsideChannelGet(int area_id, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "GI_ECMS_%d:GI_ECMS_%d", 
             area_id, area_id);
}

static inline void ECMSSpecInsideChannelGet(int area_id, char *res, int p_index)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "SI_ECMS_%d:SI_ECMS_%d_%d", 
             area_id, area_id, p_index);
}


// group_type��ʵ��server_id��did
static inline void bcm_get_int_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "bcm_intgbal_%d:bcm_intgbal_%d", 
             group_type, group_type);
}

static inline void bcm_get_int_spec_channel(int group_type, const char *hostname,
                                                  int p_index, int t_index, char *res)
{
    char *p = strstr(hostname,"bcm-");
    if( NULL == p )
    {
        p = strstr(hostname,"-bcm"); 
        if( NULL != p )
        {
            snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "bcm_intspec_%d:bcm_intspec_%d_%s", 
                     group_type, group_type, p+1);  
            return ;
        }
    }
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "bcm_intspec_%d:bcm_intspec_%d_bcm_%d", 
             group_type, group_type, p_index);
}

static inline void csm_get_int_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "csm_intgbal_%d:csm_intgbal_%d", 
             group_type, group_type);
}

static inline void csm_get_int_spec_channel(int group_type, const char *hostname,  
                                                  int p_index,  int t_index, char *res)
{
    char *p = strstr(hostname,"csm-");
    if( NULL == p )
    {
        p = strstr(hostname,"-csm"); 
        if( NULL != p )
        {     
            snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "csm_intspec_%d:csm_intspec_%d_%s", 
                     group_type, group_type, p+1);
            return ;
        }
    }
    
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "csm_intspec_%d:csm_intspec_%d_csm_%d", 
             group_type, group_type, p_index);
}

static inline void web_get_int_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "crw_spec_exchange:cr_cm_transport");
}


static inline void ccm_get_ext_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ccm_extgbal_%d:ccm_extgbal_%d", 
        group_type, group_type);
}

static inline void ccm_get_int_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ccm_intgbal_%d:ccm_intgbal_%d", 
        group_type, group_type);
}

static inline void smm_get_ext_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "smm_extgbal_%d:smm_extgbal_%d", 
        group_type, group_type);
}


static inline void smm_get_int_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "smm_intgbal_%d:smm_intgbal_%d", 
        group_type, group_type);
}

static inline void ccm_get_ext_spec_channel(int group_type, const char *hostname,  
    int p_index,  int t_index, char *res)
{
    char *p = strstr(hostname,"ccm-");
    if( NULL == p )
    {
        p = strstr(hostname,"-ccm"); 
        if( NULL != p )
        {
            snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ccm_extgbal_%d:ccm_extspec_%d_%s", 
                group_type, group_type, p+1);
            return ;
        } 
    }
  
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ccm_extgbal_%d:ccm_extspec_%d_ccm_%d", 
        group_type, group_type, p_index);
}

static inline void ccm_get_int_spec_channel(int group_type, const char *hostname,  
    int p_index,  int t_index, char *res)
{
    char *p = strstr(hostname,"ccm-");
    if( NULL == p )
    {
        p = strstr(hostname,"-ccm"); 
        if( NULL != p )
        {
            snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ccm_intgbal_%d:ccm_intspec_%d_%s", 
                     group_type, group_type, p+1);
            return ;
        }   
    }
   
   snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ccm_intgbal_%d:ccm_intspec_%d_ccm_%d", 
       group_type, group_type, p_index);

}

static inline void gmm_get_ext_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "gmm_extgbal_%d:gmm_extgbal_%d",
                    group_type, group_type);
}

static inline void gmm_get_ext_spec_channel(int group_type, const char *hostname,
                                                        int p_index,  int t_index, char *res)
{
    char *p = strstr(hostname,"gcm-");
    if( NULL == p )
    {  
        p = strstr(hostname,"-gcm");
        if( NULL != p )
        {
            snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "gmm_extspec_%d:gmm_extspec_%d_gmm%s",
                        group_type, group_type, p+4);
            return ;
        }
    }
    
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "gmm_extspec_%d:gmm_extspec_%d_gmm_%d",
                group_type, group_type, p_index);
}

static inline void gmm_get_int_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "gmm_intgbal_%d:gmm_intgbal_%d",
                    group_type, group_type);
}

static inline void gmm_get_int_spec_channel(int group_type, const char *hostname,
                                                        int p_index,  int t_index, char *res)
{
    char *p = strstr(hostname,"gcm-");
    if( NULL == p )
    {
        p = strstr(hostname,"-gcm");
        if( NULL != p )
        {    
            snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "gmm_intspec_%d:gmm_intspec_%d_gmm%s",
                        group_type, group_type, p+4);
            return ;
        }
    }

    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "gmm_intspec_%d:gmm_intspec_%d_gmm_%d",
                group_type, group_type, p_index);
}

static inline void smm_get_ext_spec_channel(int group_type, const char *hostname,
    int p_index,  int t_index, char *res)
{
    char *p = strstr(hostname,"scm-");
    if( NULL == p )
    {
        p = strstr(hostname,"-scm");
        if( NULL != p )
        {
            snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "smm_extgbal_%d:smm_extspec_%d_smm%s",
                group_type, group_type, p+4);
            return ;
        }
    }
    
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "smm_extgbal_%d:smm_extspec_%d_smm_%d",
             group_type, group_type, p_index);
}

static inline void smm_get_int_spec_channel(int group_type, const char *hostname,
    int p_index,  int t_index, char *res)
{
    char *p = strstr(hostname,"scm-");
    if( NULL == p )
    {
        p = strstr(hostname,"-scm");
        if( NULL != p )
        {
            snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "smm_intgbal_%d:smm_intspec_%d_smm%s", 
                group_type, group_type, p+4);
            return ;
        }
    }

    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "smm_intgbal_%d:smm_intspec_%d_smm_%d", 
        group_type, group_type,  p_index);
}

static inline void smm_get_api_spec_channel(int group_type, const char *hostname,  
    int p_index,  int t_index, char *res)
{
    char *p = strstr(hostname,"scm-");
    if( NULL == p )
    {
        p = strstr(hostname,"-scm");
        if( NULL != p )
        {
            snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "crw_spec_exchange:smm_apispec_%d_smm%s", 
                group_type,p+4);
            return ;
        }
    }

    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "crw_spec_exchange:smm_apispec_%d_smm_%d", 
        group_type,p_index);
}
static inline void smg_get_int_spec_channel(int group_type, const char *hostname,  
    int p_index,  int t_index, char *res)
{
    char *p = strstr(hostname,"smg-");
    if( NULL == p )
    {
        p = strstr(hostname,"-smg");
        if( NULL != p )
        {
            snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "crw_spec_exchange:smg_apispec_%d_smg%s", 
                group_type,p+4);
            return ;
        }
    }

    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "crw_spec_exchange:smg_apispec_%d_smg_%d", 
        group_type,p_index);
}

static inline void ccpcal_get_global_channel(int group_type, int did, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ccp_calgbal_%d_did_%d:ccp_calgbal_%d_did_%d", 
             group_type, did, group_type, did);
}

static inline void ccpcfg_get_global_channel(int group_type, int did, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ccp_cfggbal_%d_did_%d:ccp_cfggbal_%d_did_%d", 
             group_type, did, group_type, did);
}

static inline void ccp_get_spec_channel(int did, int group_type, const char *sid, int t_index, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ccp_calgbal_%d:ccp_spec_%d_%d_%s_%d",
        did, did, group_type, sid, t_index);
}

static inline void rp_get_spec_channel(int did, int group_type, const char *sid, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "rp_spec_%d:rp_spec_%d_%s", 
        did, group_type, sid);
}

static inline void cp_get_spec_channel(int did, int group_type, const char *sid, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "cp_spec_%d:cp_spec_%d_%s", 
        did, group_type, sid);
}

static inline void as_get_spec_channel(int did, int group_type, const char *sid, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "as_spec_%d:as_spec_%d_%s", 
        did, group_type, sid);
}

static inline void ves_get_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ves_exchange_%d:ves_global_%d",
        group_type, group_type);
}

static inline void ves_get_spec_channel(int group_type, const char *sid, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "ves_exchange_%d:ves_spec_%d_%s",
        group_type, group_type, sid);
}

static inline void vpms_get_global_channel(int group_type, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "vpms_exchange_%d:vpms_global_%d",
        group_type, group_type);
}

static inline void vpms_get_spec_channel(int group_type, const char *sid, char *res)
{
    snprintf(res, CALLCENTER_MQ_CANNEL_NAME_MAX, "vpms_exchange_%d:vpms_spec_%d_%s",
        group_type, group_type, sid);
}

/*
 * rmq_array: to store RMQ server info
 * server_num: the number of RMQ server
 */
int callcenter_mq_init(mq_server_info_t rmq_array[], int server_num);

/*
 * release RMQ server info
 */
int callcenter_mq_release(void);

/*
 * thread_num: the number of threads to be started to create consumer and consume message
 * consumer_func: the pointer of the consumer callback function and some other parameters
 * consumer_num: the number of consumer per consumer thread(connection)
 * rmq_server_id: the rmq server index
 */
int CallCenterCallbackRegister(
    int             thread_num,
    channel_func_t *consumer_func,
    int             consumer_num,
    int             rmq_server_id);

/* brief: for common use 
 * mes_type: message type
 * mes_key: key information of the message, such as callid, ccgeid
 * mes: message body
 * from: sender's channel
 * to:   receiver's channel
 * server_id: indicator for select server
 */
int CallCenterMQPush(int mes_type, const void *mes_key, const void *mes,
    const char *from, const char *to, int server_id);
#endif

