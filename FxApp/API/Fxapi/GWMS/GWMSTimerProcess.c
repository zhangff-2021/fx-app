
#include "GWMSCore.h"
#include "GWMSTimerProcess.h"
#include "BaseTimer.h"

static int GWMSTimerClear(char *timer_id)
{ 
    if (NULL == timer_id)
    {
        return -1;
    }

    memset(timer_id, 0x0, MAX_BUF_LENGTH_32); 
    return 0;
}

int GWMSTimerDelete(char *timer_id)
{
    if (NULL == timer_id)
    {
        return -1;
    }

    if (timer_id[0] != '\0')
    {
        DeleteBaseTimer(timer_id);
        GWMSTimerClear(timer_id);
    }

    return 0;
}

static int GWMSTimerAdd(unsigned long para1, unsigned long para2,
        int (*timeout_callback)(unsigned long, unsigned long),
        int timeout_secs, char *out_timer_id, int out_timer_id_len)
{
    int ret = 0;
    char timer_id[32] = {0};

    if (strlen(out_timer_id) > 0)
    {
        GWMSTimerDelete(out_timer_id);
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


int GWMSTimerTimeoutFunc(unsigned long NodeAddr, unsigned long int_adr)
{
    int               timerType      = (int)int_adr;  
    int               event          = 0;
    char             *timer_id       = NULL;
    char             *gatewayId      = NULL;


    switch(timerType)
    {
        case GWMS_TIMER_TYPE_ADD_GATEWAY_WAIT_RESPONSE:
        {
            GWMSGatewayNode      *pGatewayNode   = (GWMSGatewayNode *)NodeAddr;
            event = GWMS_EVENT_ADD_GATEWAY_WAIT_RESPONSE_TIMEOUT;
            timer_id = pGatewayNode->stateTimer;
            gatewayId = pGatewayNode->gatewayId;
            break;
        }
        case GWMS_TIMER_TYPE_GATEWAY_KA:
        {        
            GWMSGatewayNode      *pGatewayNode   = (GWMSGatewayNode *)NodeAddr;
            event = GWMS_EVENT_GATEWAY_KA_TIMEOUT;
            timer_id = pGatewayNode->stateTimer;
            gatewayId = pGatewayNode->gatewayId;
            break;
        }
        case GWMS_TIMER_TYPE_TRY_ADD_GATEWAY:
        {        
            GWMSGatewayNode      *pGatewayNode   = (GWMSGatewayNode *)NodeAddr;
            event = GWMS_EVENT_TRY_ADD_GATEWAY_TIMEOUT;
            timer_id = pGatewayNode->stateTimer;
            gatewayId = pGatewayNode->gatewayId;
            break;
        }
        default:
            return -1;
    }

    GWMSTimerClear(timer_id);

    return GWMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, gatewayId, event, NodeAddr);
}


int GWMSTimerStart(GWMSControl *pGWMSControl, void *pNode, int timerType)
{
    int   timesec = 20;
    char *timer_id = NULL;
    
    switch(timerType)
    {
        case GWMS_TIMER_TYPE_ADD_GATEWAY_WAIT_RESPONSE:
        {        
            timesec = 30;    
            break;
        }
        case GWMS_TIMER_TYPE_GATEWAY_KA:
        {
            timesec = 3600;
            break;
        }
        case GWMS_TIMER_TYPE_TRY_ADD_GATEWAY:
        {
            timesec = 300;    
            break;
        }
        default:
            return -1;
    }
    
    GWMSTimerAdd((unsigned long)pNode, (unsigned long)timerType, 
                 GWMSTimerTimeoutFunc, timesec, 
                 timer_id, MAX_BUF_LENGTH_32);
    return 0;
}

