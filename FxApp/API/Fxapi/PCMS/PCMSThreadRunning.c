
#include "PCMSCore.h"
#include "PCMSHashTable.h"
#include "PCMSWorkProcess.h"
#include "PCMSThreadPool.h"
#include "redis_api.h"

static int PCMSMsgJsonEventGet(int msgType, fx_msg_body_t *msg_body, int *event)
{
    switch ( msgType )
    {
        case FX_MSG_TYPE_RCMS_TO_PCMS_REGS_SUCCESS:
        {
            *event = PCMS_EVENT_REGS;
            break;
        }
        case FX_MSG_TYPE_RCMS_TO_PCMS_UNREGS_SUCCESS:
        {
            *event = PCMS_EVENT_UNREGS;
            break;
        }
    	default:
    	    return -1;
    }   

    return 0;
}

static int PCMSThreadRuningExternalProcess(PCMSControl *pPCMSControl, fx_task_data_t *pTaskData)
{
    fx_msg_t     *msg = pTaskData->msg;
    fx_msg_body_t msg_body;
    int           event = 0;

    if( FALSE == pPCMSControl->useful )
    {            
        PCMSCoreData    *gCoreData = PCMSCoreDataGet();
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_PCMS_MQ, msg->msgKey, specIntId);

        if( specIntId[0] != '\0' &&
            0 != strcmp(specIntId, gCoreData->func_array[1].channel_name) )
        {
            // 9999 ×ª·¢´¦Àí
            
            goto on_error;
        }
    }
    
    memset(&msg_body, 0x0, sizeof(fx_msg_body_t));

    // 9999 FS ä¿®æ”¹åŽ åˆ é™¤
    switch(msg->msgType)
    {
        case FX_MSG_TYPE_TO_ACMS_REGS_SUCCESS:
        {
            msg->msgType = FX_MSG_TYPE_RCMS_TO_PCMS_REGS_SUCCESS;
            break;
        }
        case FX_MSG_TYPE_TO_ACMS_UNREGS_SUCCESS:
        {
            msg->msgType = FX_MSG_TYPE_RCMS_TO_PCMS_UNREGS_SUCCESS;
            break;
        }
    }

    // paser json 
    if(0 != PCMSPaserRecvExternalData(msg->msgType, msg->data.msg_buf, &msg->seid, &msg->eid, &msg_body))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "Parse json failed");
    	goto on_error;
    }

    // get event
    if(0 != PCMSMsgJsonEventGet(msg->msgType, &msg_body, &event))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "GetJsonEvent failed.");
    	goto on_error;
    }

    memcpy(&msg->data.msg_body, &msg_body, sizeof(fx_msg_body_t));
    
    // add task  
    return PCMSDistributeThreadWithLock(TASK_TYPE_ParseMsg,msg->msgKey,event,msg);

 on_error:
    FX_FREE(msg);
    return -1;
}

static int PCMSThreadRuningProcess(PCMSControl *pPCMSControl, fx_task_data_t *pTaskData)
{    
    if( TASK_TYPE_OutMsg == pTaskData->taskType )
    {
        return PCMSThreadRuningExternalProcess(pPCMSControl,pTaskData);
    }
    else if( TASK_TYPE_ParseMsg == pTaskData->taskType )
    { 
        int ret = 0;
        
        if( FALSE == pPCMSControl->useful )
        {
            if( 0 != PCMSWorkInit(pPCMSControl, pTaskData))
            {
                return -1;     
            }
        }

        ret = PCMSWorkProcess(pPCMSControl, pTaskData);
        FX_FREE(pTaskData->msg);
        return ret;
    }
    else // TASK_TYPE_InternalEvent TASK_TYPE_TimerEvent
    {
        return PCMSWorkProcess(pPCMSControl, pTaskData);
    }
}

int PCMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data)
{    
    PCMSThreadPoolPara *p_data = (PCMSThreadPoolPara *)thread_data;
    fx_task_data_t *pTaskData = (fx_task_data_t *)data;
    PCMSThreadInfoStoreData storeData;
    int i = 0;
    
    /* ÅÐ¶Ï²¢±£´æmsgKey */
    memset(&storeData,0x0,sizeof(PCMSThreadInfoStoreData));
    PCMS_hash_get_data(pTaskData->msgKey, &storeData);
    if(storeData.pPCMSControl == NULL)
    {
        FxLog( LOG_LEVEL_ERROR, pTaskData->msgKey, "PCMS_hash_get_data not failed.");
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
        p_data->node[i] = (PCMSThreadPoolParaNode *)malloc(sizeof(PCMSThreadPoolParaNode));
        strcpy(p_data->node[i]->msgKey, pTaskData->msgKey);
        p_data->count++;        
        //FxLog( LOG_LEVEL_INFO, pTaskData->msgKey, "save to p_data count=%d, i=%d, msgKey=%s success.", p_data->count, i, p_data->node[i]->msgKey);
    }
 
    return PCMSThreadRuningProcess(storeData.pPCMSControl, (fx_task_data_t *)pTaskData);
}

int PCMSThreadRuningFree(int thread_index, char *thread_data)
{
    PCMSThreadPoolPara *p_data = (PCMSThreadPoolPara *)thread_data;
    int ret = 0, i = 0;

    //FxLog( LOG_LEVEL_INFO, "Debug", "thread_data=%p.",p_data);

    for(;i<p_data->count;i++)
    {      
        /* ¸üÐÂ¸Õ´¦ÀíÍê±ÏµÄÆóÒµµÄt_index */
        ret = PCMS_hash_reset_t_index(p_data->node[i]->msgKey, thread_index);
        if(ret != HashTableNoError)
        {
            FxLog(LOG_LEVEL_ERROR, p_data->node[i]->msgKey, "PCMS_reset_t_index, ret:%d", ret);
        }
        free(p_data->node[i]);
    }
    p_data->count = 0;
    return 0;
}
