#include <string.h>
#include <stdlib.h>
#include "thread_pool.h"
#include "LogApi.h"
#include "ACMSCore.h"
#include "ACMSCommon.h"
#include "ACMSTimerProcess.h"

int ACMSCommonReleaseCheck(ACMSControl *pACMSControl)
{
    if(pACMSControl->regsData)
    {
        FxLog( LOG_LEVEL_ERROR, pACMSControl->accNumber, "account regs is exist, return.");
        return 0;
    }
    
    // delete hash
    ACMS_hash_delete(pACMSControl->accNumber);
    return 0;
}

int ACMSCommonSetAccIndex(ACMSControl *pACMSControl, int accIndex)
{
    if(pACMSControl->callData)
    {
        pACMSControl->callData->accIndex = accIndex;
    }
    return 0;
}

int ACMSCommonPushStateToGCMS(ACMSControl *pACMSControl, int oldState)
{
    switch(oldState)
    {
        case ACC_STATE_Offline:        
        case ACC_STATE_Free:
        {
            goto do_handle;
        }
        case ACC_STATE_Onbusy:
        case ACC_STATE_InEval:
        {
            if(!(pACMSControl->state == ACC_STATE_Onbusy || pACMSControl->state == ACC_STATE_InEval))
            {
                goto do_handle;
            }
            break;
        }
        default:
        {
            if(!(pACMSControl->state >= ACC_STATE_SelfCallin && pACMSControl->state <= ACC_STATE_InCall))
            {
                goto do_handle;
            }
            break;
        }
    }

    return 0;
    
do_handle:
    {
        int i = 0;
        ACMSGroupData *pGroupData = &(pACMSControl->groupData);

        for(;i<MAX_BUF_LENGTH_256;i++)
        {
            if( TRUE == pGroupData->groupIdData[i].useful )
            {
                ACMSSendMsg(pACMSControl, FX_MSG_TYPE_ACMS_TO_GCMS_acc_state, &(pGroupData->groupIdData[i]));
            }
        }
    }
    return 0;
}

static int ACMSCommonAccountStateOfflineProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateOnlineProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateOnbusyProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateFreeProcessFunc(ACMSControl *pACMSControl)
{

    
    return 0; 
}


static int ACMSCommonAccountStateCallLockProcessFunc(ACMSControl *pACMSControl)
{
    FX_FREE(pACMSControl->callData);
    return 0; 
}

static int ACMSCommonAccountStateApiCallinProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateApiAnswerProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateSelfCallinProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateSelfCallProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateSelfRingProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateSelfAnswerProcessFunc(ACMSControl *pACMSControl)
{
    if(ACMS_CALL_INITIATOR_CALLIN == pACMSControl->callData->callInitiator )
    {
        return ACMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pACMSControl->accNumber, ACMS_EVENT_INT_IN_CALL, NULL);
    }
    
    return 0; 
}
static int ACMSCommonAccountStateCalledRingProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateCalledAnswerProcessFunc(ACMSControl *pACMSControl)
{    
    return ACMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pACMSControl->accNumber, ACMS_EVENT_INT_IN_CALL, NULL);
}

static int ACMSCommonAccountStateInCallProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateInEvalProcessFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateOfflineCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    return 0;
}

static int ACMSCommonAccountStateOnlineCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    return 0;
}

static int ACMSCommonAccountStateFreeCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    return 0; 
}

static int ACMSCommonAccountStateBusyCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    return 0; 
}

static int ACMSCommonAccountStateCallLockCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    if( ACC_STATE_SelfCallout == state )
    {
        // 9999 
        
        return 0;
    }
    else if( ACC_STATE_SelfCallin == state )
    {
        return 0;

    }
    else if( ACC_STATE_SelfAnswer == state )
    {
        return 0;

    }
    else if( ACC_STATE_Free == state )
    {
        return 0;

    }
    return -1; 
}

static int ACMSCommonAccountStateApiCallinCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    if( ACC_STATE_SelfCallout == state )
    {
        // 9999 
        
        return 0;
    }
    else if( ACC_STATE_SelfCallin == state )
    {
        return 0;

    }
    else if( ACC_STATE_SelfAnswer == state )
    {
        return 0;

    }
    else if( ACC_STATE_Free == state )
    {
        return 0;

    }
    return -1; 
}

static int ACMSCommonAccountStateApiAnswerCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    return 0; 
}

static int ACMSCommonAccountStateSelfCallinCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    if( ACC_STATE_SelfCallout == state ||
        ACC_STATE_SelfRing == state ||
        ACC_STATE_SelfAnswer == state )
    {
        // 9999 
        return 0;
    }
    else if( ACC_STATE_Free == state )
    {
        return 0;
    }
    
    return -1; 
}

static int ACMSCommonAccountStateSelfCallCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    if( ACC_STATE_SelfRing == state ||
        ACC_STATE_SelfAnswer == state)
    {
        // 9999 
        return 0;
    }
    else if( ACC_STATE_Free == state )
    {
        return 0;
    } 
    return -1; 
}

static int ACMSCommonAccountStateSelfRingCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    if( ACC_STATE_SelfAnswer == state )
    {
        // 9999 
        return 0;
    }
    else if( ACC_STATE_Free == state )
    {
        return 0;
    } 
    return -1; 
}

static int ACMSCommonAccountStateSelfAnswerCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    if( ACC_STATE_InCall == state )
    {
        // 9999 
        return 0;
    }
    else if( ACC_STATE_CalledRing == state )
    {
        return 0;
    }
    else if( ACC_STATE_Free == state )
    {
        return 0;
    }
    return -1; 
}
static int ACMSCommonAccountStateCalledRingCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    if( ACC_STATE_CalledAnswer == state )
    {
        return 0;
    }
    else if( ACC_STATE_Free == state ||
             ACC_STATE_InEval == state)
    {
        return 0;
    }
    return -1; 
}

static int ACMSCommonAccountStateCalledAnswerCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    if( ACC_STATE_InCall == state )
    {
        return 0;
    }
    else if( ACC_STATE_Free == state ||
             ACC_STATE_InEval == state)
    {
        return 0;
    }
    return -1; 
}

static int ACMSCommonAccountStateInCallCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    if( ACC_STATE_Free == state ||
        ACC_STATE_InEval == state)
    {
        return 0;
    }
    else if( ACC_STATE_Onbusy == state ) // 预设忙碌
    {

    }
    return -1; 
}

static int ACMSCommonAccountStateInEvalCheckSetFunc(ACMSControl *pACMSControl, int state)
{
    if( ACC_STATE_Free == state ||
        ACC_STATE_InEval == state)
    {
        return 0;
    }
    return -1; 
}

static int ACMSCommonAccountStateOfflineTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateOnlineTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateFreeTimerFunc(ACMSControl *pACMSControl)
{

    
    return 0; 
}

static int ACMSCommonAccountStateBusyTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}
static int ACMSCommonAccountStateCallLockTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateApiCallinTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateApiAnswerTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateSelfCallinTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateSelfCallTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateSelfRingTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateSelfAnswerTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}
static int ACMSCommonAccountStateCalledRingTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateCalledAnswerTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateInCallTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}

static int ACMSCommonAccountStateInEvalTimerFunc(ACMSControl *pACMSControl)
{
    return 0; 
}


static account_state_process account_state_fun_proc[] = {
    {ACC_STATE_Offline,       "offline",     ACMSCommonAccountStateOfflineProcessFunc,      ACMSCommonAccountStateOfflineCheckSetFunc,      ACMSCommonAccountStateOfflineTimerFunc},
    {ACC_STATE_Online,        "online",      ACMSCommonAccountStateOnlineProcessFunc,       ACMSCommonAccountStateOnlineCheckSetFunc,       ACMSCommonAccountStateOnlineTimerFunc},
    {ACC_STATE_Onbusy,        "onbusy",      ACMSCommonAccountStateOnbusyProcessFunc,       ACMSCommonAccountStateBusyCheckSetFunc,         ACMSCommonAccountStateBusyTimerFunc},
    {ACC_STATE_Free,          "free",        ACMSCommonAccountStateFreeProcessFunc,         ACMSCommonAccountStateFreeCheckSetFunc,         ACMSCommonAccountStateFreeTimerFunc},
    {ACC_STATE_CallLock,      "callLock",    ACMSCommonAccountStateCallLockProcessFunc,     ACMSCommonAccountStateCallLockCheckSetFunc,     ACMSCommonAccountStateCallLockTimerFunc},
    {ACC_STATE_ApiCallBackCallin,"ApiCallin",ACMSCommonAccountStateApiCallinProcessFunc,    ACMSCommonAccountStateApiCallinCheckSetFunc,    ACMSCommonAccountStateApiCallinTimerFunc},
    {ACC_STATE_ApiRespAnswer,    "ApiAnswer",ACMSCommonAccountStateApiAnswerProcessFunc,    ACMSCommonAccountStateApiAnswerCheckSetFunc,    ACMSCommonAccountStateApiAnswerTimerFunc},
    {ACC_STATE_SelfCallin,    "Selfcallin",  ACMSCommonAccountStateSelfCallinProcessFunc,   ACMSCommonAccountStateSelfCallinCheckSetFunc,   ACMSCommonAccountStateSelfCallinTimerFunc},
    {ACC_STATE_SelfCallout,   "selfCallout", ACMSCommonAccountStateSelfCallProcessFunc,     ACMSCommonAccountStateSelfCallCheckSetFunc,     ACMSCommonAccountStateSelfCallTimerFunc},
    {ACC_STATE_SelfRing,      "selfRing",    ACMSCommonAccountStateSelfRingProcessFunc,     ACMSCommonAccountStateSelfRingCheckSetFunc,     ACMSCommonAccountStateSelfRingTimerFunc},
    {ACC_STATE_SelfAnswer,    "selfAnswer",  ACMSCommonAccountStateSelfAnswerProcessFunc,   ACMSCommonAccountStateSelfAnswerCheckSetFunc,   ACMSCommonAccountStateSelfAnswerTimerFunc},
    {ACC_STATE_CalledRing,    "calledRing",  ACMSCommonAccountStateCalledRingProcessFunc,   ACMSCommonAccountStateCalledRingCheckSetFunc,   ACMSCommonAccountStateCalledRingTimerFunc},
    {ACC_STATE_CalledAnswer,  "calledAnwer", ACMSCommonAccountStateCalledAnswerProcessFunc, ACMSCommonAccountStateCalledAnswerCheckSetFunc, ACMSCommonAccountStateCalledAnswerTimerFunc},
    {ACC_STATE_InCall,        "inCall",      ACMSCommonAccountStateInCallProcessFunc,       ACMSCommonAccountStateInCallCheckSetFunc,       ACMSCommonAccountStateInCallTimerFunc},
    {ACC_STATE_InEval,        "inEval",      ACMSCommonAccountStateInEvalProcessFunc,       ACMSCommonAccountStateInEvalCheckSetFunc,       ACMSCommonAccountStateInEvalTimerFunc},
};

int ACMSCommonSetAccountState(ACMSControl *pACMSControl, int state, const char *function)
{
    if(pACMSControl->state == state)
    {
        return 0;
    }

    if(state < ACC_STATE_Offline || state > ACC_STATE_InEval)
    {
        FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]SetAccountState: %d is error state.", function, state);
        return -1;
    }

    int oldState = pACMSControl->state;

#if 0
    int ret = account_state_fun_proc[pACMSControl->state].account_state_check_set_fun(pACMSControl, state);
    if(0 != ret)
    {
        FxLog(LOG_LEVEL_ERROR, pACMSControl->accNumber, 
              "[%s]SetAccountState: %s {%d[%s] -> %d[%s]}, failed.", function, pACMSControl->accNumber, 
              pACMSControl->state, account_state_fun_proc[pACMSControl->state].account_state_name,
              state,account_state_fun_proc[state].account_state_name);
        return ret;
    }
#endif

    FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, 
          "[%s]SetAccountState: %s {%d[%s] -> %d[%s]}, success.", function, pACMSControl->accNumber, 
          pACMSControl->state, account_state_fun_proc[pACMSControl->state].account_state_name,
          state, account_state_fun_proc[state].account_state_name);
    
    pACMSControl->state = state;
    pACMSControl->stateTime = time(NULL);

    // redis set state
    //fxRedisSeatStateSet(pACMSControl->accNumber, state);

    account_state_fun_proc[pACMSControl->state].account_state_proc_fun(pACMSControl);

    // 启动状态定时器
    ACMSTimerStart(pACMSControl, ACMS_TIMER_TYPE_ACCOUNT_STATE);

    // 9999  状态推送给  内部模块  (GCMS / BCMS)
    ACMSCommonPushStateToGCMS(pACMSControl, oldState);

    // 9999  将状态推送给签入的 API(第3方模块)

    // 9999  插入账号状态表，并通知统计模块
    ACMSDbAccessAccountRealtimeStateUpdate(pACMSControl);

    return 0;
}

/*
*  检查账号是否变化状态
*/
int ACMSCommonCheckAccountState(ACMSControl *pACMSControl, const char *function)
{
    if(pACMSControl->mode == ACCOUNT_MODE_MOBILE &&
       pACMSControl->mobile[0] == '\0')
    {
        // 移动坐席模式，但移动手机号未配置，切自动将模式切换为sip话机模式
        // 更新数据库账号的模式为sip对接模式    
        pACMSControl->mode = ACCOUNT_MODE_SIP;
        ACMSDbAccessAccountUpdateMode(pACMSControl);
    }

    if(pACMSControl->mode == ACCOUNT_MODE_API &&
       pACMSControl->deviceType != ACCOUNT_DEVICETYPE_VOIP )
    {
        if(pACMSControl->state == ACC_STATE_Offline || '\0' == pACMSControl->deviceNumber[0])
        {
            // 离线，这种情况不存在，离线必须切换device_type=0

            // 更新数据库账号的devicetype=voip，deviceNumber=‘’，并释放对应话机信息

            // 释放设备 sip话机或者pstn话机
            if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_SIP)
            {
                ACMSDbAccessSipPhoneDelBindUid(pACMSControl);
            }
            else if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_PSTN)
            {
                ACMSDbAccessPstnPhoneDelBindUid(pACMSControl);
            }   
            pACMSControl->deviceType   = ACCOUNT_DEVICETYPE_VOIP;
            pACMSControl->deviceNumber[0] = '\0';
            ACMSDbAccessAccountUpdateDeviceType(pACMSControl);
        }

        if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_SIP)
        {
            if(NULL == pACMSControl->sipPhoneRegsData)
            {
                char contact[MAX_URI_BUF_LENGTH] = {0}, regs_addr[MAX_URI_BUF_LENGTH] = {0};
                long expire_time = 0;
            
                // 从数据库中获取一遍，加载释放话机在线
                if( 0 != ACMSDbAccessSipPhoneRead(pACMSControl, &expire_time, contact, regs_addr))
                {
                    //9999 获取不到话机，则进行异常处理，将deviceType修改为voip
                }

                // 2. load regs data
                if(expire_time > 0)
                {
                    if( NULL == pACMSControl->sipPhoneRegsData)
                    {
                        pACMSControl->sipPhoneRegsData = FX_MALLOC(ACMSSipPhoneRegsData);
                        FX_MEMSET(pACMSControl->sipPhoneRegsData, 0x0);
                    }

                    FX_strncpy(pACMSControl->sipPhoneRegsData->contact,contact,sizeof(pACMSControl->sipPhoneRegsData->contact));    
                    FX_strncpy(pACMSControl->sipPhoneRegsData->regsAddr,regs_addr,sizeof(pACMSControl->sipPhoneRegsData->regsAddr));    
                    pACMSControl->sipPhoneRegsData->expires = expire_time;
                
                    // restart timer for regs
                    ACMSTimerStart(pACMSControl, ACMS_TIMER_TYPE_SIPPHONE_REGS_EXPIRES);
                }
            }
        }
        else if(pACMSControl->deviceType == ACCOUNT_DEVICETYPE_PSTN)
        {
            //9999 验证话机是否被其他坐席绑定， by fx_pstn_phone
            
        }
    }

    FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, 
          "[%s]CheckAccountState: state=%d mode=%d deviceType=%d[%s] regsData=%p callData=%p.",
          function, pACMSControl->state, pACMSControl->mode, pACMSControl->deviceType, pACMSControl->deviceNumber,
          pACMSControl->regsData, pACMSControl->callData);

    // check state by mode 
    switch(pACMSControl->mode)
    {
        case ACCOUNT_MODE_SIP:
        {
            switch(pACMSControl->state)
            {
                case ACC_STATE_Free:
                {
                    if( NULL == pACMSControl->regsData)
                    {
                        ACMSSetAccountState(pACMSControl, ACC_STATE_Offline);
                    }
                    else
                    {
                        FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]CheckAccountState: no change, return.",function);
                    }
                    break;
                }
                case ACC_STATE_CallLock:
                case ACC_STATE_SelfCallin:
                case ACC_STATE_SelfRing:
                case ACC_STATE_SelfAnswer:
                case ACC_STATE_CalledRing:
                case ACC_STATE_CalledAnswer:
                case ACC_STATE_InCall:
                {
                    if( NULL == pACMSControl->regsData)
                    {
                        /* 9999 将通话结束掉，并将坐席状态切换为离线*/

                        
                        ACMSSetAccountState(pACMSControl, ACC_STATE_Offline);
                    }
                    else
                    {
                        /*9999 如果是通话中的状态，需要检查通话是否存在，如果不存在则切换空闲*/

                        if(NULL == pACMSControl->callData)
                        {
                            ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                        }
                    }
                    break;
                }
                default:
                {
                    if( NULL == pACMSControl->regsData)
                    {
                        ACMSSetAccountState(pACMSControl, ACC_STATE_Offline);
                    }
                    else
                    {
                        ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                    }
                    break;
                }
            } 
            break;
        }
        case ACCOUNT_MODE_API:
        {
            switch(pACMSControl->deviceType)
            {
                case ACCOUNT_DEVICETYPE_VOIP:
                {
                    switch(pACMSControl->state)
                    {
                        case ACC_STATE_Offline:
                        case ACC_STATE_Onbusy:
                        {                
                            FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]CheckAccountState: no change, return.",function);
                            break;
                        }
                        case ACC_STATE_Online:
                        {
                            if( NULL != pACMSControl->regsData)
                            {
                                ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                            }
                            else
                            {
                                FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]CheckAccountState: no change, return.",function);
                            }
                            break;
                        }
                        case ACC_STATE_Free:
                        {
                            if( NULL == pACMSControl->regsData)
                            {
                                ACMSSetAccountState(pACMSControl, ACC_STATE_Online);
                            }
                            else
                            {
                                FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]CheckAccountState: no change, return.",function);
                            }
                            break;
                        }
                        case ACC_STATE_CallLock:
                        case ACC_STATE_ApiCallBackCallin:
                        case ACC_STATE_ApiRespAnswer:
                        case ACC_STATE_SelfCallout:
                        case ACC_STATE_SelfRing:
                        case ACC_STATE_SelfAnswer:
                        case ACC_STATE_CalledRing:
                        case ACC_STATE_CalledAnswer:
                        case ACC_STATE_InCall:
                        {
                            if( NULL == pACMSControl->regsData)
                            {
                                /* 9999 将通话结束掉，并将坐席状态切换为离线*/
                            
                                
                                ACMSSetAccountState(pACMSControl, ACC_STATE_Online);
                            }
                            else
                            {
                                /*9999 如果是通话中的状态，需要检查通话是否存在，如果不存在则切换空闲*/
                            
                                if(NULL == pACMSControl->callData)
                                {
                                    ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                                }
                            }
                            break;
                        }
                        default:
                        {
                            if( NULL == pACMSControl->regsData)
                            {
                                ACMSSetAccountState(pACMSControl, ACC_STATE_Online);
                            }
                            else
                            {
                                ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                            }
                            break;
                        }
                    }
                    break;
                }
                case ACCOUNT_DEVICETYPE_SIP:
                {
                    switch(pACMSControl->state)
                    {
                        case ACC_STATE_Offline:
                        {
                            // 离线，这种情况不存在，离线必须切换device_type=0
                            return -1;
                        }
                        case ACC_STATE_Online:
                        {     
                            if(NULL != pACMSControl->sipPhoneRegsData)
                            {
                                ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                            }
                            else
                            {
                                FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]CheckAccountState: no change, return.",function); 
                            }
                            break;
                        }
                        case ACC_STATE_Onbusy:
                        {
                            FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]CheckAccountState: no change, return.",function);
                            break;
                        }
                        case ACC_STATE_Free:
                        {
                            if(NULL == pACMSControl->sipPhoneRegsData)
                            {
                                ACMSSetAccountState(pACMSControl, ACC_STATE_Online);
                            }
                            else
                            {
                                FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]CheckAccountState: no change, return.",function); 
                            }
                            break;
                        }
                        case ACC_STATE_CallLock:
                        case ACC_STATE_ApiCallBackCallin:
                        case ACC_STATE_ApiRespAnswer:
                        case ACC_STATE_SelfCallout:
                        case ACC_STATE_SelfRing:
                        case ACC_STATE_SelfAnswer:
                        case ACC_STATE_CalledRing:
                        case ACC_STATE_CalledAnswer:
                        case ACC_STATE_InCall:
                        {
                            if( NULL == pACMSControl->regsData)
                            {
                                /* 9999 将通话结束掉，并将坐席状态切换为离线*/
                            
                                
                                ACMSSetAccountState(pACMSControl, ACC_STATE_Online);
                            }
                            else
                            {
                                /*9999 如果是通话中的状态，需要检查通话是否存在，如果不存在则切换空闲*/
                            
                                if(NULL == pACMSControl->callData)
                                {
                                    ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                                }
                            }
                            break;
                        }
                        default:
                        {
                            if(NULL == pACMSControl->sipPhoneRegsData)
                            {
                                ACMSSetAccountState(pACMSControl, ACC_STATE_Online);
                            }
                            else
                            {
                                FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]CheckAccountState: no change, return.",function); 
                            }
                            break;
                        }
                    }
                    break;
                }
                case ACCOUNT_DEVICETYPE_PSTN:
                {
                    switch(pACMSControl->state)
                    {
                        case ACC_STATE_Offline:
                        {
                            // 离线，这种情况不存在，离线必须切换device_type=0
                            return -1;
                        }
                        case ACC_STATE_Online:
                        {
                            ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                            break;
                        }
                        case ACC_STATE_Onbusy:
                        case ACC_STATE_Free:
                        {
                            FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]CheckAccountState: no change, return.",function);
                            break;
                        }
                        case ACC_STATE_CallLock:
                        case ACC_STATE_ApiCallBackCallin:
                        case ACC_STATE_ApiRespAnswer:
                        case ACC_STATE_SelfCallout:
                        case ACC_STATE_SelfRing:
                        case ACC_STATE_SelfAnswer:
                        case ACC_STATE_CalledRing:
                        case ACC_STATE_CalledAnswer:
                        case ACC_STATE_InCall:
                        {
                            /*9999 如果是通话中的状态，需要检查通话是否存在，如果不存在则切换空闲*/
                        
                            if(NULL == pACMSControl->callData)
                            {
                                ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                            }
                            break;
                        }
                        default:
                        {
                            ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                            break;
                        }
                    }
                    break;
                }
            }
            break;
        }
        case ACCOUNT_MODE_MOBILE:
        {  
            switch(pACMSControl->state)
            {
                case ACC_STATE_Free:
                {                
                    FxLog(LOG_LEVEL_DEBUG, pACMSControl->accNumber, "[%s]CheckAccountState: no change, return.",function);
                    break;
                }
                case ACC_STATE_CallLock:
                case ACC_STATE_SelfCallout:
                case ACC_STATE_SelfRing:
                case ACC_STATE_SelfAnswer:
                case ACC_STATE_InCall:
                {
                    /*9999 如果是通话中的状态，需要检查通话是否存在，如果不存在则切换空闲*/
                    break;
                }
                default:
                {
                    ACMSSetAccountState(pACMSControl, ACC_STATE_Free);
                    break;
                }
            }
            break;
        }
    }
    return 0;
}

