#ifndef __CCMS_COMMON_H__
#define __CCMS_COMMON_H__

#include "BaseDefinition.h"

typedef int (*ua_state_process_function)(CCMSControl *pCCMSControl, CCMSChannelUa *ua);

typedef int (*ua_state_check_function)(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state);

typedef struct __ua_state_process__{
    CCMSChannelUaState                    state;    
    char                                  state_name[64];
    ua_state_process_function             state_proc_fun;
    ua_state_check_function               state_chk_fun;
}ua_state_process;

int CCMSCommonGetAccountState(CCMSChannelUa *ua);

int CCMSCommonSetAccountState(CCMSControl *pCCMSControl, CCMSChannelUa *ua, int state, const char *function);

#define CCMSSetAccountState(pCCMSControl, ua, state) CCMSCommonSetAccountState(pCCMSControl, ua, state, __FUNCTION__)


CCMSChannelUa *CCMSCommonUaAlloc(CCMSControl *pCCMSControl, int uaType, void *uaData);
CCMSChannelUa *CCMSCommonCallerGet(CCMSControl *pCCMSControl);
CCMSChannelUa *CCMSCommonCalleeGet(CCMSControl *pCCMSControl);
CCMSChannelUa *CCMSCommonLastUaGet(CCMSControl *pCCMSControl);
CCMSChannelUa *CCMSCommonUaGetByIndex(CCMSControl *pCCMSControl, int index);
CCMSChannelUa *CCMSCommonCalleeGetByUuid(CCMSControl *pCCMSControl, char *msgChannelId);


typedef struct __call_Stage_process__{
    CCMSCallStage                    call_stage;    
    char                             call_stage_name[64];
}call_stage_process;

typedef struct __session_scene_process__{
    CCMSSessionScene                 session_scene;    
    char                             session_scene_name[64];
}session_scene_process;


void CCMSCommonSetCallReason(CCMSChannelUa *pChannelUa, int callReason, int callDetailReason, const char *function);

#define CCMSSetUaCallReason(ua, callReason, callDetailReason) CCMSCommonSetCallReason(ua, callReason, callDetailReason, __FUNCTION__)



void CCMSCommonUaGwConcurrencyTimerStop(CCMSControl *pCCMSControl, CCMSChannelUa *ua);
int CCMSCommonUaGwConcurrencyTimerRestart(CCMSControl *pCCMSControl, CCMSChannelUa *ua);

#endif
