
#include "GCMSCore.h"
#include "GCMSHashTable.h"
#include "GCMSWorkProcess.h"
#include "GCMSThreadPool.h"
#include "redis_api.h"

static int GCMSMsgJsonEventGet(int msgType, fx_msg_body_t *msg_body, int *event)
{
    switch ( msgType )
    {
        case FX_MSG_TYPE_CCMS_TO_GCMS_trans_group:
        {
            *event = GCMS_EVENT_TRANS_GROUP;
            break;
        }
        case FX_MSG_TYPE_CCMS_TO_GCMS_trans_over:
        {
            *event = GCMS_EVENT_TRANS_OVER;
            break;
        }
        case FX_MSG_TYPE_ACMS_TO_GCMS_acc_state:
        {
            *event = GCMS_EVENT_ACC_STATE;
            break;
        }
        case FX_MSG_TYPE_ACMS_TO_GCMS_lock_result:
        {
            *event = GCMS_EVENT_LOCK_RESULT;
            break;
        }
    	default:
    	    return -1;
    }   

    return 0;
}

static int GCMSThreadRuningExternalProcess(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{
    fx_msg_t     *msg = pTaskData->msg;
    fx_msg_body_t msg_body;
    int           event = 0;

    if( FALSE == pGCMSControl->useful )
    {            
        GCMSCoreData    *gCoreData =GCMSCoreDataGet();
        char specIntId[MAX_BUF_LENGTH_128] = {0};
        fxRedisCacheChannelDataGet(REDIS_DB_GCMS_MQ, msg->msgKey, specIntId);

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
    if(0 != GCMSPaserRecvExternalData(msg->msgType, msg->data.msg_buf, &msg->seid, &msg->eid, &msg_body))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "Parse json failed");
    	goto on_error;
    }

    // get event
    if(0 != GCMSMsgJsonEventGet(msg->msgType, &msg_body, &event))
    {
    	FxDevLog(LOG_LEVEL_ERROR, msg->msgKey, "GetJsonEvent failed.");
    	goto on_error;
    }

    memcpy(&msg->data.msg_body, &msg_body, sizeof(fx_msg_body_t));
    
    // add task  
    return GCMSDistributeThreadWithLock(TASK_TYPE_ParseMsg,msg->msgKey,event,msg);

 on_error:
    FX_FREE(msg);
    return -1;
}

static int GCMSThreadRuningProcess(GCMSControl *pGCMSControl, fx_task_data_t *pTaskData)
{    
    if( TASK_TYPE_OutMsg == pTaskData->taskType )
    {
        return GCMSThreadRuningExternalProcess(pGCMSControl,pTaskData);
    }
    else if( TASK_TYPE_ParseMsg == pTaskData->taskType )
    { 
        int ret = 0;
        
        if( FALSE == pGCMSControl->useful )
        {
            if( 0 != GCMSWorkInit(pGCMSControl, pTaskData))
            {
                return -1;     
            }
        }

        ret = GCMSWorkProcess(pGCMSControl, pTaskData);
        FX_FREE(pTaskData->msg);
        return ret;
    }
    else // TASK_TYPE_InternalEvent TASK_TYPE_TimerEvent
    {
        return GCMSWorkProcess(pGCMSControl, pTaskData);
    }
}

int GCMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data)
{    
    GCMSThreadPoolPara *p_data = (GCMSThreadPoolPara *)thread_data;
    fx_task_data_t *pTaskData = (fx_task_data_t *)data;
    GCMSThreadInfoStoreData storeData;
    int i = 0;
    
    /* 判断并保存msgKey */
    memset(&storeData,0x0,sizeof(GCMSThreadInfoStoreData));
    GCMS_hash_get_data(pTaskData->msgKey, &storeData);
    if(storeData.pGCMSControl == NULL)
    {
        FxLog( LOG_LEVEL_ERROR, pTaskData->msgKey, "GCMS_hash_get_data not failed.");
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
        p_data->node[i] = (GCMSThreadPoolParaNode *)malloc(sizeof(GCMSThreadPoolParaNode));
        strcpy(p_data->node[i]->msgKey, pTaskData->msgKey);
        p_data->count++;        
        //FxLog( LOG_LEVEL_INFO, pTaskData->msgKey, "save to p_data count=%d, i=%d, msgKey=%s success.", p_data->count, i, p_data->node[i]->msgKey);
    }
 
    return GCMSThreadRuningProcess(storeData.pGCMSControl, (fx_task_data_t *)pTaskData);
}

int GCMSThreadRuningFree(int thread_index, char *thread_data)
{
    GCMSThreadPoolPara *p_data = (GCMSThreadPoolPara *)thread_data;
    int ret = 0, i = 0;

    //FxLog( LOG_LEVEL_INFO, "Debug", "thread_data=%p.",p_data);

    for(;i<p_data->count;i++)
    {      
        /* 更新刚处理完毕的企业的t_index */
        ret = GCMS_hash_reset_t_index(p_data->node[i]->msgKey, thread_index);
        if(ret != HashTableNoError)
        {
            FxLog(LOG_LEVEL_ERROR, p_data->node[i]->msgKey, "GCMS_reset_t_index, ret:%d", ret);
        }
        free(p_data->node[i]);
    }
    p_data->count = 0;
    return 0;
}
