
#include "CIMSCore.h"
#include "CIMSHashTable.h"
#include "CIMSTimerProcess.h"
#include "CIMSCommon.h"
#include "Fxapi_respCode.h"

#define CIMSRediscacheChannelTimeout       3600*12

static int CIMSDataInitProcess(CIMSControl *pCIMSControl, fx_task_data_t *pTaskData)
{
    CIMSCoreData    *gCoreData =CIMSCoreDataGet();
   
    FX_strncpy(pCIMSControl->sessionId,pTaskData->msg->msgKey,sizeof(pCIMSControl->sessionId));
    pCIMSControl->seid = pTaskData->msg->seid;
    pCIMSControl->eid  = pTaskData->msg->eid;

    /* 初始化信息，并开始 */
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;

    if( 0 != strcmp(pFsCallStateData->callState, "ringing"))
    {
        FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. call state %s need not handle.", 
               pFsCallStateData->callState);
        return -1;        
    }

    /* 统一拷贝通道相关字段，所有分支都需要 */
    FX_strncpy(pCIMSControl->MCCPMqAddr,pTaskData->msg->msgAddr,sizeof(pCIMSControl->MCCPMqAddr));
    FX_strncpy(pCIMSControl->channelName,pFsCallStateData->msgChannelName,sizeof(pCIMSControl->channelName));
    FX_strncpy(pCIMSControl->channelId,pFsCallStateData->msgChannelId,sizeof(pCIMSControl->channelId));
    FX_strncpy(pCIMSControl->callId,pFsCallStateData->callId,sizeof(pCIMSControl->callId));
    FX_strncpy(pCIMSControl->destinationNumber,pFsCallStateData->destinationNumber,sizeof(pCIMSControl->destinationNumber));
    FX_strncpy(pCIMSControl->callState,pFsCallStateData->callState,sizeof(pCIMSControl->callState));

    /* sofia/external/1_1000@58.240.254.106:22770 */
    char channelUaNumber[64] = {0};
    char *pa = strstr(pFsCallStateData->msgChannelName, "@");
    snprintf(channelUaNumber,sizeof(channelUaNumber),"%.*s",(int)(pa-pFsCallStateData->msgChannelName-15),pFsCallStateData->msgChannelName+15);

    if( 0 == strcmp(channelUaNumber,"callcenter_auto_answer"))
    {
        FX_strncpy(channelUaNumber,"1_1000",sizeof(channelUaNumber));
    }
    /* 为了测试呼入 */
    else if( NULL == strstr(channelUaNumber, "_") /*&& 0 == strcmp(channelUaNumber,"02557926526")*/)
    {
        FX_strncpy(channelUaNumber,"1_1001",sizeof(channelUaNumber));
        FX_strncpy(pFsCallStateData->destinationNumber,"02566684371",sizeof(pFsCallStateData->destinationNumber));
    }
    
    /* 统一流程：解析 channelUaNumber 格式 seid_eid_number */
    if( NULL != (pa = strstr(channelUaNumber, "_")))
    {
        char *pNumber = strstr(pa+1, "_");
        char  seid[16] = {0},eid[16] = {0}, number[64] = {0};
        snprintf(seid,sizeof(seid),"%.*s",(int)(pa-channelUaNumber),channelUaNumber);
        snprintf(eid,sizeof(eid),"%.*s",(int)(pNumber-pa),pa+1);
        snprintf(number,sizeof(number),"%s",pNumber+1);

        pCIMSControl->seid = FxAtol(seid);  
        pCIMSControl->eid  = FxAtol(eid);    
        FX_strncpy(pCIMSControl->accNumber,channelUaNumber,sizeof(pCIMSControl->accNumber));

        DB_FX_ACCOUNT dbAccount;
        
        memset(&dbAccount, 0x0, sizeof(DB_FX_ACCOUNT));
        dbAccount.seid = pCIMSControl->seid;
        dbAccount.eid = pCIMSControl->eid;
        FX_strncpy(dbAccount.number, number, sizeof(dbAccount.number));
        if(!DbAccessAccountReadByNumber(&dbAccount))
        {
            if(dbAccount.disabled)
            {            
                FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %lu %s is  disabled.",pCIMSControl->eid, number);
                CIMSSendMsg(pCIMSControl, FX_MSG_TYPE_TO_FS_call_control, "hangup");            
                return -1;
            }

            if(ACCOUNT_MODE_SIP != dbAccount.mode)
            {
                FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %lu %s is mode=%d not handle.",pCIMSControl->eid, 
                       number, dbAccount.mode);
                CIMSSendMsg(pCIMSControl, FX_MSG_TYPE_TO_FS_call_control, "hangup");            
                return -1;
            }

            fxRedisCacheChannelDataGet(REDIS_DB_ACMS_MQ, pCIMSControl->accNumber, pCIMSControl->ACMSMqAddr);
            if( '\0' == pCIMSControl->ACMSMqAddr[0] )
            {
                FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %lu %s find not in redis.",pCIMSControl->eid, 
                       number);
                CIMSSendMsg(pCIMSControl, FX_MSG_TYPE_TO_FS_call_control, "hangup");            
                return -1;
            }
        }
        else
        {
            FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %lu %s find not in db.",pCIMSControl->eid, number);
            CIMSSendMsg(pCIMSControl, FX_MSG_TYPE_TO_FS_call_control, "hangup");        
            return -1;
        }
    }
    else
    {
        /* channelUaNumber 不包含 "_"，无法识别格式，暂不支持 */
        FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. channelUaNumber=%s unknown format.", channelUaNumber);
        CIMSSendMsg(pCIMSControl, FX_MSG_TYPE_TO_FS_call_control, "hangup");    
        return -1;
    }

on_success:
    // insert into redis  redis exprise > hash exprise  > regs exprise / Api exprise  ( 600-3600 )
    if( fxRedisCacheChannelDataAdd(REDIS_DB_CIMS_MQ, 
                                     pCIMSControl->sessionId, 
                                     gCoreData->func_array[1].channel_name, 
                                     CIMSRediscacheChannelTimeout))
    {
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_CIMS_MQ, pCIMSControl->sessionId, specIntId);
        if( 0 == strcmp(specIntId, gCoreData->func_array[1].channel_name))
        {
            fxRedisCacheChannelDataExpireTime(REDIS_DB_CIMS_MQ, pCIMSControl->sessionId, CIMSRediscacheChannelTimeout);
        }
        else
        {
            FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %s %s.", 
                   specIntId, gCoreData->func_array[1].channel_name);
            return -1;
        }
    }

    pCIMSControl->useful = TRUE;
    CIMS_hash_update_KA_TimerInterval(pTaskData->msg->msgKey);
    FxLog( LOG_LEVEL_DEBUG, pTaskData->msg->msgKey, "init process success.");
    
    //9999 启动刷新redis数据的定时器

    return 0;
}

int CIMSWorkInit(CIMSControl *pCIMSControl, fx_task_data_t *pTaskData)
{   
    FxLog(LOG_LEVEL_INFO, pTaskData->msg->msgKey, 
          "WorkInit: useful:%d msgType:%d taskType:%d event:%d.", 
          pCIMSControl->useful, 
          pTaskData->msg->msgType,
          pTaskData->taskType,
          pTaskData->event);

    int ret = -1;
    if( CIMS_EVENT_MCCP_CALLSTATE == pTaskData->event )
    {        
        ret = CIMSDataInitProcess(pCIMSControl, pTaskData);
    }
    return ret;
}

static int CIMSWorkProcessEventHashTimeout(CIMSControl *pCIMSControl, fx_task_data_t *pTaskData)
{
    return 0;
}

int CIMSWorkProcessMccpCallState(CIMSControl *pCIMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;

    if( !strcmp(pFsCallStateData->callState, "ringing"))
    {    
        /* 坐席外呼请求：通知 ACMS 锁定坐席并通知 CCMS 外呼外部客户号码
         * 外部网关呼叫（webRTC 客户呼叫 15850683338）和普通内部呼叫
         * 都走同一套 ACMS → CCMS 流程
         * 
         * CIMS 发送 FX_MSG_TYPE_TO_ACMS_callout_callin 到 ACMS：
         *   - accNumber: 坐席账号（如 2_2_2000）
         *   - called: 被叫号码（外部客户号码，如 15850683338）
         *   - session_id: inbound 会话标识
         * ACMS 收到后：锁定坐席 → 发送 FX_MSG_TYPE_TO_CCMS_callout 到 CCMS
         * CCMS 收到后：通过配置的 SIP 网关发起外呼到外部客户
         */
        FxLog(LOG_LEVEL_INFO, pCIMSControl->sessionId, 
              "Call ringing. Sending seat callout request to ACMS: accNumber=%s, called=%s.",
              pCIMSControl->accNumber, pFsCallStateData->destinationNumber);
        CIMSSendMsg(pCIMSControl, FX_MSG_TYPE_TO_ACMS_callout_callin, NULL);
    }
    else if(!strcmp(pFsCallStateData->callState, "hangup"))
    {
        /* 挂断：通知 ACMS 取消外呼，释放坐席状态 */
        FxLog(LOG_LEVEL_INFO, pCIMSControl->sessionId, 
              "Call hangup. Sending cancel to ACMS.");
        CIMSSendMsg(pCIMSControl, FX_MSG_TYPE_TO_ACMS_callout_callin_cancel, NULL);
 
        // 释放内存
        CIMS_hash_delete(pCIMSControl->sessionId);
    }
    return 0;
}

int CIMSWorkProcessCalloutCallinRsp(CIMSControl *pCIMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_CIMS_callout_callin_rsp_t *pCalloutCallinRspData = &pTaskData->msg->data.msg_body.data.calloutCallinRspData;

    if(pCalloutCallinRspData->rsp_code == 0)
    {    
        FxLog( LOG_LEVEL_DEBUG, pTaskData->msg->msgKey, "callin rsp handle ...");
        FX_strncpy(pCIMSControl->newSessionId,pCalloutCallinRspData->new_session_id,sizeof(pCIMSControl->newSessionId));
        FX_strncpy(pCIMSControl->CCMSMqAddr,pCalloutCallinRspData->new_ccms_addr,sizeof(pCIMSControl->CCMSMqAddr));

        // 1. 通知MCCP更新MQ地址和
        CIMSSendMsg(pCIMSControl, FX_MSG_TYPE_TO_FS_callin_rsp, NULL);

        // 2. 转发呼入请求消息
        CIMSSendMsg(pCIMSControl,FX_MSG_TYPE_FS_SD_call_state, NULL);

        // 3. 释放内存
        CIMS_hash_delete(pCIMSControl->sessionId);
    }
    else
    {
        FxLog( LOG_LEVEL_DEBUG, pTaskData->msg->msgKey, "hangup handle ...");

    
        CIMSSendMsg(pCIMSControl, FX_MSG_TYPE_TO_FS_call_control, "hangup");
    }
    return 0;
}

int CIMSWorkProcess(CIMSControl *pCIMSControl, fx_task_data_t *pTaskData)
{
    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, 
          "WorkProcess: taskType:%d event:%d ...", 
          pTaskData->taskType,pTaskData->event);
    
    switch(pTaskData->event)
    {
        case CIMS_EVENT_MCCP_CALLSTATE:
        {
            return CIMSWorkProcessMccpCallState(pCIMSControl, pTaskData);
        }
        case CIMS_EVENT_CALLOUT_CALLIN_RSP:
        {
            return CIMSWorkProcessCalloutCallinRsp(pCIMSControl, pTaskData);
        }
        case CIMS_EVENT_HASH_TIMEOUT:
        {
            return CIMSWorkProcessEventHashTimeout(pCIMSControl, pTaskData);
        }
    }
    return 0;
}
