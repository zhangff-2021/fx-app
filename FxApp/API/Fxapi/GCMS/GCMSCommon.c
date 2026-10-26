#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include "thread_pool.h"
#include "LogApi.h"
#include "GCMSCore.h"
#include "GCMSCommon.h"
#include "GCMSTimerProcess.h"
#include "GCMSSeatList.h"
#include "DbAccessBaseAccountEncapsulation.h"

int GCMSCommonGroupDataInit(GCMSControl *pGCMSControl)
{
    GCMSGroupData  *pGroupData = &pGCMSControl->groupData;

    GCMSSeatListInit(&pGroupData->initList);
    GCMSSeatListInit(&pGroupData->freeList);    
    GCMSSeatListInit(&pGroupData->doLockingList);
    GCMSSeatListInit(&pGroupData->notFreeList);

    GCMSSeatNode *pSeatNode = NULL;
    DB_FX_ACCOUNT *pDbAccount = NULL;
    int count = 0, i = 0;

    DbAccessGroupAccountGetByGid(pGCMSControl->seid, pGCMSControl->gid, &pDbAccount, &count);

    FxLog(LOG_LEVEL_DEBUG, pGCMSControl->groupId, "seid=%lu gid=%lu count=%d.", pGCMSControl->seid, pGCMSControl->gid, count);

    for(;i < count; i++)
    {
        pSeatNode = GCMSSeatNodeInit(pGCMSControl->groupId, &pDbAccount[i]);
        
        GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_INIT);
    }

    return 0;
}

int GCMSCommonCallDataInit(GCMSControl *pGCMSControl)
{
    GCMSCallData *pCallData = &pGCMSControl->callData; 

    GCMSCallListInit(&pCallData->startList);
    
    GCMSCallListInit(&pCallData->abnormalQueueList);
    GCMSCallListInit(&pCallData->vipQueueList);
    GCMSCallListInit(&pCallData->normalQueueList);
    
    GCMSCallListInit(&pCallData->transSeatLockList);
    
    GCMSCallListInit(&pCallData->transSeatList);

    return 0;
}

int GCMSSetSeatSubNoFreeState(GCMSSeatNode *pSeatNode, int subNoFreeState)
{
    FxLog(LOG_LEVEL_DEBUG, pSeatNode->groupId, 
          "SetSubNoFreeState:%s {%d -> %d}, success.", pSeatNode->accNumber, pSeatNode->subNoFreeState, subNoFreeState);
    pSeatNode->subNoFreeState = subNoFreeState;
    return 0;
}

int GCMSGetSeatState(GCMSSeatNode *pSeatNode)
{
    return pSeatNode->state;
}

int GCMSCommonSetSeatState(GCMSControl *pGCMSControl, GCMSSeatNode *pSeatNode, int state, const char *function)
{
    if(pSeatNode->state == state)
    {
        return 0;
    }

    GCMSGroupData  *pGroupData = &pGCMSControl->groupData;
    int oldState = pSeatNode->state;
    FxLog(LOG_LEVEL_DEBUG, pGCMSControl->groupId, 
          "[%s]SetSeatState:%s {%d -> %d}, success.", function, pSeatNode->accNumber, oldState, state);

    GCMSSeatNodeDel(pGroupData, pSeatNode);
    pSeatNode->state = state;
    GCMSSeatNodeAdd(pGroupData, pSeatNode);

    // 停止定时器
    GCMSTimerDelete(pSeatNode->stateTimer);

    switch(state)
    {
        case GCMSSeatState_INIT:
        {
            pSeatNode->acmsMqId[0] = '\0';
            fxRedisCacheChannelDataGet(REDIS_DB_ACMS_MQ, pSeatNode->accNumber, pSeatNode->acmsMqId);
            if( '\0' == pSeatNode->acmsMqId[0])
            {
                //9999 检查坐席是否是移动坐席

                GCMSSetSeatSubNoFreeState(pSeatNode, GCMSSubNoFreeState_OFFLINE);
                GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_NOFREE);
            }
            else
            {  
                // 发送坐席加载消息
                GCMSSendMsg(pGCMSControl, pSeatNode, FX_MSG_TYPE_GCMS_TO_ACMS_group_load, NULL);
           
                // 启动5s超时定时器  （超时后切状态未非空闲）
                GCMSTimerStart(pGCMSControl, pSeatNode, GCMS_TIMER_TYPE_SEAT_STATE_INIT);
            }
            break;
        }
        case GCMSSeatState_FREE:
        {
            //产生work事件
            GCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pGCMSControl->groupId, GCMS_EVENT_INT_WORK, NULL);
            break;         
        }
        case GCMSSeatState_DOLOCKING:
        {
            // 启动锁定状态超时定时器
            GCMSTimerStart(pGCMSControl, pSeatNode, GCMS_TIMER_TYPE_SEAT_STATE_LOCK);
            break;
        }
        case GCMSSeatState_NOFREE:
        {
            break;
        }
    }

    return 0;
}



int GCMSCommonSetCallState(GCMSControl *pGCMSControl, GCMSCallNode *pCallNode, int state, const char *function)
{
    if(pCallNode->state == state)
    {
        return 0;
    }
    
    GCMSGroupData  *pGroupData = &pGCMSControl->groupData;
    GCMSCallData  *pCallData = &pGCMSControl->callData;    
    int oldState = pCallNode->state;
    FxLog(LOG_LEVEL_DEBUG, pGCMSControl->groupId, 
          "[%s]SetCallState:%s %s {%d -> %d}, success.", function, pCallNode->sessionId, pCallNode->customerNumber, oldState, state);

    GCMSCallNodeDel(pCallData, pCallNode);
    pCallNode->state = state;
    GCMSCallNodeAdd(pCallData, pCallNode);

    // 停止定时器
    GCMSTimerDelete(pCallNode->stateTimer);
    
    switch(state)
    {
        case GCMSCallState_TransStart:
        {
            //产生start trans事件
            GCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pGCMSControl->groupId, GCMS_EVENT_INT_START, NULL);
            break;
        }
        case GCMSCallState_TransQueue:
        {
            // 发送排队消息
            GCMSSendMsg(pGCMSControl, pCallNode, FX_MSG_TYPE_GCMS_TO_CCMS_queue_notify, NULL);

            // 启动排队超时定时器  
            GCMSTimerStart(pGCMSControl, pCallNode, GCMS_TIMER_TYPE_QUEUE_TIMEOUT);
            break;
        }
        case GCMSCallState_TransSeatLock:
        {
            if( pGroupData->freeList.seatCount > 0)
            {
                //9999 获取空闲坐席 (最大空闲优先、顺序、随机)
                GCMSSeatNode *pSeatNode = GCMSSeatNodeFreeSeatGet(pGCMSControl);

                // 绑定关系
                Fx_strncpy(pCallNode->number, pSeatNode->dbAccount.number, sizeof(pCallNode->number));
                Fx_strncpy(pSeatNode->sessionId, pCallNode->sessionId, sizeof(pSeatNode->sessionId));

                // 将seatnode状态为dolocking 
                GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_DOLOCKING);

                // 发送锁定消息
                GCMSSendMsg(pGCMSControl, pSeatNode, FX_MSG_TYPE_GCMS_TO_ACMS_lock_query, NULL);
                
                // 启动锁定超时定时器5s
                GCMSTimerStart(pGCMSControl, pCallNode, GCMS_TIMER_TYPE_LOCK_TIMEOUT);
            }
            else
            {
                Fx_strncpy(pCallNode->resultData, "NoFreeSeat", sizeof(pCallNode->resultData));
                GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransResult);
            }
            break;
        }
        case GCMSCallState_TransSeat:
        {
            // 发送转接坐席请求
            GCMSSendMsg(pGCMSControl, pCallNode, FX_MSG_TYPE_GCMS_TO_CCMS_trans_seat, NULL);
        
            // 启动转接超时定时器
            GCMSTimerStart(pGCMSControl, pCallNode, GCMS_TIMER_TYPE_TRANS_TIMEOUT);
            break;
        }
        case GCMSCallState_TransOver:
        {
            if(GCMSCallState_TransSeatLock == oldState)
            {
                GCMSSeatNode *pSeatNode = GCMSSeatNodeGet(pGCMSControl, pCallNode->number);

                if( GCMSSeatState_DOLOCKING == GCMSGetSeatState(pSeatNode) ||
                    (GCMSSeatState_NOFREE == GCMSGetSeatState(pSeatNode) && GCMSSubNoFreeState_LOCK_SUCCESS == pSeatNode->subNoFreeState) )
                {
                    pSeatNode->sessionId[0] = '\0';
                    
                    // 发送解除锁定消息
                    GCMSSendMsg(pGCMSControl, pSeatNode, FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query, NULL);
                }
            }

            //释放callnode
            GCMSCallNodeRelease(pGCMSControl, pCallNode);
            break;
        }
        case GCMSCallState_TransResult:
        {
            // 通知转接结果
            GCMSSendMsg(pGCMSControl, pCallNode, FX_MSG_TYPE_GCMS_TO_CCMS_trans_result, NULL);

            //释放callnode
            GCMSCallNodeRelease(pGCMSControl, pCallNode);
            break;
        }
    }

    return 0;    
}
