#ifndef __ECMS_COMMON_H__
#define __ECMS_COMMON_H__

#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"
#include "hash_list.h"
#include "DbAccessBaseAccountEncapsulation.h"

#define ECMS_ENTERPRISE_MAX_NUMBER 128

#define GATEWAY_CONFIG_USERNAME    "username"
#define GATEWAY_CONFIG_PASSWORD    "password"
#define GATEWAY_CONFIG_FROM_USER   "from_user"
#define GATEWAY_CONFIG_FROM_DOMAIN "from_domain"
#define GATEWAY_CONFIG_PROXY       "proxy"
#define GATEWAY_CONFIG_REALM       "realm"
#define GATEWAY_CONFIG_EXPIRE_SECONDS       "expire_seconds"
#define GATEWAY_CONFIG_RETRY_SECONDS        "retry_seconds"
#define GATEWAY_CONFIG_EXTENSION_IN_CONTACT "extension_in_contact"
#define GATEWAY_CONFIG_REGISTER             "register"
#define GATEWAY_CONFIG_REGISTER_TRANSPORT   "register_transport"

/*
 网关状态机
*/
enum
{
    GatewayState_Init = 0,     // 1. 向fs发送AddGateway消息；2. 启动添加行为超时定时器
    GatewayState_Reged = 1,    // 1. 注册成功；2. 刷新到数据库
    GatewayState_Unreged = 2,  // 收到unreged，启动定时器32s，超时导致切换解注册状态
    GatewayState_Noreg = 3,    // 收到noreg，直接设置状态
    GatewayState_Noanswer = 4, // 1. 启动启动无响应定时器，定时器到期后继续信息添加行为    
    GatewayState_Release = 5,  // 释放
};

typedef struct __gateway_node_config__
{    
    char username[MAX_BUF_LENGTH_64];    
    char password[MAX_BUF_LENGTH_64];
    char from_user[MAX_BUF_LENGTH_64];
    char from_domain[MAX_BUF_LENGTH_256];
    char proxy[MAX_BUF_LENGTH_256];    
    char realm[MAX_BUF_LENGTH_64];
    char expire_seconds[MAX_BUF_LENGTH_16];
    char retry_seconds[MAX_BUF_LENGTH_16];
    char extension_in_contact[MAX_BUF_LENGTH_16];
    char register1[MAX_BUF_LENGTH_16];
    char register_transport[MAX_BUF_LENGTH_16];
} gatewayNodeConfig;

typedef struct __gateway_node__
{    
    struct list_head                     e;

    void                                *pECMSControl;
    unsigned long                        eid;
    DB_FX_GATEWAY2                       dbGatewayData;
    gatewayNodeConfig                    dbConfigData;

    int                                  delFlag;

    long                                 expires;    
    int                                  state;
    char                                 stateTimer[MAX_BUF_LENGTH_32];  // 状态定时器
    char                                 kaTimer[MAX_BUF_LENGTH_32];     // 保活定时器
    
    char                                 mccpMqId[MAX_BUF_LENGTH_128];
} gatewayNode;

typedef struct __gateway_list__
{    
    struct list_head                     head;
    int                                  gatewayCount;
} gatewayList;

typedef struct __enterprise_data__{
    int                     index;
    
    int                     isRefresh;

    DB_FX_ENTERPRISE        dbEnterpriseData;


    // 企业配置


    // 企业网关
    gatewayList             gwList;      
}EnterpriseData;

typedef struct __super_enterprise_data__{
    // 超级企业配置
    DB_FX_SUPER_ENTERPRISE   dbSuperEnterpriseData;

    EnterpriseData          *eData[ECMS_ENTERPRISE_MAX_NUMBER]; 
}SuperEnterpriseData;

typedef struct __ECMS_control_t {
    int                      t_index;    
    int                      count;

    BOOL                     useful;
    unsigned long            seid;
    
    char                     ecId[MAX_BUF_LENGTH_64];   /* ec_seid */
    SuperEnterpriseData      ecData;
} ECMSControl;

int ECMSCommonSetGatewayState(ECMSControl *pECMSControl, EnterpriseData *pEnterpriseData, gatewayNode *pGatewayNode, int state, const char *function);

#define ECMSSetGatewayState(pGWMSControl, pEnterpriseData, pGatewayNode, state) ECMSCommonSetGatewayState(pGWMSControl, pEnterpriseData, pGatewayNode, state, __FUNCTION__)

EnterpriseData *ECMSCommonGetEnterpriseData(ECMSControl *pECMSControl, unsigned long eid);

#endif
