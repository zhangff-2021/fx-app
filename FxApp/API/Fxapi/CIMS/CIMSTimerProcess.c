
#include "CIMSCore.h"
#include "CIMSTimerProcess.h"
#include "BaseTimer.h"

static int CIMSTimerClear(char *timer_id)
{ 
    if (NULL == timer_id)
    {
        return -1;
    }

    memset(timer_id, 0x0, MAX_BUF_LENGTH_32); 
    return 0;
}

int CIMSTimerDelete(char *timer_id)
{
    if (NULL == timer_id)
    {
        return -1;
    }

    if (timer_id[0] != '\0')
    {
        DeleteBaseTimer(timer_id);
        CIMSTimerClear(timer_id);
    }

    return 0;
}

static int CIMSTimerAdd(unsigned long para1, unsigned long para2,
        int (*timeout_callback)(unsigned long, unsigned long),
        int timeout_secs, char *out_timer_id, int out_timer_id_len)
{
    int ret = 0;
    char timer_id[32] = {0};

    if (strlen(out_timer_id) > 0)
    {
        CIMSTimerDelete(out_timer_id);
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


int CIMSTimerTimeoutFunc(unsigned long NodeAddr, unsigned long int_adr)
{
    int               timerType      = (int)int_adr;  
    int               event          = 0;
    char             *timer_id       = NULL;
    char             *gatewayId      = NULL;


    switch(timerType)
    {
        case CIMS_TIMER_TYPE_CHECK_SUPER_ENTERPRISE_STATE:
        {
            //CIMSGatewayNode      *pGatewayNode   = (CIMSGatewayNode *)NodeAddr;
            //event = CIMS_EVENT_ADD_GATEWAY_WAIT_RESPONSE_TIMEOUT;
            //timer_id = pGatewayNode->stateTimer;
            //gatewayId = pGatewayNode->gatewayId;
            break;
        }
        default:
            return -1;
    }

    CIMSTimerClear(timer_id);

    return CIMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, gatewayId, event, NodeAddr);
}


int CIMSTimerStart(CIMSControl *pCIMSControl, void *pNode, int timerType)
{
    int   timesec = 20;
    char *timer_id = NULL;
    
    switch(timerType)
    {
        case CIMS_TIMER_TYPE_CHECK_SUPER_ENTERPRISE_STATE:
        {
            timesec = 3600;
            break;
        }
        default:
            return -1;
    }
    
    CIMSTimerAdd((unsigned long)pNode, (unsigned long)timerType, 
                 CIMSTimerTimeoutFunc, timesec, 
                 timer_id, MAX_BUF_LENGTH_32);
    return 0;
}

