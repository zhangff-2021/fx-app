
#include "CCMSWorkProcessCallStage.h"

#include "CCMSWorkProcessEventCOPH.h"
#include "CCMSWorkProcessEventCOAH.h"
#include "CCMSWorkProcessEventISWH.h"

int CCMSWorkProcessCallStageINIT(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{       
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage init process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_SM_CO:
            return CCMSWorkProcessEventInit_SM_CO(pCCMSControl, pTaskData);
        case CCMS_EVENT_AI_CO:
            return CCMSWorkProcessEventInit_AI_CO(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_CI:
            return CCMSWorkProcessEventInit_CL_CI(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_CO:        
        default:
            return -1;
    }    
    return -1;
}

int CCMSWorkProcessCallStageCOPH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage coph process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_SL_IP:
            return CCMSWorkProcessEventCOPH_SL_IP(pCCMSControl, pTaskData);
        case CCMS_EVENT_AI_IP:
            return CCMSWorkProcessEventCOPH_AI_IP(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_CO: 
            return CCMSWorkProcessEventCOPH_SD_CO(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_RP:
            return CCMSWorkProcessEventCOPH_SM_RP(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_CT:  
            return CCMSWorkProcessEventCOPH_SM_CT(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_CT:
            return CCMSWorkProcessEventCOPH_SD_CT(pCCMSControl, pTaskData);
        default:
            return -1;
    }    
    return -1;
}

int CCMSWorkProcessCallStageCOAH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage coah process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_SL_IA:
            return CCMSWorkProcessEventCOAH_SL_IA(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_RX:
            return CCMSWorkProcessEventCOAH_SD_RX(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_HU:
            return CCMSWorkProcessEventCOAH_SD_HU(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_AW:
            return CCMSWorkProcessEventCOAH_SD_AW(pCCMSControl, pTaskData);        
        default:
            return -1;
    }
    return -1;
}

int CCMSWorkProcessCallStageCOCB(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage cocb process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_SL_IB:
            return CCMSWorkProcessEventCOCB_SL_IB(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_RX:
            return CCMSWorkProcessEventCOCB_SD_RX(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_HU:
            return CCMSWorkProcessEventCOCB_SD_HU(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_AW:
            return CCMSWorkProcessEventCOCB_SD_AW(pCCMSControl, pTaskData);        
        default:
            return -1;
    }
    return 0;
}

int CCMSWorkProcessCallStageCOCL(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage cocl process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_CL_IL:
        case CCMS_EVENT_SL_IL:
            return CCMSWorkProcessEventCOCL_SL_IL(pCCMSControl, pTaskData);
            
        case CCMS_EVENT_CL_RX:
            return CCMSWorkProcessEventCOCL_CL_RX(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_MC:
            return CCMSWorkProcessEventCOCL_CL_MC(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_AW:
            return CCMSWorkProcessEventCOCL_CL_AW(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_HU:
            return CCMSWorkProcessEventCOCL_CL_HU(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_CF:
            return CCMSWorkProcessEventCOCL_CL_CF(pCCMSControl, pTaskData);


        case CCMS_EVENT_SD_RX: 
            return CCMSWorkProcessEventCOCL_SD_RX(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_MC:  
            return CCMSWorkProcessEventCOCL_SD_MC(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_AW:
            return CCMSWorkProcessEventCOCL_SD_AW(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_HU:
            return CCMSWorkProcessEventCOCL_SD_HU(pCCMSControl, pTaskData);
        default:
            return -1;
    }
    return -1;
}

int CCMSWorkProcessCallStageCOIN(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage coin process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_SL_IN:
            return CCMSWorkProcessEventCOIN_SL_IN(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_RP:
            return CCMSWorkProcessEventCOIN_SM_RP(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_RX:
            return CCMSWorkProcessEventCOIN_SM_RX(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_RF:
            return CCMSWorkProcessEventCOIN_SM_RF(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_CT:
            return CCMSWorkProcessEventCOIN_SM_CT(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_AW:
            return CCMSWorkProcessEventCOIN_SM_AW(pCCMSControl, pTaskData);
            
            
        case CCMS_EVENT_SD_RX:
            return CCMSWorkProcessEventCOIN_SD_RX(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_MC:
            return CCMSWorkProcessEventCOIN_SD_MC(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_CM:
            return CCMSWorkProcessEventCOIN_SD_CM(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_HU:
            return CCMSWorkProcessEventCOIN_SD_HU(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_AW:
            return CCMSWorkProcessEventCOIN_SD_AW(pCCMSControl, pTaskData);        
        default:
            return -1;
    }  
    return -1;
}

int CCMSWorkProcessCallStageCIPH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage ciph process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_CI_IP:
            return CCMSWorkProcessEventCIPH_CI_IP(pCCMSControl, pTaskData);
        default:
            return -1;
    }    
    return -1;
}

int CCMSWorkProcessCallStageCIAH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage ciah process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_CI_IA:
            return CCMSWorkProcessEventCIAH_CI_IA(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_RX:
            return CCMSWorkProcessEventCIAH_CL_RX(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_AW:
            return CCMSWorkProcessEventCIAH_CL_AW(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_HU:
        default:
            return -1;
    }
    return -1;
}

int CCMSWorkProcessCallStagePNMU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage pnmu process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_CI_IN:
            return CCMSWorkProcessEventPNMU_CI_IN(pCCMSControl, pTaskData);
        default:
            return -1;
    }
    return -1;
}

int CCMSWorkProcessCallStageINMU(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage inmu process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_CI_IM:
            return CCMSWorkProcessEventINMU_CI_IM(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_HU:    
            return CCMSWorkProcessEventINMU_CL_HU(pCCMSControl, pTaskData);
        default:
            return CCMSWorkProcessEventINMU_DF(pCCMSControl, pTaskData);
    }
    return -1;
}

int CCMSWorkProcessCallStageIMCI(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage imci process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_SL_IN:
            return CCMSWorkProcessEventIMCI_SL_IN(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_RP:
            return CCMSWorkProcessEventIMCI_SM_RP(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_RX:
            return CCMSWorkProcessEventIMCI_SM_RX(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_RF:
            return CCMSWorkProcessEventIMCI_SM_RF(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_CT:
            return CCMSWorkProcessEventIMCI_SM_CT(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_AW:
            return CCMSWorkProcessEventIMCI_SM_AW(pCCMSControl, pTaskData);
            
            
        case CCMS_EVENT_SD_RX:
            return CCMSWorkProcessEventIMCI_SD_RX(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_MC:
            return CCMSWorkProcessEventIMCI_SD_MC(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_CM:
            return CCMSWorkProcessEventIMCI_SD_CM(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_HU:
            return CCMSWorkProcessEventIMCI_SD_HU(pCCMSControl, pTaskData);
        case CCMS_EVENT_SD_AW:
            return CCMSWorkProcessEventIMCI_SD_AW(pCCMSControl, pTaskData);  

        case CCMS_EVENT_CL_HU:
            return CCMSWorkProcessEventIMCI_CL_HU(pCCMSControl, pTaskData); 
        default:
            return -1;
    }  
    return -1;
}

int CCMSWorkProcessCallStagePINC(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage pinc process event=%d.", pTaskData->event);
    return 0;
}

int CCMSWorkProcessCallStageIMCA(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage imca process event=%d.", pTaskData->event);
    return 0;
}

int CCMSWorkProcessCallStageISWH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage iswh process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_CL_IW:  
            return CCMSWorkProcessEventISWH_CL_IW(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_HU:
            return CCMSWorkProcessEventISWH_CL_HU(pCCMSControl, pTaskData); 
        case CCMS_EVENT_SD_HU:
            return CCMSWorkProcessEventISWH_SD_HU(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_HU: 
            return CCMSWorkProcessEventISWH_SM_HU(pCCMSControl, pTaskData);  
        default:
            return CCMSWorkProcessEventISWH_DF(pCCMSControl, pTaskData);
    }
    return -1;
}

int CCMSWorkProcessCallStageINCH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage inch process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_SL_IC:
            return CCMSWorkProcessEventINCH_SL_IC(pCCMSControl, pTaskData);
        case CCMS_EVENT_CL_HU:
            return CCMSWorkProcessEventINCH_CL_HU(pCCMSControl, pTaskData); 
        case CCMS_EVENT_SD_HU:
            return CCMSWorkProcessEventINCH_SD_HU(pCCMSControl, pTaskData);
        case CCMS_EVENT_SM_HU: 
            return CCMSWorkProcessEventINCH_SM_HU(pCCMSControl, pTaskData);
        default:
            return -1;
    }
    return -1;
}

int CCMSWorkProcessCallStageICTH(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage icth process event=%d.", pTaskData->event);
    return 0;
}

int CCMSWorkProcessCallStageSEVL(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage sevl process event=%d.", pTaskData->event);
    return 0;
}

int CCMSWorkProcessCallStageCEND(CCMSControl *pCCMSControl, fx_task_data_t *pTaskData)
{    
    FxLog(LOG_LEVEL_INFO, pCCMSControl->sessionId, "callstage cend process event=%d.", pTaskData->event);
    switch (pTaskData->event)
    {
        case CCMS_EVENT_CL_HU:
            return CCMSWorkProcessEventCEND_CL_HU(pCCMSControl, pTaskData); 
        case CCMS_EVENT_SD_HU:
            return CCMSWorkProcessEventCEND_SD_HU(pCCMSControl, pTaskData);
        case CCMS_EVENT_CC_RS:
            return CCMSWorkProcessEventCEND_CC_RS(pCCMSControl, pTaskData);
        default:
            return -1;
    }
    return -1;
}

