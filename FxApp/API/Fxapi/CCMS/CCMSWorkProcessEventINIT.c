
#include "CCMSWorkProcessEventINIT.h"
#include "PhoneNumberType.h"
#include "CCMSCommon.h"

int CCMSWorkProcessEventInit_CL_CI(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    DB_EXTERNAL_NUMBER *pDbExternalNumber = NULL;
    int count = 0;
    CCMSChannelUa *pCustomer = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_CallinCustomer, pTaskData);

    CCMSSetAccountState(pCCMSControl, pCustomer, CCMS_CHANNEL_UA_STATE_INCOMING);

    // 根据网关name， 根据网关查找对应的企业等信息    
    DbAccessExternalNumberGetByName(pTaskData->msg->data.msg_body.data.fsCallStateData.destinationNumber, &pDbExternalNumber, &count);

    CCMSCommonSetSessionScene(pCCMSControl,CCMS_SESSION_SCENCE_CALLIN);

    if(pDbExternalNumber == NULL)
    {
        FxLog(LOG_LEVEL_ERROR, pCCMSControl->sessionId, "gateway name:%s is not find, failed.", 
              pTaskData->msg->data.msg_body.data.fsCallStateData.destinationNumber);
        CCMSSetUaCallReason(pCustomer, CALL_REASON_CUSTOMER_CALLIN_FAILED, 0);
        CCMSSetAccountState(pCCMSControl, pCustomer, CCMS_CHANNEL_UA_STATE_CALLED);
        return -1;
    }    

    // 初始化customer 根据外线表
    pCCMSControl->seid = pDbExternalNumber->seid;
    pCCMSControl->eid  = pDbExternalNumber->eid; 
    FX_strncpy(pCustomer->gwNumber, pDbExternalNumber->pub_number, sizeof(pCustomer->gwNumber));
    pCustomer->flow_id = pDbExternalNumber->ivr_flow_id;

    FX_FREE(pDbExternalNumber);

    CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_CIPH);
    return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_CI_IP, NULL);
}

int CCMSWorkProcessEventInit_SM_CO(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_CCMS_callout_t *pCalloutData = &(pTaskData->msg->data.msg_body.data.calloutData);
    CCMSChannelUa *caller = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_Account_Caller, pTaskData);

    CCMSSetAccountState(pCCMSControl, caller, CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY);

    char customerNumber[MAX_BUF_LENGTH_32] = {0};
    int numberType = PhoneNumberType(pCalloutData->calloutNumber, customerNumber);
    if(numberType >= PHONE_NUMBER_TYPE_MOBILE && numberType < PHONE_NUMBER_TYPE_MAYBE_LOCAL_FIXED)
    {
        /* 呼叫外线号码 */

        FxLog(LOG_LEVEL_DEBUG, pCCMSControl->sessionId, "customerNumber:%s number type=%d", customerNumber, numberType);
        CCMSChannelUa *pCustomer = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_CalloutCustomer, customerNumber);

        CCMSCommonSetSessionScene(pCCMSControl,CCMS_SESSION_SCENCE_CALLOUT);

        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COPH);
        return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IP, NULL);
    }
    else
    { 
        DB_FX_ACCOUNT dbAccount;
        
        memset(&dbAccount, 0x0, sizeof(DB_FX_ACCOUNT));
        dbAccount.seid = pCCMSControl->seid;
        dbAccount.eid = pCCMSControl->eid;
        FX_strncpy(dbAccount.number, pCalloutData->calloutNumber, sizeof(dbAccount.number));
        if(!DbAccessAccountReadByNumber(&dbAccount))
        {
            /* 呼叫内线分机 */
            CCMSCommonSetSessionScene(pCCMSControl,CCMS_SESSION_SCENCE_CALLINTER);
            CCMSChannelUa *pCallee = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_Account_Callee, &dbAccount);

            if(dbAccount.disabled)
            {
                FxLog(LOG_LEVEL_ERROR, pCCMSControl->sessionId, "account:%s is disable, failed.", pCallee->channelNumber);  

                // 响应呼出请求
                CCMSSendMsg(pCCMSControl, caller, FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLEE_DISABLED].rsp_code);
                
                // 被叫账号 已经停用
                CCMSSetUaCallReason(pCallee, CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_DISABLE);       
                CCMSSetAccountState(pCCMSControl, caller, CCMS_CHANNEL_UA_STATE_CALLED);
                return -1;
            }
            
            CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COPH);
            return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IP, NULL);
        }
        else
        {
            /* 呼叫的号码错误 */
        
            CCMSChannelUa *pCustomer = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_CalloutCustomer, NULL);
        
            CCMSCommonSetSessionScene(pCCMSControl,CCMS_SESSION_SCENCE_CALLOUT);
            FX_strncpy(pCustomer->channelNumber, pCalloutData->calloutNumber, sizeof(pCustomer->channelNumber));
       
            FxLog(LOG_LEVEL_ERROR, pCCMSControl->sessionId, "customerNumber:%s number type=%d is illegal, failed.", customerNumber, numberType);  

            // 响应呼出请求
            CCMSSendMsg(pCCMSControl, caller, FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLOUT_NUMBER_ILLEGAL].rsp_code);

            // 被叫号码非法
            CCMSSetUaCallReason(pCustomer, CALL_REASON_CUSTOMER_CALL_FAILED, CALL_DETAIL_REASON_CUSTOMER_NUMBER_ILLEGAL);       
            CCMSSetAccountState(pCCMSControl, caller, CCMS_CHANNEL_UA_STATE_CALLED);
            return -1;
        }   
    }
}

int CCMSWorkProcessEventInit_AI_CO(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FX_MSG_TYPE_TO_CCMS_callout_t *pCalloutData = &(pTaskData->msg->data.msg_body.data.calloutData);
    CCMSChannelUa *caller = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_Account_Robot, NULL);

    FX_strncpy(caller->data.accountData.ACMSMqAddr, pTaskData->msg->msgAddr, sizeof(caller->data.accountData.ACMSMqAddr));

    snprintf(caller->channelNumber,sizeof(caller->channelNumber),"%s",strstr(pCalloutData->acc_number,"_")+1);

    char customerNumber[MAX_BUF_LENGTH_32] = {0};
    int numberType = PhoneNumberType(pCalloutData->calloutNumber, customerNumber);
    if(numberType >= PHONE_NUMBER_TYPE_MOBILE && numberType < PHONE_NUMBER_TYPE_MAYBE_LOCAL_FIXED)
    {
        FxLog(LOG_LEVEL_DEBUG, pCCMSControl->sessionId, "customerNumber:%s number type=%d", customerNumber, numberType);  
        CCMSCommonSetSessionScene(pCCMSControl,CCMS_SESSION_SCENCE_CALLOUT);
        CCMSChannelUa *pCustomer = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_CalloutCustomer, customerNumber);

        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COPH);
        return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_AI_IP, NULL);
    }
    else
    {
        DB_FX_ACCOUNT dbAccount;
        
        memset(&dbAccount, 0x0, sizeof(DB_FX_ACCOUNT));
        dbAccount.seid = pCCMSControl->seid;
        dbAccount.eid = pCCMSControl->eid;
        FX_strncpy(dbAccount.number, pCalloutData->calloutNumber, sizeof(dbAccount.number));
        if(!DbAccessAccountReadByNumber(&dbAccount))
        {
            CCMSCommonSetSessionScene(pCCMSControl,CCMS_SESSION_SCENCE_CALLINTER);
            CCMSChannelUa *pCallee = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_Account_Callee, &dbAccount);

            if(dbAccount.disabled)
            {
                FxLog(LOG_LEVEL_ERROR, pCCMSControl->sessionId, "account:%s is disable, failed.", pCallee->channelNumber);  
                
                // 被叫账号 已经停用
                CCMSSetUaCallReason(pCallee,CALL_REASON_ACCOUNT_CALL_FAILED, CALL_DETAIL_REASON_ACCOUNT_DISABLE);       
                CCMSSetAccountState(pCCMSControl, caller, CCMS_CHANNEL_UA_STATE_CALLED);
                return -1;
            }
            
            CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COPH);
            return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_AI_IP, NULL);
        }
        else
        {
            CCMSCommonSetSessionScene(pCCMSControl,CCMS_SESSION_SCENCE_CALLOUT);
            CCMSChannelUa *pCustomer = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_CalloutCustomer, NULL);
            FX_strncpy(pCustomer->channelNumber, pCalloutData->calloutNumber, sizeof(pCustomer->channelNumber));
       
            FxLog(LOG_LEVEL_ERROR, pCCMSControl->sessionId, "customerNumber:%s number type=%d is illegal, failed.", customerNumber, numberType);  

            // 响应呼出请求
            CCMSSendMsg(pCCMSControl, caller, FX_MSG_TYPE_TO_ACMS_callout_rsp, &g_rsp_code[FX_RESPONSE_CODE_CALLOUT_NUMBER_ILLEGAL].rsp_code);

            // 被叫号码非法
            CCMSSetUaCallReason(pCustomer,CALL_REASON_CUSTOMER_CALL_FAILED, CALL_DETAIL_REASON_CUSTOMER_NUMBER_ILLEGAL);       
            CCMSSetAccountState(pCCMSControl, caller, CCMS_CHANNEL_UA_STATE_CALLED);
            return -1;
        }
    }
}

