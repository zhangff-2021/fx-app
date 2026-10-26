#ifndef __GWMS_COMMON_H__
#define __GWMS_COMMON_H__

#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"
#include "hash_list.h"
#include "DbAccessBaseAccountEncapsulation.h"

/*
 网关状态机
 INIT --> USEFUL /NOUSEFUL
*/
enum
{
    GWMSGatewayState_INIT,     // 1. 向fs发送AddGateway消息；2. 启动添加行为超时定时器
    GWMSGatewayState_USEFUL,   // 1. 收到状态消息； 3. 停止添加行为超时定时器，并启动ka定时器
    GWMSGatewayState_NOUSEFUL, 
    GWMSGatewayState_NOANSWER, // 1. 启动启动无响应定时器，定时器到期后继续信息添加行为
};

typedef struct __GWMS_gateway_node__
{    
    struct list_head                     e;    
    char                                 gatewayId[MAX_BUF_LENGTH_64];   /* gw_seid */
    DB_EXTERNAL_NUMBER                   dbExternalNumber;

    int                                  delFlag;
    
    int                                  state;
    char                                 stateTimer[MAX_BUF_LENGTH_32];  // 定时器

    char                                 mccpMqId[MAX_BUF_LENGTH_128];
} GWMSGatewayNode;

typedef struct __GWMS_gateway_list__
{    
    struct list_head                     head;
    int                                  gatewayCount;
} GWMSGatewayList;

typedef struct __gateway_data__{
    char                    mccpMqId[MAX_BUF_LENGTH_128];

    // sum  = init + useful + not userful
    GWMSGatewayList         initList;      // 向fs请求添加网关
    GWMSGatewayList         usefulList;    // 添加成功
    GWMSGatewayList         notUsefulList; // 添加失败、注册失败    
    GWMSGatewayList         noAnswerList;  // 超时无响应
}gateway_data;

/*  
通话状态机 
*/
enum
{
    GWMSCallState_GatewayQuery,     // 请求网关
    GWMSCallState_GatewayQueryRsp,  // 响应请求网关
    GWMSCallState_GatewayQueryErr,  // 请求失败
    GWMSCallState_GatewayCallStart, // 呼叫开始
    GWMSCallState_GatewayCallEnd,   // 呼叫结束
};

typedef struct __GWMS_call_node__
{    
    struct list_head                     e;

    char                                 gatewayId[MAX_BUF_LENGTH_64];   /* gw_seid */
    char                                 sessionId[MAX_BUF_LENGTH_64];
    char                                 number[MAX_BUF_LENGTH_64];
    int                                  index;
    
    char                                 ccmsMqId[MAX_BUF_LENGTH_128];

    int                                  state;
    char                                 stateTimer[MAX_BUF_LENGTH_32];  // 定时器
} GWMSCallNode;

typedef struct __GWMS_call_list__
{    
    struct list_head        head;
    int                     callCount;
} GWMSCallList;

typedef struct __call_data__{
    GWMSCallList  callList;
}call_data;

typedef struct __GWMS_control_t {
    int           t_index;
    int           count;

    BOOL          useful;
    unsigned long seid;
    
    char          gatewayId[MAX_BUF_LENGTH_64];   /* gw_seid */
    gateway_data  gatewayData;
    call_data     callData;
} GWMSControl;

int GWMSCommonSetGatewayState(GWMSControl *pGWMSControl, GWMSGatewayNode *pGatewayNode, int state, const char *function);

#define GWMSSetGatewayState(pGWMSControl, pGatewayNode, state) GWMSCommonSetGatewayState(pGWMSControl, pGatewayNode, state, __FUNCTION__)



int GWMSCommonSetCallState(GWMSControl *pGWMSControl, GWMSCallNode *pCallNode, int state, const char *function);

#define GWMSSetCallState(pGWMSControl, pCallNode, state) GWMSCommonSetCallState(pGWMSControl, pCallNode, state, __FUNCTION__)

#endif
