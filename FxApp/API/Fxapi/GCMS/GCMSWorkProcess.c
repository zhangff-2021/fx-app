
#include "GCMSCore.h"
#include "GCMSHashTable.h"
#include "GCMSTimerProcess.h"
#include "GCMSCommon.h"
#include "GCMSCallList.h"
#include "GCMSSeatList.h"

#define GCMSRediscacheChannelTimeout       3600*12

static int GCMSDataInitProcess(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{
    GCMSCoreData    *gCoreData =GCMSCoreDataGet();
  
    pGCMSControl->seid = pTaskData->msg->seid;
    FX_strncpy(pGCMSControl->groupId,pTaskData->msg->msgKey,sizeof(pGCMSControl->groupId));

    pGCMSControl->gid = FxAtol(strstr(pTaskData->msg->msgKey,"_")+1);

    GCMSCommonCallDataInit(pGCMSControl);

    GCMSCommonGroupDataInit(pGCMSControl);

    // insert into redis  redis exprise > hash exprise  > regs exprise / Api exprise  ( 600-3600 )
    if( fxRedisCacheChannelDataAdd(REDIS_DB_GCMS_MQ, 
                                     pGCMSControl->groupId, 
                                     gCoreData->func_array[1].channel_name, 
                                     GCMSRediscacheChannelTimeout))
    {
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_GCMS_MQ, pGCMSControl->groupId, specIntId);
        if( 0 == strcmp(specIntId, gCoreData->func_array[1].channel_name))
        {
            fxRedisCacheChannelDataExpireTime(REDIS_DB_GCMS_MQ, pGCMSControl->groupId, GCMSRediscacheChannelTimeout);
            goto on_success;
        }
        FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %s %s.", 
               specIntId, gCoreData->func_array[3].channel_name);
        return -1;
    }

on_success:
    pGCMSControl->useful = TRUE;
    GCMS_hash_update_KA_TimerInterval(pTaskData->msg->msgKey);
    FxLog( LOG_LEVEL_DEBUG, pTaskData->msg->msgKey, "init process success.");
    
    //9999 启动刷新redis数据的定时器

    return 0;
}

int GCMSWorkInit(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{   
    FxLog(LOG_LEVEL_INFO, pTaskData->msg->msgKey, 
          "WorkInit: useful:%d msgType:%d taskType:%d event:%d.", 
          pGCMSControl->useful, 
          pTaskData->msg->msgType,
          pTaskData->taskType,
          pTaskData->event);

    int ret = -1;
    if( GCMS_EVENT_TRANS_GROUP == pTaskData->event )
    {        
        ret = GCMSDataInitProcess(pGCMSControl, pTaskData);
    }
    return ret;
}

static int GCMSWorkProcessTransGroup(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_t *pTsGroupData = &(pTaskData->msg->data.msg_body.data.tsGroupData);        
    GCMSCallNode *pCallNode = GCMSCallNodeGet(pGCMSControl, pTsGroupData->sessionId);

    if( NULL == pCallNode )
    {
        pCallNode = GCMSCallNodeInit(pGCMSControl->groupId, pTsGroupData->sessionId, pTsGroupData->customerNumber, 
                                     pTsGroupData->queueTime, pTsGroupData->refuseNum, pTsGroupData->refuseTime, 
                                     pTsGroupData->refuseCurNum, pTsGroupData->refuseAccList,pTaskData->msg->msgAddr);
    }
    else
    {
        pCallNode->refuseCurNum = pTsGroupData->refuseCurNum;
        Fx_strncpy(pCallNode->refuseAccList,pTsGroupData->refuseAccList,sizeof(pCallNode->refuseAccList));
    }
    
    GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransStart);
    return 0;
}

static int GCMSWorkProcessTransOver(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t *pTsOverData = &(pTaskData->msg->data.msg_body.data.tsOverData);        
    GCMSCallNode *pCallNode = GCMSCallNodeGet(pGCMSControl, pTsOverData->sessionId);

    GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransOver);

    return 0;
}

static int GCMSWorkProcessAccState(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_ACMS_TO_GCMS_acc_state_t *pAccStateData = &(pTaskData->msg->data.msg_body.data.accStateData);        
    GCMSSeatNode *pSeatNode = GCMSSeatNodeGet(pGCMSControl, pAccStateData->number);

    switch(pAccStateData->state)
    {
        case ACC_STATE_Offline:
        {
            GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_NOFREE);
            GCMSSetSeatSubNoFreeState(pSeatNode, GCMSSubNoFreeState_OFFLINE);
            break;
        }
        case ACC_STATE_Free:
        {        
            GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_FREE);
            break;
        }
        case ACC_STATE_Onbusy:
        case ACC_STATE_InEval:
        {        
            GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_NOFREE);            
            GCMSSetSeatSubNoFreeState(pSeatNode, GCMSSubNoFreeState_BUSY);
            break;
        }
        case ACC_STATE_CallLock:
        {
            if( 0 == strcmp(pSeatNode->sessionId,pAccStateData->sessionId))
            {
                GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_NOFREE); 
                GCMSSetSeatSubNoFreeState(pSeatNode, GCMSSubNoFreeState_LOCK_SUCCESS);
            }
            else
            {
                GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_NOFREE);            
                GCMSSetSeatSubNoFreeState(pSeatNode, GCMSSubNoFreeState_INCALL);
            }
            break;
        }
        default:
        {        
            GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_NOFREE);            
            GCMSSetSeatSubNoFreeState(pSeatNode, GCMSSubNoFreeState_INCALL);
            break;
        }        
    }

    return 0;
}

static int GCMSWorkProcessLockResult(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_ACMS_TO_GCMS_lock_result_t *pLockResultData = &(pTaskData->msg->data.msg_body.data.lockResultData);        
    GCMSSeatNode *pSeatNode = GCMSSeatNodeGet(pGCMSControl, pLockResultData->number);

    if( 0 == pLockResultData->resultCode)
    {
        GCMSCallNode *pCallNode = GCMSCallNodeGet(pGCMSControl, pSeatNode->sessionId);
        if(pCallNode == NULL)
        {
            return 0;
        }
        
        GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransSeat);
    }
    else
    {
        GCMSCallNode *pCallNode = GCMSCallNodeGet(pGCMSControl, pSeatNode->sessionId);
        if(pCallNode == NULL)
        {
            return 0;
        }
        GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransStart);    
    }
    return 0;
}

static int GCMSWorkProcessIntStart(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{
    GCMSGroupData  *pGroupData = &pGCMSControl->groupData;    
    GCMSCallNode   *pCallNode = GCMSCallNodeGetFristStartList(pGCMSControl);
 
    if( pGroupData->freeList.seatCount > 0)
    {
        GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransSeatLock);
    }
    else
    {
        if(pCallNode->queueTime > 0)
        {
            GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransQueue);
        }
        else
        {
            if( pGroupData->initList.seatCount > 0)
            {
                GCMSTimerStart(pGCMSControl, pCallNode, GCMS_TIMER_TYPE_TRY_START_WORK_AGAIN);
            }
            else
            {
                /* 无空闲坐席 */
                Fx_strncpy(pCallNode->resultData, "NoFreeSeat", sizeof(pCallNode->resultData));
                GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransResult);
            }
        }  
    }  

    return 0;
}

static int GCMSWorkProcessIntWork(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{
    GCMSGroupData  *pGroupData = &pGCMSControl->groupData;     
    GCMSCallNode   *pCallNode = GCMSCallNodeGetFristStartList(pGCMSControl);

    if( NULL == pCallNode)
    {
        pCallNode = GCMSCallNodeGetQueueList(pGCMSControl);
        if(NULL == pCallNode)
        {
            FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "IntWork: get not call node in queue.");
            return 0;
        }
    }
    
    if( pGroupData->freeList.seatCount > 0)
    {
        GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransSeatLock);
    }
  
    return 0;
}

static int GCMSWorkProcessTimerTypeTryStartWorkAgain(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{    
    GCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pGCMSControl->groupId, GCMS_EVENT_INT_START, NULL);
    return 0;
}

static int GCMSWorkProcessTimerTypeQueueTimeout(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{  
    GCMSCallNode   *pCallNode = (GCMSCallNode *)pTaskData->msg;

    /* 排队超时 */
    Fx_strncpy(pCallNode->resultData, "QueueTimeout", sizeof(pCallNode->resultData));
    GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransResult);

    return 0;
}

static int GCMSWorkProcessTimerTypeLockTimeout(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{    
    GCMSCallNode   *pCallNode = (GCMSCallNode *)pTaskData->msg;

    if(pCallNode->queueTime > 0)
    {
        pCallNode->type=2;
        GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransQueue);
    }
    else
    {
        /* 锁定失败 */
        Fx_strncpy(pCallNode->resultData, "LockTimeout", sizeof(pCallNode->resultData));
        GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransResult);
    }
    return 0;
}

static int GCMSWorkProcessTimerTypeTransTimeout(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{    
    GCMSCallNode   *pCallNode = (GCMSCallNode *)pTaskData->msg;

    GCMSSetCallState(pGCMSControl, pCallNode, GCMSCallState_TransOver);

    return 0;
}

static int GCMSWorkProcessTimerTypeSeatStateInit(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{    
    GCMSSeatNode   *pSeatNode = (GCMSSeatNode *)pTaskData->msg;

    GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_NOFREE);
    GCMSSetSeatSubNoFreeState(pSeatNode, GCMSSubNoFreeState_OFFLINE);
    return 0;
}

static int GCMSWorkProcessTimerTypeSeatStateLock(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{    
    GCMSSeatNode   *pSeatNode = (GCMSSeatNode *)pTaskData->msg;

    GCMSSetSeatState(pGCMSControl, pSeatNode, GCMSSeatState_FREE);

    return 0;
}

static int GCMSWorkProcessEventHashTimeout(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{
    GCMS_hash_delete(pGCMSControl->groupId);
    return 0;
}

int GCMSWorkProcess(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{
    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, 
          "WorkProcess: taskType:%d event:%d ...", 
          pTaskData->taskType,pTaskData->event);
    
    switch(pTaskData->event)
    {
        case GCMS_EVENT_TRANS_GROUP:
        {
            return GCMSWorkProcessTransGroup(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_TRANS_OVER:
        {
            return GCMSWorkProcessTransOver(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_ACC_STATE:
        {
            return GCMSWorkProcessAccState(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_LOCK_RESULT:
        {
            return GCMSWorkProcessLockResult(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_INT_START:
        {
            return GCMSWorkProcessIntStart(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_INT_WORK:
        {
            return GCMSWorkProcessIntWork(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_TIMER_TYPE_TRY_START_WORK_AGAIN:
        {
            return GCMSWorkProcessTimerTypeTryStartWorkAgain(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_TIMER_TYPE_QUEUE_TIMEOUT:
        {
            return GCMSWorkProcessTimerTypeQueueTimeout(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_TIMER_TYPE_LOCK_TIMEOUT:
        {
            return GCMSWorkProcessTimerTypeLockTimeout(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_TIMER_TYPE_TRANS_TIMEOUT:
        {
            return GCMSWorkProcessTimerTypeTransTimeout(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_TIMER_TYPE_SEAT_STATE_INIT:
        {
            return GCMSWorkProcessTimerTypeSeatStateInit(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_TIMER_TYPE_SEAT_STATE_LOCK:
        {
            return GCMSWorkProcessTimerTypeSeatStateLock(pGCMSControl, pTaskData);
        }
        case GCMS_EVENT_HASH_TIMEOUT:
        {
            return GCMSWorkProcessEventHashTimeout(pGCMSControl, pTaskData);
        }
    }
    return 0;
}
