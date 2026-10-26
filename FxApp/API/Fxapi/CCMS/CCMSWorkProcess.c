
#include "CCMSCore.h"
#include "CCMSHashTable.h"
#include "CCMSTimerProcess.h"

#include "CCMSWorkProcessCallStage.h"

#include "CCMSWorkProcessEventCOPH.h"
#include "CCMSWorkProcessEventCOAH.h"
#include "CCMSWorkProcessEventISWH.h"
#include "CCMSCommon.h"

#define CCMSRedipCCMSControlacheChannelTimeout       3600*4

static int CCMSDataInitProcess(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSCoreData    *gCoreData = CCMSCoreDataGet();

    pCCMSControl->seid = pTaskData->msg->seid;
    pCCMSControl->eid  = pTaskData->msg->eid;
    snprintf(pCCMSControl->sessionId, sizeof(pCCMSControl->sessionId),"%s",pTaskData->msgKey);
    
    if( CCMS_EVENT_CL_CI == pTaskData->event)
    {
        FX_strncpy(pCCMSControl->MccpMqAddr, pTaskData->msg->msgAddr, sizeof(pCCMSControl->MccpMqAddr));
    }

    // insert into redis  redis exprise > hash exprise  > regs exprise / Api exprise  ( 600-3600 )
    if( fxRedisCacheChannelDataAdd(REDIS_DB_CCMS_MQ, 
                                     pCCMSControl->sessionId, 
                                     gCoreData->func_array[3].channel_name, 
                                     CCMSRedipCCMSControlacheChannelTimeout))
    {
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_CCMS_MQ, pCCMSControl->sessionId, specIntId);
        if( 0 == strcmp(specIntId, gCoreData->func_array[3].channel_name))
        {
            fxRedisCacheChannelDataExpireTime(REDIS_DB_CCMS_MQ, pCCMSControl->sessionId, CCMSRedipCCMSControlacheChannelTimeout);
            goto on_success;
        }
        FxLog( LOG_LEVEL_ERROR, pTaskData->msgKey, "init process failed. %s %s.", 
               specIntId, gCoreData->func_array[3].channel_name);
        return -1;
    }

on_success:
    pCCMSControl->useful = TRUE;
    CCMS_hash_update_KA_TimerInterval(pTaskData->msgKey);
    FxLog( LOG_LEVEL_DEBUG, pTaskData->msgKey, "init process success.");
    
    //9999 启动刷新redis数据的定时器

    return 0;
}

int CCMSWorkInit(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{   
    FxLog(LOG_LEVEL_INFO, pTaskData->msg->msgKey, 
          "WorkInit: useful:%d msgType:%d taskType:%d event:%d.", 
          pCCMSControl->useful, 
          pTaskData->msg->msgType,
          pTaskData->taskType,
          pTaskData->event);

    int ret = -1;
	switch(pTaskData->event)
	{        
		case CCMS_EVENT_SM_CO:
		case CCMS_EVENT_CL_CO:
        case CCMS_EVENT_CL_CI:
		case CCMS_EVENT_AI_CO:
			return CCMSDataInitProcess(pCCMSControl, pTaskData);
	    
	}
    return ret;
}

int CCMSWorkProcess(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, 
          "WorkProcess: taskType:%d callStage:%d event:%d ...", 
          pTaskData->taskType, pCCMSControl->callStage, pTaskData->event);
    
    switch( pCCMSControl->callStage )
    {
        case CCMS_CALL_STAGE_INIT:  /* 通话初始化（init），通话初始化阶段 */
            return CCMSWorkProcessCallStageINIT(pCCMSControl, pTaskData);
           
        case CCMS_CALL_STAGE_COPH:  /* 呼出预处理阶段 */
            return CCMSWorkProcessCallStageCOPH(pCCMSControl, pTaskData);
    
        case CCMS_CALL_STAGE_COCB:  /* 呼出回拨阶段 */
            return CCMSWorkProcessCallStageCOCB(pCCMSControl, pTaskData);

        case CCMS_CALL_STAGE_COCL:  /* 呼叫客户阶段 */
            return CCMSWorkProcessCallStageCOCL(pCCMSControl, pTaskData);
            
        case CCMS_CALL_STAGE_COIN:  /* 呼叫账号阶段 */
            return CCMSWorkProcessCallStageCOIN(pCCMSControl, pTaskData);
            
           
        case CCMS_CALL_STAGE_CIPH:  /* 呼入预处理阶段 */
            return CCMSWorkProcessCallStageCIPH(pCCMSControl, pTaskData);
            
        case CCMS_CALL_STAGE_CIAH:  /* 呼入接听处理阶段 */
            return CCMSWorkProcessCallStageCIAH(pCCMSControl, pTaskData);
        
        case CCMS_CALL_STAGE_PNMU:  /* 菜单前处理阶段 */
            return CCMSWorkProcessCallStagePNMU(pCCMSControl, pTaskData);
            
        case CCMS_CALL_STAGE_INMU:  /* 在菜单中阶段 */
            return CCMSWorkProcessCallStageINMU(pCCMSControl, pTaskData);

        case CCMS_CALL_STAGE_IMCI:  /* 菜单呼叫账号阶段 */
            return CCMSWorkProcessCallStageIMCI(pCCMSControl, pTaskData);
            
        case CCMS_CALL_STAGE_PINC:  /* 通话前即播放中阶段 */
            return CCMSWorkProcessCallStagePINC(pCCMSControl, pTaskData);
  

        case CCMS_CALL_STAGE_IMCA:  /* 菜单呼叫AI阶段 */
            return CCMSWorkProcessCallStageIMCA(pCCMSControl, pTaskData);

            
        case CCMS_CALL_STAGE_ISWH:  /* 话术处理阶段 */
            return CCMSWorkProcessCallStageISWH(pCCMSControl, pTaskData);
            
        case CCMS_CALL_STAGE_INCH:  /* 通话中阶段 */
            return CCMSWorkProcessCallStageINCH(pCCMSControl, pTaskData);
            

        case CCMS_CALL_STAGE_ICTH:  /* 转接请求处理阶段 */
            return CCMSWorkProcessCallStageICTH(pCCMSControl, pTaskData);
            
        case CCMS_CALL_STAGE_SEVL:  /* 满意度评价处理阶段 */
            return CCMSWorkProcessCallStageSEVL(pCCMSControl, pTaskData); 
            

        case CCMS_CALL_STAGE_CEND:  /* 结束（call over），即通话正准备结束 */
            return CCMSWorkProcessCallStageCEND(pCCMSControl, pTaskData); 

        default:
            return -1;   
    }

    return 0;
}
