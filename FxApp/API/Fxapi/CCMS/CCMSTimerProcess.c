
#include "CCMSCore.h"
#include "CCMSTimerProcess.h"
#include "BaseTimer.h"

static int CCMSTimerClear(char *timer_id)
{ 
    if (NULL == timer_id)
    {
        return -1;
    }

    memset(timer_id, 0x0, MAX_BUF_LENGTH_32); 
    return 0;
}

int CCMSTimerDelete(char *timer_id)
{
    if (NULL == timer_id)
    {
        return -1;
    }

    if (timer_id[0] != '\0')
    {
        DeleteBaseTimer(timer_id);
        CCMSTimerClear(timer_id);
    }

    return 0;
}

static int CCMSTimerAdd(unsigned long para1, unsigned long para2,
        int (*timeout_callback)(unsigned long, unsigned long),
        int timeout_secs, char *out_timer_id, int out_timer_id_len)
{
    int ret = 0;
    char timer_id[32] = {0};

    if (strlen(out_timer_id) > 0)
    {
        CCMSTimerDelete(out_timer_id);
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


int CCMSTimerTimeoutFunc(unsigned long CCMSUaAddr, unsigned long int_adr)
{
    CCMSChannelUa    *ua   = (CCMSChannelUa *)CCMSUaAddr;
    int               timerType      = (int)int_adr;  
    int               event          = 0;
    char             *timer_id       = NULL;
    
    if(NULL == ua)  
    {
        return -1;
    }

    switch(timerType)
    {
        case CCMS_TIMER_TYPE_UA_STATE:
        {
            event = CCMS_EVENT_UA_STATE_TIMEOUT;
            timer_id = ua->stateTimer;
            break;
        }
        case CCMS_TIMER_TYPE_UA_GW_CONCURRENCY:
        {
            event = CCMS_EVENT_UA_GW_CONCURRENCY_TIMEOUT;
            timer_id = ua->gwConcurrencyTimer;
            break;
        }
        default:
            break;
    }

    CCMSTimerClear(timer_id);

    return CCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, ua->sessionId, event, ua);
}


int CCMSTimerStart(CCMSControl *pCCMSControl,CCMSChannelUa *ua,int timerType)
{
    int   timesec = 20;
    char *timer_id = NULL;
    
    switch(timerType)
    {
        case CCMS_TIMER_TYPE_UA_STATE:
        {
            timer_id = ua->stateTimer;
            int state = CCMSCommonGetAccountState(ua);
            switch(state)
            {
                case CCMS_CHANNEL_UA_STATE_CALLIN_QUERY:
                {
                    timesec = 3;    // 3s 请求呼叫被叫时响应超时时间3秒
                    break;
                }
                case CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY_RSP:
                {
                    timesec = 10;   // 10s 等待主叫呼入
                    break;
                }
                case CCMS_CHANNEL_UA_STATE_CALLIN_ANSWER:
                {
                    timesec = 20;    // 8s
                    break;
                }                
                case CCMS_CHANNEL_UA_STATE_CALLIN_QRING:
                {
                    timesec = 60;   // 60s
                    break;
                }
                case CCMS_CHANNEL_UA_STATE_CALLING:
                case CCMS_CHANNEL_UA_STATE_INCOMING:
                {
                    timesec = 20;    // 20s
                    break;
                }
                case CCMS_CHANNEL_UA_STATE_RING:
                {
                    timesec = 60;  // 60s
                    break;                    
                }
                case CCMS_CHANNEL_UA_STATE_CALLED:
                {
                    // config
                    timesec = 20;  // 20s
                    break;
                }
                case CCMS_CHANNEL_UA_STATE_CONFIRM:
                case CCMS_CHANNEL_UA_STATE_DISCONNECT:
                case CCMS_CHANNEL_UA_STATE_CALLIN_REFUSE:
                default:
                    return CCMSTimerDelete(timer_id);
            }
            break;
        }
        case CCMS_TIMER_TYPE_UA_GW_CONCURRENCY:
        {        
            timer_id = ua->gwConcurrencyTimer;     
            timesec = 30;  // 30s
            break;
        }
    }
    
    CCMSTimerAdd((unsigned long)ua, (unsigned long)timerType, 
                 CCMSTimerTimeoutFunc, timesec, 
                 timer_id, MAX_BUF_LENGTH_32);
    return 0;
}

