#ifndef __PCMS_COMMON_H__
#define __PCMS_COMMON_H__

#include "BaseDefinition.h"

int PCMSCommonSetSipPhoneState(PCMSControl *pPCMSControl, int state, const char *function);

#define PCMSSetSipPhoneState(pPCMSControl, state) PCMSCommonSetSipPhoneState(pPCMSControl, state, __FUNCTION__)


#endif
