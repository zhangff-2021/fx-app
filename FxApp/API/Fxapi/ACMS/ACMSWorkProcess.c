
#include "ACMSCore.h"
#include "ACMSHashTable.h"
#include "ACMSTimerProcess.h"
#include "ACMSCommon.h"
#include "Fxapi_respCode.h"

#define ACMSRediscacheChannelTimeout       3600

static int ACMSDataInitProcessLoad(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    char contact[MAX_URI_BUF_LENGTH] = {0}, regs_addr[MAX_URI_BUF_LENGTH] = {0};
    long expire_time = 0;
    
    // 1. get realtime_state from db
    ACMSDbAccessAccountRealtimeStateRead(pACMSControl, &expire_time, contact, regs_addr);

    // 2. load regs data
    if(expire_time > 0)
    {
        if( NULL == pACMSControl->regsData)
        {
            pACMSControl->regsData = FX_MALLOC(ACMSRegsData);
            FX_MEMSET(pACMSControl->regsData, 0x0);
        }
        FX_MSG_TYPE_TO_ACMS_regs_t *pRegsData = &(pTaskData->msg->data.msg_body.data.regsData); 

        FX_strncpy(pACMSControl->regsData->contact,contact,sizeof(pACMSControl->regsData->contact));    
        FX_strncpy(pACMSControl->regsData->regsAddr,regs_addr,sizeof(pACMSControl->regsData->regsAddr));    
        pACMSControl->regsData->expires = expire_time;

        // restart timer for regs
        ACMSTimerStart(pACMSControl, ACMS_TIMER_TYPE_REGS_EXPIRES);
    }

    //3 检查账号状态是否需要变化
    ACMSCheckAccountState(pACMSControl);

    return 0;
}

static int ACMSDataInitProcess(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    ACMSCoreData    *gCoreData =ACMSCoreDataGet();

    FX_strncpy(pACMSControl->accNumber,pTaskData->msg->msgKey,sizeof(pACMSControl->accNumber));
    if(pTaskData->msg->eid == 0 || pTaskData->msg->seid == 0)
    {
        // msgKey: seid_eid_number 
        sscanf(pTaskData->msg->msgKey, "%lu_%lu_%s", &pTaskData->msg->eid, &pTaskData->msg->seid, pACMSControl->number);
    }
    else 
    {
        snprintf(pACMSControl->number, sizeof(pACMSControl->number), "%s", strrchr(pACMSControl->accNumber,'_')+1);
    }

    pACMSControl->seid = pTaskData->msg->seid;
    pACMSControl->eid  = pTaskData->msg->eid;
    // get all info from db
    if( ACMSDbAccessAccountRead(pACMSControl) || pACMSControl->uid == 0 )
    {        
        FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %lu %lu %s.", 
               pACMSControl->seid, pACMSControl->eid, pACMSControl->number);
        return -1;
    }

    // process load 
    ACMSDataInitProcessLoad(pACMSControl, pTaskData);

    // insert into redis  redis exprise > hash exprise  > regs exprise / Api exprise  ( 600-3600 )
    if( fxRedisCacheChannelDataAdd(REDIS_DB_ACMS_MQ, 
                                     pACMSControl->accNumber, 
                                     gCoreData->func_array[3].channel_name, 
                                     ACMSRediscacheChannelTimeout))
    {
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_ACMS_MQ, pACMSControl->accNumber, specIntId);
        if( 0 == strcmp(specIntId, gCoreData->func_array[3].channel_name))
        {
            fxRedisCacheChannelDataExpireTime(REDIS_DB_ACMS_MQ, pACMSControl->accNumber, ACMSRediscacheChannelTimeout);
            goto on_success;
        }
        FxLog( LOG_LEVEL_ERROR, pTaskData->msg->msgKey, "init process failed. %s %s.", 
               specIntId, gCoreData->func_array[3].channel_name);
        return -1;
    }

on_success:
    pACMSControl->useful = TRUE;
    ACMS_hash_update_KA_TimerInterval(pTaskData->msg->msgKey);
    FxLog( LOG_LEVEL_DEBUG, pTaskData->msg->msgKey, "init process success.");

    /* 如果分机是机器人，需要将状态初始化为空闲 */
    if(ACCOUNT_ATTRIBUTE_ROBOT == pACMSControl->attribute)
    {
        ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
    }

    // set answerType/mobile/deviceNumber into redis
    //fxRedisSeatAnswerTypeSet(pACMSControl->accNumber, pACMSControl->answerType, pACMSControl->mobile, pACMSControl->deviceNumber);
    //9999 启动刷新redis数据的定时器
    
    return 0;
}

int ACMSWorkInit(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{   
    FxLog(LOG_LEVEL_INFO, pTaskData->msg->msgKey, 
          "WorkInit: useful:%d msgType:%d taskType:%d event:%d.", 
          pACMSControl->useful, 
          pTaskData->msg->msgType,
          pTaskData->taskType,
          pTaskData->event);

    int ret = -1;
    if( ACMS_EVENT_ACCOUNT_REGS == pTaskData->event ||
        ACMS_EVENT_SIPPHONE_REGS == pTaskData->event ||
        ACMS_EVENT_API_staffControl == pTaskData->event ||
        ACMS_EVENT_API_staffCallout == pTaskData->event /* 机器人外呼使用 */)
    {        
        ret = ACMSDataInitProcess(pACMSControl, pTaskData);
    }
    return ret;
}

static int ACMSWorkProcessEventAccountRegs(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    if( NULL == pACMSControl->regsData)
    {
        pACMSControl->regsData = FX_MALLOC(ACMSRegsData);
        FX_MEMSET(pACMSControl->regsData, 0x0);
    }
    FX_MSG_TYPE_TO_ACMS_regs_t *pRegsData = &(pTaskData->msg->data.msg_body.data.regsData); 

    FX_strncpy(pACMSControl->regsData->contact,pRegsData->contact,sizeof(pACMSControl->regsData->contact));    
    FX_strncpy(pACMSControl->regsData->regsAddr,pRegsData->regsAddr,sizeof(pACMSControl->regsData->regsAddr));    
    FX_strncpy(pACMSControl->regsData->userAgent,pRegsData->userAgent,sizeof(pACMSControl->regsData->userAgent));
    FX_strncpy(pACMSControl->regsData->RMSMqAddr,pTaskData->msg->msgAddr,sizeof(pACMSControl->regsData->RMSMqAddr));
    pACMSControl->regsData->expires = pRegsData->expires;

    // 更新数据库
    ACMSDbAccessAccountRealtimeStateUpdateRegsData(pACMSControl);

    // 判断是否来自通用通道
    if( 0 == strncmp(pTaskData->msg->msgRecvAddr,"G_", 2))
    {
        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_RCMS_GMQ_RSP, pRegsData->callid); 
    }

    // restart timer for regs
    ACMSTimerStart(pACMSControl, ACMS_TIMER_TYPE_REGS_EXPIRES);

    // 每次注册需要刷新redis
    if(0 != fxRedisCacheChannelDataExpireTime(REDIS_DB_ACMS_MQ, pACMSControl->accNumber, ACMSRediscacheChannelTimeout))
    {    
        ACMSCoreData    *gCoreData =ACMSCoreDataGet();
        fxRedisCacheChannelDataAdd(REDIS_DB_ACMS_MQ, pACMSControl->accNumber, 
                                   gCoreData->func_array[3].channel_name, 
                                   ACMSRediscacheChannelTimeout);
    }

    // 检查账号状态是否需要变化
    ACMSCheckAccountState(pACMSControl);

    return 0;
}

static int ACMSWorkProcessEventAccountUnRegs(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    if( NULL == pACMSControl->regsData )
    {
        return 0;
    }

    //解注册时，30s后超时
    pACMSControl->regsData->expires = 10;

    // restart timer for regs
    ACMSTimerStart(pACMSControl, ACMS_TIMER_TYPE_REGS_EXPIRES);

    return 0;
}

static int ACMSWorkProcessEventAccountRegsTimeout(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    if( NULL == pACMSControl->regsData)
    {
        goto on_return;
    }

    // stop timer for regs
    ACMSTimerDelete(pACMSControl->regsData->regsExpiresTimer);
    FX_FREE(pACMSControl->regsData);

    // 更新数据库
    ACMSDbAccessAccountRealtimeStateUpdateRegsData(pACMSControl);

on_return:
    // 检查账号状态是否需要变化
    ACMSCheckAccountState(pACMSControl);
    return 0;
}

static int ACMSWorkProcessEventSipPhoneRegs(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    if( NULL == pACMSControl->sipPhoneRegsData)
    {
        pACMSControl->sipPhoneRegsData = FX_MALLOC(ACMSSipPhoneRegsData);
        FX_MEMSET(pACMSControl->sipPhoneRegsData, 0x0);
    }
    FX_MSG_TYPE_PCMS_TO_ACMS_REGS_SUCCESS_t *pPCMSToACMSRegsData = &(pTaskData->msg->data.msg_body.data.PCMSToACMSRegsData); 

    FX_strncpy(pACMSControl->sipPhoneRegsData->contact,pPCMSToACMSRegsData->contact,sizeof(pACMSControl->regsData->contact));    
    FX_strncpy(pACMSControl->sipPhoneRegsData->regsAddr,pPCMSToACMSRegsData->regsAddr,sizeof(pACMSControl->regsData->regsAddr));    
    FX_strncpy(pACMSControl->sipPhoneRegsData->userAgent,pPCMSToACMSRegsData->userAgent,sizeof(pACMSControl->regsData->userAgent));
    FX_strncpy(pACMSControl->sipPhoneRegsData->RMSMqAddr,pTaskData->msg->msgAddr,sizeof(pACMSControl->regsData->RMSMqAddr));
    pACMSControl->sipPhoneRegsData->expires = pPCMSToACMSRegsData->expires+10;

    // restart timer for regs
    ACMSTimerStart(pACMSControl, ACMS_TIMER_TYPE_SIPPHONE_REGS_EXPIRES);

    // 检查账号状态是否需要变化
    ACMSCheckAccountState(pACMSControl);
    
    return 0;
}

static int ACMSWorkProcessEventSipPhoneUnRegs(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    if( NULL == pACMSControl->sipPhoneRegsData)
    {
        goto on_return;
    }

    // stop timer for regs
    ACMSTimerDelete(pACMSControl->sipPhoneRegsData->regsExpiresTimer);
    FX_FREE(pACMSControl->sipPhoneRegsData);

on_return:
    // 检查账号状态是否需要变化
    ACMSCheckAccountState(pACMSControl);
    return 0;
}

static int ACMSWorkProcessEventSipPhoneRegsTimeout(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    return ACMSWorkProcessEventSipPhoneUnRegs(pACMSControl, pTaskData);
}

static int ACMSWorkProcessEventApiStaffControl(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_API_TO_ACMS_staffControl_t *pStaffControlData = &(pTaskData->msg->data.msg_body.data.staffControlData);        
    int   ret = 0, preset_mode = 0;
    char *rsp_content = NULL;

    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, 
          "StaffControl: mode=%d deviceType=%d deviceNumber=%s state=%d ---> mode=%d deviceType=%d deviceNumber=%s state=%d", 
          pACMSControl->mode, pACMSControl->deviceType, pACMSControl->deviceNumber,pACMSControl->state,
          pStaffControlData->mode, pStaffControlData->deviceType, pStaffControlData->device_number,pStaffControlData->state);


    //1. 判断模式是否存在变化
    if( pStaffControlData->mode != -1 && 
        pStaffControlData->mode != pACMSControl->mode )
    {
        if(pStaffControlData->mode == ACCOUNT_MODE_SIP ||
           pStaffControlData->mode == ACCOUNT_MODE_MOBILE )
        {
            // a 如果切换为移动模式时手机号必须填
            if(pStaffControlData->mode == ACCOUNT_MODE_MOBILE && pACMSControl->mobile[0] == '\0')
            {            
                ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_CHG_STATE_FAIL, NULL, &rsp_content);
                FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "StaffControl: goto on_return");
                goto on_return;    
            }
        
            // b 原来是api对接模式的话释放设备号码
            if(pACMSControl->mode == ACCOUNT_MODE_API && pACMSControl->deviceType != ACCOUNT_DEVICETYPE_VOIP)
            {
                // 释放设备 sip话机或者pstn话机
                if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_SIP)
                {
                    ACMSDbAccessSipPhoneDelBindUid(pACMSControl);
                }
                else if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_PSTN)
                {
                    ACMSDbAccessPstnPhoneDelBindUid(pACMSControl);
                }

                 // c 更新账号数据库 模式 和 设备
                pACMSControl->mode            = pStaffControlData->mode;
                pACMSControl->deviceNumber[0] = '\0';
                pACMSControl->deviceType      = ACCOUNT_DEVICETYPE_VOIP;
                ACMSDbAccessAccountUpdateModeAndDeviceType(pACMSControl);                
                FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "StaffControl: goto on_success");
                goto on_success;               
            }

            // c 更新账号数据库 模式
            pACMSControl->mode         = pStaffControlData->mode;
            ACMSDbAccessAccountUpdateMode(pACMSControl);            
            FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "StaffControl: goto on_success");
            goto on_success;
        }
        else // 切换为 api对接模式
        {
            preset_mode = 1;    
            FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "StaffControl: goto do_api_mode");
            goto do_api_mode;
        }
    }

    // 2. 移动模式和sip对接模式下不需要API登陆空闲消息处理
    if(ACCOUNT_MODE_API != pACMSControl->mode)
    {
        ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_CHG_STATE_FAIL, NULL, &rsp_content);        
        FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "StaffControl: goto on_return");
        goto on_return; 
    }

do_api_mode:
    // 3. 判断状态是否设置离线
    if(pStaffControlData->state == ACC_STATE_Offline)
    {
        if(pACMSControl->deviceType != ACCOUNT_DEVICETYPE_VOIP)
        {
            // 释放设备 sip话机或者pstn话机
            if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_SIP)
            {
                ACMSDbAccessSipPhoneDelBindUid(pACMSControl);
            }
            else if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_PSTN)
            {
                ACMSDbAccessPstnPhoneDelBindUid(pACMSControl);
            }   
            pACMSControl->deviceType      = ACCOUNT_DEVICETYPE_VOIP;
            pACMSControl->deviceNumber[0] = '\0';

            if (preset_mode)
            {
                // 更新账号数据库 模式 和 设备
                pACMSControl->mode            = pStaffControlData->mode;
                pACMSControl->deviceNumber[0] = '\0';
                pACMSControl->deviceType      = ACCOUNT_DEVICETYPE_VOIP;
                ACMSDbAccessAccountUpdateModeAndDeviceType(pACMSControl);                
                FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "StaffControl: goto on_success");
                goto on_success;               
            }
        }

        if (preset_mode)
        {
            // 更新账号数据库 模式
            pACMSControl->mode = pStaffControlData->mode;
            ACMSDbAccessAccountUpdateMode(pACMSControl);
        }  
        FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "StaffControl: goto on_success");
        goto on_success;
    }

    // 4. deviceType是否需要修改
    if(pStaffControlData->deviceType != -1)
    {
        if(pStaffControlData->deviceType != pACMSControl->deviceType )
        {
            if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_VOIP)
            {
                // voip --> sip/pstn
                // 检查话机是否被占用，绑定sip/pstn话机
                if(pStaffControlData->deviceType == ACCOUNT_DEVICETYPE_SIP)
                {
                    ret = ACMSDbAccessSipPhoneAddBindUid(pACMSControl, pStaffControlData->device_number);
                }
                else if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_PSTN)
                {
                    ret = ACMSDbAccessPstnPhoneAddBindUid(pACMSControl, pStaffControlData->device_number);
                }
                if(0 != ret )
                {
                    ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_CHG_STATE_FAIL, NULL, &rsp_content); // 提示话机已经被占用                    
                    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "StaffControl: goto on_return");
                    goto on_return;
                }

                pACMSControl->deviceType = pStaffControlData->deviceType;
                Fx_strncpy(pACMSControl->deviceNumber, pStaffControlData->device_number, sizeof(pACMSControl->deviceNumber));
                ACMSDbAccessAccountUpdateDeviceType(pACMSControl);
            }
            else if(pStaffControlData->deviceType == ACCOUNT_DEVICETYPE_VOIP)
            {
                // sip/pstn --> voip
            
                // 释放设备 sip话机或者pstn话机
                if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_SIP)
                {
                    ACMSDbAccessSipPhoneDelBindUid(pACMSControl);
                }
                else if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_PSTN)
                {
                    ACMSDbAccessPstnPhoneDelBindUid(pACMSControl);
                }
                pACMSControl->deviceType      = ACCOUNT_DEVICETYPE_VOIP;
                pACMSControl->deviceNumber[0] = '\0';
                ACMSDbAccessAccountUpdateDeviceType(pACMSControl);
            } 
            else
            {
                // sip --> pstn 或者 pstn --> sip话机 
                if( 0 != ACMSDbAccessTransactionSetDeviceData(pACMSControl, pStaffControlData))
                {                
                    // 数据库事务操作
                    ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_CHG_STATE_FAIL, NULL, &rsp_content); // 提示话机已经被占用                    
                    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "StaffControl: goto on_return");
                    goto on_return;                   
                }
            }
        }
        else if(pStaffControlData->deviceType != ACCOUNT_DEVICETYPE_VOIP)
        {
            if(0 != strcmp(pStaffControlData->device_number,pACMSControl->deviceNumber))
            {
                // 数据库事务操作      
                // 检查话机是否被占用, 释放坐席原来的话机，并绑定新的话机处理
                if( 0 != ACMSDbAccessTransactionSetDeviceData(pACMSControl, pStaffControlData))
                {
                    ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_CHG_STATE_FAIL, NULL, &rsp_content); // 提示话机已经被占用                    
                    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, "StaffControl: goto on_return");
                    goto on_return;                   
                }  
            }
        }
    }

    // 5. deviceType是否需要修改
    if (preset_mode)
    {
        // 更新账号数据库 模式
        pACMSControl->mode = pStaffControlData->mode;
        ACMSDbAccessAccountUpdateMode(pACMSControl);
    }

    // 6. state是否需要修改
    if((pStaffControlData->state == ACC_STATE_Online || pStaffControlData->state == ACC_STATE_Onbusy) && pStaffControlData->state != pACMSControl->state)
    {
        switch(pACMSControl->state)
        {
            case ACC_STATE_Offline:
            case ACC_STATE_Online:
            case ACC_STATE_Onbusy:         
                ACMSSetAccountState(pACMSControl, pStaffControlData->state); 
                break;
            case ACC_STATE_Free:
                if(pStaffControlData->state == ACC_STATE_Onbusy)
                {
                    ACMSSetAccountState(pACMSControl, pStaffControlData->state); 
                }
                break;
            default:
                if(pStaffControlData->state == ACC_STATE_Onbusy)
                {
                    pACMSControl->isPresetBusyState = TRUE;
                }
                break;
        }
    }

on_success:
    // 检查账号状态是否需要变化
    ACMSCheckAccountState(pACMSControl);

    ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_NO_ERROR, NULL, &rsp_content);

on_return:
    ACMSSendToRAMS(pACMSControl,pStaffControlData->request_uuid,pTaskData->msg->msgAddr,rsp_content);
    FX_FREE(rsp_content);
    
    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, 
          "StaffControl: mode=%d deviceType=%d deviceNumber=%s state=%d", 
          pACMSControl->mode, pACMSControl->deviceType, pACMSControl->deviceNumber,pACMSControl->state);    
    return 0;
}

static int ACMSWorkProcessEventApiStaffCallout(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_API_TO_ACMS_staffCallout_t *pStaffCalloutData = &(pTaskData->msg->data.msg_body.data.staffCalloutData);        
    int   ret = 0;
    char *rsp_content = NULL;

    // set account state 
    if( !ACMSSetAccountState(pACMSControl, ACC_STATE_CallLock))
    {        
        pACMSControl->callData = FX_MALLOC(ACMSCallData);
        FX_MEMSET(pACMSControl->callData, 0x0);
        
        ACMSCallInitatorApiCallout *pApiCalloutData = &(pACMSControl->callData->data.apiCalloutData);
        pACMSControl->callData->callInitiator = ACMS_CALL_INITIATOR_API_CALLOUT;
        FX_create_session_id(CCMS_SESSION_SCENCE_CALLOUT, pACMSControl->eid, 
        pACMSControl->callData->sessionId, sizeof(pACMSControl->callData->sessionId));
        FX_strncpy(pApiCalloutData->userField, pStaffCalloutData->userField, sizeof(pApiCalloutData->userField));
        FX_strncpy(pApiCalloutData->called, pStaffCalloutData->called, sizeof(pApiCalloutData->called));

        if(ACCOUNT_ATTRIBUTE_ROBOT == pACMSControl->attribute )
        {
            FX_MSG_TYPE_TO_ACMS_robot_callout_t *pRobotCalloutData = &(pTaskData->msg->data.msg_body.data.robotCalloutData);
            FX_strncpy(pApiCalloutData->called, pRobotCalloutData->callout_number, sizeof(pApiCalloutData->called));
        }

        pApiCalloutData->requestTime = time(NULL);
        FX_strncpy(pApiCalloutData->requestRAMSAddr, pTaskData->msg->msgAddr, sizeof(pApiCalloutData->requestRAMSAddr));
        FX_strncpy(pApiCalloutData->requestUuid, pStaffCalloutData->request_uuid, sizeof(pApiCalloutData->requestUuid));

        // 通知 CCMS 外呼请求
        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_callout, NULL);
        return 0;
    }
    else
    {
        ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_CALLOUT_FAIL, NULL, &rsp_content);
        ret = -1;
    }
    
on_return:
    ACMSSendToRAMS(pACMSControl,pStaffCalloutData->request_uuid,pTaskData->msg->msgAddr,rsp_content);
    FX_FREE(rsp_content);    
    return ret;
}

static int ACMSWorkProcessEventApiStaffHangup(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_API_TO_ACMS_staffHangup_t *pStaffHangupData = &(pTaskData->msg->data.msg_body.data.staffHangupData);        
    char *rsp_content = NULL;
    ACMSCallInitatorApiCallout *pApiCalloutData = &(pACMSControl->callData->data.apiCalloutData);

    if( pACMSControl->state >= ACC_STATE_CallLock &&
        pACMSControl->state <= ACC_STATE_InCall )
    {
        /* 3s 内请求有效，否则则重复操作 */
        if(pApiCalloutData->requestTime+3 >= time(NULL))
        {        
            ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_REPEAT_OPERATE, NULL, &rsp_content);
            goto on_return;    
        }
        
        pApiCalloutData->requestTime = time(NULL);
        FX_strncpy(pApiCalloutData->requestRAMSAddr, pTaskData->msg->msgAddr, sizeof(pApiCalloutData->requestRAMSAddr));
        FX_strncpy(pApiCalloutData->requestUuid, pStaffHangupData->request_uuid, sizeof(pApiCalloutData->requestUuid));
  
        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_call_control, "hangup");
        return 0;
    }
    else
    {    
        ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_NO_ERROR, NULL, &rsp_content);
    }

on_return:
    ACMSSendToRAMS(pACMSControl,pStaffHangupData->request_uuid,pTaskData->msg->msgAddr,rsp_content);
    FX_FREE(rsp_content);    
    return 0;
}

static int ACMSWorkProcessEventSeatAnswer(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_ACMS_seat_answer_t *pSeatAnswerData = &(pTaskData->msg->data.msg_body.data.seatAnswerData);
    char *rsp_content = NULL;
    ACMSCallInitatorApiCallout *pApiCalloutData = &(pACMSControl->callData->data.apiCalloutData);

    if( pACMSControl->state == ACC_STATE_SelfCallin )
    {
        /* 3s 内请求有效，否则则重复操作 */
        if(pApiCalloutData->requestTime+3 >= time(NULL))
        {        
            ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_REPEAT_OPERATE, NULL, &rsp_content);
            goto on_return;    
        }
    
        pApiCalloutData->requestTime = time(NULL);
        FX_strncpy(pApiCalloutData->requestRAMSAddr, pTaskData->msg->msgAddr, sizeof(pApiCalloutData->requestRAMSAddr));
        FX_strncpy(pApiCalloutData->requestUuid, pSeatAnswerData->request_uuid, sizeof(pApiCalloutData->requestUuid));

        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_call_control, "answer");
        return 0;
    }
    else
    {    
        ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_ANSWER_NO_INCALLQUERY, NULL, &rsp_content);
    }

on_return:
    ACMSSendToRAMS(pACMSControl,pSeatAnswerData->request_uuid,pTaskData->msg->msgAddr,rsp_content);
    FX_FREE(rsp_content);    
    return 0;
}

static int ACMSWorkProcessEventSeatHangup(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_ACMS_seat_hangup_t *pSeatHangupData = &(pTaskData->msg->data.msg_body.data.seatHangupData);
    char *rsp_content = NULL;
    ACMSCallInitatorApiCallout *pApiCalloutData = &(pACMSControl->callData->data.apiCalloutData);

    if( pACMSControl->state >= ACC_STATE_CallLock &&
        pACMSControl->state <= ACC_STATE_InCall )
    {
        /* 3s 内请求有效，否则则重复操作 */
        if(pApiCalloutData->requestTime+3 >= time(NULL))
        {        
            ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_REPEAT_OPERATE, NULL, &rsp_content);
            goto on_return;    
        }
        
        pApiCalloutData->requestTime = time(NULL);
        FX_strncpy(pApiCalloutData->requestRAMSAddr, pTaskData->msg->msgAddr, sizeof(pApiCalloutData->requestRAMSAddr));
        FX_strncpy(pApiCalloutData->requestUuid, pSeatHangupData->request_uuid, sizeof(pApiCalloutData->requestUuid));
    
        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_call_control, "hangup");
        return 0;
    }
    else
    {    
        ACMSJsonResponseWithoutBody(HTTP_API_RESPONSE_CODE_HANGUP_CALL_NOT_EXIST, NULL, &rsp_content);
    }

on_return:
    ACMSSendToRAMS(pACMSControl,pSeatHangupData->request_uuid,pTaskData->msg->msgAddr,rsp_content);
    FX_FREE(rsp_content);    
    return 0;
}

static int ACMSWorkProcessEventSeatCalloutCallin(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    if( ACC_STATE_Free == ACMSCommonGetAccountState(pACMSControl) )
    {    
        // 普通sip客户端外呼

        // 设置坐席状态为锁定
        ACMSSetAccountState(pACMSControl, ACC_STATE_CallLock);
        
        pACMSControl->callData = FX_MALLOC(ACMSCallData);
        FX_MEMSET(pACMSControl->callData, 0x0);
        
        ACMSCallInitatorSipCallout *pSipCalloutData = &(pACMSControl->callData->data.sipCalloutData);
        pACMSControl->callData->callInitiator = ACMS_CALL_INITIATOR_SIP_CALLOUT;
        FX_create_session_id(CCMS_SESSION_SCENCE_CALLOUT, pACMSControl->eid, 
        pACMSControl->callData->sessionId, sizeof(pACMSControl->callData->sessionId));
        FX_strncpy(pSipCalloutData->called,pTaskData->msg->data.msg_body.data.calloutCallinData.called,sizeof(pSipCalloutData->called));
        FX_strncpy(pSipCalloutData->calloutCallinCIMSMqAddr,pTaskData->msg->msgAddr,sizeof(pSipCalloutData->calloutCallinCIMSMqAddr));
        FX_strncpy(pSipCalloutData->calloutCallinSessionId,pTaskData->msg->data.msg_body.data.calloutCallinData.session_id,sizeof(pSipCalloutData->calloutCallinSessionId));

        // 通知 CCMS 外呼请求
        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_callout, NULL);
        return 0;
    }
    else
    {
        int rsp_code = 404;

        if( NULL == pACMSControl->callData )
        {
            pACMSControl->callData = FX_MALLOC(ACMSCallData);
        }
        
        ACMSCallInitatorSipCallout *pSipCalloutData = &(pACMSControl->callData->data.sipCalloutData);
        FX_strncpy(pSipCalloutData->calloutCallinCIMSMqAddr,pTaskData->msg->msgAddr,sizeof(pSipCalloutData->calloutCallinCIMSMqAddr));
        FX_strncpy(pSipCalloutData->calloutCallinSessionId,pTaskData->msg->data.msg_body.data.calloutCallinData.session_id,
                   sizeof(pSipCalloutData->calloutCallinSessionId));
        // 响应呼出设备呼入请求
        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CIMS_callout_callin_rsp, &(rsp_code));
        FX_FREE(pACMSControl->callData);
        return -1;
    }
}

static int ACMSWorkProcessEventSeatCalloutCallinCancel(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_call_control, "hangup");
    return 0;
}

static int ACMSWorkProcessEventSeatCalloutRsp(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_ACMS_callout_rsp_t *pCalloutRspData = &(pTaskData->msg->data.msg_body.data.calloutRspData);        

    FX_strncpy(pACMSControl->callData->CCMSMqAddr,pTaskData->msg->msgAddr,sizeof(pACMSControl->callData->CCMSMqAddr));

    if(pACMSControl->callData->callInitiator == ACMS_CALL_INITIATOR_SIP_CALLOUT)
    {
        // 响应呼出设备呼入请求
        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CIMS_callout_callin_rsp, &(pCalloutRspData->rsp_code));
        return 0;
    }
    else
    {
        char *rsp_content = NULL;

        ACMSJsonResponseWithSessionId(pCalloutRspData->rsp_code, pACMSControl->callData->sessionId, &rsp_content);

        if( 0 != pCalloutRspData->rsp_code)
        {
            ACMSSetAccountState(pACMSControl, ACC_STATE_Free); 
        }
       
        pACMSControl->callData->data.apiCalloutData.requestTime = 0;
        ACMSSendToRAMS(pACMSControl,pACMSControl->callData->data.apiCalloutData.requestUuid,
                       pACMSControl->callData->data.apiCalloutData.requestRAMSAddr,rsp_content);
        FX_FREE(rsp_content);    
        return 0;
    }
}

static int ACMSWorkProcessEventSeatCallControlRsp(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    char *rsp_content = NULL;
    FX_MSG_TYPE_TO_ACMS_callcontrol_rsp_t *pCallControlRspData = &(pTaskData->msg->data.msg_body.data.callControlRspData);        

    if(pACMSControl->callData->callInitiator == ACMS_CALL_INITIATOR_SIP_CALLOUT)
    {
        ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
    }
    else
    {
        ACMSJsonResponseWithoutBody(pCallControlRspData->rsp_code, NULL, &rsp_content);

        pACMSControl->callData->data.apiCalloutData.requestTime = 0;
        ACMSSendToRAMS(pACMSControl,pACMSControl->callData->data.apiCalloutData.requestUuid,
                       pACMSControl->callData->data.apiCalloutData.requestRAMSAddr,rsp_content);
        FX_FREE(rsp_content);    
        return 0;
    }
}

static int ACMSWorkProcessEventStateNotify(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_ACMS_state_notify_t *pStateNotify = &(pTaskData->msg->data.msg_body.data.stateNotifyData);        

    ACMSCommonSetAccIndex(pACMSControl, pStateNotify->acc_index);

    if(!strcmp(pStateNotify->callState, "calling"))
    {
        ACMSSetAccountState(pACMSControl, ACC_STATE_SelfCallout);
    }
    else if(!strcmp(pStateNotify->callState, "ring"))
    {
        ACMSSetAccountState(pACMSControl, ACC_STATE_SelfRing);
    }
    else if(!strcmp(pStateNotify->callState, "answer"))
    {
        ACMSSetAccountState(pACMSControl, ACC_STATE_SelfAnswer);
    }
    else if(!strcmp(pStateNotify->callState, "disconnect"))
    {
        ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
    }
    else if(!strcmp(pStateNotify->callState, "incoming"))
    {
        ACMSSetAccountState(pACMSControl, ACC_STATE_SelfCallin);
    }
    else
    {
        return -1;
    }
    return 0;
}

static int ACMSWorkProcessEventCalledStateNotify(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_ACMS_called_state_notify_t *pStateNotify = &(pTaskData->msg->data.msg_body.data.calledStateNotifyData);        

    if(!strcmp(pStateNotify->callState, "ring"))
    {
        ACMSSetAccountState(pACMSControl, ACC_STATE_CalledRing);
    }
    else if(!strcmp(pStateNotify->callState, "answer"))
    {
        ACMSSetAccountState(pACMSControl, ACC_STATE_CalledAnswer);
    }
    else if(!strcmp(pStateNotify->callState, "disconnect"))
    {
        ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
    }
    else
    {
        return -1;
    }    
    return 0;
}

static int ACMSWorkProcessEventInternelInCall(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    ACMSSetAccountState(pACMSControl, ACC_STATE_InCall);
    return 0;
}

static int ACMSWorkProcessEventCallinAccount(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    if( !ACMSSetAccountState(pACMSControl, ACC_STATE_CallLock))
    {
        ACMSCoreData    *gCoreData = ACMSCoreDataGet();
        
        pACMSControl->callData = FX_MALLOC(ACMSCallData);
        FX_MEMSET(pACMSControl->callData, 0x0);
        pACMSControl->callData->callInitiator = ACMS_CALL_INITIATOR_CALLIN;
        FX_strncpy(pACMSControl->callData->sessionId,pTaskData->msg->data.msg_body.data.callinAccountData.session_id,
                   sizeof(pACMSControl->callData->sessionId));
        FX_strncpy(pACMSControl->callData->CCMSMqAddr,pTaskData->msg->msgAddr,
                   sizeof(pACMSControl->callData->CCMSMqAddr));

        //响应成功
        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_callin_account_rsp, &g_rsp_code[FX_RESPONSE_CODE_NO_ERROR].rsp_code);
    }
    else
    {
        int state = ACMSCommonGetAccountState(pACMSControl);

        switch(state)
        {
            case ACC_STATE_Offline:
            {
                // 响应失败
                ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_callin_account_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLEE_OFFLINE].rsp_code);
                break;
            }
            case ACC_STATE_Onbusy:
            {
                // 响应失败
                ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_callin_account_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLEE_BUSY].rsp_code);
                break;
            }
            case ACC_STATE_InEval:
            {
                // 响应失败
                ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_callin_account_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLEE_INEVAL].rsp_code);
                break;
            }
            default:
            {
                // 响应失败
                ACMSSendMsg(pACMSControl, FX_MSG_TYPE_TO_CCMS_callin_account_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLEE_INCALL].rsp_code);
                break;
            }
        }
    }
    
    return 0;
}

static int ACMSWorkProcessEventCallinAccountCancel(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    return ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
}

static int ACMSWorkProcessEventGroupLoad(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_GCMS_TO_ACMS_group_load_t *pGroupLoadData = &pTaskData->msg->data.msg_body.data.groupLoadData;
    ACMSGroupData *pGroupData = &(pACMSControl->groupData);
    int i = 0;
    
    for(;i<MAX_BUF_LENGTH_256;i++)
    {
        if( TRUE == pGroupData->groupIdData[i].useful && 
            0 == strcmp(pGroupData->groupIdData[i].groupId, pGroupLoadData->groupId))
        {
            return 0;
        }
    }

    for(i=0;i<MAX_BUF_LENGTH_256;i++)
    {
        if( FALSE == pGroupData->groupIdData[i].useful)
        {    
            Fx_strncpy(pGroupData->groupIdData[i].GCMSMqAddr, pTaskData->msg->msgAddr, sizeof(pGroupData->groupIdData[i].GCMSMqAddr));
            Fx_strncpy(pGroupData->groupIdData[i].groupId, pGroupLoadData->groupId, sizeof(pGroupData->groupIdData[i].groupId));
            pGroupData->groupIdData[i].useful = TRUE;    
            ACMSSendMsg(pACMSControl, FX_MSG_TYPE_ACMS_TO_GCMS_acc_state, &(pGroupData->groupIdData[i]));
            return 0;
        }
    }

    return 0;
}

static int ACMSWorkProcessEventLockQuery(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_GCMS_TO_ACMS_lock_query_t *pLockQueryData = &pTaskData->msg->data.msg_body.data.lockQueryData;
    
    if( ACC_STATE_Free == ACMSCommonGetAccountState(pACMSControl) )
    {
        FX_MSG_TYPE_ACMS_TO_GCMS_lock_result_t lockResult;

        memset(&lockResult, 0x0, sizeof(FX_MSG_TYPE_ACMS_TO_GCMS_lock_result_t));
        Fx_strncpy(lockResult.groupId, pLockQueryData->groupId, sizeof(lockResult.groupId));        
        Fx_strncpy(lockResult.GCMSMqAddr, pTaskData->msg->msgAddr, sizeof(lockResult.GCMSMqAddr));        
        Fx_strncpy(lockResult.number, pACMSControl->number, sizeof(lockResult.number));
        lockResult.resultCode = 0;
        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_ACMS_TO_GCMS_lock_result, &lockResult);
    
        pACMSControl->callData = FX_MALLOC(ACMSCallData);
        FX_MEMSET(pACMSControl->callData, 0x0);
        pACMSControl->callData->callInitiator = ACMS_CALL_INITIATOR_CALLIN;
        FX_strncpy(pACMSControl->callData->sessionId, pLockQueryData->sessionId, sizeof(pACMSControl->callData->sessionId));

        // 设置坐席状态为锁定
        ACMSSetAccountState(pACMSControl, ACC_STATE_CallLock);
    }
    else
    {
        FX_MSG_TYPE_ACMS_TO_GCMS_lock_result_t lockResult;

        memset(&lockResult, 0x0, sizeof(FX_MSG_TYPE_ACMS_TO_GCMS_lock_result_t));
        Fx_strncpy(lockResult.groupId, pLockQueryData->groupId, sizeof(lockResult.groupId));        
        Fx_strncpy(lockResult.number, pACMSControl->number, sizeof(lockResult.number));
        lockResult.resultCode = 1;
        ACMSSendMsg(pACMSControl, FX_MSG_TYPE_ACMS_TO_GCMS_lock_result, &lockResult);
    }
    
    return 0;
}

static int ACMSWorkProcessEventUnlockQuery(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_GCMS_TO_ACMS_unlock_query_t *pUnlockQueryData = &pTaskData->msg->data.msg_body.data.unlockQueryData;

    if( ACC_STATE_CallLock == ACMSCommonGetAccountState(pACMSControl) )
    {
        if( 0 == strcmp(pACMSControl->callData->sessionId,pUnlockQueryData->sessionId))
        {
            // 设置坐席状态为空闲
            ACMSSetAccountState(pACMSControl, ACC_STATE_Free);          
        }
    }
    return 0;
}

static int ACMSWorkProcessEventGroupUnload(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_GCMS_TO_ACMS_group_unload_t *pGroupUnloadData = &pTaskData->msg->data.msg_body.data.groupUnloadData;
    ACMSGroupData *pGroupData = &(pACMSControl->groupData);
    int i = 0;
    
    for(;i<MAX_BUF_LENGTH_256;i++)
    {
        if( TRUE == pGroupData->groupIdData[i].useful && 
            0 == strcmp(pGroupData->groupIdData[i].groupId, pGroupUnloadData->groupId))
        {
            memset(&pGroupData->groupIdData[i], 0x0, sizeof(ACMSGroupIdData));
            return 0;
        }
    }
    return 0;
}

static int  ACMSWorkProcessEventHashTimeout(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    if(pACMSControl->state == ACC_STATE_Offline)
    {
        ACMSCommonReleaseCheck(pACMSControl);
    }
    return 0;
}

int ACMSWorkProcess(ACMSControl *pACMSControl, fx_task_data_t *pTaskData)
{
    FxLog(LOG_LEVEL_DEBUG, pTaskData->msgKey, 
          "WorkProcess: taskType:%d event:%d ...", 
          pTaskData->taskType,pTaskData->event);
    
    switch(pTaskData->event)
    {
        case ACMS_EVENT_ACCOUNT_REGS:
            return ACMSWorkProcessEventAccountRegs(pACMSControl, pTaskData);
        case ACMS_EVENT_ACCOUNT_UNREGS:
            return ACMSWorkProcessEventAccountUnRegs(pACMSControl, pTaskData);
        case ACMS_EVENT_ACCOUNT_REGS_EXPIRES_TIMEOUT: 
            return ACMSWorkProcessEventAccountRegsTimeout(pACMSControl, pTaskData);
        case ACMS_EVENT_SIPPHONE_REGS:
            return ACMSWorkProcessEventSipPhoneRegs(pACMSControl, pTaskData);
        case ACMS_EVENT_SIPPHONE_UNREGS:
            return ACMSWorkProcessEventSipPhoneUnRegs(pACMSControl, pTaskData);
        case ACMS_EVENT_SIPPHONE_REGS_EXPIRES_TIMEOUT:
            return ACMSWorkProcessEventSipPhoneRegsTimeout(pACMSControl, pTaskData);

        case ACMS_EVENT_API_staffControl:
            return ACMSWorkProcessEventApiStaffControl(pACMSControl, pTaskData);
            
        case ACMS_EVENT_API_staffCallout:
            return ACMSWorkProcessEventApiStaffCallout(pACMSControl, pTaskData);

        case ACMS_EVENT_API_staffHangup:
            return ACMSWorkProcessEventApiStaffHangup(pACMSControl, pTaskData);

        case ACMS_EVENT_API_staffAnswer:
            return ACMSWorkProcessEventSeatAnswer(pACMSControl, pTaskData);
        case ACMS_EVENT_API_staffRefuse:
            return ACMSWorkProcessEventSeatHangup(pACMSControl, pTaskData);


        case ACMS_EVENT_SEAT_CALLOUT_CALLIN:
            return ACMSWorkProcessEventSeatCalloutCallin(pACMSControl, pTaskData);
        case ACMS_EVENT_SEAT_CALLOUT_CALLIN_CANCEL:  
            return ACMSWorkProcessEventSeatCalloutCallinCancel(pACMSControl, pTaskData);

        case ACMS_EVENT_CALLIN_ACCOUNT:
            return ACMSWorkProcessEventCallinAccount(pACMSControl, pTaskData); 
        case ACMS_EVENT_CALLIN_ACCOUNT_CANCEL:  
            return ACMSWorkProcessEventCallinAccountCancel(pACMSControl, pTaskData); 

        
        case ACMS_EVENT_SEAT_CALLOUT_RSP:  
            return ACMSWorkProcessEventSeatCalloutRsp(pACMSControl, pTaskData);
        case ACMS_EVENT_SEAT_CALLCONTROL_RSP:  
            return ACMSWorkProcessEventSeatCallControlRsp(pACMSControl, pTaskData);
      
        case ACMS_EVENT_STATE_NOTIFY:
            return ACMSWorkProcessEventStateNotify(pACMSControl, pTaskData);
        case ACMS_EVENT_CALLED_STATE_NOTIFY:
            return ACMSWorkProcessEventCalledStateNotify(pACMSControl, pTaskData);  
            

            
        case ACMS_EVENT_INT_IN_CALL:
            return ACMSWorkProcessEventInternelInCall(pACMSControl, pTaskData); 
        case ACMS_EVENT_HASH_TIMEOUT:
            return ACMSWorkProcessEventHashTimeout(pACMSControl, pTaskData); 
        case ACMS_EVENT_ACCOUNT_STATE_TIMEOUT:
            return;

        case ACMS_EVENT_GROUP_LOAD:
            return ACMSWorkProcessEventGroupLoad(pACMSControl, pTaskData);
        case ACMS_EVENT_LOCK_QUERY:        
            return ACMSWorkProcessEventLockQuery(pACMSControl, pTaskData);
        case ACMS_EVENT_UNLOCK_QUERY:
            return ACMSWorkProcessEventUnlockQuery(pACMSControl, pTaskData);
        case ACMS_EVENT_GROUP_UNLOAD:        
            return ACMSWorkProcessEventGroupUnload(pACMSControl, pTaskData);
    }
    return 0;
}
