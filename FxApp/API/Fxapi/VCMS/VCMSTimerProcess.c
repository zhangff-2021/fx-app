
#include "VCMSCore.h"
#include "VCMSTimerProcess.h"
#include "BaseTimer.h"

static int VCMSTimerClear(char *timer_id)
{ 
    if (NULL == timer_id)
    {
        return -1;
    }

    memset(timer_id, 0x0, MAX_BUF_LENGTH_32); 
    return 0;
}

int VCMSTimerDelete(char *timer_id)
{
    if (NULL == timer_id)
    {
        return -1;
    }

    if (timer_id[0] != '\0')
    {
        DeleteBaseTimer(timer_id);
        VCMSTimerClear(timer_id);
    }

    return 0;
}

static int VCMSTimerAdd(unsigned long para1, unsigned long para2,
        int (*timeout_callback)(unsigned long, unsigned long),
        int timeout_secs, char *out_timer_id, int out_timer_id_len)
{
    int ret = 0;
    char timer_id[32] = {0};

    if (strlen(out_timer_id) > 0)
    {
        VCMSTimerDelete(out_timer_id);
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


int VCMSTimerTimeoutFunc(unsigned long VCMSControlAddr, unsigned long int_adr)
{
    VCMSControl      *pVCMSControl   = (VCMSControl *)VCMSControlAddr;
    int               timerType      = (int)int_adr;  
    int               event          = 0;
    char             *timer_id       = NULL;
    
    if(NULL == pVCMSControl)  
    {
        return -1;
    }

    switch(timerType)
    {
        default:
            break;
    }

    VCMSTimerClear(timer_id);

    return VCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, pVCMSControl->ivrFlowId, event, NULL);
}


int VCMSTimerStart(VCMSControl *pVCMSControl, int timerType)
{
    int   timesec = 20;
    char *timer_id = NULL;
    
    switch(timerType)
    {
        default:
            break;
    }
    
    VCMSTimerAdd((unsigned long)pVCMSControl, (unsigned long)timerType, 
                 VCMSTimerTimeoutFunc, timesec, 
                 timer_id, MAX_BUF_LENGTH_32);
    return 0;
}

