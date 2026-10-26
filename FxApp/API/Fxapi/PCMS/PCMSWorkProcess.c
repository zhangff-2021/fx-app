
#include "PCMSCore.h"
#include "PCMSHashTable.h"
#include "PCMSTimerProcess.h"
#include "PCMSCommon.h"
#include "Fxapi_respCode.h"

#define PCMSRediscacheChannelTimeout       3600

static int PCMSDataInitProcess(PCMSControl *pPCMSControl, fx_task_data_t *pTaskData)
{
    PCMSCoreData    *gCoreData =PCMSCoreDataGet();

    if(pTaskData->msg->eid == 0)
    {
        char eid[16] = {0};

        snprintf(eid, sizeof(eid), "%.*s", (int)(strstr(pTaskData->msg->msgKey,"_") - pTaskData->msg->msgKey), pTaskData->msg->msgKey);
        pTaskData->msg->eid = atoi(eid);

        // 9999 get seid by eid
        pTaskData->msg->seid = pTaskData->msg->eid;
    }
    
    pPCMSControl->seid = pTaskData->msg->seid;
    pPCMSControl->eid  = pTaskData->msg->eid;
    FX_strncpy(pPCMSControl->accNumber,pTaskData->msg->msgKey,sizeof(pPCMSControl->accNumber));
    snprintf(pPCMSControl->number, sizeof(pPCMSControl->number), "%s", strstr(pPCMSControl->accNumber,"_")+1);
    
    // get all info from db
    if( PCMSDbAccessSipPhoneReadBindUid(pPCMSControl) )
    {        
        FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %lu %lu %s.", 
               pPCMSControl->seid, pPCMSControl->eid, pPCMSControl->number);
        return -1;
    }

    // insert into redis  redis exprise > hash exprise  > regs exprise / Api exprise  ( 600-3600 )
    if( fxRedisCacheChannelDataAdd(REDIS_DB_PCMS_MQ, 
                                     pPCMSControl->accNumber, 
                                     gCoreData->func_array[3].channel_name, 
                                     PCMSRediscacheChannelTimeout))
    {
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_PCMS_MQ, pPCMSControl->accNumber, specIntId);
        if( 0 == strcmp(specIntId, gCoreData->func_array[3].channel_name))
        {
            fxRedisCacheChannelDataExpireTime(REDIS_DB_PCMS_MQ, pPCMSControl->accNumber, PCMSRediscacheChannelTimeout);
            goto on_success;
        }
        FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %s %s.", 
               specIntId, gCoreData->func_array[3].channel_name);
        return -1;
    }

on_success:
    pPCMSControl->useful = TRUE;
    PCMS_hash_update_KA_TimerInterval(pTaskData->msg->msgKey);
    FxLog( LOG_LEVEL_DEBUG, pTaskData->msg->msgKey, "init process success.");
    return 0;
}

int PCMSWorkInit(PCMSControl *pPCMSControl, fx_task_data_t *pTaskData)
{   
    FxLog(LOG_LEVEL_INFO, pTaskData->msg->msgKey, 
          "WorkInit: useful:%d msgType:%d taskType:%d event:%d.", 
          pPCMSControl->useful, 
          pTaskData->msg->msgType,
          pTaskData->taskType,
          pTaskData->event);

    int ret = -1;
    if( PCMS_EVENT_REGS == pTaskData->event )
    {        
        ret = PCMSDataInitProcess(pPCMSControl, pTaskData);
    }
    return ret;
}

static int PCMSWorkProcessEventRegs(PCMSControl *pPCMSControl, fx_task_data_t *pTaskData)
{
    if( NULL == pPCMSControl->regsData)
    {
        pPCMSControl->regsData = FX_MALLOC(PCMSRegsData);
        FX_MEMSET(pPCMSControl->regsData, 0x0);
    }
    FX_MSG_TYPE_RCMS_TO_PCMS_REGS_SUCCESS_t *pRCMSToPCMSRegsData = &(pTaskData->msg->data.msg_body.data.RCMSToPCMSRegsData); 

    FX_strncpy(pPCMSControl->regsData->contact,pRCMSToPCMSRegsData->contact,sizeof(pPCMSControl->regsData->contact));    
    FX_strncpy(pPCMSControl->regsData->regsAddr,pRCMSToPCMSRegsData->regsAddr,sizeof(pPCMSControl->regsData->regsAddr));    
    FX_strncpy(pPCMSControl->regsData->userAgent,pRCMSToPCMSRegsData->userAgent,sizeof(pPCMSControl->regsData->userAgent));
    FX_strncpy(pPCMSControl->regsData->RMSMqAddr,pTaskData->msg->msgAddr,sizeof(pPCMSControl->regsData->RMSMqAddr));
    pPCMSControl->regsData->expires = pRCMSToPCMSRegsData->expires;

    if( 0 == strncmp(pTaskData->msg->msgRecvAddr,"G_", 2))
    {
        PCMSSendMsg(pPCMSControl, FX_MSG_TYPE_TO_RCMS_GMQ_RSP, pRCMSToPCMSRegsData->callid); 
    }

    PCMSDbAccessSipPhoneUpdateRegsData(pPCMSControl);

    // restart timer for regs
    PCMSTimerStart(pPCMSControl, PCMS_TIMER_TYPE_REGS_EXPIRES);

    fxRedisCacheChannelDataExpireTime(REDIS_DB_PCMS_MQ, pPCMSControl->accNumber, PCMSRediscacheChannelTimeout);

    PCMSDbAccessSipPhoneReadBindUid(pPCMSControl);
    if(pPCMSControl->bind_uid > 0)
    {
        if(0 == PCMSDbAccessAccountRead(pPCMSControl) &&
           pPCMSControl->disabled == FALSE &&
           pPCMSControl->mode == ACCOUNT_MODE_API && 
           pPCMSControl->deviceType == ACCOUNT_DEVICETYPE_SIP)
        {
            PCMSSendMsg(pPCMSControl, FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS, NULL);
        }
        else
        {
            PCMSDbAccessSipPhoneDelBindUid(pPCMSControl);
        }
    }
    return 0;
}

static int PCMSWorkProcessEventUnRegs(PCMSControl *pPCMSControl, fx_task_data_t *pTaskData)
{
    if( NULL == pPCMSControl->regsData )
    {
        return 0;
    }

    pPCMSControl->regsData->expires = 10;

    // restart timer for regs
    PCMSTimerStart(pPCMSControl, PCMS_TIMER_TYPE_REGS_EXPIRES);

    return 0;
}

static int PCMSWorkProcessEventRegsTimeout(PCMSControl *pPCMSControl, fx_task_data_t *pTaskData)
{
    if( NULL == pPCMSControl->regsData)
    {
        goto on_return;
    }

    // stop timer for regs
    PCMSTimerDelete(pPCMSControl->regsData->regsExpiresTimer);
    FX_FREE(pPCMSControl->regsData);
    
    PCMSDbAccessSipPhoneReadBindUid(pPCMSControl);
    if(pPCMSControl->bind_uid > 0)
    {
        if(0 == PCMSDbAccessAccountRead(pPCMSControl) &&
           pPCMSControl->disabled == FALSE &&
           pPCMSControl->mode == ACCOUNT_MODE_API && 
           pPCMSControl->deviceType == ACCOUNT_DEVICETYPE_SIP)
        {
            PCMSSendMsg(pPCMSControl, FX_MSG_TYPE_PCMS_TO_ACMS_UNREGS_SUCCESS, NULL);
        }
        else
        {
            PCMSDbAccessSipPhoneDelBindUid(pPCMSControl);
        }
    }

on_return:
    PCMSDbAccessSipPhoneDelRegsData(pPCMSControl);
    PCMS_hash_delete(pPCMSControl->accNumber);
    return 0;
}

int PCMSWorkProcess(PCMSControl *pPCMSControl, fx_task_data_t *pTaskData)
{
    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, 
          "WorkProcess: taskType:%d event:%d ...", 
          pTaskData->taskType,pTaskData->event);
    
    switch(pTaskData->event)
    {
        case PCMS_EVENT_REGS:
            return PCMSWorkProcessEventRegs(pPCMSControl, pTaskData);
        case PCMS_EVENT_UNREGS:
            return PCMSWorkProcessEventUnRegs(pPCMSControl, pTaskData);
        case PCMS_EVENT_REGS_EXPIRES_TIMEOUT: 
            return PCMSWorkProcessEventRegsTimeout(pPCMSControl, pTaskData);
        case PCMS_EVENT_HASH_TIMEOUT:
            return;
    }
    return 0;
}
