
#include "PCMSCore.h"
#include "PCMSTimerProcess.h"
#include "BaseTimer.h"

static int PCMSTimerClear(char *timer_id)
{ 
    if (NULL == timer_id)
    {
        return -1;
    }

    memset(timer_id, 0x0, MAX_BUF_LENGTH_32); 
    return 0;
}

int PCMSTimerDelete(char *timer_id)
{
    if (NULL == timer_id)
    {
        return -1;
    }

    if (timer_id[0] != '\0')
    {
        DeleteBaseTimer(timer_id);
        PCMSTimerClear(timer_id);
    }

    return 0;
}

static int PCMSTimerAdd(unsigned long para1, unsigned long para2,
        int (*timeout_callback)(unsigned long, unsigned long),
        int timeout_secs, char *out_timer_id, int out_timer_id_len)
{
    int ret = 0;
    char timer_id[32] = {0};

    if (strlen(out_timer_id) > 0)
    {
        PCMSTimerDelete(out_timer_id);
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


int PCMSTimerTimeoutFunc(unsigned long PCMSControlAddr, unsigned long int_adr)
{
    PCMSControl      *pPCMSControl   = (PCMSControl *)PCMSControlAddr;
    int               timerType      = (int)int_adr;  
    int               event          = 0;
    char             *timer_id       = NULL;
    
    if(NULL == pPCMSControl)  
    {
        return -1;
    }

    switch(timerType)
    {
        case PCMS_TIMER_TYPE_REGS_EXPIRES:
        {
            event = PCMS_EVENT_REGS_EXPIRES_TIMEOUT;
            timer_id = pPCMSControl->regsData->regsExpiresTimer;
            break;
        }
        default:
            break;
    }

    PCMSTimerClear(timer_id);

    return PCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, pPCMSControl->accNumber, event, NULL);
}


int PCMSTimerStart(PCMSControl *pPCMSControl, int timerType)
{
    int   timesec = 20;
    char *timer_id = NULL;
    
    switch(timerType)
    {
        case PCMS_TIMER_TYPE_REGS_EXPIRES:
        {
            timer_id = pPCMSControl->regsData->regsExpiresTimer;
            timesec = pPCMSControl->regsData->expires;
            break;
        }
    }
    
    PCMSTimerAdd((unsigned long)pPCMSControl, (unsigned long)timerType, 
                 PCMSTimerTimeoutFunc, timesec, 
                 timer_id, MAX_BUF_LENGTH_32);
    return 0;
}

