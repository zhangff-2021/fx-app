#ifndef __GCMS_COMMON_H__
#define __GCMS_COMMON_H__

#include "FxapiBaseDefinition.h"
#include "BaseDefinition.h"
#include "hash_list.h"
#include "DbAccessBaseAccountEncapsulation.h"

/*
 技能组处理坐席状态机
*/
enum
{
    GCMSSeatState_INIT,      // 1. 向ACMS发送GroupLoad消息；2. 启动5s超时定时器  （超时后切状态未非空闲）
    GCMSSeatState_FREE,      // 1. 停止定时器， 2. 状态切换空闲； 3. 产生work事件    
    GCMSSeatState_DOLOCKING, // 1. 启动5s超时定时器   (超时后切空闲等待再次锁定)    
    GCMSSeatState_NOFREE,    // 1. 停止定时器； ACMS推送非空闲状态 （忙碌、锁定、通话中、话后处理等）
};

enum
{
    GCMSSubNoFreeState_OFFLINE,      // 离线
    GCMSSubNoFreeState_BUSY,         // 忙碌(忙碌/话后处理)
    GCMSSubNoFreeState_LOCK_SUCCESS, // 锁定成功
    GCMSSubNoFreeState_INCALL,       // 通话中(其他通话锁定/通话中等) 
};

typedef struct __GCMS_seat_node__
{    
    struct list_head                     e;    
    char                                 groupId[MAX_BUF_LENGTH_64];   /* g_gid / u_uid */

    char                                 accNumber[MAX_BUF_LENGTH_64]; /* eid_number */
    DB_FX_ACCOUNT                        dbAccount;

    char                                 acmsMqId[MAX_BUF_LENGTH_128];
    
    int                                  state;
    char                                 stateTimer[MAX_BUF_LENGTH_32];  // 定时器

    // 离线/忙碌(忙碌/话后处理)/锁定成功/通话中(其他通话锁定/通话中等) 
    int                                  subNoFreeState;                 // 非空闲下的细化状态  
     
    char                                 sessionId[MAX_BUF_LENGTH_64];   // 通话标识
} GCMSSeatNode;

typedef struct __GCMS_seat_list__
{    
    struct list_head                     head;
    int                                  seatCount;
} GCMSSeatList;

typedef struct __gcms_group_data__{
    unsigned long           gid;

    DB_FX_GROUP             dbGroup;
    
    int                     accountCount;
    DB_FX_GROUP_ACCOUNT    *pDbAccount;

    GCMSSeatList            initList;      // 向fs请求添加网关
    GCMSSeatList            freeList;      // 空闲的坐席列表    
    GCMSSeatList            doLockingList; // 正在锁定中的坐席列表    
    GCMSSeatList            notFreeList;   // 非空闲的坐席列表    
}GCMSGroupData;

/*  
通话状态机 

1. 收到请求转接消息    -> 根据sessionid获取callnode -> 未获取到callnode    初始化callnode，将callnode状态置为开始转接请求
                                                  获取到callnode， 将callnode状态置为开始转接请求

                                                                                                      
2. 收到start trans事件  --> 获取开始转接队列上callnode --> 判断存在空闲坐席列表  
不存在( 如果不排队情况：检查坐席是否存在initList ，存在则表示技能组还未初始化完成，启动1s定时器到期后再次产生开始转接work事件 )
                                                     不存在则表示技能组已经初始化完成，将callnode状态置为转接结果 ：  无空闲坐席
       ( 如果排队情况：将callnode状态置为排队中） 
 
存在     (将callnode状态置为请求锁定坐席)
                                                                                                                                                   

3. 收到锁定响应消息 --> 获取callnode后，锁定成功 ：将callnode状态置为转接坐席 
                                         锁定失败 ：将callnode状态切换开始转接

4. 收到坐席状态消息   -->         切换seatnode状态 


5. 收到转接结束消息 -->   获取callnode后，如果状态是锁定坐席状态，发送解除锁定请求，然后将callnode状态置为转接结束
                          获取callnode后，如果状态是其他状态将callnode状态置为转接结束

6. 收到work事件 --> 检查是否存在空闲坐席， 如果存在空闲坐席获取排队第1位的callnode，将callnode状态置为请求锁定坐席

7.   排队超时定时器到期事件      --> 将callnode状态置为转接结果 ： 排队超时
     锁定超时定时器到期事件  --> callnode排队情况：将callnode状态切换为排队中（abnormal排队），不排队情况将callnode状态置为转接结果 ： 锁定超时
     转接超时定时器到期事件--> 将callnode状态置为转接结束

 8. 坐席状态初始化定时器到期事件 --> seatnode切换为非空闲
     坐席状态锁定定时器到期事件--> seatnode切换为空闲
*/
enum
{
    GCMSCallState_TransStart,       // 开始转接 1. 将callnode从原来的队列删除进入开始请求队列    2. 产生start trans事件
    GCMSCallState_TransQueue,       // 排队中      1. 将callnode从原来的队列删除进入排队队列 2.  发送排队消息 3.  启动排队超时定时器
    GCMSCallState_TransSeatLock,    // 请求锁定坐席 1. 将callnode从原来的队列删除并进入锁定队列 2.  获取空闲坐席，将seatnode状态为Locking,  并  向ACMS发起锁定请求；4.  启动锁定超时定时器5s
    GCMSCallState_TransSeat,        // 转接坐席   1.将callnode从原来的队列删除并进入转接坐席列表2.发送转接坐席请求 3.   启动转接超时定时器120s
    GCMSCallState_TransOver,        // 转接结束 1.将callnode从原来的队列删除  2.如果状态是锁定坐席状态，发送解除锁定请求 3. 释放callnode
    GCMSCallState_TransResult,      // 转接结果 1. 将callnode从原来的队列删除 2. 通知转接结果，3.释放callnode
};

typedef struct __GCMS_call_node__
{    
    struct list_head                     e;

    char                                 groupId[MAX_BUF_LENGTH_64];   /* g_gid / u_uid */
    char                                 sessionId[MAX_BUF_LENGTH_64];
    char                                 customerNumber[MAX_LEN_COLUMN_VALUE];  // customerNumber  
    int                                  queueTime;      // 排队时长 
    int                                  refuseNum;      // 流转次数    
    int                                  refuseTime;     // 流程超时时间
    int                                  refuseCurNum;   // 流转实际次数 
    char                                 refuseAccList[MAX_BUF_LENGTH_256];

    char                                 ccmsMqId[MAX_BUF_LENGTH_128];

    int                                  type; // 0 normal  1vip  2 abnormal

    //保存转接结果 QueueTimeout、
    char                                 resultData[MAX_BUF_LENGTH_64];

    int                                  state;
    char                                 stateTimer[MAX_BUF_LENGTH_32];  // 定时器
    
    char                                 number[MAX_BUF_LENGTH_64];      // 通话转接的坐席
} GCMSCallNode;

typedef struct __GCMS_call_list__
{    
    struct list_head        head;
    int                     callCount;
} GCMSCallList;

typedef struct __gcms_call_data__{
    GCMSCallList  startList;          //开始请求列表

    GCMSCallList  abnormalQueueList;  //异常排队    锁定失败等异常场景
    GCMSCallList  vipQueueList;       //vip客户进入排队
    GCMSCallList  normalQueueList;    //普通客户进入排队

    GCMSCallList  transSeatLockList;      //正在转接坐席列表   

    GCMSCallList  transSeatList;      //正在转接坐席列表   
}GCMSCallData;

typedef struct __GCMS_control_t {
    int           t_index;
    int           count;

    BOOL          useful;
    unsigned long seid;
    
    char          groupId[MAX_BUF_LENGTH_64];   /* g_gid / u_uid */    
    unsigned long gid;
    GCMSGroupData groupData;
    GCMSCallData  callData;
} GCMSControl;

int GCMSCommonSetSeatState(GCMSControl *pGCMSControl, GCMSSeatNode *pSeatNode, int state, const char *function);

#define GCMSSetSeatState(pGCMSControl, pSeatNode, state) GCMSCommonSetSeatState(pGCMSControl, pSeatNode, state, __FUNCTION__)


int GCMSCommonSetCallState(GCMSControl *pGCMSControl, GCMSCallNode *pCallNode, int state, const char *function);

#define GCMSSetCallState(pGCMSControl, pCallNode, state) GCMSCommonSetCallState(pGCMSControl, pCallNode, state, __FUNCTION__)

#endif
