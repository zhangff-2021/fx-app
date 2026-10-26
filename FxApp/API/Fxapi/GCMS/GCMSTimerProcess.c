
#include "GCMSCore.h"
#include "GCMSTimerProcess.h"
#include "BaseTimer.h"

static int GCMSTimerClear(char *timer_id)
{ 
    if (NULL == timer_id)
    {
        return -1;
    }

    memset(timer_id, 0x0, MAX_BUF_LENGTH_32); 
    return 0;
}

int GCMSTimerDelete(char *timer_id)
{
    if (NULL == timer_id)
    {
        return -1;
    }

    if (timer_id[0] != '\0')
    {
        DeleteBaseTimer(timer_id);
        GCMSTimerClear(timer_id);
    }

    return 0;
}

static int GCMSTimerAdd(unsigned long para1, unsigned long para2,
        int (*timeout_callback)(unsigned long, unsigned long),
        int timeout_secs, char *out_timer_id, int out_timer_id_len)
{
    int ret = 0;
    char timer_id[32] = {0};

    if (strlen(out_timer_id) > 0)
    {
        GCMSTimerDelete(out_timer_id);
    }

    ret = AddNewBaseTimer(para1, para2,
            timeout_callback, timer_id, timeout_secs);
    if (BASE_TIMER_NO_ERROR != ret)
    {
        ret = -1;
    }
    else
    {
        Fx_strncpy(out_timer_id, timer_id, out_timer_id_len);
    }

    return ret;
}


int GCMSTimerTimeoutFunc(unsigned long NodeAddr, unsigned long int_adr)
{
    int               timerType      = (int)int_adr;  
    int               event          = 0;
    char             *timer_id       = NULL;
    char             *groupId      = NULL;


    switch(timerType)
    {
        case GCMS_TIMER_TYPE_TRY_START_WORK_AGAIN:
        {
            GCMSCallNode      *pCallNode   = (GCMSCallNode *)NodeAddr;
            event = GCMS_EVENT_TIMER_TYPE_TRY_START_WORK_AGAIN;
            timer_id = pCallNode->stateTimer;
            groupId = pCallNode->groupId;
            break;
        }
        case GCMS_TIMER_TYPE_QUEUE_TIMEOUT:
        {        
            GCMSCallNode      *pCallNode   = (GCMSCallNode *)NodeAddr;
            event = GCMS_EVENT_TIMER_TYPE_QUEUE_TIMEOUT;
            timer_id = pCallNode->stateTimer;
            groupId = pCallNode->groupId;
            break;
        }
        case GCMS_TIMER_TYPE_LOCK_TIMEOUT:
        {        
            GCMSCallNode      *pCallNode   = (GCMSCallNode *)NodeAddr;
            event = GCMS_EVENT_TIMER_TYPE_LOCK_TIMEOUT;
            timer_id = pCallNode->stateTimer;
            groupId = pCallNode->groupId;
            break;
        }
        case GCMS_TIMER_TYPE_TRANS_TIMEOUT:
        {        
            GCMSCallNode      *pCallNode   = (GCMSCallNode *)NodeAddr;
            event = GCMS_EVENT_TIMER_TYPE_TRANS_TIMEOUT;
            timer_id = pCallNode->stateTimer;
            groupId = pCallNode->groupId;
            break;
        }
        case GCMS_TIMER_TYPE_SEAT_STATE_INIT:
        {
            GCMSSeatNode      *pSeatNode   = (GCMSSeatNode *)NodeAddr;
            event = GCMS_EVENT_TIMER_TYPE_SEAT_STATE_INIT;
            timer_id = pSeatNode->stateTimer;
            groupId = pSeatNode->groupId;
            break;
        }
        case GCMS_TIMER_TYPE_SEAT_STATE_LOCK:
        {
            GCMSSeatNode      *pSeatNode   = (GCMSSeatNode *)NodeAddr;
            event = GCMS_EVENT_TIMER_TYPE_SEAT_STATE_LOCK;
            timer_id = pSeatNode->stateTimer;
            groupId = pSeatNode->groupId;
        }
        default:
            return -1;
    }

    GCMSTimerClear(timer_id);

    return GCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, groupId, event, NodeAddr);
}


int GCMSTimerStart(GCMSControl *pGCMSControl, void *pNode, int timerType)
{
    int   timesec = 20;
    char *timer_id = NULL;
    
    switch(timerType)
    {
        case GCMS_TIMER_TYPE_TRY_START_WORK_AGAIN:
        {        
            GCMSCallNode      *pCallNode   = (GCMSCallNode *)pNode;
            timer_id = pCallNode->stateTimer;
            timesec = 1;    
            break;
        }
        case GCMS_TIMER_TYPE_QUEUE_TIMEOUT:
        {
            GCMSCallNode      *pCallNode   = (GCMSCallNode *)pNode;
            timer_id = pCallNode->stateTimer;
            timesec = 3600;
            break;
        }
        case GCMS_TIMER_TYPE_LOCK_TIMEOUT:
        {
            GCMSCallNode      *pCallNode   = (GCMSCallNode *)pNode;
            timer_id = pCallNode->stateTimer;
            timesec = 5;    
            break;
        }
        case GCMS_TIMER_TYPE_TRANS_TIMEOUT:
        {
            GCMSCallNode      *pCallNode   = (GCMSCallNode *)pNode;
            timer_id = pCallNode->stateTimer;
            timesec = 120;    
            break;
        }
        case GCMS_TIMER_TYPE_SEAT_STATE_INIT:
        {
            GCMSSeatNode      *pSeatNode   = (GCMSSeatNode *)pNode;
            timer_id = pSeatNode->stateTimer;       
            timesec = 5;    
            break;
        }
        case GCMS_TIMER_TYPE_SEAT_STATE_LOCK:
        {
            GCMSSeatNode      *pSeatNode   = (GCMSSeatNode *)pNode;
            timer_id = pSeatNode->stateTimer;
            timesec = 5;    
            break;
        }
        default:
            return -1;
    }
    
    GCMSTimerAdd((unsigned long)pNode, (unsigned long)timerType, 
                 GCMSTimerTimeoutFunc, timesec, 
                 timer_id, MAX_BUF_LENGTH_32);
    return 0;
}

