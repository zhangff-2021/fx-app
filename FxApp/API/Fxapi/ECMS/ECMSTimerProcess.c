
#include "ECMSCore.h"
#include "ECMSTimerProcess.h"
#include "BaseTimer.h"

static int ECMSTimerClear(char *timer_id)
{ 
    if (NULL == timer_id)
    {
        return -1;
    }

    memset(timer_id, 0x0, MAX_BUF_LENGTH_32); 
    return 0;
}

int ECMSTimerDelete(char *timer_id)
{
    if (NULL == timer_id)
    {
        return -1;
    }

    if (timer_id[0] != '\0')
    {
        DeleteBaseTimer(timer_id);
        ECMSTimerClear(timer_id);
    }

    return 0;
}

static int ECMSTimerAdd(unsigned long para1, unsigned long para2,
        int (*timeout_callback)(unsigned long, unsigned long),
        int timeout_secs, char *out_timer_id, int out_timer_id_len)
{
    int ret = 0;
    char timer_id[32] = {0};

    if (strlen(out_timer_id) > 0)
    {
        ECMSTimerDelete(out_timer_id);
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


int ECMSTimerTimeoutFunc(unsigned long NodeAddr, unsigned long int_adr)
{
    int               timerType      = (int)int_adr;  
    int               event          = 0;
    char             *timer_id       = NULL;
    char             *ecId           = NULL;


    switch(timerType)
    {
        case ECMS_TIMER_TYPE_CHECK_SUPER_ENTERPRISE_STATE:
        {
            //ECMSGatewayNode      *pGatewayNode   = (ECMSGatewayNode *)NodeAddr;
            //event = ECMS_EVENT_ADD_GATEWAY_WAIT_RESPONSE_TIMEOUT;
            //timer_id = pGatewayNode->stateTimer;
            //gatewayId = pGatewayNode->gatewayId;
            break;
        }
        case ECMS_TIMER_TYPE_ADD_GATEWAY_WAIT_RESPONSE:
        {
            gatewayNode      *pGatewayNode   = (gatewayNode *)NodeAddr;
            ECMSControl      *pECMSControl = (ECMSControl *)pGatewayNode->pECMSControl;
            event    = ECMS_EVENT_ADD_GATEWAY_WAIT_RESPONSE_TIMEOUT;
            timer_id = pGatewayNode->stateTimer;
            ecId     = pECMSControl->ecId;
            break;
        }
        case ECMS_TIMER_TYPE_GATEWAY_KA:
        {
            gatewayNode      *pGatewayNode   = (gatewayNode *)NodeAddr;
            ECMSControl      *pECMSControl = (ECMSControl *)pGatewayNode->pECMSControl;
            event    = ECMS_EVENT_GATEWAY_KA_TIMEOUT;
            timer_id = pGatewayNode->stateTimer;
            ecId     = pECMSControl->ecId;
            break;
        }
        case ECMS_TIMER_TYPE_TRY_ADD_GATEWAY:
        {    
            gatewayNode      *pGatewayNode   = (gatewayNode *)NodeAddr;
            ECMSControl      *pECMSControl = (ECMSControl *)pGatewayNode->pECMSControl;
            event    = ECMS_EVENT_TRY_ADD_GATEWAY_TIMEOUT;
            timer_id = pGatewayNode->stateTimer;
            ecId     = pECMSControl->ecId;
            break;
        }
        default:
            return -1;
    }

    ECMSTimerClear(timer_id);

    return ECMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, ecId, event, NodeAddr);
}


int ECMSTimerStart(ECMSControl *pECMSControl, void *pNode, int timerType)
{
    int   timesec = 20;
    char *timer_id = NULL;
    
    switch(timerType)
    {
        case ECMS_TIMER_TYPE_CHECK_SUPER_ENTERPRISE_STATE:
        {
            timesec = 3600;
            break;
        }
        case ECMS_TIMER_TYPE_ADD_GATEWAY_WAIT_RESPONSE:
        {   
            gatewayNode *pGatewayNode = (gatewayNode *)pNode;
            timer_id = pGatewayNode->stateTimer; 
            timesec = 60;    
            break;
        }
        case ECMS_TIMER_TYPE_GATEWAY_KA:
        {   
            gatewayNode *pGatewayNode = (gatewayNode *)pNode;
            timer_id = pGatewayNode->kaTimer; 
            timesec = 900;
            break;
        }
        case ECMS_TIMER_TYPE_TRY_ADD_GATEWAY:
        {      
            gatewayNode *pGatewayNode = (gatewayNode *)pNode;
            timer_id = pGatewayNode->stateTimer; 
            timesec = 60;    
            break;
        }
        default:
            return -1;
    }
    
    ECMSTimerAdd((unsigned long)pNode, (unsigned long)timerType, 
                 ECMSTimerTimeoutFunc, timesec, 
                 timer_id, MAX_BUF_LENGTH_32);
    return 0;
}

