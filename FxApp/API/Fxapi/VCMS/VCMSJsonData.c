#include <string.h>
#include <errno.h>
#include "json-c/json.h"
#include "json-c/json_object_private.h"
#include "BaseDefinition.h"
#include "VCMSCore.h"
#include "BaseJsonDefinition.h"

static int JsonObjectGetValue(struct json_object *obj, char *key, int type, void *data)
{
    if (NULL == obj || NULL == key)
    {
        return -1;
    }
    struct json_object *objvalue = NULL;
    int intvalue = 0;
    long int64value = 0;
    const char *strvalue = NULL;
    objvalue = json_object_object_get(obj, key);
    if (NULL == objvalue)
    {
       return -1;
    }
    switch (type)
    {
        case FX_JSONINT:
            intvalue = json_object_get_int(objvalue);
            *(int *)data = intvalue;
            break;
        case FX_JSONSTR:
            strvalue = json_object_get_string(objvalue);
            if (strvalue != NULL)
            {
                strcpy(data, strvalue);
            }
            break;
        case FX_JSONINT64:
            int64value = json_object_get_int64(objvalue);
            *(long *)data = int64value;
            break;
    }
    return 0;
}

int GetVCMS_FX_MSG_TYPE_TO_VCMS_enter_ivr(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_VCMS_enter_ivr_t     *pEnterIvrData = &msg_body->data.enterIvrData;

    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pEnterIvrData->session_id);

    return 0;
}

int GetVCMS_FX_MSG_TYPE_TO_VCMS_out_ivr(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    
    FX_MSG_TYPE_TO_VCMS_out_ivr_t     *pOutIvrData = &msg_body->data.outIvrData;

    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pOutIvrData->session_id);

    return 0;
}

int GetVCMS_FX_MSG_TYPE_TO_VCMS_state_data(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_VCMS_state_data_t     *pStateData = &msg_body->data.stateData;

    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pStateData->session_id);
    JsonObjectGetValue(obj, FX_JSON_STATE_DATA, FX_JSONSTR, (void *)pStateData->state_data);

    return 0;
}

int GetVCMS_FX_MSG_TYPE_TO_VCMS_dtmf_data(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_VCMS_dtmf_data_t     *pDtmfData = &msg_body->data.dtmfData;

    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pDtmfData->session_id);
    JsonObjectGetValue(obj, FX_JSON_DTMF_DATA, FX_JSONSTR, (void *)pDtmfData->dtmf_data);

    return 0;
}

int GetVCMS_FX_MSG_TYPE_TO_VCMS_speech_data(
    struct json_object  *obj,
    fx_msg_body_t       *msg_body)
{
    if(obj == NULL || msg_body == NULL)
    {
        return -1;
    }
    FX_MSG_TYPE_TO_VCMS_speech_data_t     *pSpeechData = &msg_body->data.speechData;

    JsonObjectGetValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pSpeechData->session_id);
    JsonObjectGetValue(obj, FX_JSON_SPEECH_DATA, FX_JSONSTR, (void *)pSpeechData->speech_data);

    return 0;
}

int VCMSPaserRecvExternalData(int msgType,char *msg_buf,unsigned long *seid,unsigned long *eid,fx_msg_body_t *msg_body)
{
    if(NULL == msg_buf || NULL == msg_body)
    {
        return -1;
    }
    struct json_object *obj = NULL, *objvalue = NULL;
    obj = json_tokener_parse(msg_buf);
    char *value = NULL;
    int ret = -1;
    
    if (NULL == obj)
    {
        return -1;
    }
    
    JsonObjectGetValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)seid);
    JsonObjectGetValue(obj, FX_JSON_EID, FX_JSONINT64, (void *)eid);

    switch (msgType)
    {
        case FX_MSG_TYPE_TO_VCMS_enter_ivr:
            ret = GetVCMS_FX_MSG_TYPE_TO_VCMS_enter_ivr(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_VCMS_out_ivr:
            ret = GetVCMS_FX_MSG_TYPE_TO_VCMS_out_ivr(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_VCMS_state_data:
            ret = GetVCMS_FX_MSG_TYPE_TO_VCMS_state_data(obj, msg_body);
            break;
        case FX_MSG_TYPE_TO_VCMS_dtmf_data:
            ret = GetVCMS_FX_MSG_TYPE_TO_VCMS_dtmf_data(obj, msg_body);
            break;            
        case FX_MSG_TYPE_TO_VCMS_speech_data:
            ret = GetVCMS_FX_MSG_TYPE_TO_VCMS_speech_data(obj, msg_body);
            break;
    }

on_return:
    json_object_put(obj);
    return 0;
}

#define FX_JSON_VCMS_NAME    "name"
#define FX_JSON_VCMS_VALUE   "value"

#define FX_JSON_VCMS_ACTION    "action"

#define FX_JSON_VCMS_VOICES  "voices"
#define FX_JSON_VCMS_VOICE   "voice"
#define FX_JSON_VCMS_LABEL   "label"
#define FX_JSON_VCMS_FILE_NAME   "file_name"
#define FX_JSON_VCMS_TEXT        "text"

#define FX_JSON_VCMS_CLASSS  "classs"
#define FX_JSON_VCMS_CLASS   "class"

#define FX_JSON_VCMS_QUESTIONS  "questions"
#define FX_JSON_VCMS_QUESTION_CLASS  "QuestionClass"
#define FX_JSON_VCMS_ANSWER_VOICEID  "AnswerVoiceId"

#define FX_JSON_VCMS_NODE_TREE             "nodetree"
#define FX_JSON_VCMS_NO_ANSWER_NODE_TREE   "noanswernodetree"
#define FX_JSON_VCMS_NO_MATCH_NODE_TREE    "nomatchnodetree"
#define FX_JSON_VCMS_QUESTION_NODE_TREE    "questionnodetree"
#define FX_JSON_VCMS_NODE                  "node"

#define FX_JSON_VCMS_PARM                 "parm"
#define FX_JSON_VCMS_PARM_VoiceId                    "VoiceId"
#define FX_JSON_VCMS_PARM_AllowSayTerminated         "AllowSayTerminated"
#define FX_JSON_VCMS_PARM_AllowDigitTerminated         "AllowDigitTerminated"
#define FX_JSON_VCMS_PARM_TimeDuration    "TimeDuration"
#define FX_JSON_VCMS_PARM_IsMatchQuestion "IsMatchQuestion"
#define FX_JSON_VCMS_PARM_Value1    "Value1"
#define FX_JSON_VCMS_PARM_Value2    "Value2"

#define FX_JSON_VCMS_PARM_DigitNum  "DigitNum"
#define FX_JSON_VCMS_PARM_IsEndKey  "IsEndKey"

#define FX_JSON_VCMS_PARM_Gid             "Gid"
#define FX_JSON_VCMS_PARM_QueueTime       "QueueTime"
#define FX_JSON_VCMS_PARM_RefuseNum       "RefuseNum"
#define FX_JSON_VCMS_PARM_RefuseTime      "RefuseTime"

#define FX_JSON_VCMS_EVENT                 "event"
#define FX_JSON_VCMS_EVENT_IvrStarted      "IvrStarted"
#define FX_JSON_VCMS_EVENT_PlayFinished      "PlayFinished"
#define FX_JSON_VCMS_EVENT_DigitTerminated   "DigitTerminated"
#define FX_JSON_VCMS_EVENT_SayTerminated     "SayTerminated"
#define FX_JSON_VCMS_EVENT_TimeOut         "TimeOut"
#define FX_JSON_VCMS_EVENT_NotMatch        "NotMatch"
#define FX_JSON_VCMS_EVENT_Equal        "Equal"
#define FX_JSON_VCMS_EVENT_Greater      "Greater"
#define FX_JSON_VCMS_EVENT_Less         "Less"
#define FX_JSON_VCMS_EVENT_GetFinished         "GetFinished"
#define FX_JSON_VCMS_EVENT_D0         "D0"
#define FX_JSON_VCMS_EVENT_D1         "D1"
#define FX_JSON_VCMS_EVENT_D2         "D2"
#define FX_JSON_VCMS_EVENT_D3         "D3"
#define FX_JSON_VCMS_EVENT_D4         "D4"
#define FX_JSON_VCMS_EVENT_D5         "D5"
#define FX_JSON_VCMS_EVENT_D6         "D6"
#define FX_JSON_VCMS_EVENT_D7         "D7"
#define FX_JSON_VCMS_EVENT_D8         "D8"
#define FX_JSON_VCMS_EVENT_D9         "D9"
#define FX_JSON_VCMS_EVENT_DA         "DA"
#define FX_JSON_VCMS_EVENT_DH         "DH"

#define FX_JSON_VCMS_EVENT_TransFinished         "TransFinished"
#define FX_JSON_VCMS_EVENT_AllBusySeat           "AllBusySeat"
#define FX_JSON_VCMS_EVENT_QueueTimeOut          "QueueTimeOut"
#define FX_JSON_VCMS_EVENT_NoAnswerSeat          "NoAnswerSeat"
#define FX_JSON_VCMS_EVENT_RingTimeout           "RingTimeout"


#define FX_JSON_VCMS_nextNode               "nextNode"


#define FX_JSON_VCMS_SET_VAR               "setVar"

/*
{
        "action": "Comp",
        "label": "no_match_compare_start",
        "name": "未匹配处理比较1",
        "parm": {
                  "Value1": "[no_match_compare_value]",
                  "Value2": "1"
        },
        "event": {
                  "Equal": "no_match_compare2",
                  "Greater": "no_match_compare2",
                  "Less": "no_match_play1"
        },
        "setVar": [{
                  "name": "[no_match_compare_node_label]",
                  "value": "[last_play_node_label]"
        }]
        "class":[
                            {
                                        "label": "listen_say1_yes",
                                        "name": "肯定中性回答",
                                        "nextNode": "compare_yes1",
                              },
                              {
                                        "label": "listen_say1_no",
                                        "name": "否定回答",
                                        "nextNode": "compare_no1",
                              },
        ]
}
*/
int VCMSPaserNodeData(struct json_object *nodeObj, int node_type, int index, ivr_node_data *pNode)
{
    char action[64] = {0};    
    char tmp[64] = {0};
    struct json_object *paramObj = NULL, *eventObj = NULL;
    struct json_object *setVarArrarObj = NULL, *setVarObj = NULL;    
    struct json_object *classArrarObj = NULL, *classObj = NULL;
    int i = 0;

    pNode->nodeType = node_type;
    JsonObjectGetValue(nodeObj, FX_JSON_VCMS_ACTION, FX_JSONSTR, (void *)action);
    pNode->action = VCMSCommonNodeActionGet(action);
    JsonObjectGetValue(nodeObj, FX_JSON_VCMS_LABEL, FX_JSONSTR, (void *)pNode->label);    
    JsonObjectGetValue(nodeObj, FX_JSON_VCMS_NAME, FX_JSONSTR, (void *)pNode->name);

    paramObj = json_object_object_get(nodeObj, FX_JSON_VCMS_PARM);
    eventObj = json_object_object_get(nodeObj, FX_JSON_VCMS_EVENT);
    switch(pNode->action)
    {
        case VCMS_IVR_NODE_START:
        {    
            ivr_node_data_start *pData = (ivr_node_data_start *)malloc(sizeof(ivr_node_data_start));
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_IvrStarted, FX_JSONSTR, (void *)pData->event_IvrStarted);
            pNode->data = pData;
            FxLog( LOG_LEVEL_DEBUG, "PaserNode", "%d %s param[] event[%s].", index, action, pData->event_IvrStarted);
            break;
        }
        case VCMS_IVR_NODE_PLAY:
        {     
            ivr_node_data_play *pData = (ivr_node_data_play *)malloc(sizeof(ivr_node_data_play));
            JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_VoiceId, FX_JSONSTR, (void *)pData->param_VoiceId);
            if(0 == JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_AllowSayTerminated, FX_JSONSTR, (void *)tmp))
            {
                pData->param_AllowSayTerminated = atoi(tmp);
            }
            if(0 == JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_AllowDigitTerminated, FX_JSONSTR, (void *)tmp))
            {
                pData->param_AllowDigitTerminated = atoi(tmp);
            }
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_PlayFinished, FX_JSONSTR, (void *)pData->event_PlayFinished);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_SayTerminated, FX_JSONSTR, (void *)pData->event_SayTerminated);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_DigitTerminated, FX_JSONSTR, (void *)pData->event_DigitTerminated);  
            pNode->data = pData;

            FxLog( LOG_LEVEL_DEBUG, "PaserNode", "%d %s param[%s] event[%s %s %s].", index, action, pData->param_VoiceId, 
            pData->event_PlayFinished, pData->event_SayTerminated, pData->event_DigitTerminated);
            break;
        }
        case VCMS_IVR_NODE_LISTEN:
        {     
            ivr_node_data_listen *pData = (ivr_node_data_listen *)malloc(sizeof(ivr_node_data_listen));
            JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_TimeDuration, FX_JSONSTR, (void *)tmp);        
            pData->param_TimeDuration = atoi(tmp);
            JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_IsMatchQuestion, FX_JSONSTR, (void *)tmp);
            pData->param_IsMatchQuestion = atoi(tmp);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_TimeOut, FX_JSONSTR, (void *)pData->event_TimeOut);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_NotMatch, FX_JSONSTR, (void *)pData->event_NotMatch);  

            FxLog( LOG_LEVEL_DEBUG, "PaserNode", "%d %s param[%d %d] event[%s %s].", index, action, pData->param_TimeDuration, 
                   pData->param_IsMatchQuestion, pData->event_TimeOut, pData->event_NotMatch);


            // 聚类处理
            classArrarObj = json_object_object_get(nodeObj, FX_JSON_VCMS_CLASS);
            if(classArrarObj)
            {
                pNode->classCnt = json_object_array_length(classArrarObj);
                if(pNode->classCnt>0)
                {
                    pNode->pClass  =  (ivr_node_class *)malloc(pNode->classCnt*sizeof(ivr_node_class)); 
                    memset(pNode->pClass, 0x0, pNode->classCnt*sizeof(ivr_node_class));
                    for(i = 0; i < pNode->classCnt; i++ )
                    {
                        classObj = json_object_array_get_idx(classArrarObj, i);        
                        JsonObjectGetValue(classObj, FX_JSON_VCMS_LABEL, FX_JSONSTR, (void *)pNode->pClass[i].label);
                        JsonObjectGetValue(classObj, FX_JSON_VCMS_nextNode, FX_JSONSTR, (void *)pNode->pClass[i].next_node_label);

                        FxLog( LOG_LEVEL_DEBUG, "PaserNode", "%d %s class[%d %s %s].", index, action, i,
                               pNode->pClass[i].label, pNode->pClass[i].next_node_label);

                    }
                }
            }

            pNode->data = pData;
            break;
        }
        case VCMS_IVR_NODE_DIGIT:
        {
            ivr_node_data_digit *pData = (ivr_node_data_digit *)malloc(sizeof(ivr_node_data_digit));

            JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_TimeDuration, FX_JSONSTR, (void *)tmp);        
            pData->param_TimeDuration = atoi(tmp);

            JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_DigitNum, FX_JSONSTR, (void *)tmp);        
            pData->param_DigitNum = atoi(tmp);

            if( 0 == JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_IsEndKey, FX_JSONSTR, (void *)tmp))
            {
                pData->param_IsEndKey = atoi(tmp);
            }
            
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_TimeOut, FX_JSONSTR, (void *)pData->event_TimeOut);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_GetFinished, FX_JSONSTR, (void *)pData->event_GetFinished);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_D0, FX_JSONSTR, (void *)pData->event_D0);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_D1, FX_JSONSTR, (void *)pData->event_D1);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_D2, FX_JSONSTR, (void *)pData->event_D2);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_D3, FX_JSONSTR, (void *)pData->event_D3);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_D4, FX_JSONSTR, (void *)pData->event_D4);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_D5, FX_JSONSTR, (void *)pData->event_D5);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_D6, FX_JSONSTR, (void *)pData->event_D6);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_D7, FX_JSONSTR, (void *)pData->event_D7);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_D8, FX_JSONSTR, (void *)pData->event_D8);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_D9, FX_JSONSTR, (void *)pData->event_D9);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_DA, FX_JSONSTR, (void *)pData->event_DA);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_DH, FX_JSONSTR, (void *)pData->event_DH); 
            
            pNode->data = pData;
            break;
        }
        case VCMS_IVR_NODE_TO_GROUP:
        {
            ivr_node_data_to_group *pData = (ivr_node_data_to_group *)malloc(sizeof(ivr_node_data_to_group));

            JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_Gid, FX_JSONSTR, (void *)tmp);        
            pData->param_Gid = FxAtol(tmp);
            if( 0 == JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_QueueTime, FX_JSONSTR, (void *)tmp))
            {
                pData->param_QueueTime = FxAtoi(tmp);
            }
            if( 0 == JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_RefuseNum, FX_JSONSTR, (void *)tmp))
            {
                pData->param_RefuseNum = FxAtoi(tmp);
            }
            if( 0 == JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_RefuseTime, FX_JSONSTR, (void *)tmp))
            {     
                pData->param_RefuseTime = FxAtoi(tmp);
            }
 
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_TransFinished, FX_JSONSTR, (void *)pData->event_TransFinished);            
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_AllBusySeat, FX_JSONSTR, (void *)pData->event_AllBusySeat);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_QueueTimeOut, FX_JSONSTR, (void *)pData->event_QueueTimeOut);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_NoAnswerSeat, FX_JSONSTR, (void *)pData->event_NoAnswerSeat);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_RingTimeout, FX_JSONSTR, (void *)pData->event_RingTimeout);

            pNode->data = pData;
            break;
        }
        case VCMS_IVR_NODE_COMP:
        {     
            ivr_node_data_to_comp *pData = (ivr_node_data_to_comp *)malloc(sizeof(ivr_node_data_to_comp));
            JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_Value1, FX_JSONSTR, (void *)pData->param_Value1);
            JsonObjectGetValue(paramObj, FX_JSON_VCMS_PARM_Value2, FX_JSONSTR, (void *)pData->param_Value2);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_Equal, FX_JSONSTR, (void *)pData->event_Equal);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_Greater, FX_JSONSTR, (void *)pData->event_Greater);
            JsonObjectGetValue(eventObj, FX_JSON_VCMS_EVENT_Less, FX_JSONSTR, (void *)pData->event_Less); 

            FxLog( LOG_LEVEL_DEBUG, "PaserNode", "%d %s param[value1:%s value2:%s] event[=%s >%s <%s].", index, action, pData->param_Value1, 
                   pData->param_Value2, pData->event_Equal, pData->event_Greater, pData->event_Less);
            pNode->data = pData;
            break;
        }
        case VCMS_IVR_NODE_OVER:        
            FxLog( LOG_LEVEL_DEBUG, "PaserNode", "%d %s [].", index, action);
            break;
        default:            
            FxLog( LOG_LEVEL_DEBUG, "PaserNode", "%d %s is not useful.", index, action);
            break;
    }

    // 赋值处理
    setVarArrarObj = json_object_object_get(nodeObj, FX_JSON_VCMS_SET_VAR);
    if(setVarArrarObj)
    {
        pNode->setVarCnt = json_object_array_length(setVarArrarObj);
        if(pNode->setVarCnt>0)
        {
            pNode->pSetVar =  (ivr_node_set_var *)malloc(pNode->setVarCnt*sizeof(ivr_node_set_var)); 
            memset(pNode->pSetVar, 0x0, pNode->setVarCnt*sizeof(ivr_node_set_var));
            for(i = 0; i < pNode->setVarCnt; i++ )
            {
                setVarObj = json_object_array_get_idx(setVarArrarObj, i);        
                JsonObjectGetValue(setVarObj, FX_JSON_VCMS_NAME, FX_JSONSTR, (void *)pNode->pSetVar[i].name);
                JsonObjectGetValue(setVarObj, FX_JSON_VCMS_VALUE, FX_JSONSTR, (void *)pNode->pSetVar[i].value);
                FxLog( LOG_LEVEL_DEBUG, "PaserNode", "%d %s SetVar[%d %s %s].", index, action, i, pNode->pSetVar[i].name, pNode->pSetVar[i].value);
            }
        }
    }
    return 0;
}

int VCMSPaserQuestionNodeData(struct json_object *nodeObj, int index, ivr_question_data *pNode)
{
    JsonObjectGetValue(nodeObj, FX_JSON_VCMS_LABEL, FX_JSONSTR, (void *)pNode->label);    
    JsonObjectGetValue(nodeObj, FX_JSON_VCMS_NAME, FX_JSONSTR, (void *)pNode->name); 
    JsonObjectGetValue(nodeObj, FX_JSON_VCMS_QUESTION_CLASS, FX_JSONSTR, (void *)pNode->questionClassLabel);    
    JsonObjectGetValue(nodeObj, FX_JSON_VCMS_ANSWER_VOICEID, FX_JSONSTR, (void *)pNode->answerVoiceIdLabel); 
    JsonObjectGetValue(nodeObj, FX_JSON_VCMS_nextNode, FX_JSONSTR, (void *)pNode->next_node_label);    

    FxLog( LOG_LEVEL_DEBUG, "PaserQuestionNode", "%d %s[%s] questionclass:%s answerVoiceId:%s next_node_label:%s.", index, pNode->label, pNode->name, pNode->questionClassLabel, 
    pNode->answerVoiceIdLabel,pNode->next_node_label);

    return 0;
}

int VCMSPaserFlowData(VCMSControl *pVCMSControl, char *msg_buf)
{
    struct json_object *obj = NULL;
    struct json_object *objvoices = NULL, *voicesArrarObj = NULL, *voiceObj = NULL;
    struct json_object *objclasss = NULL, *classArrarObj = NULL, *classObj = NULL, *textArrarObj = NULL, *textObj = NULL;    
    struct json_object *nodeTreeArrarObj = NULL, *noanswerArrarObj = NULL, *nomatchArrarObj = NULL, *noanswernodetree = NULL, *nomatchnodetree = NULL;
    struct json_object *node = NULL;
    struct json_object *objquestions = NULL, *questionArrarObj = NULL;    
    struct json_object *questionnodetree = NULL, *questionNodeArrarObj = NULL;

    char name[256] = {0};
    char tmpBuf[1024] = {0};
    int i = 0, j = 0;

    obj = json_tokener_parse(msg_buf);
    if(NULL == obj)
    {    
        FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "paser ivr failed.");
        return -1;
    }
    
    JsonObjectGetValue(obj, FX_JSON_VCMS_NAME, FX_JSONSTR, (void *)name);

    FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "paser ivr name: %s.", name);

    ivr_flow_data *pFlowData = NULL;    

    pFlowData =  (ivr_flow_data *)malloc(sizeof(ivr_flow_data));
    memset(pFlowData, 0, sizeof(ivr_flow_data));
    FX_strncpy(pFlowData->flow_name, name, sizeof(pFlowData->flow_name));

    /* 初始化提示音 */
    objvoices = json_object_object_get(obj, FX_JSON_VCMS_VOICES);
    if(NULL != objvoices)
    {
        voicesArrarObj = json_object_object_get(objvoices, FX_JSON_VCMS_VOICE);
        pFlowData->voiceCnt = json_object_array_length(voicesArrarObj);
        if(pFlowData->voiceCnt>0)
        {
            pFlowData->pVoice =  (ivr_flow_voice *)malloc(pFlowData->voiceCnt*sizeof(ivr_flow_voice));   
            memset(pFlowData->pVoice , 0, pFlowData->voiceCnt*sizeof(ivr_flow_voice));
        }
        for(i = 0; i < pFlowData->voiceCnt; i++ )
        {
            voiceObj = json_object_array_get_idx(voicesArrarObj, i);        
            JsonObjectGetValue(voiceObj, FX_JSON_VCMS_LABEL, FX_JSONSTR, (void *)pFlowData->pVoice[i].label);    
            JsonObjectGetValue(voiceObj, FX_JSON_VCMS_NAME, FX_JSONSTR, (void *)pFlowData->pVoice[i].name);
            JsonObjectGetValue(voiceObj, FX_JSON_VCMS_FILE_NAME, FX_JSONSTR, (void *)pFlowData->pVoice[i].file_name);
            JsonObjectGetValue(voiceObj, FX_JSON_VCMS_TEXT, FX_JSONSTR, (void *)tmpBuf);
            pFlowData->pVoice[i].text = (char *)malloc(strlen(tmpBuf)+1);
            strcpy(pFlowData->pVoice[i].text, tmpBuf);
            FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "voice %d [%s] [%s].", i+1, pFlowData->pVoice[i].label, pFlowData->pVoice[i].text);
        }
    }

    /* 初始化聚类 */
    objclasss = json_object_object_get(obj, FX_JSON_VCMS_CLASSS);
    if(NULL != objclasss)
    {
        classArrarObj = json_object_object_get(objclasss, FX_JSON_VCMS_CLASS);
        pFlowData->classCnt = json_object_array_length(classArrarObj);
        if(pFlowData->classCnt>0)
        {
            pFlowData->pClass =  (ivr_flow_class *)malloc(pFlowData->classCnt*sizeof(ivr_flow_class)); 
            memset(pFlowData->pClass , 0, pFlowData->classCnt*sizeof(ivr_flow_class));
        }
        for(i = 0; i < pFlowData->classCnt; i++ )
        {
            classObj = json_object_array_get_idx(classArrarObj, i);        
            JsonObjectGetValue(classObj, FX_JSON_VCMS_LABEL, FX_JSONSTR, (void *)pFlowData->pClass[i].label);    
            JsonObjectGetValue(classObj, FX_JSON_VCMS_NAME, FX_JSONSTR, (void *)pFlowData->pClass[i].name);

            FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "class %d [%s %s].", i+1, pFlowData->pClass[i].label, pFlowData->pClass[i].name);

            textArrarObj = json_object_object_get(classObj, FX_JSON_VCMS_TEXT);
    	    pFlowData->pClass[i].valueCnt = json_object_array_length(textArrarObj);
            pFlowData->pClass[i].pValue = (ivr_flow_class_value *)malloc(pFlowData->pClass[i].valueCnt*sizeof(ivr_flow_class_value)); 
            for(j = 0; j < pFlowData->pClass[i].valueCnt; j++)
            {
    		    textObj = json_object_array_get_idx(textArrarObj, j);
                strcpy(tmpBuf, json_object_to_json_string(textObj));
                tmpBuf[strlen(tmpBuf)-1] = '\0';
                pFlowData->pClass[i].pValue[j].value = (char *)malloc(strlen(tmpBuf)+1);
                strcpy(pFlowData->pClass[i].pValue[j].value, tmpBuf+1);
                
                FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "class %d [%s] %d[%s].", i+1, pFlowData->pClass[i].label,
                j+1,pFlowData->pClass[i].pValue[j].value);
            }
        }
    }

    /* 初始化问题库 */
    objquestions = json_object_object_get(obj, FX_JSON_VCMS_QUESTIONS);
    if(NULL != objquestions)
    {
        questionArrarObj = json_object_object_get(objquestions, FX_JSON_VCMS_NODE);    
        pFlowData->questionCnt = json_object_array_length(questionArrarObj);
        if(pFlowData->questionCnt>0)
        {
            pFlowData->pQuestion =  (ivr_question_data *)malloc(pFlowData->questionCnt*sizeof(ivr_question_data));
            memset(pFlowData->pQuestion, 0x0, pFlowData->questionCnt*sizeof(ivr_question_data));
        }   
        for(i = 0; i < pFlowData->questionCnt; i++ )
        {
            node = json_object_array_get_idx(questionArrarObj, i);        
            VCMSPaserQuestionNodeData(node, i, &pFlowData->pQuestion[i]);
        }
    }

    int nodeTreeCnt = 0, noAnswerNodeTreeCnt = 0, noMatchNodeTreeCnt = 0, questionNodeTreeCnt = 0;


    nodeTreeArrarObj = json_object_object_get(obj, FX_JSON_VCMS_NODE_TREE);  
    nodeTreeCnt = json_object_array_length(nodeTreeArrarObj);  
    noanswernodetree = json_object_object_get(obj, FX_JSON_VCMS_NO_ANSWER_NODE_TREE); 
    if(NULL != noanswernodetree)
    {
        noanswerArrarObj = json_object_object_get(noanswernodetree, FX_JSON_VCMS_NODE); 
        noAnswerNodeTreeCnt = json_object_array_length(noanswerArrarObj); 
    }
    nomatchnodetree = json_object_object_get(obj, FX_JSON_VCMS_NO_MATCH_NODE_TREE);
    if(NULL != nomatchnodetree)
    {
        nomatchArrarObj = json_object_object_get(nomatchnodetree, FX_JSON_VCMS_NODE);
        noMatchNodeTreeCnt = json_object_array_length(nomatchArrarObj);
    }
    questionnodetree = json_object_object_get(obj, FX_JSON_VCMS_QUESTION_NODE_TREE);
    if(NULL != questionnodetree)
    { 
        questionArrarObj = json_object_object_get(questionnodetree, FX_JSON_VCMS_NODE);
        questionNodeTreeCnt = json_object_array_length(questionArrarObj);
    }
    
    pFlowData->nodeCnt = nodeTreeCnt + noAnswerNodeTreeCnt + noMatchNodeTreeCnt+questionNodeTreeCnt;
    if(pFlowData->nodeCnt>0)
    {
        pFlowData->pNode =  (ivr_node_data *)malloc(pFlowData->nodeCnt*sizeof(ivr_node_data));
        memset(pFlowData->pNode, 0x0, pFlowData->nodeCnt*sizeof(ivr_node_data));
    }

    for(i = 0; i < nodeTreeCnt; i++ )
    {
        node = json_object_array_get_idx(nodeTreeArrarObj, i);        
        VCMSPaserNodeData(node, 0, i, &pFlowData->pNode[i]);
    }

    for(j = 0; j < noAnswerNodeTreeCnt; j++ )
    {
        node = json_object_array_get_idx(noanswerArrarObj, j);        
        VCMSPaserNodeData(node, 1, i, &pFlowData->pNode[i]);
        i++;
    }

    for(j = 0; j < noMatchNodeTreeCnt; j++ )
    {
        node = json_object_array_get_idx(nomatchArrarObj, j);        
        VCMSPaserNodeData(node, 2, i, &pFlowData->pNode[i]);
        i++;
    }

    for(j = 0; j < questionNodeTreeCnt; j++ )
    {
        node = json_object_array_get_idx(questionArrarObj, j);        
        VCMSPaserNodeData(node, 3, i, &pFlowData->pNode[i]);
        i++;
    }

    pVCMSControl->pFlowData = pFlowData;

    FxLog( LOG_LEVEL_DEBUG, pVCMSControl->ivrFlowId, "==================END===================");
    json_object_put(obj);
    return 0;    
}

int JsonObjectAddValue(struct json_object *obj, char *key, int type, void *data)
{
    int intvalue = 0;
    const char *strvalue = NULL;
    long int64 = 0;
    struct json_object *subobj = NULL;

    switch (type)
    {
        case FX_JSONINT:
            intvalue = *((int *)data);
            subobj = json_object_new_int(intvalue);
            break;
        case FX_JSONSTR:
            strvalue = (char *)data;
            if (0 == strlen(strvalue))
            {
                return -1;
            }
            subobj = json_object_new_string(strvalue);
            break;
        case FX_JSONINT64:
            int64 = *((long *)data);
            subobj = json_object_new_int64(int64);
            break;
        case FX_JSONOBJ:
            subobj = (struct json_object *)data;
            break;
    }
    if (NULL == subobj)
    {
        return -1;
    }
    json_object_object_add(obj, key, subobj);
    return 0;
}

#if 0
int AddBaseGroupControlJsonData(GroupControlMsgData *MsgData, struct json_object *obj)
{ 
    JsonObjectAddValue(obj, FX_JSON_MSGSRC, FX_JSONSTR, (void *)MsgData->msgSrc);
    if(MsgData->msgType == MSG_TYPE_GBALMQ_RSP)
    {
        return 0;
    }
    JsonObjectAddValue(obj, FX_JSON_SRCMQID, FX_JSONSTR, (void *)MsgData->msgSrcMqId);
    JsonObjectAddValue(obj, FX_JSON_MSGKEY, FX_JSONSTR, (void *)MsgData->msgKey);
    JsonObjectAddValue(obj, FX_JSON_MSGTYPE, FX_JSONINT, (void *)(&(MsgData->msgType)));
    JsonObjectAddValue(obj, FX_JSON_CCGEID, FX_JSONINT64, (void *)(&(MsgData->ccgeid)));
    JsonObjectAddValue(obj, FX_JSON_EID, FX_JSONSTR, (void *)MsgData->eid);
    if (MsgData->msgType != MSG_TYPE_MSG && MsgData->msgType != MSG_TYPE_GBALMQ_RSP)
    {
        JsonObjectAddValue(obj, FX_JSON_UANUMBER, FX_JSONSTR, (void *)MsgData->uaNumber);
    }
    JsonObjectAddValue(obj, FX_JSON_TIMESTAMP, FX_JSONINT64, (void *)(&(MsgData->timestamp)));
    JsonObjectAddValue(obj, FX_JSON_GROUPTYPE, FX_JSONINT, (void *)(&(MsgData->groupType)));
    JsonObjectAddValue(obj, FX_JSON_MSGID, FX_JSONSTR, (void *)MsgData->msgId);
    return 0;
}

int CreateTransferRspJsonData(
    GroupControlMsgData *msgData,
    struct json_object  *dataObj)
{
    if(msgData == NULL || dataObj == NULL)
    {
        return -1;
    }

    GroupControlMsgDataTransferRsp *transferRsp = &(msgData->data.TransferRsp);
    JsonObjectAddValue(dataObj, FX_JSON_ACTION, FX_JSONINT, (void *)(&(transferRsp->action)));
    JsonObjectAddValue(dataObj, FX_JSON_REASON, FX_JSONINT, (void *)(&(transferRsp->reason)));
    return 0;
}

int CreateCallinLockJsonData(
    GroupControlMsgData *msgData,
    struct json_object  *dataObj)
{
    if(msgData == NULL || dataObj == NULL)
    {
        return -1;
    }

    GroupControlMsgDataTransferLock *transferLock = &(msgData->data.TransferLock);
    JsonObjectAddValue(dataObj, FX_JSON_ACTION, FX_JSONINT, (void *)(&(transferLock->action)));
    JsonObjectAddValue(dataObj, FX_JSON_CCNUMBER, FX_JSONSTR, (void *)(transferLock->ccNumber));
    JsonObjectAddValue(dataObj, FX_JSON_GROUP_INDEX_ID, FX_JSONSTR, (void *)(transferLock->groupId));

    return 0;
}

int CreateCallSeatJsonData(
    GroupControlMsgData *msgData,
    struct json_object *dataObj)
{
    if(msgData == NULL || dataObj == NULL)
    {
        return -1;
    }

    GroupControlMsgDataCallSeat *callSeat = &(msgData->data.callSeat);
    JsonObjectAddValue(dataObj, FX_JSON_ACTION, FX_JSONINT, (void *)(&(callSeat->action)));
    JsonObjectAddValue(dataObj, FX_JSON_SEATNUMBER, FX_JSONSTR, (void *)(callSeat->seatNumber));

    return 0;
}

int CreateTransferQueueQuitJsonData(
    GroupControlMsgData *msgData,
    struct json_object  *dataObj)
{
    if(msgData == NULL || dataObj == NULL)
    {
        return -1;
    }

    GroupControlMsgDataTransferLeave *transferLeave = &(msgData->data.TransferLeave);
    JsonObjectAddValue(dataObj, FX_JSON_ACTION, FX_JSONINT, (void *)(&(transferLeave->action)));
    JsonObjectAddValue(dataObj, FX_JSON_REASON, FX_JSONINT, (void *)(&(transferLeave->reason)));

    return 0;
}

#endif

int CreatVCMSJsonData(fx_msg_t *pMsgData, char *buff)
{
    struct json_object *obj = NULL;
    char key[32] = {0};
    obj = json_object_new_object();
    const char *strptr = NULL;
    if (NULL == obj)
    {
        return -1;
    }

    JsonObjectAddValue(obj, FX_JSON_MSG_NAME, FX_JSONSTR, (void *)pMsgData->msgName);
    JsonObjectAddValue(obj, FX_JSON_MSG_ADDR, FX_JSONSTR, (void *)pMsgData->msgAddr);
    JsonObjectAddValue(obj, FX_JSON_SEID, FX_JSONINT64, (void *)(&(pMsgData->seid)));
    JsonObjectAddValue(obj, FX_JSON_EID, FX_JSONINT64, (void *)(&(pMsgData->eid)));
    JsonObjectAddValue(obj, FX_JSON_SESSION_ID, FX_JSONSTR, (void *)pMsgData->msgKey);
    
    switch (pMsgData->msgType)
    {
        case FX_MSG_TYPE_TO_CCMS_start_play:
        {
            FX_MSG_TYPE_TO_CCMS_start_play_t *pStartPlayData = &(pMsgData->data.msg_body.data.startPlayData);
            JsonObjectAddValue(obj, FX_JSON_FILE_NAME, FX_JSONSTR, (void *)pStartPlayData->file_name);
            JsonObjectAddValue(obj, FX_JSON_ALLOW_SAY, FX_JSONINT, (void *)(&(pStartPlayData->is_allow_say)));
            JsonObjectAddValue(obj, FX_JSON_ALLOW_DIGIT, FX_JSONINT, (void *)(&(pStartPlayData->is_allow_digit)));
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_start_digit:
        {
            FX_MSG_TYPE_TO_CCMS_start_digit_t *pStartDigitData = &(pMsgData->data.msg_body.data.startDigitData);
            JsonObjectAddValue(obj, FX_JSON_TIME_DURATION, FX_JSONINT, (void *)(&(pStartDigitData->time_duration)));            
            JsonObjectAddValue(obj, FX_JSON_DIGIT_NUM, FX_JSONINT, (void *)(&(pStartDigitData->digit_num)));
            JsonObjectAddValue(obj, FX_JSON_IS_END_KEY, FX_JSONINT, (void *)(&(pStartDigitData->is_end_key)));
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_start_say:
        {
            FX_MSG_TYPE_TO_CCMS_start_say_t *pStartSayData = &(pMsgData->data.msg_body.data.startSayData);
            JsonObjectAddValue(obj, FX_JSON_TIME_DURATION, FX_JSONINT, (void *)(&(pStartSayData->time_duration)));
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_trans_seat:
        {
            FX_MSG_TYPE_TO_CCMS_trans_seat_t *pTransSeatData = &(pMsgData->data.msg_body.data.transSeatData);            
            JsonObjectAddValue(obj, FX_JSON_TRANS_UID, FX_JSONINT64, (void *)(&(pTransSeatData->uid)));
            JsonObjectAddValue(obj, FX_JSON_QUEUE_TIME, FX_JSONINT, (void *)(&(pTransSeatData->queueTime)));
            break;
        }
        case FX_MSG_TYPE_TO_CCMS_trans_group:
        {
            FX_MSG_TYPE_TO_CCMS_trans_group_t *pTransGroupData = &(pMsgData->data.msg_body.data.transGroupData);
            JsonObjectAddValue(obj, FX_JSON_TRANS_GID, FX_JSONINT64, (void *)(&(pTransGroupData->gid)));
            JsonObjectAddValue(obj, FX_JSON_QUEUE_TIME, FX_JSONINT, (void *)(&(pTransGroupData->queueTime)));
            JsonObjectAddValue(obj, FX_JSON_REFUSE_NUM, FX_JSONINT, (void *)(&(pTransGroupData->refuseNum)));
            JsonObjectAddValue(obj, FX_JSON_REFUSE_TIME, FX_JSONINT, (void *)(&(pTransGroupData->refuseTime)));
            break;
        }
    }

on_return:
    strptr = json_object_to_json_string(obj);
    if (NULL == strptr)
    {
        return -1;
    }
    strcpy(buff, strptr);
    json_object_put(obj);
    return 0;
}

