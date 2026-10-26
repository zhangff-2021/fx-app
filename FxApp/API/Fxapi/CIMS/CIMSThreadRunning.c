
#include "CIMSCore.h"
#include "CIMSHashTable.h"
#include "CIMSWorkProcess.h"
#include "CIMSThreadPool.h"
#include "redis_api.h"

static int CIMSMsgJsonEventGet(int msgType, fx_msg_body_t *msg_body, int *event)
{
    switch ( msgType )
    {
        case FX_MSG_TYPE_FS_SD_call_state:
        {
            *event = CIMS_EVENT_MCCP_CALLSTATE;
            break;
        }
        case FX_MSG_TYPE_TO_CIMS_callout_callin_rsp:
        {
            *event = CIMS_EVENT_CALLOUT_CALLIN_RSP;
            break;
        }
    	default:
    	    return -1;
    }   

    return 0;
}

static int CIMSThreadRuningExternalProcess(CIMSControl *pCIMSControl, fx_task_data_t *pTaskData)
{
    fx_msg_t     *msg = pTaskData->msg;
    fx_msg_body_t msg_body;
    int           event = 0;

    if( FALSE == pCIMSControl->useful )
    {            
        CIMSCoreData    *gCoreData =CIMSCoreDataGet();
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_CIMS_MQ, msg->msgKey, specIntId);

        if( specIntId[0] != '\0' &&
            0 != strcmp(specIntId, gCoreData->func_array[1].channel_name) )
        {
            // 9999 转发处理
            FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "transfer handle...");
            
            goto on_error;
        }
    }
    
    memset(&msg_body, 0x0, sizeof(fx_msg_body_t));

    // paser json 
    if(0 != CIMSPaserRecvExternalData(msg->msgType, msg->data.msg_buf, &msg->seid, &msg->eid, &msg_body))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "Parse json failed");
    	goto on_error;
    }

    // get event
    if(0 != CIMSMsgJsonEventGet(msg->msgType, &msg_body, &event))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "GetJsonEvent failed.");
    	goto on_error;
    }

    memcpy(&msg->data.msg_body, &msg_body, sizeof(fx_msg_body_t));
    
    // add task  
    return CIMSDistributeThreadWithLock(TASK_TYPE_ParseMsg,msg->msgKey,event,msg);

 on_error:
    FX_FREE(msg);
    return -1;
}

static int CIMSThreadRuningProcess(CIMSControl *pCIMSControl, fx_task_data_t *pTaskData)
{    
    if( TASK_TYPE_OutMsg == pTaskData->taskType )
    {
        return CIMSThreadRuningExternalProcess(pCIMSControl,pTaskData);
    }
    else if( TASK_TYPE_ParseMsg == pTaskData->taskType )
    { 
        int ret = 0;
        
        if( FALSE == pCIMSControl->useful )
        {
            if( 0 != CIMSWorkInit(pCIMSControl, pTaskData))
            {
                return -1;     
            }
        }

        ret = CIMSWorkProcess(pCIMSControl, pTaskData);
        FX_FREE(pTaskData->msg);
        return ret;
    }
    else // TASK_TYPE_InternalEvent TASK_TYPE_TimerEvent
    {
        return CIMSWorkProcess(pCIMSControl, pTaskData);
    }
}

int CIMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data)
{    
    CIMSThreadPoolPara *p_data = (CIMSThreadPoolPara *)thread_data;
    fx_task_data_t *pTaskData = (fx_task_data_t *)data;
    CIMSThreadInfoStoreData storeData;
    int i = 0;
    
    /* 判断并保存msgKey */
    memset(&storeData,0x0,sizeof(CIMSThreadInfoStoreData));
    CIMS_hash_get_data(pTaskData->msgKey, &storeData);
    if(storeData.pCIMSControl == NULL)
    {
        FxLog( LOG_LEVEL_ERROR, pTaskData->msgKey, "CIMS_hash_get_data not failed.");
        return -1;
    }

    //FxLog( LOG_LEVEL_INFO, "MAIN", "thread_data=%p.",p_data);
   
    for(;i<p_data->count;i++)
    {
        if( 0 == strcmp(p_data->node[i]->msgKey, pTaskData->msgKey) )
        {
            break;
        }
    }
    
    if(i == p_data->count)
    {
        p_data->node[i] = (CIMSThreadPoolParaNode *)malloc(sizeof(CIMSThreadPoolParaNode));
        strcpy(p_data->node[i]->msgKey, pTaskData->msgKey);
        p_data->count++;        
        //FxLog( LOG_LEVEL_INFO, pTaskData->msgKey, "save to p_data count=%d, i=%d, msgKey=%s success.", p_data->count, i, p_data->node[i]->msgKey);
    }
 
    return CIMSThreadRuningProcess(storeData.pCIMSControl, (fx_task_data_t *)pTaskData);
}

int CIMSThreadRuningFree(int thread_index, char *thread_data)
{
    CIMSThreadPoolPara *p_data = (CIMSThreadPoolPara *)thread_data;
    int ret = 0, i = 0;

    //FxLog( LOG_LEVEL_INFO, "Debug", "thread_data=%p.",p_data);

    for(;i<p_data->count;i++)
    {      
        /* 更新刚处理完毕的企业的t_index */
        ret = CIMS_hash_reset_t_index(p_data->node[i]->msgKey, thread_index);
        if(ret != HashTableNoError)
        {
            FxLog(LOG_LEVEL_ERROR, p_data->node[i]->msgKey, "CIMS_reset_t_index, ret:%d", ret);
        }
        free(p_data->node[i]);
    }
    p_data->count = 0;
    return 0;
}
