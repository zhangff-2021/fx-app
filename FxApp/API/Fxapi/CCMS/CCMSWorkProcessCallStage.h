
#ifndef __CCMS_WORK_PROCESS_CALL_STAGE_H__
#define __CCMS_WORK_PROCESS_CALL_STAGE_H__

#include "CCMSCore.h"

int CCMSWorkProcessCallStageINIT(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageCOPH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageCOAH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageCOCB(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageCOCL(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageCOIN(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageCIPH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageCIAH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStagePNMU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageINMU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageIMCI(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStagePINC(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageIMCA(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageISWH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageINCH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageICTH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageSEVL(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);
int CCMSWorkProcessCallStageCEND(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData);


#endif

