#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSWorkProcessEventCOPH.h"

int CCMSWorkProcessEventCOPH_SL_IP(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    if(CCMS_SESSION_SCENCE_CALLOUT == CCMSCommonGetSessionScene(pCCMSControl)) // 呼叫外线
    {
        //1. 检查坐席外呼权限 (内拨、本地、本省、全国)

        // 2. a. 企业呼叫总时长       b.坐席呼叫时长

        // 3. 企业并发限制
        
        // 4. 黑白名单检查

        //防骚扰检查

        /*
         * 获取直线gateway方式：
         
        
         * 获取总机gateway方式：(获取公共号码) seid、eid、 session_id、callindex
         *   start transaction
             // 1. 获取可用网关表
             select id,name,number,max_concurrency from fx_gateway where seid and eid and type=0 and status=0 and disabled=0 and is_allow_outcall=1
                                        and gw_state=1 and gw_state_timestamp>unix_timestamp(now())
                                        and ((restrict_type=0 and restrict_count<%d and restrict_timestamp=unix_timestamp(date(now()))) ||
                                            (restrict_type=0 and %d>0 and restrict_timestamp<>unix_timestamp(date(now()))) ||
                                            (restrict_type=1 and restrict_count<restrict_number and restrict_timestamp=unix_timestamp(date(now()))) ||
                                            (restrict_type=1 and restrict_number>0 and restrict_timestamp<>unix_timestamp(date(now()))) ||
                                            (restrict_type=2)) ;
                                            
             // 2. 获取网关并发数表 超时时间60s ，刷新时间20s
             select gwid,count(id) from fx_gateway_concurrency where seid and eid and call_timeout_timestamp>unix_timestamp(now()) group by gwid;

             // 3. 排除并发数超过的网关
             for(i= 0, i < gatewatemaxcount;i ++)
             {
               for(j= 0; j <concurrencymaxcount;j++)
             }

             // 4. 随机获取总机号码、顺序获取总机

             // 5. update fx_gateway set restrict_count=restrict_count+1 where seid and eid and name and restrict_timestamp=unix_timestamp(date(now()))
                   if(update 不成功)
                   {
                       update fx_gateway set restrict_count=restrict_count+1,restrict_timestamp=unix_timestamp(date(now())) where seid and eid and name
                   }

             // 6. insert into fx_gateway_concurrency(seid, eid, gwid, session_id, call_index, call_timeout_timestamp)
             commint      
        */
        CCMSChannelUa *pCustomer = CCMSCommonCalleeGet(pCCMSControl);

        int ret = CCMSCommonUaRuleGet(pCCMSControl, pCustomer);
        if( 0 != ret )
        {
            // 9999 加上具体的原因
            CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLEE_OFFLINE].rsp_code);
            
            CCMSSetUaCallReason(pCustomer, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_OFFLINE);
            CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLED);
            return -1;
        }

        // 响应呼出请求 （成功响应）
        CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_NO_ERROR].rsp_code);

        // 主叫状态 切换到外呼响应
        CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY_RSP);
    }
    else                                                                         // 呼叫内线
    {
        CCMSChannelUa *pCallee = CCMSCommonCalleeGet(pCCMSControl);
        int state = 0;
    
        // 检查坐席状态
        DbAccessAccountRealtimeStateRead(pCCMSControl->seid,pCCMSControl->eid,pCallee->data.accountData.account_uid, &state);

        switch(state)
        {
            case ACC_STATE_Offline:
            {                
                // 响应呼出请求
                CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLEE_OFFLINE].rsp_code);
        
                CCMSSetUaCallReason(pCallee, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_OFFLINE);
                CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLED);
                return -1;
            }
            case ACC_STATE_Free:
            {
                break;
            }
            case ACC_STATE_Online:
            case ACC_STATE_Onbusy:
            case ACC_STATE_InEval:
            {
                // 响应呼出请求
                CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLEE_BUSY].rsp_code);
            
                CCMSSetUaCallReason(pCallee, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_BUSY);
                CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLED);
                return -1;
            }
            default:
            {
                // 响应呼出请求
                CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLEE_BUSY].rsp_code);
            
                CCMSSetUaCallReason(pCallee, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_BUSY);
                CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLED);
                return -1;
            }
        }

        // 响应呼出请求 （成功响应）
        CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_NO_ERROR].rsp_code);

        // 主叫状态 切换到外呼响应
        CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY_RSP);
    }

#if 0
    CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COCB);
    return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IB, NULL);    
#endif
    return 0;
}

int CCMSWorkProcessEventCOPH_AI_IP(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    if(CCMS_SESSION_SCENCE_CALLOUT == CCMSCommonGetSessionScene(pCCMSControl)) // 呼叫外线
    {
        //1. 检查坐席外呼权限 (内拨、本地、本省、全国)

        // 2. a. 企业呼叫总时长        b.坐席呼叫时长

        // 3. 企业并发限制
        
        // 4. 黑白名单检查

        //防骚扰检查


        CCMSChannelUa *pCustomer = CCMSCommonCalleeGet(pCCMSControl);

        int ret = CCMSCommonUaRuleGet(pCCMSControl, pCustomer);
        if( 0 != ret )
        {
            // 9999 加上具体的原因
            CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLEE_OFFLINE].rsp_code);
            
            CCMSSetUaCallReason(pCustomer, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_OFFLINE);
            CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLED);
            return -1;
        }
        
#if 0
        // 获取gateway
        CCMSChannelUa *pCustomer = CCMSCommonCalleeGet(pCCMSControl);
        snprintf(pCustomer->channelUaNumber,sizeof(pCustomer->channelUaNumber),"%s@%s", 
                 pCustomer->channelNumber,"cc-jskf02-cr-test-sp.emic.com.cn:9500");
        snprintf(pCustomer->invite_contact,sizeof(pCustomer->invite_contact),"sip:%s@%s", 
                 "g243n1065", "47.100.96.231:9996");
        snprintf(pCustomer->invite_from_uri,sizeof(pCustomer->invite_from_uri),"sip:%s@%s", 
                 "g243n1065", "47.100.96.231:9996");
        snprintf(pCustomer->invite_from_display,sizeof(pCustomer->invite_from_display), "%s", "g243n1065");
        snprintf(pCustomer->invite_route_uri,sizeof(pCustomer->invite_route_uri), "sip:%s", "47.100.96.231:9996;transport=tcp");
#endif

        // 响应呼出请求 （成功响应）
        CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_NO_ERROR].rsp_code);

        // 机器人直接进入接通阶段
        CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CONFIRM);

        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COCL);
        CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_CL_IL, NULL); 
    }
    else                                                                         // 呼叫内线
    {
        CCMSChannelUa *pCallee = CCMSCommonCalleeGet(pCCMSControl);

    
        // 检查坐席状态
        DbAccessAccountRealtimeStateRead();

        // 尝试呼入被叫，及更新被叫状态未锁定
        CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLIN_QUERY);
    }
    return 0;
}

int CCMSWorkProcessEventCOPH_SD_CO(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl); 
    FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &(pTaskData->msg->data.msg_body.data.fsCallStateData);

    FX_strncpy(caller->channelUaNumber, pFsCallStateData->msgChannelName, sizeof(caller->channelUaNumber));
    
    // 更新主叫的channel id
    FX_strncpy(caller->channelId, pFsCallStateData->msgChannelId, sizeof(caller->channelId));
    // 更新通话的mccp的地址
    FX_strncpy(pCCMSControl->MccpMqAddr, pTaskData->msg->msgAddr, sizeof(pCCMSControl->MccpMqAddr));

    // 主叫状态 切换到sip incoming
    CCMSSetAccountState(pCCMSControl, caller, CCMS_CHANNEL_UA_STATE_INCOMING);

    if(CCMS_SESSION_SCENCE_CALLOUT == CCMSCommonGetSessionScene(pCCMSControl)) // 呼叫外线
    {
        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COCL);
        return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IL, NULL);
    }
    else                                                                       // 呼叫内线
    {
        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COIN);      
        return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IN, NULL); 
    }
}

int CCMSWorkProcessEventCOPH_SM_RP(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl);
    CCMSChannelUa *called = CCMSCommonCalleeGet(pCCMSControl);

    if(FX_RESPONSE_CODE_NO_ERROR == pTaskData->msg->data.msg_body.data.callinAccountRspData.rsp_code )
    {
        snprintf(called->channelUaNumber,sizeof(called->channelUaNumber),"%s@%s", 
                 called->channelNumber,
                 pTaskData->msg->data.msg_body.data.callinAccountRspData.client_addr);
        snprintf(called->invite_contact,sizeof(called->invite_contact),"sip:%s@%s", 
                 called->ACMSMsgKey,pTaskData->msg->data.msg_body.data.callinAccountRspData.regs_route_uri+4);
        snprintf(called->invite_from_uri,sizeof(called->invite_from_uri),"sip:%s@%s", 
                 caller->channelNumber,pTaskData->msg->data.msg_body.data.callinAccountRspData.regs_route_uri+4);
        snprintf(called->invite_from_display,sizeof(called->invite_from_display),"%s", 
                 caller->channelNumber);
        snprintf(called->invite_route_uri,sizeof(called->invite_route_uri),"%s", 
                 pTaskData->msg->data.msg_body.data.callinAccountRspData.regs_route_uri);
  
        // 响应呼出请求 （成功响应）
        CCMSSendMsg(pCCMSControl, caller, FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_NO_ERROR].rsp_code);

        // 主叫状态 切换到外呼响应
        CCMSSetAccountState(pCCMSControl, caller, CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY_RSP);

        // 被叫状态切换到消息响应
        CCMSSetAccountState(pCCMSControl, called, CCMS_CHANNEL_UA_STATE_CALLIN_ANSWER);

        if(CCMS_CHANNEL_UA_TYPE_Account_Robot == caller->uaType)
        {
            // 机器人直接进入接通阶段
            CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CONFIRM);
        
            CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COIN);
            return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IN, NULL);
        }
    }
    else
    {
        // 响应呼出请求 （成功响应）
        CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_ACMS_callout_rsp, &pTaskData->msg->data.msg_body.data.callinAccountRspData.rsp_code);

        switch(pTaskData->msg->data.msg_body.data.callinAccountRspData.rsp_code)
        {
            case FX_RESPONSE_CODE_CALLEE_OFFLINE:
            {
                CCMSSetUaCallReason(called, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_OFFLINE);
                break;
            }
            case FX_RESPONSE_CODE_CALLEE_BUSY:
            case FX_RESPONSE_CODE_CALLEE_INCALL:
            case FX_RESPONSE_CODE_CALLEE_INEVAL:
            {
                CCMSSetUaCallReason(called, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_BUSY);
                break;
            }
            default:
            {
                CCMSSetUaCallReason(called, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_BUSY);
                break;
            }
        }
        CCMSSetAccountState(pCCMSControl, called, CCMS_CHANNEL_UA_STATE_CALLED);
    }
    
    return 0;
}

int CCMSWorkProcessEventCOPH_SM_CT(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_ACMS_callout_rsp, &pTaskData->msg->data.msg_body.data.callinAccountRspData.rsp_code);
    
    CCMSSetUaCallReason(CCMSCommonCalleeGet(pCCMSControl), CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_BUSY);
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCalleeGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLED);
}

int CCMSWorkProcessEventCOPH_SD_CT(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    CCMSSetUaCallReason(CCMSCommonCallerGet(pCCMSControl), CALL_REASON_ACCOUNT_BEFORE_CALL_ESTABLISHED, 0);  
    return CCMSSetAccountState(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), CCMS_CHANNEL_UA_STATE_CALLED);
}

