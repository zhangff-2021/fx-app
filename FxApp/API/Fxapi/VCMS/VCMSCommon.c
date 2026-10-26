#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include "thread_pool.h"
#include "LogApi.h"
#include "VCMSCore.h"
#include "VCMSCommon.h"
#include "VCMSTimerProcess.h"
#include "VCMSText.h"
#include "VCMSTextDefaultIVR.h"

inline int Get_NLP_Index_Quick()
{
    srand((unsigned)time(NULL) + rand()); 
    return rand() % 64;
}

static void VCMSCommonVariableMalloc(VCMSCallNode *pCallNode, char *key)
{
    pCallNode->variableData[pCallNode->variableCnt] = (ivr_flow_variable *)malloc(sizeof(ivr_flow_variable));
    memset(pCallNode->variableData[pCallNode->variableCnt], 0x0, sizeof(ivr_flow_variable)); 
    strcpy(pCallNode->variableData[pCallNode->variableCnt]->key, key);
    pCallNode->variableCnt++;
    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "VariableMalloc: %d %s.", pCallNode->variableCnt-1, key);
}

char *VCMSCommonVariableGet(VCMSCallNode *pCallNode, char *name)
{
    int i = 0;

    if( name[0] != '[' )
    {
        FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "VariableGet: %s is not Variable.", name);
        return NULL;
    }
  
    for( ; i < pCallNode->variableCnt; i++)
    {
        if( 0 == strcmp(pCallNode->variableData[i]->key,name))
        {
            break;
        }
    }

    if(i == pCallNode->variableCnt)
    { 
        FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "VariableGet: %s is NULL.", name);
        return NULL;    
    }

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "VariableGet: %d %s [%s].",i, name, pCallNode->variableData[i]->value);
    return pCallNode->variableData[i]->value;
}

static int VCMSCommonVariableSet(VCMSCallNode *pCallNode, char *name, char *value)
{
    int i = 0;

    if( name[0] != '[' ) 
    {
        FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "VariableSet: %s is not Variable.", name);
        return -1;
    }
    
    for( ; i < pCallNode->variableCnt; i++)
    {
        if( 0 == strcmp(pCallNode->variableData[i]->key,name))
        {
            break;
        }
    }

    if(i == pCallNode->variableCnt)
    {
        VCMSCommonVariableMalloc(pCallNode, name);     
    }

    if( value[0] == '[' )
    {
        char *tmpValue = VCMSCommonVariableGet(pCallNode,value);

        if(!tmpValue)
        {
            FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "VariableSet: %d %s %s is not VariableGet, return.", i, pCallNode->variableData[i]->key, value);
            return -1;
        }
        
        FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "VariableSet: %d %s [ %s -> %s]", i, pCallNode->variableData[i]->key, pCallNode->variableData[i]->value, tmpValue);
        strcpy(pCallNode->variableData[i]->value, tmpValue);
    }
    else 
    {
        FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "VariableSet: %d %s [ %s -> %s]", i, pCallNode->variableData[i]->key, pCallNode->variableData[i]->value, value); 
        strcpy(pCallNode->variableData[i]->value, value);
    }
    return 0;
}

/*
*  节点中设置变量处理
*/
static int VCMSCommonIvrNodeVariableSet(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    if( pCallNode->pNode->setVarCnt > 0)
    {
        int i = 0;
        for(;i<pCallNode->pNode->setVarCnt; i++)
        {
            VCMSCommonVariableSet(pCallNode, 
                                  pCallNode->pNode->pSetVar[i].name, 
                                  pCallNode->pNode->pSetVar[i].value);
        }
    }
    return 0;
}

/*
*  通过label 获取节点信息
*/
static ivr_node_data *VCMSCommonIvrNodeGet(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, char *label)
{
    int i = 0;
    for(;i<pVCMSControl->pFlowData->nodeCnt;i++)
    {
        if( 0 == strcmp(pVCMSControl->pFlowData->pNode[i].label,label))
        {
            return &pVCMSControl->pFlowData->pNode[i];
        }
    }

    if( label[0] == '[' )
    {
        char *value = VCMSCommonVariableGet(pCallNode,label);
        if(value == NULL)
        {
            return NULL;
        }
        
        for(i=0;i<pVCMSControl->pFlowData->nodeCnt;i++)
        {
            if( 0 == strcmp(pVCMSControl->pFlowData->pNode[i].label,value))
            {
                return &pVCMSControl->pFlowData->pNode[i];
            }
        }
    }
    
    return NULL;
}

ivr_flow_voice *VCMSCommonIvrVoiceGet(VCMSControl *pVCMSControl, char *label)
{
    int i = 0;
    for(;i<pVCMSControl->pFlowData->voiceCnt;i++)
    {
        if( 0 == strcmp(pVCMSControl->pFlowData->pVoice[i].label,label))
        {
            return &pVCMSControl->pFlowData->pVoice[i];
        }
    }
    return NULL;
}

ivr_flow_class *VCMSCommonFlowClassGet(VCMSControl *pVCMSControl, char *label)
{
    int i = 0;
    for(;i<pVCMSControl->pFlowData->classCnt;i++)
    {
        if( 0 == strcmp(pVCMSControl->pFlowData->pClass[i].label,label))
        {
            return &pVCMSControl->pFlowData->pClass[i];
        }
    }
    return NULL;
}


static int VCMSCommonIvrNodeStartProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "StartProcessParamFunc: %s ... ", pCallNode->pNode->label);

    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
    return 0;
}

static int VCMSCommonIvrNodePlayProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    ivr_node_data_play *pData = (ivr_node_data_play *)pCallNode->pNode->data;

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "PlayProcessParamFunc: %s ... ", pCallNode->pNode->label);

    //1.  给CCMS 发送播放提示音请求
    VCMSSendMsg(pVCMSControl, pCallNode, FX_MSG_TYPE_TO_CCMS_start_play, pData);

    VCMSCommonVariableSet(pCallNode, "[sys_last_play_label]", pCallNode->pNode->label);
    if(0 == pCallNode->pNode->nodeType )
    {
        VCMSCommonVariableSet(pCallNode, "[sys_last_play_node_label]", pCallNode->pNode->label);
    }
    
    // 2. 启动定时器 默认最大300s

    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
    return 0;
}

static int VCMSCommonIvrNodeListenProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    ivr_node_data_listen *pData = (ivr_node_data_listen *)pCallNode->pNode->data;
    char *pLastSay = NULL;

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "ListenProcessParamFunc: %s ... ", pCallNode->pNode->label);

    // 1. 查看是否存在last digit 或者 last say
    pLastSay = VCMSCommonVariableGet(pCallNode, "[lastSay]");
    if( NULL != pLastSay && '\0' != pLastSay[0])
    {
        FX_MSG_TYPE_TO_VCMS_speech_data_t speechData;
        
        memset(&speechData, 0x0, sizeof(FX_MSG_TYPE_TO_VCMS_speech_data_t));
        FX_strncpy(speechData.speech_data, pLastSay, sizeof(speechData.speech_data));

        VCMSCommonVariableSet(pCallNode, "[lastSay]", "");
        
        VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
        
        VCMSCommonIvrNodeEvent(pVCMSControl, pCallNode, VCMS_IVR_EVENT_SAY_DATA, &speechData);
        return 0;
    }

    // 2. 通知收号或者听说话
    VCMSSendMsg(pVCMSControl, pCallNode, FX_MSG_TYPE_TO_CCMS_start_say, pData);  
   
    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
    return 0;
}

static int VCMSCommonIvrNodeDigitProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    ivr_node_data_digit *pData = (ivr_node_data_digit *)pCallNode->pNode->data;

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "DigitProcessParamFunc: %s ... ", pCallNode->pNode->label);

    VCMSSendMsg(pVCMSControl, pCallNode, FX_MSG_TYPE_TO_CCMS_start_digit, pData);  

    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
    return 0;
}

static int VCMSCommonIvrNodeListenAndDigitProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "ListenAndDigitProcessParamFunc: %s ... ", pCallNode->pNode->label);

    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
    return 0;
}

static int VCMSCommonIvrNodeToGroupProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    ivr_node_data_to_group *pData = (ivr_node_data_to_group *)pCallNode->pNode->data;

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "ToGroupProcessParamFunc: %s ... ", pCallNode->pNode->label);

    VCMSSendMsg(pVCMSControl, pCallNode, FX_MSG_TYPE_TO_CCMS_trans_group, pData);

    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
    return 0;
}

static int VCMSCommonIvrNodeToSeatProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    ivr_node_data_to_seat *pData = (ivr_node_data_to_seat *)pCallNode->pNode->data;

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "ToSeatProcessParamFunc: %s ... ", pCallNode->pNode->label);

    VCMSSendMsg(pVCMSControl, pCallNode, FX_MSG_TYPE_TO_CCMS_trans_seat, pData);

    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
    return 0;
}

static int VCMSCommonIvrNodeToOutPhoneProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "ToOutPhoneProcessParamFunc: %s ... ", pCallNode->pNode->label);

    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
    return 0;
}

static int VCMSCommonIvrNodeCompProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{   
    ivr_node_data_to_comp *pData = (ivr_node_data_to_comp *)pCallNode->pNode->data;
    
    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "CompProcessParamFunc: %s ... ", pCallNode->pNode->label);

    char *v1 = VCMSCommonVariableGet(pCallNode, pData->param_Value1);
    char *v2 = VCMSCommonVariableGet(pCallNode, pData->param_Value2);
    int value1 = 0, value2 = 0;

    if( NULL != v1 && '\0' != v1[0])
    {
        value1 = atoi(v1);
    }
    else if('[' != pData->param_Value1[0])
    {
        value1 = atoi(pData->param_Value1);
    }

    if( NULL != v2 && '\0' != v2[0])
    {
        value2 = atoi(v2);
    }
    else if('[' != pData->param_Value2[0])
    { 
        value2 = atoi(pData->param_Value2);
    }

    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);

    if(value1 == value2)
    {
        VCMSCommonIvrNodeEvent(pVCMSControl, pCallNode, VCMS_IVR_EVENT_EQUAL, NULL);
    }
    else if(value1 > value2)
    {
        VCMSCommonIvrNodeEvent(pVCMSControl, pCallNode, VCMS_IVR_EVENT_GREATER, NULL);
    }
    else
    {
        VCMSCommonIvrNodeEvent(pVCMSControl, pCallNode, VCMS_IVR_EVENT_LESS, NULL);
    }    
    return 0;
}

static int VCMSCommonIvrNodeSetVarProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "SetVarProcessParamFunc: %s ... ", pCallNode->pNode->label);

    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
    return 0;
}

static int VCMSCommonIvrNodeOverProcessParamFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode)
{
    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "OverProcessParamFunc: %s ... ", pCallNode->pNode->label);

    // 通知CCMS IVR处理结束
    VCMSSendMsg(pVCMSControl, pCallNode, FX_MSG_TYPE_TO_CCMS_ivr_over, NULL);
    
    VCMSCommonIvrNodeVariableSet(pVCMSControl, pCallNode);
    return 0;
}

static int VCMSCommonIvrNodeStartProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    ivr_node_data_start *pData = (ivr_node_data_start *)pCallNode->pNode->data;
    ivr_node_data       *pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_IvrStarted);

    if( NULL == pNextNode)
    {
        // 异常处理，通知通话ivr节点结束
        return -1;
    }
    
    pCallNode->pNode = pNextNode;

    return VCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pVCMSControl->ivrFlowId, VCMS_EVENT_IVR_ENTER_NODE, pCallNode);
}

static int VCMSCommonIvrNodePlayProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    ivr_node_data_play *pData = (ivr_node_data_play *)pCallNode->pNode->data;
    ivr_node_data       *pNextNode = NULL;

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "PlayProcessEventFunc: event:%d", event);

    if(VCMS_IVR_EVENT_PLAY_FINISHED == event)
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_PlayFinished);
    }
    else if(VCMS_IVR_EVENT_SAY_DATA == event)
    {
        FX_MSG_TYPE_TO_VCMS_speech_data_t *pSpeechData = (FX_MSG_TYPE_TO_VCMS_speech_data_t *)data;    
    
        // 赋值内部变量 LastSay
        VCMSCommonVariableSet(pCallNode, "[lastSay]", pSpeechData->speech_data);
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_SayTerminated);
    }
    else if(VCMS_IVR_EVENT_DTMF_DATA == event)
    {
        // 赋值内部变量 LastDigit
        FX_MSG_TYPE_TO_VCMS_dtmf_data_t *pDtmfData = (FX_MSG_TYPE_TO_VCMS_dtmf_data_t *)data;    

        VCMSCommonVariableSet(pCallNode, "[lastDigit]", pDtmfData->dtmf_data);

        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_DigitTerminated);
    }
    
    pCallNode->pNode = pNextNode;

    return VCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pVCMSControl->ivrFlowId, VCMS_EVENT_IVR_ENTER_NODE, pCallNode);
}

static int VCMSCommonIvrNodeListenProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    ivr_node_data_listen *pData = (ivr_node_data_listen *)pCallNode->pNode->data;
    ivr_node_data       *pNextNode = NULL;

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "ListenProcessEventFunc: event:%d", event);

    if(VCMS_IVR_EVENT_SAY_DATA == event)
    {
        int i = 0, j = 0;
        int index = Get_NLP_Index_Quick();
        char buf[1024] = {0};
        ivr_flow_class *pClass = NULL;
        char *rsp_buf = NULL, *rsp_log = NULL;
        int  rsp_len = 0;
        float sorce = 0, max_sorce = 0;
        float max_sorce_list[16] = {0};
        
        // 进行相似度检查
        //9999 后续做异步处理
        
        FX_MSG_TYPE_TO_VCMS_speech_data_t *pSpeechData = (FX_MSG_TYPE_TO_VCMS_speech_data_t *)data;
        
        FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "===> SpeechData:%s", 
               pSpeechData->speech_data);

        if(pCallNode->pNode->classCnt <= 0)
        {
            goto on_question_handle;
        }

        for(;i < pCallNode->pNode->classCnt;i++)
        {
            pClass = VCMSCommonFlowClassGet(pVCMSControl, pCallNode->pNode->pClass[i].label);       
            if(!pClass)
            {
                FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "======> No%d. %s is not useful", 
                       i, pCallNode->pNode->pClass[i].label);
            }  

            FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "======> No%d. %s %s Start", 
                       i, pCallNode->pNode->pClass[i].label, pClass->name);
            for(j =0;j<pClass->valueCnt;j++)
            {
                snprintf(buf,sizeof(buf),"%s:%s", pSpeechData->speech_data, pClass->pValue[j].value);
                if(0 == NLPChannelConnectToServer(index, buf, strlen(buf), &rsp_buf, &rsp_len, &rsp_log))
                {
                    sorce = atof(rsp_buf);
                    FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "======> No%d. %s score:[%s] %f.", 
                               i, buf, rsp_buf, sorce);
                    if(sorce >= 0.9)
                    {
                        break;
                    }
                    else if(sorce > max_sorce )
                    {
                        max_sorce = sorce;
                    }
                }
                else
                {
                    FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "======> No%d. %s rsp_log:[%s]", 
                               i, buf, rsp_log);
                }
                FREE_IF_NOT_NULL(rsp_buf);
            }

            if(j == pClass->valueCnt)
            {
                max_sorce_list[i] = max_sorce;  
                max_sorce = 0;
            }
            else
            {
                break;
            }
        }

        if(i < pCallNode->pNode->classCnt)
        {
            pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pCallNode->pNode->pClass[i].next_node_label);
        }
        else
        {            
            for(i = 0; i < pCallNode->pNode->classCnt; i++)
            {
                if( max_sorce < max_sorce_list[i] )
                {
                    j = i;
                    max_sorce = max_sorce_list[i];
                    FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "======> No%d max_sorce:%f", j, max_sorce);
                }
            }

            if(max_sorce > 0.55)
            {
                pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pCallNode->pNode->pClass[j].next_node_label);
            }
        }

on_question_handle:
        if( NULL == pNextNode)
        {
            float question_max_sorce_list[1024] = {0};
        
            /* 匹配问题库 */
            for( i =0; i<pVCMSControl->pFlowData->questionCnt; i++)
            {
                pClass = VCMSCommonFlowClassGet(pVCMSControl, pVCMSControl->pFlowData->pQuestion[i].questionClassLabel);       
                if(!pClass)
                {
                    FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "======> No%d. %s is not useful", 
                           i, pCallNode->pNode->pClass[i].label);
                }  

                FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "======> No%d. %s %s Start", 
                           i, pClass->label, pClass->name);
                for(j =0;j<pClass->valueCnt;j++)
                {
                    snprintf(buf,sizeof(buf),"%s:%s", pSpeechData->speech_data, pClass->pValue[j].value);
                    if(0 == NLPChannelConnectToServer(index, buf, strlen(buf), &rsp_buf, &rsp_len, &rsp_log))
                    {
                        sorce = atof(rsp_buf);
                        FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "======> No%d. %s score:[%s] %f.", 
                                   i, buf, rsp_buf, sorce);
                        if(sorce >= 0.9)
                        {
                            break;
                        }
                        else if(sorce > max_sorce )
                        {
                            max_sorce = sorce;
                        }
                    }
                    else
                    {
                        FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "======> No%d. %s rsp_log:[%s]", 
                                   i, buf, rsp_log);
                    }
                    FREE_IF_NOT_NULL(rsp_buf);
                }

                if(j == pClass->valueCnt)
                {
                    question_max_sorce_list[i] = max_sorce;  
                    max_sorce = 0;
                }
                else
                {
                    break;
                }
            }

            if(i < pCallNode->pNode->classCnt)
            {            
                VCMSCommonVariableSet(pCallNode, "[sys_answer_question_voice_id]", pVCMSControl->pFlowData->pQuestion[i].answerVoiceIdLabel);
                pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pVCMSControl->pFlowData->pQuestion[i].next_node_label);
            }
            else
            {
                for(i = 0; i < pVCMSControl->pFlowData->questionCnt; i++)
                {
                    if( max_sorce < question_max_sorce_list[i] )
                    {
                        j = i;
                        max_sorce = question_max_sorce_list[i];
                        FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "======> No%d max_sorce:%f", j, max_sorce);
                    }
                }

                if(max_sorce > 0.55)
                {                
                    VCMSCommonVariableSet(pCallNode, "[sys_answer_question_voice_id]", pVCMSControl->pFlowData->pQuestion[j].answerVoiceIdLabel);
                    pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pVCMSControl->pFlowData->pQuestion[j].next_node_label);
                }
                else
                {
                    pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_NotMatch);
                }
            }
        }
    }
    else if(VCMS_IVR_EVENT_LISTEN_TIMEOUT == event)
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_TimeOut);
    }

    pCallNode->pNode = pNextNode;

    return VCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pVCMSControl->ivrFlowId, VCMS_EVENT_IVR_ENTER_NODE, pCallNode);
}

static int VCMSCommonIvrNodeDigitProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    ivr_node_data_digit *pData = (ivr_node_data_digit *)pCallNode->pNode->data;
    ivr_node_data       *pNextNode = NULL;

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "DigitProcessEventFunc: event:%d", event);

    switch(event)
    {
        case VCMS_IVR_EVENT_DTMF_DATA:
        {
            FX_MSG_TYPE_TO_VCMS_dtmf_data_t *pDtmfData = (FX_MSG_TYPE_TO_VCMS_dtmf_data_t *)data;    
        
            pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_GetFinished);
            break;
        }
        case VCMS_IVR_EVENT_DIGIT_TIMEOUT:
        {
            pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_TimeOut);
            break;
        }
    }

    pCallNode->pNode = pNextNode;

    return VCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pVCMSControl->ivrFlowId, VCMS_EVENT_IVR_ENTER_NODE, pCallNode);
}

static int VCMSCommonIvrNodeListenAndDigitProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    return 0;
}

static int VCMSCommonIvrNodeToGroupProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    ivr_node_data_to_group *pData = (ivr_node_data_to_group *)pCallNode->pNode->data;
    ivr_node_data       *pNextNode = NULL;

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "ToGroupProcessEventFunc: event:%d", event);

    if(VCMS_IVR_EVENT_TransFinished == event)
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_TransFinished);
    }
    else if(VCMS_IVR_EVENT_AllBusySeat == event)
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_AllBusySeat);
    }
    else if(VCMS_IVR_EVENT_QueueTimeOut == event)
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_QueueTimeOut);
    }
    else if(VCMS_IVR_EVENT_NoAnswerSeat == event)
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_NoAnswerSeat);
    }
    else if(VCMS_IVR_EVENT_RingTimeout == event)
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_RingTimeout);
    } 
    else
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_AllBusySeat);
    }
    
    pCallNode->pNode = pNextNode;

    return VCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pVCMSControl->ivrFlowId, VCMS_EVENT_IVR_ENTER_NODE, pCallNode);
}

static int VCMSCommonIvrNodeToSeatProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    return 0;
}

static int VCMSCommonIvrNodeToOutPhoneProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    return 0;
}

static int VCMSCommonIvrNodeCompProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    ivr_node_data_to_comp *pData = (ivr_node_data_to_comp *)pCallNode->pNode->data;
    ivr_node_data       *pNextNode = NULL;

    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "CompProcessEventFunc: event:%d", event);

    if(VCMS_IVR_EVENT_EQUAL == event)
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_Equal);
    }
    else if(VCMS_IVR_EVENT_GREATER == event)
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_Greater);
    }
    else
    {
        pNextNode = VCMSCommonIvrNodeGet(pVCMSControl, pCallNode, pData->event_Less);
    }
    
    pCallNode->pNode = pNextNode;

    return VCMSDistributeThreadWithLock(TASK_TYPE_InternalEvent, pVCMSControl->ivrFlowId, VCMS_EVENT_IVR_ENTER_NODE, pCallNode);
}

static int VCMSCommonIvrNodeSetVarProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    return 0;
}

static int VCMSCommonIvrNodeOverProcessEventFunc(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    FxLog( LOG_LEVEL_DEBUG, pCallNode->sessionId, "OverProcessEventFunc: event:%d", event);

    return 0;
}

static ivr_node_process ivr_node_fun_proc[] = {
    {VCMS_IVR_NODE_START,              "Start",           VCMSCommonIvrNodeStartProcessParamFunc,         VCMSCommonIvrNodeStartProcessEventFunc,  NULL},
    {VCMS_IVR_NODE_PLAY,               "Play",            VCMSCommonIvrNodePlayProcessParamFunc,          VCMSCommonIvrNodePlayProcessEventFunc,        NULL},
    {VCMS_IVR_NODE_LISTEN,             "Listen",          VCMSCommonIvrNodeListenProcessParamFunc,        VCMSCommonIvrNodeListenProcessEventFunc,       NULL},
    {VCMS_IVR_NODE_DIGIT,              "Digit",           VCMSCommonIvrNodeDigitProcessParamFunc,         VCMSCommonIvrNodeDigitProcessEventFunc,   NULL},
    {VCMS_IVR_NODE_LISTEN_AND_DIGIT,   "ListenAndDigit",  VCMSCommonIvrNodeListenAndDigitProcessParamFunc,VCMSCommonIvrNodeListenAndDigitProcessEventFunc, NULL},
    {VCMS_IVR_NODE_TO_GROUP,           "ToGroup",         VCMSCommonIvrNodeToGroupProcessParamFunc,       VCMSCommonIvrNodeToGroupProcessEventFunc,   NULL},
    {VCMS_IVR_NODE_TO_SEAT,            "ToSeat",          VCMSCommonIvrNodeToSeatProcessParamFunc,        VCMSCommonIvrNodeToSeatProcessEventFunc,    NULL},
    {VCMS_IVR_NODE_TO_OUTPHONE,        "ToOutPhone",      VCMSCommonIvrNodeToOutPhoneProcessParamFunc,    VCMSCommonIvrNodeToOutPhoneProcessEventFunc,   NULL},
    {VCMS_IVR_NODE_COMP,               "Comp",            VCMSCommonIvrNodeCompProcessParamFunc,          VCMSCommonIvrNodeCompProcessEventFunc,       NULL},
    {VCMS_IVR_NODE_SETVAR,             "SetVar",          VCMSCommonIvrNodeSetVarProcessParamFunc,        VCMSCommonIvrNodeSetVarProcessEventFunc,     NULL},
    {VCMS_IVR_NODE_OVER,               "Over",            VCMSCommonIvrNodeOverProcessParamFunc,          VCMSCommonIvrNodeOverProcessEventFunc,       NULL},
};

int VCMSCommonIvrNodeEvent(VCMSControl *pVCMSControl, VCMSCallNode *pCallNode, int event, void *data)
{
    int action = pCallNode->pNode->action;

    if( VCMS_IVR_EVENT_IN_NODE == event )
    {
        return ivr_node_fun_proc[action].ivr_node_proc_param(pVCMSControl, pCallNode);
    }
    else
    {
        return ivr_node_fun_proc[action].ivr_node_proc_event(pVCMSControl, pCallNode, event, data); 
    }
    return 0;
}

int VCMSCommonIvrFlowParse(VCMSControl *pVCMSControl)
{
    char *p  = strstr(pVCMSControl->ivrFlowId,"_");
    char *p1 = strstr(p+1,"_");

    pVCMSControl->flowId = FxAtol(p1+1);

    switch(pVCMSControl->flowId)
    {
        case 10: 
            return VCMSPaserFlowData(pVCMSControl, IVR_DEMO1);
        default: // 默认流程
            return VCMSPaserFlowData(pVCMSControl, DEFAULT_IVR_FLOW);   
    }
    return -1;
}

int VCMSCommonIvrFlowRelease(VCMSControl *pVCMSControl)
{
    return 0;
}

int VCMSCommonNodeActionGet(char *action)
{
    int i = 0;
    for(;i<VCMS_IVR_NODE_MAX;i++)
    {
        if( 0 == strcmp(ivr_node_fun_proc[i].name,action))
        {
            return i;
        }
    }
    return -1;
}

