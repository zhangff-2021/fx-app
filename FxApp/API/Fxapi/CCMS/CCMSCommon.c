#include <string.h>
#include <stdlib.h>
#include "thread_pool.h"
#include "LogApi.h"
#include "CCMSCore.h"
#include "CCMSCommon.h"
#include "CCMSTimerProcess.h"
#include "uuid.h"
#include "AesCryptoApi.h"

char *CCMSCommonGetUuid(char *buf)
{
    uuid_t   uuid;

    // get uuid
    uuid_generate(uuid);
    uuid_unparse(uuid, buf);

#if 0
    const char *c = "89ab";
    char *p = buf;
    int n;
    for( n = 0; n < 16; ++n )
    {
        int b = rand()%255;
        switch( n )
        {
            case 6:
                sprintf(p, "4%x", b%15 );
            break;
            case 8:
                sprintf(p, "%c%x", c[rand()%strlen(c)], b%15 );
            break;
            default:
                sprintf(p, "%02x", b);
            break;
        }
 
        p += 2;
        switch( n )
        {
            case 3:
            case 5:
            case 7:
            case 9:
                *p++ = '-';
                break;
        }
    }
    *p = 0;
#endif
    return buf;
}

static call_stage_process call_stage_fun_proc[] =
{
    {CCMS_CALL_STAGE_INIT, "INIT" },
    
    {CCMS_CALL_STAGE_COPH, "COPH" },
    {CCMS_CALL_STAGE_COCB, "COCB" },
    {CCMS_CALL_STAGE_COCL, "COCL" },
    {CCMS_CALL_STAGE_COIN, "COIN" },
    {CCMS_CALL_STAGE_CIPH, "CIPH" },
    {CCMS_CALL_STAGE_CIAH, "CIAH" },
    {CCMS_CALL_STAGE_PNMU, "PNMU" },
    {CCMS_CALL_STAGE_INMU, "INMU" },
    {CCMS_CALL_STAGE_IMCI, "IMCI" },
    {CCMS_CALL_STAGE_PINC, "PINC" },
    {CCMS_CALL_STAGE_IMCA, "IMCA" },
    
    {CCMS_CALL_STAGE_ISWH, "ISWH" },
    {CCMS_CALL_STAGE_INCH, "INCH" },
    
    {CCMS_CALL_STAGE_ICTH, "ICTH" },
    
    {CCMS_CALL_STAGE_SEVL, "SEVL" },
    {CCMS_CALL_STAGE_CEND, "CEND" },
};

int CCMSCommonSetCallStage(CCMSControl *pCCMSControl, int callStage)
{
    FxLog(LOG_LEVEL_DEBUG, pCCMSControl->sessionId, 
          "SetCallStage:{%d(%s) -> %d(%s)}, Success.", 
          pCCMSControl->callStage, 
          call_stage_fun_proc[pCCMSControl->callStage].call_stage_name,
          callStage,
          call_stage_fun_proc[callStage].call_stage_name);
    pCCMSControl->callStage = callStage;
    return 0;
}

static session_scene_process session_scene_fun_proc[] =
{
    {0, "none" },
    {CCMS_SESSION_SCENCE_CALLIN,             "Callin" },
    {CCMS_SESSION_SCENCE_CALLOUT,            "Callout" },
    {CCMS_SESSION_SCENCE_CALLINTER,          "Callinter" },
    {CCMS_SESSION_SCENCE_PREDICTIVE_CALLOUT, "PredictiveCallout" },
    {CCMS_SESSION_SCENCE_PREVIEW_CALLOUT,    "PreviewCallout" },
    {CCMS_SESSION_SCENCE_MEETING,            "Meeting" },    
    {0, "none" },
    {0, "none" },
    {0, "none" },
    {CCMS_SESSION_SCENCE_TRANSFER_GROUP,     "TransferGroup" },
    {CCMS_SESSION_SCENCE_TRANSFER_ACCOUNT,   "TransferAccount" },
    {CCMS_SESSION_SCENCE_TRANSFER_OUTLINE,   "TransferOutline" },
    {CCMS_SESSION_SCENCE_MONITOR_LISTEN,     "MonitorListen" },
    {CCMS_SESSION_SCENCE_MONITOR_INSERT,     "MonitorInsert" },
    {CCMS_SESSION_SCENCE_MONITOR_BREAK,      "MonitorBreak" },
    {CCMS_SESSION_SCENCE_MONITOR_REPLACE,    "MonitorReplace" },
};

int CCMSCommonIsUaCustomer(CCMSChannelUa *pChannelUa)
{
    if(pChannelUa->uaType == CCMS_CHANNEL_UA_TYPE_CalloutCustomer ||
       pChannelUa->uaType == CCMS_CHANNEL_UA_TYPE_CallinCustomer)
    {
        return TRUE;
    }
    return FALSE;
}

int CCMSCommonSetSessionScene(CCMSControl *pCCMSControl, int sessionScene)
{
    FxLog(LOG_LEVEL_DEBUG, pCCMSControl->sessionId, 
          "SetSessionScene:{%d(%s) -> %d(%s)}, Success.", 
          pCCMSControl->sessionScene, 
          session_scene_fun_proc[pCCMSControl->sessionScene].session_scene_name,
          sessionScene,
          session_scene_fun_proc[sessionScene].session_scene_name);
    pCCMSControl->sessionScene = sessionScene;
    return 0;
}

int CCMSCommonGetSessionScene(CCMSControl *pCCMSControl)
{
    return pCCMSControl->sessionScene;
}

void CCMSCommonSetCallReason(CCMSChannelUa *pChannelUa, int callReason, int callDetailReason, const char *function)
{
    if(!pChannelUa->callReason)
    {    
        FxLog(LOG_LEVEL_DEBUG, pChannelUa->sessionId,"SetCallReason: %s %d %s callReason:%d callDetailReason:%d.\n",
        function,
        pChannelUa->uaIndex, 
        pChannelUa->channelNumber, 
        callReason, callDetailReason);
        pChannelUa->callReason = callReason;
        pChannelUa->callDetailReason = callDetailReason;
    }
}

CCMSChannelUa *CCMSCommonCallerGet(CCMSControl *pCCMSControl)
{
    return pCCMSControl->ua[0];
}

CCMSChannelUa *CCMSCommonCalleeGet(CCMSControl *pCCMSControl)
{
    return pCCMSControl->ua[1];
}

/* ªÒ»°ua list◊Ó∫Ûµƒua */
CCMSChannelUa *CCMSCommonLastUaGet(CCMSControl *pCCMSControl)
{
    return pCCMSControl->ua[pCCMSControl->uaCnt-1];
}

CCMSChannelUa *CCMSCommonUaGetByIndex(CCMSControl *pCCMSControl, int index)
{
    return pCCMSControl->ua[index];
}

CCMSChannelUa *CCMSCommonCalleeGetByUuid(CCMSControl *pCCMSControl, char *msgChannelId)
{
    int i = 0;
    for(; i<pCCMSControl->uaCnt; i++)
    {
        FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, 
              "getCalleeByUuid %d %s : %s, return.\n", 
              i, pCCMSControl->ua[i]->channelId,msgChannelId);
        if( 0 == strcmp(pCCMSControl->ua[i]->channelId, msgChannelId))
        {
            return pCCMSControl->ua[i];
        }
    }
    FxLog(LOG_LEVEL_ERROR, pCCMSControl->sessionId,"getCalleeByUuid return NULL.\n");
    return NULL;
}

/*
*  Ëé∑ÂèñÂùêÂ∏≠Ê®°Âºè
*/
int CCMSCommonUaModeGet(CCMSChannelUa *ua)
{
    if(ua->uaType != CCMS_CHANNEL_UA_TYPE_CallinCustomer &&
       ua->uaType != CCMS_CHANNEL_UA_TYPE_CalloutCustomer)
    {
        return ua->data.accountData.mode;
    }
    return -1;
}

/*
* ÈáçË¶ÅÂáΩÊï∞
*/
int CCMSCommonUaRuleGet(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{
    switch(ua->uaType)
    {
        case CCMS_CHANNEL_UA_TYPE_CalloutCustomer:
        {
            DB_COMMON_CONFIG *config = NULL;
            int config_count = 0;
            
            DbAccessTransactionGatewayGet(pCCMSControl->seid, pCCMSControl->eid, 100, pCCMSControl->sessionId, 
                                          ua->uaIndex, &(ua->gwid), ua->gwName, ua->gwNumber);
            if(ua->gwid == 0)
            {
                FxLog(LOG_LEVEL_DEBUG, pCCMSControl->sessionId,"UaRuleGet: find not gateway.");
                return -1;
            }

            FxLog(LOG_LEVEL_DEBUG, pCCMSControl->sessionId,"UaRuleGet: gwid=%lu, gwName=%s, gwNumber=%s.", ua->gwid, ua->gwName, ua->gwNumber);

            config_count = 4;
            config = (DB_COMMON_CONFIG *)FxMalloc(config_count*sizeof(DB_COMMON_CONFIG));
            memset(config, 0x0, config_count*sizeof(DB_COMMON_CONFIG));
            FX_strncpy(config[0].key, "from_user", sizeof(config[0].key));
            FX_strncpy(config[1].key, "from_domain", sizeof(config[1].key)); 
            FX_strncpy(config[2].key, "proxy", sizeof(config[2].key));
            FX_strncpy(config[3].key, "register_transport", sizeof(config[3].key));
            DbAccessTransactionGatewayConfigGet(pCCMSControl->seid, pCCMSControl->eid, ua->gwid, config, config_count);

            /* uaNumber: 10086@from_domain  invite_contact: sip:from_user@proxy

            snprintf(ua->channelUaNumber,sizeof(ua->channelUaNumber),"%s@%s", 
                     ua->channelNumber,"cc-jskf02-cr-test-sp.emic.com.cn:9500");
            snprintf(ua->invite_contact,sizeof(ua->invite_contact),"sip:%s@%s", 
                     "g243n1065", "47.100.96.231:9996");
            snprintf(ua->invite_from_uri,sizeof(ua->invite_from_uri),"sip:%s@%s", 
                     "g243n1065", "47.100.96.231:9996");
            snprintf(ua->invite_from_display,sizeof(ua->invite_from_display), "%s", "g243n1065");
            snprintf(ua->invite_route_uri,sizeof(ua->invite_route_uri), "sip:%s;transport=tcp", "47.100.96.231:9996");

            */
            snprintf(ua->channelUaNumber,sizeof(ua->channelUaNumber),"%s@%s", ua->channelNumber, config[1].value);
            snprintf(ua->invite_contact,sizeof(ua->invite_contact),"sip:%s@%s", config[0].value, config[2].value);
            snprintf(ua->invite_from_uri,sizeof(ua->invite_from_uri),"sip:%s@%s", config[0].value, config[2].value);
            snprintf(ua->invite_from_display,sizeof(ua->invite_from_display), "%s", config[0].value);
            snprintf(ua->invite_route_uri,sizeof(ua->invite_route_uri), "sip:%s;transport=%s", config[2].value, config[3].value);

            //9999 ÂêØÂä®Âà∑Êñ∞ÁΩëÂÖ≥Âπ∂ÂèëÂÆöÊó∂Âô®  
            CCMSTimerStart(pCCMSControl, ua, CCMS_TIMER_TYPE_UA_GW_CONCURRENCY);

            FREE_IF_NOT_NULL(config);
            return 0;
        }
    }
    return -1;
}

void CCMSCommonUaTransGroupDataAlloc(
CCMSControl *pCCMSControl, 
CCMSChannelUa *ua, 
FX_MSG_TYPE_TO_CCMS_trans_group_t *pTransGroupData)
{
    CCMSChannelUa *pCustomer = CCMSCommonCallerGet(pCCMSControl);

    ua->data.accountData.group_id = pTransGroupData->gid;
    ua->data.accountData.pTsGroupData = (FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_t *)malloc(sizeof(FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_t));
    
    memset(ua->data.accountData.pTsGroupData, 0x0, sizeof(FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_t));
    FX_strncpy(ua->data.accountData.pTsGroupData->sessionId,      pCCMSControl->sessionId, sizeof(ua->data.accountData.pTsGroupData->sessionId));    
    FX_strncpy(ua->data.accountData.pTsGroupData->customerNumber, pCustomer->channelNumber, sizeof(ua->data.accountData.pTsGroupData->customerNumber));
    ua->data.accountData.pTsGroupData->queueTime  = pTransGroupData->queueTime;            
    ua->data.accountData.pTsGroupData->refuseNum  = pTransGroupData->refuseNum;            
    ua->data.accountData.pTsGroupData->refuseTime = pTransGroupData->refuseTime;

    return ;
}

void CCMSCommonUaTransGroupDataSeatAnswer(
CCMSControl *pCCMSControl, 
CCMSChannelUa *ua)
{
    CCMSChannelUa *pCustomer = CCMSCommonCallerGet(pCCMSControl);

    /* Õ®÷™GCMS◊¯œØΩ”Õ® */
    {
        FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t transOverData;

        memset(&transOverData, 0x0, sizeof(FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t));
        FX_strncpy(transOverData.sessionId,      pCCMSControl->sessionId, sizeof(transOverData.sessionId));    
        FX_strncpy(transOverData.customerNumber, ua->data.accountData.pTsGroupData->customerNumber, sizeof(transOverData.customerNumber));
        FX_strncpy(transOverData.reasonStr,      "TransSeatAnswer", sizeof(transOverData.reasonStr));
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_CCMS_TO_GCMS_trans_over, &transOverData);
    }
    
    /* Õ®÷™VCMS¿Îø™ivr¡˜≥Ã */
    if(pCustomer->isIvrFlow)
    {    
        CCMSSendMsg(pCCMSControl, pCustomer, FX_MSG_TYPE_TO_VCMS_out_ivr, NULL);
        pCustomer->isIvrFlow = FALSE;
    }

    /*  Õ∑≈ts group data */
    FX_FREE(ua->data.accountData.pTsGroupData);
    return ;
}

void CCMSCommonUaTransGroupDataCustomerHangup(
CCMSControl *pCCMSControl, 
CCMSChannelUa *ua)
{
    CCMSChannelUa *pCustomer = CCMSCommonCallerGet(pCCMSControl);

    /* Õ®÷™GCMS◊¯œØΩ”Õ® */
    {
        FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t transOverData;

        memset(&transOverData, 0x0, sizeof(FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t));
        FX_strncpy(transOverData.sessionId,      pCCMSControl->sessionId, sizeof(transOverData.sessionId));    
        FX_strncpy(transOverData.customerNumber, ua->data.accountData.pTsGroupData->customerNumber, sizeof(transOverData.customerNumber));
        FX_strncpy(transOverData.reasonStr,      "CustomerHangup", sizeof(transOverData.reasonStr));
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_CCMS_TO_GCMS_trans_over, &transOverData);
    }
    
    /* Õ®÷™VCMS¿Îø™ivr¡˜≥Ã */
    if(pCustomer->isIvrFlow)
    {    
        CCMSSendMsg(pCCMSControl, pCustomer, FX_MSG_TYPE_TO_VCMS_out_ivr, NULL);
        pCustomer->isIvrFlow = FALSE;
    }

    /*  Õ∑≈ts group data */
    FX_FREE(ua->data.accountData.pTsGroupData);
    return ;
}

void CCMSCommonUaTransGroupDataRefuse(
CCMSControl *pCCMSControl, 
CCMSChannelUa *ua)
{
    if( NULL == ua->data.accountData.pTsGroupData)
    {
        return ;
    }

    FX_MSG_TYPE_CCMS_TO_GCMS_trans_group_t *pTsGroupData = ua->data.accountData.pTsGroupData;

    if(pTsGroupData->refuseNum > 0)
    {
        // ‘ –Ì¡˜◊™
        if(pTsGroupData->refuseNum > pTsGroupData->refuseCurNum)
        {
            pTsGroupData->refuseCurNum++;
            if(pTsGroupData->refuseAccList[0] == '\0')
            {
                snprintf(pTsGroupData->refuseAccList, sizeof(pTsGroupData->refuseAccList),"%s",ua->data.accountData.account_number);
            }
            else
            {
                snprintf(pTsGroupData->refuseAccList, sizeof(pTsGroupData->refuseAccList),"%s,%s",pTsGroupData->refuseAccList,
                         ua->data.accountData.account_number);
            }

            /* ‘Ÿ¥Œ¡˜◊™∏¯œ¬“ª∏ˆ◊¯œØ */
            CCMSChannelUa *pCallee = CCMSCommonUaAlloc(pCCMSControl, CCMS_CHANNEL_UA_TYPE_Account_Callee, NULL);   
            pCallee->data.accountData.group_id = ua->data.accountData.group_id;
            pCallee->data.accountData.pTsGroupData = ua->data.accountData.pTsGroupData;
            ua->data.accountData.pTsGroupData = NULL;            
            CCMSSendMsg(pCCMSControl, pCallee, FX_MSG_TYPE_CCMS_TO_GCMS_trans_group, pCallee->data.accountData.pTsGroupData);
        }
        else
        {
            // ¥ÔµΩ¡˜◊™¥Œ ˝
            
            /* Õ®÷™GCMS¡˜◊™¥ÔµΩ◊Ó¥Û¡˜◊™¥Œ ˝ */
            {
                FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t transOverData;
            
                memset(&transOverData, 0x0, sizeof(FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t));
                FX_strncpy(transOverData.sessionId,      pCCMSControl->sessionId,      sizeof(transOverData.sessionId));    
                FX_strncpy(transOverData.customerNumber, pTsGroupData->customerNumber, sizeof(transOverData.customerNumber));
                FX_strncpy(transOverData.reasonStr,      "RefuseOutNum",               sizeof(transOverData.reasonStr));
                CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_CCMS_TO_GCMS_trans_over, &transOverData);
            }

            /* Õ®÷™VCMS¡˜◊™¥ÔµΩ◊Ó¥Û¥Œ ˝ */
            CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_VCMS_state_data, "RefuseOutNum");
        
            CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_INMU);      

            /*  Õ∑≈ts group data */
            FX_FREE(ua->data.accountData.pTsGroupData);
        }
    }
    else
    {
        // ≤ª‘ –Ì¡˜◊™

        /* Õ®÷™GCMS¡˜◊™¥ÔµΩ◊Ó¥Û¡˜◊™¥Œ ˝ */
        {
            FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t transOverData;
        
            memset(&transOverData, 0x0, sizeof(FX_MSG_TYPE_CCMS_TO_GCMS_trans_over_t));
            FX_strncpy(transOverData.sessionId,      pCCMSControl->sessionId,      sizeof(transOverData.sessionId));    
            FX_strncpy(transOverData.customerNumber, pTsGroupData->customerNumber, sizeof(transOverData.customerNumber));
            FX_strncpy(transOverData.reasonStr,      "TransSeatNoAnswer",          sizeof(transOverData.reasonStr));
            CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_CCMS_TO_GCMS_trans_over, &transOverData);
        }

        /* Õ®÷™VCMS¡˜◊™¥ÔµΩ◊Ó¥Û¥Œ ˝ */
        CCMSSendMsg(pCCMSControl, CCMSCommonCallerGet(pCCMSControl), FX_MSG_TYPE_TO_VCMS_state_data, "TransSeatNoAnswer");
    
        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_INMU);      

        /*  Õ∑≈ts group data */
        FX_FREE(ua->data.accountData.pTsGroupData);        
    }

    return;
}

int CCMSCommonUaInit(CCMSControl *pCCMSControl, CCMSChannelUa *ua, void *uaData)
{
    if(NULL == uaData)
    {
        return -1;
    }
    
    switch(ua->uaType)
    {
        case CCMS_CHANNEL_UA_TYPE_Account_Caller:
        {
            fx_task_data_t *pTaskData = (fx_task_data_t *)uaData; 
            FX_MSG_TYPE_TO_CCMS_callout_t *pCalloutData = &(pTaskData->msg->data.msg_body.data.calloutData);
            DB_FX_ACCOUNT dbAccount;
            
            FX_strncpy(ua->data.accountData.ACMSMqAddr, pTaskData->msg->msgAddr, sizeof(ua->data.accountData.ACMSMqAddr));
            
            snprintf(ua->channelNumber,sizeof(ua->channelNumber),"%s",strstr(pCalloutData->acc_number,"_")+1);
            snprintf(ua->ACMSMsgKey,   sizeof(ua->ACMSMsgKey),   "%s",pCalloutData->acc_number);
            snprintf(ua->channelUaNumber,sizeof(ua->channelUaNumber),"%s@%s", 
                     ua->channelNumber, pCalloutData->client_addr);
            CCMSCommonGetUuid(ua->channelId);
            
            snprintf(ua->invite_contact,sizeof(ua->invite_contact),"sip:%s@%s", 
                     ua->ACMSMsgKey, pCalloutData->regs_route_uri+4);
            snprintf(ua->invite_from_uri,sizeof(ua->invite_from_uri),"sip:%s@%s", 
                     ua->ACMSMsgKey, pCalloutData->regs_route_uri+4);
            snprintf(ua->invite_from_display,sizeof(ua->invite_from_display),"%s", 
                     ua->channelNumber);
            snprintf(ua->invite_route_uri,sizeof(ua->invite_route_uri),"%s", 
                     pCalloutData->regs_route_uri);
            
            memset(&dbAccount, 0x0, sizeof(DB_FX_ACCOUNT));
            dbAccount.seid = pCCMSControl->seid;
            dbAccount.eid = pCCMSControl->eid;
            FX_strncpy(dbAccount.number, ua->channelNumber, sizeof(dbAccount.number));
            if(!DbAccessAccountReadByNumber(&dbAccount))
            {
                ua->data.accountData.account_uid = dbAccount.id;
                FX_strncpy(ua->data.accountData.account_number, dbAccount.number, sizeof(ua->data.accountData.account_number));
                FX_strncpy(ua->data.accountData.account_name,    dbAccount.name, sizeof(ua->data.accountData.account_name));
                FX_strncpy(ua->data.accountData.account_work_number, dbAccount.work_number, sizeof(ua->data.accountData.account_work_number));
                ua->data.accountData.mode     = dbAccount.mode;
                ua->data.accountData.disabled = dbAccount.disabled;
            }
            break;
        }
        case CCMS_CHANNEL_UA_TYPE_Account_Callee:
        {
            DB_FX_ACCOUNT *pDbAccount = (DB_FX_ACCOUNT *)uaData;
            
            snprintf(ua->channelNumber,sizeof(ua->channelNumber),"%s",pDbAccount->number);
            CCMSCommonGetUuid(ua->channelId);

            snprintf(ua->ACMSMsgKey,     sizeof(ua->ACMSMsgKey),     "%lu_%s", pCCMSControl->eid,pDbAccount->number);
            snprintf(ua->channelUaNumber,sizeof(ua->channelUaNumber),"%lu_%s", pCCMSControl->eid,pDbAccount->number);
            
            ua->data.accountData.account_uid = pDbAccount->id;
            FX_strncpy(ua->data.accountData.account_number, pDbAccount->number, sizeof(ua->data.accountData.account_number));
            FX_strncpy(ua->data.accountData.account_name, pDbAccount->name, sizeof(ua->data.accountData.account_name));
            FX_strncpy(ua->data.accountData.account_work_number, pDbAccount->work_number, sizeof(ua->data.accountData.account_work_number));
            ua->data.accountData.mode     = pDbAccount->mode;
            ua->data.accountData.disabled = pDbAccount->disabled;
            break;
        }
        case CCMS_CHANNEL_UA_TYPE_CalloutCustomer:
        {
            snprintf(ua->channelNumber,sizeof(ua->channelNumber),"%s",(char *)uaData);
            CCMSCommonGetUuid(ua->channelId);

            // 9999 ªÒ»° customer id

            aes_cbc_pcsk5_encrypt(ua->channelNumber, strlen(ua->channelNumber), ua->data.customerData.customer_encrypte_number);
            break;
        }
        case CCMS_CHANNEL_UA_TYPE_CallinCustomer:
        {
            fx_task_data_t *pTaskData = (fx_task_data_t *)uaData; 
            FX_MSG_TYPE_FS_SD_call_state_t *pFsCallStateData = &pTaskData->msg->data.msg_body.data.fsCallStateData;
            char *pa = NULL;
            
            pa = strstr(pFsCallStateData->msgChannelName, "@");
            
            /* sofia/external/******@106.15.183.72 */
            snprintf(ua->channelNumber,sizeof(ua->channelNumber),"%.*s", (int)(pa-pFsCallStateData->msgChannelName-15),pFsCallStateData->msgChannelName+15);
            FX_strncpy(ua->channelUaNumber,pFsCallStateData->msgChannelName,sizeof(ua->channelUaNumber));
            FX_strncpy(ua->channelId, pFsCallStateData->msgChannelId, sizeof(ua->channelId));

            aes_cbc_pcsk5_encrypt(ua->channelNumber, strlen(ua->channelNumber), ua->data.customerData.customer_encrypte_number);
            break;
        }
    }
    return 0;
}

CCMSChannelUa *CCMSCommonUaAlloc(CCMSControl *pCCMSControl, int uaType, void *uaData)
{
    CCMSChannelUa *ua = (CCMSChannelUa *)malloc(sizeof(CCMSChannelUa));

    memset(ua, 0x0, sizeof(CCMSChannelUa));
    ua->uaType  = uaType;
    ua->uaIndex = pCCMSControl->uaCnt;
    FX_strncpy(ua->sessionId, pCCMSControl->sessionId, sizeof(ua->sessionId));    
    pCCMSControl->ua[pCCMSControl->uaCnt] = ua;
    pCCMSControl->uaCnt++;

    if(uaData)
    {
        CCMSCommonUaInit(pCCMSControl, ua, uaData);
    }

    return ua;
}

static int CCMSCommonSessionRelease(CCMSControl *pCCMSControl)
{
    CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_CEND);      
    return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_CC_RS, NULL);
}

int CCMSCommonReleaseCheck(CCMSControl *pCCMSControl)
{
    int i = 0, validCnt = 0, bi = 0;
    for(; i<pCCMSControl->uaCnt; i++)
    {
        if( CCMS_CHANNEL_UA_STATE_INIT != CCMSCommonGetAccountState(pCCMSControl->ua[i]) &&
            CCMS_CHANNEL_UA_STATE_DISCONNECT != CCMSCommonGetAccountState(pCCMSControl->ua[i]) )
        {
            bi = i;
            validCnt++;
        }
    }

    if( validCnt >= 2 )
    {
        return 0;
    }
    else if( validCnt == 1 )
    {
        /* ºÏ≤È◊Ó∫Û «∑Ò «øÕªß£¨»Áπ˚ « «∑Ò‘⁄¬˙“‚∂»∆¿º€£¨◊™Ω”∆‰À˚◊¯œØ ± µ» */
        if( CCMS_CHANNEL_UA_TYPE_CalloutCustomer == pCCMSControl->ua[bi]->uaType ||
            CCMS_CHANNEL_UA_TYPE_CallinCustomer == pCCMSControl->ua[bi]->uaType )
        {
            // 9999 
            if(CCMS_SESSION_SCENCE_CALLOUT == CCMSCommonGetSessionScene(pCCMSControl)) 
            {
                //∆’Õ®Õ‚∫Ù Ω´±ªΩ–π“∂œ ∫Û–¯¥¶¿Ì¬˙“‚∂»µ˜≤Èµ»≤Ÿ◊˜
                CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_CEND);  
                return CCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, pCCMSControl->sessionId, CCMS_EVENT_UA_STATE_CALLED, pCCMSControl->ua[bi]);
            }
            
            return 0;
        }        
        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_CEND);  
        return CCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, pCCMSControl->sessionId, CCMS_EVENT_UA_STATE_CALLED, pCCMSControl->ua[bi]);
    }
    else
    {   
        for(i = 0; i<pCCMSControl->uaCnt; i++)
        {
            CCMSCommonUaGwConcurrencyTimerStop(pCCMSControl, pCCMSControl->ua[i]);
        }
        return CCMSCommonSessionRelease(pCCMSControl);
    }
}

static int CCMSCommonUaStateInitProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{
    ua->initTimestamp = time(NULL);
    return 0; 
}

static int CCMSCommonUaStateCallinQueryProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{    
    int sessionScene = CCMSCommonGetSessionScene(pCCMSControl);

    ua->callinQueryTimestamp = time(NULL);

    switch(sessionScene)
    {
        case CCMS_SESSION_SCENCE_CALLOUT:
        {
            break;
        }
        case CCMS_SESSION_SCENCE_CALLINTER:
        {    
            CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl);
            CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_ACMS_callin_account, caller->channelNumber);
            break;
        }
        case CCMS_SESSION_SCENCE_CALLIN:
        {
            CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl);
            CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_ACMS_callin_account, caller->channelNumber);
            break;
        }
    }
    return 0; 
}

static int CCMSCommonUaStateCallinQRingProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{    
    ua->callinQRingTimestamp = time(NULL);
    return 0; 
}

static int CCMSCommonUaStateCallinRefuseProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{    
    ua->callinRefuseTimestamp = ua->disconnectTimestamp = time(NULL);

    FxLog(LOG_LEVEL_DEBUG, pCCMSControl->sessionId, "set %d ua:%s state: %d -> %d, success.", 
          ua->uaIndex, ua->channelNumber, ua->state, CCMS_CHANNEL_UA_STATE_DISCONNECT);
    ua->state = CCMS_CHANNEL_UA_STATE_DISCONNECT;    
    CCMSCommonReleaseCheck(pCCMSControl);
    return 0; 
}
static int CCMSCommonUaStateCallinAnswerProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{    
    ua->callinAnswerTimestamp = time(NULL);
    return 0; 
}

static int CCMSCommonUaStateCalloutQueryProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{    
    ua->calloutQueryTimestamp = time(NULL);
    return 0; 
}

static int CCMSCommonUaStateCalloutQueryRspProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{    
    if( ACCOUNT_MODE_API == ua->data.accountData.mode )
    {
        CCMSCommonSetCallStage(pCCMSControl, CCMS_CALL_STAGE_COCB);
        return CCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pCCMSControl->sessionId, CCMS_EVENT_SL_IB, NULL);
    }
    return 0; 
}

static int CCMSCommonUaStateCallingProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{    
    ua->callingOrIncomingTimestamp = time(NULL);
    CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_FS_call, NULL);

    if(FALSE == CCMSCommonIsUaCustomer(ua))
    {
        // Õ®÷™∫ÙΩ–◊¯œØ…Ë±∏
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_ACMS_state_notify,        "calling");
    }
    return 0; 
}

static int CCMSCommonUaStateIncomingProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{    
    ua->callingOrIncomingTimestamp = time(NULL);

    if(FALSE == CCMSCommonIsUaCustomer(ua))
    {
        // Õ®÷™∫ÙΩ–◊¯œØ…Ë±∏
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_ACMS_state_notify,        "incoming");
    }
    return 0; 
}

static int CCMSCommonUaStateRingProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{
    ua->ringTimestamp = time(NULL);
    if(ua->uaType >= CCMS_CHANNEL_UA_TYPE_Account_Caller)
    {
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_ACMS_state_notify,        "ring");
    }
    else if(CCMS_CHANNEL_UA_TYPE_CalloutCustomer == ua->uaType && 
            CCMS_SESSION_SCENCE_CALLOUT == CCMSCommonGetSessionScene(pCCMSControl))
    {
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_ACMS_called_state_notify, "ring");
    }

    return 0; 
}

static int CCMSCommonUaStateConfirmProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{    
    ua->confirmTimestamp = time(NULL); 
    if(ua->uaType >= CCMS_CHANNEL_UA_TYPE_Account_Caller )
    {
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_ACMS_state_notify,        "answer");
    }
    else if(CCMS_CHANNEL_UA_TYPE_CalloutCustomer == ua->uaType && 
            CCMS_SESSION_SCENCE_CALLOUT == CCMSCommonGetSessionScene(pCCMSControl))
    {
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_ACMS_called_state_notify, "answer");
    }
    return 0; 
}

static int CCMSCommonUaStateCalledProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{
    if( CCMS_CHANNEL_UA_TYPE_Account_Robot == ua->uaType )
    {
        return CCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, ua->sessionId, CCMS_EVENT_UA_STATE_DISCONNECT, ua);
    }

    if( ua->callingOrIncomingTimestamp )
    {
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_FS_call_control,     "hangup");
    }
    else
    {
        /* »Áπ˚∏¯±ªΩ–◊¯œØ∑¢ÀÕ¡À∫Ù»Î«Î«Û£¨π“∂œ ±–Ë“™∑¢ÀÕ»°œ˚∫Ù»Î«Î«Ûœ˚œ¢ */
        if(ua->callinQueryTimestamp)
        {
            CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_ACMS_callin_account_cancel, NULL);
        }
    
        return CCMSDistributeThreadWithLock(TASK_TYPE_TimerEvent, ua->sessionId, CCMS_EVENT_UA_STATE_DISCONNECT, ua);
    }
    
    return 0; 
}

static int CCMSCommonUaStateDisconnectProcessFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{
    ua->disconnectTimestamp = time(NULL);
    if(ua->uaType >= CCMS_CHANNEL_UA_TYPE_Account_Caller)
    {
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_ACMS_state_notify, "disconnect");
    }
    
    if(ua->isIvrFlow)
    {    
        CCMSSendMsg(pCCMSControl, ua, FX_MSG_TYPE_TO_VCMS_out_ivr, NULL);
    } 

    CCMSCommonUaGwConcurrencyTimerStop(pCCMSControl, ua);

    CCMSCommonReleaseCheck(pCCMSControl);
    return 0; 
}

static int CCMSCommonUaStateInitCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_INIT)
    {
        return -1;
    }
    return 0;
}

static int CCMSCommonUaStateCallinQueryCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_CALLIN_QUERY)
    {
        return -1;
    }
    return 0;
}

static int CCMSCommonUaStateCallinQRingCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_CALLIN_QRING)
    {
        return -1;
    }
    return 0;
}

static int CCMSCommonUaStateCallinRefuseCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_CALLIN_REFUSE)
    {
        return -1;
    }
    return 0;
}

static int CCMSCommonUaStateCallinAnswerCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_CALLIN_ANSWER)
    {
        return -1;
    }
    return 0; 
}

static int CCMSCommonUaStateCalloutQueryCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY)
    {
        return -1;
    }
    return 0; 
}

static int CCMSCommonUaStateCalloutQueryRspCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY_RSP)
    {
        return -1;
    }
    return 0; 
}

static int CCMSCommonUaStateCallingCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_CALLING)
    {
        return -1;
    }
    return 0;
}

static int CCMSCommonUaStateIncomingCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_INCOMING)
    {
        return -1;
    }
    return 0;
}

static int CCMSCommonUaStateRingCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_RING)
    {
        return -1;
    }
    return 0;
}

static int CCMSCommonUaStateConfirmCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_CONFIRM)
    {
        return -1;
    }
    return 0;
}
static int CCMSCommonUaStateCalledCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_CALLED)
    {
        return -1;
    }
    return 0;
}

static int CCMSCommonUaStateDisconnectCheckFunc(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state)
{
    if(ua->state > CCMS_CHANNEL_UA_STATE_DISCONNECT)
    {
        return -1;
    }
    return 0; 
}

static ua_state_process ua_state_fun_proc[] = {
{CCMS_CHANNEL_UA_STATE_INIT,              "init",           CCMSCommonUaStateInitProcessFunc,             CCMSCommonUaStateInitCheckFunc, },
{CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY,     "calloutQuery",   CCMSCommonUaStateCalloutQueryProcessFunc,     CCMSCommonUaStateCalloutQueryCheckFunc, },
{CCMS_CHANNEL_UA_STATE_CALLOUT_QUERY_RSP, "calloutQueryRsp",CCMSCommonUaStateCalloutQueryRspProcessFunc,  CCMSCommonUaStateCalloutQueryRspCheckFunc, },
{CCMS_CHANNEL_UA_STATE_CALLIN_QUERY,      "callinQuery",    CCMSCommonUaStateCallinQueryProcessFunc,      CCMSCommonUaStateCallinQueryCheckFunc, },
{CCMS_CHANNEL_UA_STATE_CALLIN_QRING,      "callinQRing",    CCMSCommonUaStateCallinQRingProcessFunc,      CCMSCommonUaStateCallinQRingCheckFunc, },
{CCMS_CHANNEL_UA_STATE_CALLIN_REFUSE,     "callinRefuse",   CCMSCommonUaStateCallinRefuseProcessFunc,     CCMSCommonUaStateCallinRefuseCheckFunc, },
{CCMS_CHANNEL_UA_STATE_CALLIN_ANSWER,     "callinAnswer",   CCMSCommonUaStateCallinAnswerProcessFunc,     CCMSCommonUaStateCallinAnswerCheckFunc, },
{CCMS_CHANNEL_UA_STATE_CALLING,           "calling",        CCMSCommonUaStateCallingProcessFunc,          CCMSCommonUaStateCallingCheckFunc, },
{CCMS_CHANNEL_UA_STATE_INCOMING,          "incoming",       CCMSCommonUaStateIncomingProcessFunc,         CCMSCommonUaStateIncomingCheckFunc, },
{CCMS_CHANNEL_UA_STATE_RING,              "ring",           CCMSCommonUaStateRingProcessFunc,             CCMSCommonUaStateRingCheckFunc, },
{CCMS_CHANNEL_UA_STATE_CONFIRM,           "confirm",        CCMSCommonUaStateConfirmProcessFunc,          CCMSCommonUaStateConfirmCheckFunc, },
{CCMS_CHANNEL_UA_STATE_CALLED,            "called",         CCMSCommonUaStateCalledProcessFunc,           CCMSCommonUaStateCalledCheckFunc, },
{CCMS_CHANNEL_UA_STATE_DISCONNECT,        "disconnect",     CCMSCommonUaStateDisconnectProcessFunc,       CCMSCommonUaStateDisconnectCheckFunc, },
};

int CCMSCommonSetAccountState(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state, const char *function)
{
    if(ua->state == state)
    {
        return 0;
    }

    int ret = ua_state_fun_proc[ua->state].state_chk_fun(pCCMSControl, ua, state);
    if(0 != ret)
    {
        FxLog(LOG_LEVEL_ERROR, pCCMSControl->sessionId, 
              "[%s]SetUaState:%d %s {%d(%s) -> %d(%s)}, failed.", function, ua->uaIndex, ua->channelNumber, 
              ua->state, ua_state_fun_proc[ua->state].state_name, state, ua_state_fun_proc[state].state_name);
        return 0;
    }

    FxLog(LOG_LEVEL_DEBUG, pCCMSControl->sessionId, 
          "[%s]SetUaState:%d %s {%d(%s) -> %d(%s)}, success.", function, ua->uaIndex, ua->channelNumber, 
          ua->state, ua_state_fun_proc[ua->state].state_name, state, ua_state_fun_proc[state].state_name);
    ua->state = state;

    ua_state_fun_proc[ua->state].state_proc_fun(pCCMSControl, ua);

    // ∆Ù∂Ø◊¥Ã¨∂® ±∆˜
    CCMSTimerStart(pCCMSControl, ua, CCMS_TIMER_TYPE_UA_STATE);

    // 9999  ◊¥Ã¨Õ∆ÀÕ∏¯  ƒ⁄≤øƒ£øÈ  (GCMS / BCMS)

    // 9999  Ω´◊¥Ã¨Õ∆ÀÕ∏¯«©»Îµƒ API(µ⁄3∑Ωƒ£øÈ)

    return 0;
}

int CCMSCommonGetAccountState(CCMSChannelUa *ua)
{
    return ua->state;
}

void CCMSCommonGenerateCallRecordByUa(DB_SESSION_RECORD *pDbRecord, CCMSChannelUa *ua)
{
    pDbRecord->account_uid = ua->data.accountData.account_uid;            
    FX_strncpy(pDbRecord->account_number, ua->data.accountData.account_number, sizeof(pDbRecord->account_number));
    FX_strncpy(pDbRecord->account_name,   ua->data.accountData.account_name,   sizeof(pDbRecord->account_name));
    FX_strncpy(pDbRecord->account_work_number, ua->data.accountData.account_work_number, sizeof(pDbRecord->account_work_number));
    FX_strncpy(pDbRecord->account_gw_number,   ua->gwNumber,   sizeof(pDbRecord->account_gw_number));
    pDbRecord->account_initiate_time   = ua->initTimestamp;
    pDbRecord->account_ring_time       = ua->ringTimestamp;
    pDbRecord->account_answer_time     = ua->confirmTimestamp;
    pDbRecord->account_disconnect_time = ua->disconnectTimestamp;
    pDbRecord->account_hold_duration   = ua->data.accountData.account_hold_duration;  
    pDbRecord->account_call_duration   = ua->data.accountData.account_call_duration; 

    pDbRecord->group_id   = ua->data.accountData.group_id; 
    FX_strncpy(pDbRecord->group_name,   ua->data.accountData.group_name,   sizeof(pDbRecord->group_name));
    pDbRecord->enqueue_time = ua->data.accountData.enqueue_time;

    return ;
}

void CCMSCommonGenerateCallDetailRecordByUa(DB_SESSION_DETAIL_RECORD *pDbDetailRecord, DB_SESSION_RECORD *pDbRecord, CCMSChannelUa *ua)
{
    memset(pDbDetailRecord, 0x0, sizeof(DB_SESSION_DETAIL_RECORD));

    pDbDetailRecord->seid = pDbRecord->seid;
    pDbDetailRecord->eid  = pDbRecord->eid;
    FX_strncpy(pDbDetailRecord->session_id, pDbRecord->session_id, sizeof(pDbDetailRecord->session_id));
    pDbDetailRecord->session_type = pDbRecord->session_type;

    pDbDetailRecord->call_index  = ua->uaIndex;

    pDbDetailRecord->customer_id = pDbRecord->customer_id;    
    FX_strncpy(pDbDetailRecord->customer_name, pDbRecord->customer_name, sizeof(pDbDetailRecord->customer_name));
    FX_strncpy(pDbDetailRecord->customer_number, pDbRecord->customer_number, sizeof(pDbDetailRecord->customer_number));
    FX_strncpy(pDbDetailRecord->customer_hide_number, pDbRecord->customer_hide_number, sizeof(pDbDetailRecord->customer_hide_number));
    FX_strncpy(pDbDetailRecord->customer_encrypte_number, pDbRecord->customer_encrypte_number, sizeof(pDbDetailRecord->customer_encrypte_number));

    pDbDetailRecord->account_uid = ua->data.accountData.account_uid;            
    FX_strncpy(pDbDetailRecord->account_number, ua->data.accountData.account_number, sizeof(pDbRecord->account_number));
    FX_strncpy(pDbDetailRecord->account_name,   ua->data.accountData.account_name,   sizeof(pDbRecord->account_name));
    FX_strncpy(pDbDetailRecord->account_work_number, ua->data.accountData.account_work_number, sizeof(pDbRecord->account_work_number));
    FX_strncpy(pDbDetailRecord->account_gw_number,   ua->gwNumber,   sizeof(pDbRecord->account_gw_number));
    pDbDetailRecord->account_initiate_time   = ua->initTimestamp;
    pDbDetailRecord->account_ring_time       = ua->ringTimestamp;
    pDbDetailRecord->account_answer_time     = ua->confirmTimestamp;
    pDbDetailRecord->account_disconnect_time = ua->disconnectTimestamp;
    pDbDetailRecord->account_hold_duration   = ua->data.accountData.account_hold_duration;  
    pDbDetailRecord->account_call_duration   = ua->data.accountData.account_call_duration; 

    pDbDetailRecord->group_id   = ua->data.accountData.group_id; 
    FX_strncpy(pDbDetailRecord->group_name,   ua->data.accountData.group_name,   sizeof(pDbRecord->group_name));
    pDbDetailRecord->enqueue_time = ua->data.accountData.enqueue_time;
    pDbDetailRecord->enqueue_time_duration = ua->data.accountData.enqueue_time_duration;

    pDbDetailRecord->call_reason = ua->callReason;
    pDbDetailRecord->call_detail_reason = ua->callDetailReason;

    return ;
}


/* …˙≥…Õ®ª∞º«¬º */
void CCMSCommonGenerateCallRecord(CCMSControl *pCCMSControl)
{
    DB_SESSION_RECORD        dbRecord;
    DB_SESSION_DETAIL_RECORD dbDetailRecord;

    memset(&dbRecord, 0x0, sizeof(DB_SESSION_RECORD));
    dbRecord.seid = pCCMSControl->seid;
    dbRecord.eid  = pCCMSControl->eid;
    FX_strncpy(dbRecord.session_id, pCCMSControl->sessionId, sizeof(dbRecord.session_id));
    dbRecord.session_type = pCCMSControl->sessionScene;
    switch(pCCMSControl->sessionScene)
    {
        case CCMS_SESSION_SCENCE_CALLOUT:
        {
            break;
        }
        case CCMS_SESSION_SCENCE_CALLINTER:
        {                
            CCMSChannelUa *caller = CCMSCommonCallerGet(pCCMSControl);            
            CCMSChannelUa *callee = CCMSCommonCalleeGet(pCCMSControl);

            dbRecord.customer_id = callee->data.accountData.account_uid;            
            FX_strncpy(dbRecord.customer_name,       callee->data.accountData.account_name, sizeof(dbRecord.customer_name));
            FX_strncpy(dbRecord.customer_number,     callee->data.accountData.account_number, sizeof(dbRecord.customer_number));
            FX_strncpy(dbRecord.customer_hide_number, callee->data.accountData.account_work_number, sizeof(dbRecord.customer_hide_number));
            FX_strncpy(dbRecord.customer_gw_number, callee->gwNumber, sizeof(dbRecord.customer_gw_number));
            dbRecord.customer_initiate_time  = callee->initTimestamp;
            dbRecord.customer_ring_time      = callee->ringTimestamp;
            dbRecord.customer_answer_time    = callee->confirmTimestamp;
            dbRecord.customer_disconnect_time= callee->disconnectTimestamp;

            CCMSCommonGenerateCallRecordByUa(&dbRecord, caller);

            dbRecord.total_call_duration = callee->confirmTimestamp > 0 ? (callee->disconnectTimestamp-callee->confirmTimestamp):0;
            dbRecord.call_reason         = caller->callReason;
            dbRecord.call_detail_reason  = caller->callDetailReason;

            // –Œ≥…detailº«¬º
            CCMSCommonGenerateCallDetailRecordByUa(&dbDetailRecord, &dbRecord, caller);
            CCMSCommonGenerateCallDetailRecordByUa(&dbDetailRecord, &dbRecord, callee);

            DbAccessSessionRecordInsert(&dbRecord);
            DbAccessSessionDetailRecordInsert(&dbDetailRecord);
            break;
        }
        case CCMS_SESSION_SCENCE_CALLIN:
        {
            break;
        }
    }

    return ;
}

void CCMSCommonUaGwConcurrencyTimerStop(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{
    if( '\0' != ua->gwConcurrencyTimer[0])
    {
        CCMSTimerDelete(ua->gwConcurrencyTimer);

        //9999 Âà†Èô§ fx_gateway_concurrency by session
        DbAccessGatewayConcurrencyDelete(pCCMSControl->seid, pCCMSControl->eid, ua->gwid, ua->sessionId, ua->uaIndex);
    }
    return ;
}

int CCMSCommonUaGwConcurrencyTimerRestart(CCMSControl *pCCMSControl, CCMSChannelUa *ua)
{
    // 9999 Êõ¥Êñ∞ fx_gateway_concurrency by session
    DbAccessGatewayConcurrencyUpdate(pCCMSControl->seid, pCCMSControl->eid, ua->gwid, ua->sessionId, ua->uaIndex);
    
    // ÈáçÊñ∞ÂêØÂä®Âà∑Êñ∞ÁΩëÂÖ≥Âπ∂ÂèëÂÆöÊó∂Âô®  
    CCMSTimerStart(pCCMSControl, ua, CCMS_TIMER_TYPE_UA_GW_CONCURRENCY);
    return 0;
}

