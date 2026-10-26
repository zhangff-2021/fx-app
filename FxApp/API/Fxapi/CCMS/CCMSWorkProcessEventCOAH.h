
#ifndef __CCMS_WORK_PROCESS_EVENT_COAH_H__
#define __CCMS_WORK_PROCESS_EVENT_COAH_H__

#include "CCMSCore.h"

int CCMSWorkProcessEventCOAH_SL_IA(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessEventCOAH_SD_RX(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessEventCOAH_SD_HU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessEventCOAH_SD_AW(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);

#endif

