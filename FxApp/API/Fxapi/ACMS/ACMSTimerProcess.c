
#include "ACMSCore.h"
#include "ACMSTimerProcess.h"
#include "BaseTimer.h"

static int ACMSTimerClear(char *timer_id)
{ 
    if (NULL == timer_id)
    {
        return -1;
    }

    memset(timer_id, 0x0, MAX_BUF_LENGTH_32); 
    return 0;
}

int ACMSTimerDelete(char *timer_id)
{
    if (NULL == timer_id)
    {
        return -1;
    }

    if (timer_id[0] != '\0')
    {
        DeleteBaseTimer(timer_id);
        ACMSTimerClear(timer_id);
    }

    return 0;
}

static int ACMSTimerAdd(unsigned long para1, unsigned long para2,
        int (*timeout_callback)(unsigned long, unsigned long),
        int timeout_secs, char *out_timer_id, int out_timer_id_len)
{
    int ret = 0;
    char timer_id[32] = {0};

    if (strlen(out_timer_id) > 0)
    {
        ACMSTimerDelete(out_timer_id);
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


int ACMSTimerTimeoutFunc(unsigned long ACMSControlAddr, unsigned long int_adr)
{
    ACMSControl      *pACMSControl   = (ACMSControl *)ACMSControlAddr;
    int               timerType      = (int)int_adr;  
    int               event          = 0;
    char             *timer_id       = NULL;
    
    if(NULL == pACMSControl)  
    {
        return -1;
    }

    switch(timerType)
    {
        case ACMS_TIMER_TYPE_REGS_EXPIRES:
        {
            event = ACMS_EVENT_ACCOUNT_REGS_EXPIRES_TIMEOUT;
            timer_id = pACMSControl->regsData->regsExpiresTimer;
            break;
        }
        case ACMS_TIMER_TYPE_ACCOUNT_STATE:
        {
            event = ACMS_EVENT_ACCOUNT_STATE_TIMEOUT;
            timer_id = pACMSControl->stateTimer;
            break;
        }
        default:
            break;
    }

    ACMSTimerClear(timer_id);

    return ACMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, pACMSControl->accNumber, event, NULL);
}


int ACMSTimerStart(ACMSControl *pACMSControl, int timerType)
{
    int   timesec = 20;
    char *timer_id = NULL;
    
    switch(timerType)
    {
        case ACMS_TIMER_TYPE_REGS_EXPIRES:
        {
            timer_id = pACMSControl->regsData->regsExpiresTimer;
            timesec = pACMSControl->regsData->expires;
            break;
        }
        case ACMS_TIMER_TYPE_ACCOUNT_STATE:
        {
            timer_id = pACMSControl->stateTimer;
            switch(pACMSControl->state)
            {
                case ACC_STATE_Offline:
                {
                    timesec = 5;  // 5s
                    break;
                }                
                case ACC_STATE_Onbusy:
                case ACC_STATE_Free:
                case ACC_STATE_InCall:
                {
                    timesec = 300;  // 5min
                    break;
                }
                case ACC_STATE_SelfCallin:
                {
                    // config
                    timesec = 20;  // 20s
                    break;                    
                }
                case ACC_STATE_CalledRing:
                {
                    // config
                    timesec = 40;  // 20s
                    break;
                }
                case ACC_STATE_InEval:
                {
                    // config
                    timesec = 20;  // 20s
                    break;
                }
                default:
                    break;
            }
            break;
        }
    }
    
    ACMSTimerAdd((unsigned long)pACMSControl, (unsigned long)timerType, 
                 ACMSTimerTimeoutFunc, timesec, 
                 timer_id, MAX_BUF_LENGTH_32);
    return 0;
}

