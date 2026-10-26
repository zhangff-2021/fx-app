
#include "GWMSCore.h"
#include "GWMSHashTable.h"
#include "GWMSTimerProcess.h"
#include "GWMSCommon.h"
#include "GWMSCallList.h"
#include "GWMSGatewayList.h"

#define GWMSRediscacheChannelTimeout       3600*12

static int GWMSDataInitProcess(GWMSControl *pGWMSControl, fx_task_data_t *pTaskData)
{
    GWMSCoreData    *gCoreData =GWMSCoreDataGet();
  
    pGWMSControl->seid = pTaskData->msg->seid;
    FX_strncpy(pGWMSControl->gatewayId,pTaskData->msg->msgKey,sizeof(pGWMSControl->gatewayId));

    GWMSCommonCallDataInit(pGWMSControl);

    GWMSCommonGatewayDataInit(pGWMSControl);

    // insert into redis  redis exprise > hash exprise  > regs exprise / Api exprise  ( 600-3600 )
    if( fxRedisCacheChannelDataAdd(REDIS_DB_GWMS_MQ, 
                                     pGWMSControl->gatewayId, 
                                     gCoreData->func_array[1].channel_name, 
                                     GWMSRediscacheChannelTimeout))
    {
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_GWMS_MQ, pGWMSControl->gatewayId, specIntId);
        if( 0 == strcmp(specIntId, gCoreData->func_array[1].channel_name))
        {
            fxRedisCacheChannelDataExpireTime(REDIS_DB_GWMS_MQ, pGWMSControl->gatewayId, GWMSRediscacheChannelTimeout);
            goto on_success;
        }
        FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %s %s.", 
               specIntId, gCoreData->func_array[3].channel_name);
        return -1;
    }

on_success:
    pGWMSControl->useful = TRUE;
    GWMS_hash_update_KA_TimerInterval(pTaskData->msg->msgKey);
    FxLog( LOG_LEVEL_DEBUG, pTaskData->msg->msgKey, "init process success.");
    
    //9999 启动刷新redis数据的定时器

    return 0;
}

int GWMSWorkInit(GWMSControl *pGWMSControl, fx_task_data_t *pTaskData)
{   
    FxLog(LOG_LEVEL_INFO, pTaskData->msg->msgKey, 
          "WorkInit: useful:%d msgType:%d taskType:%d event:%d.", 
          pGWMSControl->useful, 
          pTaskData->msg->msgType,
          pTaskData->taskType,
          pTaskData->event);

    int ret = -1;
    if( GWMS_EVENT_INIT_GATEWAY == pTaskData->event )
    {        
        ret = GWMSDataInitProcess(pGWMSControl, pTaskData);
    }
    return ret;
}

static int GWMSWorkProcessEventHashTimeout(GWMSControl *pGWMSControl, fx_task_data_t *pTaskData)
{
    GWMS_hash_delete(pGWMSControl->gatewayId);
    return 0;
}

int GWMSWorkProcessQueryGateway(GWMSControl *pGWMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_CCMS_TO_GWMS_query_gateway_t *pQueryGatewayData = &(pTaskData->msg->data.msg_body.data.queryGatewayData);
    GWMSCallNode *pCallNode = NULL;

    pCallNode = GWMSCallNodeInit(pGWMSControl->gatewayId, pQueryGatewayData->sessionId, 
                                 pQueryGatewayData->index, pQueryGatewayData->number, 
                                 pTaskData->msg->msgRecvAddr);
    if(pCallNode)
    {
        GWMSSetCallState(pGWMSControl, pCallNode, GWMSCallState_GatewayQuery);
    }
    return 0;
}

/*
{"MsgName":"GatewayState","MsgAddr":"S_FSC_0_1_2:S_FSC_0_1_2","GatewayId":"000205c2","GatewayName":"g243n1065","State
":"NOREG"}

state:
NOREG:     // 未注册成功

TRYING:       //  注册过程中
REGISTER:     //  注册过程中
REGED:     // 注册成功

UNREGED:   //超时解注册
*/
int GWMSWorkProcessGatewayState(GWMSControl *pGWMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_gateway_state_t *pFsGatewayStateData = &(pTaskData->msg->data.msg_body.data.fsGatewayStateData);
    GWMSGatewayNode *pGatewayNode = GWMSGatewayNodeGet(pGWMSControl, pFsGatewayStateData->name);

    if( NULL == pGatewayNode)
    {
        return -1;
    }

    if( 0 == strcmp(pFsGatewayStateData->state, "REGED") )
    {
        GWMSSetGatewayState(pGWMSControl, pGatewayNode, GWMSGatewayState_USEFUL);       
    }
    else if( 0 == strcmp(pFsGatewayStateData->state, "UNREGED") ||
             0 == strcmp(pFsGatewayStateData->state, "NOREG") )
    {
        GWMSSetGatewayState(pGWMSControl, pGatewayNode, GWMSGatewayState_NOUSEFUL);
    }

    return 0;
}


int GWMSWorkProcess(GWMSControl *pGWMSControl, fx_task_data_t *pTaskData)
{
    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, 
          "WorkProcess: taskType:%d event:%d ...", 
          pTaskData->taskType,pTaskData->event);
    
    switch(pTaskData->event)
    {
        case GWMS_EVENT_QUERY_GATEWAY:
        {
            return GWMSWorkProcessQueryGateway(pGWMSControl, pTaskData);
        }
        case GWMS_EVENT_GATEWAY_STATE:
        {
            return GWMSWorkProcessGatewayState(pGWMSControl, pTaskData);
        }
        case GWMS_EVENT_ADD_GATEWAY_WAIT_RESPONSE_TIMEOUT:
        {
            break;
        }
        case GWMS_EVENT_GATEWAY_KA_TIMEOUT:
        {
            break;
        }
        case GWMS_EVENT_TRY_ADD_GATEWAY_TIMEOUT:
        {
            break;
        }
        case GWMS_EVENT_HASH_TIMEOUT:
            return GWMSWorkProcessEventHashTimeout(pGWMSControl, pTaskData);
    }
    return 0;
}
