#ifndef __VCMS_COMMON_H__
#define __VCMS_COMMON_H__

#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"
#include "hash_list.h"

typedef enum
{
    VCMS_IVR_EVENT_IVR_STARTED    = 0,    
    VCMS_IVR_EVENT_PLAY_FINISHED  = 1,
    VCMS_IVR_EVENT_SAY_DATA       = 2,
    VCMS_IVR_EVENT_DTMF_DATA      = 3,    
    VCMS_IVR_EVENT_LISTEN_TIMEOUT = 4,
    VCMS_IVR_EVENT_DIGIT_TIMEOUT  = 5,
    VCMS_IVR_EVENT_EQUAL          = 6,
    VCMS_IVR_EVENT_GREATER        = 7,
    VCMS_IVR_EVENT_LESS           = 8,

    VCMS_IVR_EVENT_TransFinished  = 9,   /* 转接技能组   事件   ：      转接完成*/  
    VCMS_IVR_EVENT_AllBusySeat    = 10,  /* 转接技能组   事件   ：      坐席全忙*/  
    VCMS_IVR_EVENT_QueueTimeOut   = 11,  /* 转接技能组   事件   ：      排队超时*/  
    VCMS_IVR_EVENT_NoAnswerSeat   = 12,  /* 转接技能组   事件   ：      无坐席应答*/  
    VCMS_IVR_EVENT_RingTimeout    = 13,  /* 转接技能组   事件   ：      振铃超时*/  

    VCMS_IVR_EVENT_IN_NODE        = 99,
}VCMSIvrEvent;

typedef enum
{
    VCMS_IVR_NODE_START = 0,          // 开始节点
    VCMS_IVR_NODE_PLAY,
    VCMS_IVR_NODE_LISTEN,    
    VCMS_IVR_NODE_DIGIT,
    VCMS_IVR_NODE_LISTEN_AND_DIGIT,
    VCMS_IVR_NODE_TO_GROUP,
    VCMS_IVR_NODE_TO_SEAT,
    VCMS_IVR_NODE_TO_OUTPHONE,
    VCMS_IVR_NODE_COMP,
    VCMS_IVR_NODE_SETVAR,
    VCMS_IVR_NODE_OVER,
    VCMS_IVR_NODE_MAX,
}VCMSIvrNodeAction;

typedef struct __ivr_node_data_start_{
    char event_IvrStarted[64];
}ivr_node_data_start;

/*
元素名	名称	类型	非空	解释
VoiceId	语音id	参数	是	播放的语音文件ID
AllowDigitTerminated	是否收号中断	参数	否	不加或者0表示不中断， 1：允许中断
AllowSayTerminated	是否允许说话中断	参数	否	不加或者0表示不中断， 1：允许中断
				
PlayFinished	播放结束	事件	是	
DigitTerminated	按键中断	事件	否	
SayTerminated	说话中断	事件	否	
*/
typedef struct __ivr_node_data_play_{
    char param_VoiceId[64];
    int  param_AllowSayTerminated;
    int  param_AllowDigitTerminated;

    char event_PlayFinished[64];
    char event_SayTerminated[64];
    char event_DigitTerminated[64];
}ivr_node_data_play;

/*
元素名	名称	类型	非空	解释
TimeDuration	时长	参数	是	听话时长
IsMatchQuestion	是否匹配问题库	参数	否	默认匹配
				
TimeOut	时间超时	事件	是	听话超时事件
NotMatch	未匹配聚类	事件	是	没有匹配上预设聚类
*/
typedef struct __ivr_node_data_listen_{
    int  param_TimeDuration;
    int  param_IsMatchQuestion;

    char event_TimeOut[64];
    char event_NotMatch[64];
}ivr_node_data_listen;

/*
元素名	名称	类型	非空	解释
TimeDuration	时长	参数	是	收号时长
DigitNum	按键数	参数	是	接收按键个数
EndKey	是否以#结束	参数	否	是否以#结束
GetInterval	收号间隔时间	参数	否	默认8s
				
TimeOut	时间超时	事件	是	超时事件
GetFinished	收号完成	事件	是	收号完成
D0-D9，DA，DH	单号事件	事件	否	按键数为1才生效
*/
typedef struct __ivr_node_data_digit_{
    int  param_TimeDuration;
    int  param_DigitNum; 
    int  param_IsEndKey;

    char event_TimeOut[64];   
    char event_GetFinished[64];
    char event_D0[64];
    char event_D1[64];
    char event_D2[64];
    char event_D3[64];
    char event_D4[64];
    char event_D5[64];
    char event_D6[64];
    char event_D7[64];
    char event_D8[64];
    char event_D9[64];
    char event_DA[64]; // *
    char event_DH[64]; // #
}ivr_node_data_digit;

typedef struct __ivr_node_data_listen_and_digit_{
}ivr_node_data_listen_and_digit;

/*
元素名	名称	类型	非空	解释
gid	技能组id	参数	是	技能组ID
QueueTime	排队超时时长	参数	是	
RefuseNum	流转次数	参数	否	
RefuseTime	流转时长	参数	否	
				
TransFinished	转接完成	事件	是	
AllBusySeat     坐席全忙	事件	二选一	
QueueTimeOut    排队超时	事件		
NoAnswerSeat	无坐席响应	事件		
RingTimeout  	振铃超时	事件		
*/
typedef struct __ivr_node_data_to_group_{
    unsigned long param_Gid;
    int  param_QueueTime;
    int  param_RefuseNum;
    int  param_RefuseTime;

    char event_TransFinished[64]; 
    char event_AllBusySeat[64];
    char event_QueueTimeOut[64];
    char event_NoAnswerSeat[64];
    char event_RingTimeout[64];
}ivr_node_data_to_group;

/*
元素名	名称	类型	非空	解释
uid	坐席id	参数	是	分机号
QueueTime	排队超时时长	参数	是	
				
TransFinished	转接完成	事件	是	
SeatBusy	坐席忙	事件	是	坐席状态为通话中、忙碌、话后等状态
SeatLogout	坐席未签入	事件	是	坐席没有签入系统
QueueTimeOut	排队超时	事件	是	排队时间超出排队等待时长
SeatDisabled	坐席停用	事件	是	坐席停用
RingTimeout	坐席振铃超时	事件	是	坐席振铃后超时未接
SeatNotExist	坐席不存在	事件	是	指定坐席不存在
*/
typedef struct __ivr_node_data_to_seat_{
    unsigned long param_Uid;
    int           param_QueueTime;

    char          event_TransFinished[64];
    char          event_SeatBusy[64];
    char          event_SeatLogout[64];
    char          event_QueueTimeout[64];
    char          event_SeatDisabled[64];
    char          event_RingTimeout[64];
    char          event_SeatNotExist[64];
}ivr_node_data_to_seat;

typedef struct __ivr_node_data_to_outphone_{
}ivr_node_data_to_outphone;

/*
元素名	名称	类型	非空	解释
CompType	比较类型	参数	否	默认为0 数值比较  1 字符串比较
Value1	比较值1	参数	是	
Value2	比较值2	参数	是	
				
Equal	相同	事件	是	
Greater	大于	事件	是	
Less	小于	事件	是	
*/
typedef struct __ivr_node_data_to_comp_{
    int  param_CompType;
    char param_Value1[256];
    char param_Value2[256];

    char event_Equal[64];
    char event_Greater[64];
    char event_Less[64];
}ivr_node_data_to_comp;

/*
元素名	名称	类型	非空	解释
Name	变量名	参数	是	
Value	设置值	参数	是	
				
SetFinished	设置完成	事件	是	
*/
typedef struct __ivr_node_data_to_set_var_{
    char param_Name[256];
    char param_Value[256];

    char event_SetFinished[64];
}ivr_node_data_to_set_var;

typedef struct __ivr_node_data_to_over_{
}ivr_node_data_to_over;

typedef struct __ivr_node_class__{
    char                       label[64];
    char                       next_node_label[64];
}ivr_node_class;

typedef struct __ivr_node_set_var__{
    char                       name[64];
    char                       value[256];
}ivr_node_set_var;

typedef struct __ivr_node_data__{
    char                       label[64];
    char                       name[256];

    int                        nodeType; // 0:  normal node 1: no answer 2: no match 3: question node 

    VCMSIvrNodeAction          action;
    void                      *data;

    int                        classCnt;
    ivr_node_class            *pClass;

    int                        setVarCnt;
    ivr_node_set_var          *pSetVar;  // 节点中设置变量 采用数组方式
}ivr_node_data;

typedef struct __ivr_flow_voice__{
    char                       label[64];
    char                       name[256];
    char                       file_name[256];
    int                        size;
    int                        time_duration;
    int                        md5hash;
    char                       *text; //需要申请内存的
}ivr_flow_voice;

typedef struct __ivr_flow_class_value__{
    char *value;                      // 需要申请内存的
}ivr_flow_class_value;

typedef struct __ivr_flow_class__{
    char                       label[64];
    char                       name[256];
    int                        valueCnt;
    ivr_flow_class_value       *pValue;
}ivr_flow_class;

typedef struct __ivr_flow_variable__{
    char                       key[64];
    char                       value[256];   
}ivr_flow_variable;

typedef struct __ivr_question_data__{
    char                       label[64];
    char                       name[256];
    char                       questionClassLabel[64];
    char                       answerVoiceIdLabel[64];
    char                       next_node_label[64];
}ivr_question_data;

typedef struct __ivr_flow_data__{
    char                       flow_name[256];

    /* 变量 */
    int                        variableCnt;
    ivr_flow_variable         *pVariable;

    /* 语音 */
    int                        voiceCnt;
    ivr_flow_voice            *pVoice;

    /* 聚类 */
    int                        classCnt;
    ivr_flow_class            *pClass;

    /* 问题库 */
    int                        questionCnt;
    ivr_question_data         *pQuestion;

    /* 节点 */
    int                        nodeCnt;
    ivr_node_data             *pNode;
}ivr_flow_data;


typedef struct __VCMS_call_node__
{    
    struct list_head                     e;

    char                                 ivrFlowId[MAX_BUF_LENGTH_64];   /* f_eid_flowId */
    char                                 sessionId[MAX_BUF_LENGTH_64];
    char                                 specMqId[MAX_BUF_LENGTH_128];

    int                                  variableCnt;
    ivr_flow_variable                   *variableData[MAX_BUF_LENGTH_1024]; 
    
    ivr_node_data                       *pNode; /* 当前所在节点 */
} VCMSCallNode;

typedef struct __VCMS_call_list__
{    
    struct list_head        head;
    int                     callCount;
} VCMSCallList;

typedef struct __VCMS_control_t {
    int           t_index;
    int           count;

    BOOL          useful;
    unsigned long seid;
    unsigned long eid;

    unsigned long flowId;
    char          ivrFlowId[MAX_BUF_LENGTH_64];   /* f_eid_flowId */
    ivr_flow_data *pFlowData;
    VCMSCallList  callList;
} VCMSControl;

typedef int (*ivr_node_process_param)(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode);

typedef int (*ivr_node_process_event)(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data);

typedef int (*ivr_node_process_parse)(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode);

typedef struct __ivr_node_process__{
    VCMSIvrNodeAction          action;
    char                       name[64];
    ivr_node_process_param     ivr_node_proc_param;
    ivr_node_process_event     ivr_node_proc_event;
    ivr_node_process_parse     ivr_node_proc_parse;
}ivr_node_process;

ivr_flow_voice *VCMSCommonIvrVoiceGet(VCMSControl *pVCMSControl, char *label);

char *VCMSCommonVariableGet(VCMSCallNode *pCallNode, char *name);

#endif
