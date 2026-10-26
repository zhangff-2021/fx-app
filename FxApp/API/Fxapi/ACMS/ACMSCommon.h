#ifndef __ACMS_COMMON_H__
#define __ACMS_COMMON_H__

#include "BaseDefinition.h"

typedef int (*account_state_process_function)(ACMSControl *pACMSControl);

typedef int (*account_state_check_set_function)(ACMSControl *pACMSControl, int state);

typedef int (*account_state_timer_function)(ACMSControl *pACMSControl);

typedef struct __account_state_process__{
    FXAccountState                        account_state;
    char                                  account_state_name[64];
    account_state_process_function        account_state_proc_fun;
    account_state_check_set_function      account_state_check_set_fun; 
    account_state_timer_function          account_state_timer_fun;
}account_state_process;

int ACMSCommonSetAccountState(ACMSControl *pACMSControl, int state, const char *function);

#define ACMSSetAccountState(pACMSControl, state) ACMSCommonSetAccountState(pACMSControl, state, __FUNCTION__)

int ACMSCommonCheckAccountState(ACMSControl *pACMSControl, const char *function);

#define ACMSCheckAccountState(pACMSControl) ACMSCommonCheckAccountState(pACMSControl, __FUNCTION__)

static inline int ACMSCommonGetAccountState(ACMSControl *pACMSControl)
{
    return pACMSControl->state;
}

#endif
