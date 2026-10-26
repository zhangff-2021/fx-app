
#include "ECMSCore.h"
#include "ECMSHashTable.h"
#include "ECMSTimerProcess.h"
#include "ECMSCommon.h"
#include "Fxapi_respCode.h"
#include "ECMSGatewayList.h"

#define ECMSRediscacheChannelTimeout       3600*12

static int ECMSDataInitProcess(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{
    ECMSCoreData    *gCoreData =ECMSCoreDataGet();
  
    FX_strncpy(pECMSControl->ecId,pTaskData->msg->msgKey,sizeof(pECMSControl->ecId));
    pECMSControl->seid = atol(strstr(pTaskData->msg->msgKey,"ec_")+3);
    pECMSControl->ecData.dbSuperEnterpriseData.id = pECMSControl->seid;

    // insert into redis  redis exprise > hash exprise  > regs exprise / Api exprise  ( 600-3600 )
    if( fxRedisCacheChannelDataAdd(REDIS_DB_ECMS_MQ, 
                                     pECMSControl->ecId, 
                                     gCoreData->func_array[1].channel_name, 
                                     ECMSRediscacheChannelTimeout))
    {
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_ECMS_MQ, pECMSControl->ecId, specIntId);
        if( 0 == strcmp(specIntId, gCoreData->func_array[1].channel_name))
        {
            fxRedisCacheChannelDataExpireTime(REDIS_DB_ECMS_MQ, pECMSControl->ecId, ECMSRediscacheChannelTimeout);
            goto on_success;
        }
        FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %s %s.", 
               specIntId, gCoreData->func_array[3].channel_name);
        return -1;
    }

on_success:
    pECMSControl->useful = TRUE;
    ECMS_hash_update_KA_TimerInterval(pTaskData->msg->msgKey);
    FxLog( LOG_LEVEL_DEBUG, pTaskData->msg->msgKey, "init process success.");
    
    //9999 启动刷新redis数据的定时器

    return 0;
}

int ECMSWorkInit(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{   
    FxLog(LOG_LEVEL_INFO, pTaskData->msg->msgKey, 
          "WorkInit: useful:%d msgType:%d taskType:%d event:%d.", 
          pECMSControl->useful, 
          pTaskData->msg->msgType,
          pTaskData->taskType,
          pTaskData->event);

    int ret = -1;
    if( ECMS_EVENT_SUPER_ENTERPRISE_START == pTaskData->event )
    {        
        ret = ECMSDataInitProcess(pECMSControl, pTaskData);
    }
    return ret;
}

static int ECMSWorkProcessEventHashTimeout(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{
    // 1. 检查超级企业状态


    // 2. 如果超级企业停止，则产生事件   ECMS_EVENT_DEL_ECDATA

    //ECMS_hash_delete(pECMSControl->ecId);
    return 0;
}

int ECMSWorkProcessSuperEnterpriseStatus(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_API_TO_ECMS_UpdSuperEnterpriseStatus_t *pUpdSuperEnterpriseStatusData = &(pTaskData->msg->data.msg_body.data.updSuperEnterpriseStatusData);

    if(pUpdSuperEnterpriseStatusData->request_uuid[0] != '\0')
    {    
        char *rsp_content = NULL;
        
        ECMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_NO_ERROR, NULL, &rsp_content);
        ECMSSendToRAMS(pECMSControl,pUpdSuperEnterpriseStatusData->request_uuid,pTaskData->msg->msgAddr,rsp_content);
        FX_FREE(rsp_content);
    }
    
    return ECMSCommonSuperEnterpriseRefresh(pECMSControl);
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
int ECMSWorkProcessGatewayState(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_gateway_state_t *pFsGatewayStateData = &(pTaskData->msg->data.msg_body.data.fsGatewayStateData);
    EnterpriseData *pEnterpriseData = ECMSCommonGetEnterpriseData(pECMSControl, atol(pFsGatewayStateData->eid));
    if( NULL == pEnterpriseData)
    {
        return -1;
    }
    gatewayNode *pGatewayNode = ECMSGatewayNodeGet(&(pEnterpriseData->gwList), pFsGatewayStateData->name);

    if( 0 == strcmp(pFsGatewayStateData->state, "REGED") )
    {
        pGatewayNode->expires = atol(pFsGatewayStateData->expires);
        ECMSSetGatewayState(pECMSControl, pEnterpriseData, pGatewayNode, GatewayState_Reged);       
    }
    else if( 0 == strcmp(pFsGatewayStateData->state, "UNREGED"))
    {
        ECMSSetGatewayState(pECMSControl, pEnterpriseData, pGatewayNode, GatewayState_Unreged);
    }
    else if(0 == strcmp(pFsGatewayStateData->state, "NOREG"))
    {
        ECMSSetGatewayState(pECMSControl, pEnterpriseData, pGatewayNode, GatewayState_Noreg);       
    }
    return 0;
}

int ECMSWorkProcessAddGatewayWaitResponseTimeout(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{
    gatewayNode *pGatewayNode = (gatewayNode *)pTaskData->msg;
    EnterpriseData *pEnterpriseData = ECMSCommonGetEnterpriseData(pECMSControl, pGatewayNode->eid);
    if( NULL == pEnterpriseData)
    {
        return -1;
    }
    
    ECMSSetGatewayState(pECMSControl, pEnterpriseData, pGatewayNode, GatewayState_Noanswer);
    return 0;
}

int ECMSWorkProcessGatewayKaTimeout(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{
    gatewayNode *pGatewayNode = (gatewayNode *)pTaskData->msg;
    EnterpriseData *pEnterpriseData = ECMSCommonGetEnterpriseData(pECMSControl, pGatewayNode->eid);
    if( NULL == pEnterpriseData)
    {
        return -1;
    }

    ECMSTimerStart(pECMSControl, pGatewayNode, ECMS_TIMER_TYPE_GATEWAY_KA);
    
    // 向fs发送KaGateway消息
    ECMSSendMsg(pECMSControl, pGatewayNode, FX_MSG_TYPE_TO_FS_gateway_control, "KaGateway");
    return 0;
}

int ECMSWorkProcessAddGatewayTimeout(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{
    gatewayNode *pGatewayNode = (gatewayNode *)pTaskData->msg;
    EnterpriseData *pEnterpriseData = ECMSCommonGetEnterpriseData(pECMSControl, pGatewayNode->eid);
    if( NULL == pEnterpriseData)
    {
        return -1;
    }
    
    ECMSSetGatewayState(pECMSControl, pEnterpriseData, pGatewayNode, GatewayState_Init);
    return 0;
}

int ECMSWorkProcess(ECMSControl *pECMSControl, fx_task_data_t *pTaskData)
{
    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, 
          "WorkProcess: taskType:%d event:%d ...", 
          pTaskData->taskType,pTaskData->event);
    
    switch(pTaskData->event)
    {
        case ECMS_EVENT_SUPER_ENTERPRISE_START:        
        case ECMS_EVENT_SUPER_ENTERPRISE_STOP:
        {
            return ECMSWorkProcessSuperEnterpriseStatus(pECMSControl, pTaskData);
        }
        case ECMS_EVENT_GATEWAY_STATE:
        {
            return ECMSWorkProcessGatewayState(pECMSControl, pTaskData);
        }
        case ECMS_EVENT_HASH_TIMEOUT:
        {
            return ECMSWorkProcessEventHashTimeout(pECMSControl, pTaskData);
        }
        case ECMS_EVENT_ADD_GATEWAY_WAIT_RESPONSE_TIMEOUT:
        {
            return ECMSWorkProcessAddGatewayWaitResponseTimeout(pECMSControl, pTaskData);
        }
        case ECMS_EVENT_GATEWAY_KA_TIMEOUT:
        {
            return ECMSWorkProcessGatewayKaTimeout(pECMSControl, pTaskData);
        }
        case ECMS_EVENT_TRY_ADD_GATEWAY_TIMEOUT:
        {
            return ECMSWorkProcessAddGatewayTimeout(pECMSControl, pTaskData);
        }
    }
    return 0;
}
