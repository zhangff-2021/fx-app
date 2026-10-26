#include "GCMSCallList.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GCMSCore.h"

#define GCMS_CALL_LIST "callList"

void GCMSCallListInit(
    GCMSCallList *callList)
{
    INIT_LIST_HEAD(&callList->head);
    callList->callCount = 0;
    
    FxLog(LOG_LEVEL_DEBUG, GCMS_CALL_LIST, "callListInit, callList=%p[%d].", callList, callList->callCount);
    return;
}

void GCMSCallListAdd(
    GCMSCallList          *callList,
    GCMSCallNode       *callNode)
{
    list_add_head(&callNode->e, &callList->head);
    callList->callCount++;
    
    FxLog(LOG_LEVEL_DEBUG, GCMS_CALL_LIST, "callNodeAdd, callNode=%p to callList=%p[%d].", callNode, callList, callList->callCount);
    return;
}

void GCMSCallListDel(
    GCMSCallList           *callList,
    GCMSCallNode        *callNode)
{
    list_del(&callNode->e);
    callList->callCount--;  
    
    FxLog(LOG_LEVEL_DEBUG, GCMS_CALL_LIST, "callNodeDel, callNode=%p from callList=%p[%d].", callNode, callList, callList->callCount);
    return;
}

GCMSCallNode *GCMSCallNodeInit(char *groupId,char *sessionId, char *customerNumber, 
                                      int queueTime, int refuseNum, int refuseTime, 
                                      int refuseCurNum, char *refuseAccList, char *ccmsMqId)
{
    GCMSCallNode *node = NULL;

    node = FX_MALLOC(GCMSCallNode);
    memset(node, 0x0, sizeof(GCMSCallNode));
    Fx_strncpy(node->groupId,groupId,sizeof(node->groupId));
    Fx_strncpy(node->sessionId,sessionId,sizeof(node->sessionId));
    Fx_strncpy(node->customerNumber,customerNumber,sizeof(node->customerNumber));
    node->queueTime = queueTime; 
    node->refuseNum = refuseNum;
    node->refuseTime = refuseTime;
    node->refuseCurNum = refuseCurNum;
    Fx_strncpy(node->refuseAccList,refuseAccList,sizeof(node->refuseAccList));
    Fx_strncpy(node->ccmsMqId,ccmsMqId,sizeof(node->ccmsMqId));
    node->state = -1;
    return node;
}

static GCMSCallNode *GCMSCallNodeGet2(GCMSCallList          *callList, char *sessionId)
{
    GCMSCallNode *node = NULL;

    int i = 0,count = callList->callCount;
 
    if(count > 0)
    {
        node = list_entry(callList->head.next, GCMSCallNode, e);        
        for (; i < count; ++i)
        {
            if( NULL != node && 0 == strcmp(node->sessionId,sessionId))
            { 
                break;
            }        
            node = list_entry(node->e.next, GCMSCallNode, e);
        }
    }

    return node;
}

GCMSCallNode *GCMSCallNodeGetFristStartList(GCMSControl *pGCMSControl)
{
    GCMSCallNode *node = NULL;
    int count = pGCMSControl->callData.startList.callCount;

    if(count > 0)
    {
        node = list_entry(pGCMSControl->callData.startList.head.next, GCMSCallNode, e);  
    }
    return node;
}

GCMSCallNode *GCMSCallNodeGetQueueList(GCMSControl *pGCMSControl)
{
    GCMSCallNode *node = NULL;
    int count = pGCMSControl->callData.abnormalQueueList.callCount;

    if(count > 0)
    {
        node = list_entry(pGCMSControl->callData.abnormalQueueList.head.next, GCMSCallNode, e);  
    }

    if(node != NULL)
    {
        return node;
    }

    count = pGCMSControl->callData.vipQueueList.callCount;
    if(count > 0)
    {
        node = list_entry(pGCMSControl->callData.vipQueueList.head.next, GCMSCallNode, e);  
    }

    if(node != NULL)
    {
        return node;
    }

    count = pGCMSControl->callData.normalQueueList.callCount;
    if(count > 0)
    {
        node = list_entry(pGCMSControl->callData.normalQueueList.head.next, GCMSCallNode, e);  
    }
    
    return node;
}

GCMSCallNode *GCMSCallNodeGet(GCMSControl *pGCMSControl, char *sessionId)
{
    GCMSCallNode *node = NULL;

    node = GCMSCallNodeGet2(&pGCMSControl->callData.transSeatList, sessionId);
    if( NULL != node)
    {
        return node;
    }

    node = GCMSCallNodeGet2(&pGCMSControl->callData.transSeatLockList, sessionId);
    if( NULL != node)
    {
        return node;
    }

    node = GCMSCallNodeGet2(&pGCMSControl->callData.abnormalQueueList, sessionId);
    if( NULL != node)
    {
        return node;
    }

    node = GCMSCallNodeGet2(&pGCMSControl->callData.vipQueueList, sessionId);
    if( NULL != node)
    {
        return node;
    }

    node = GCMSCallNodeGet2(&pGCMSControl->callData.normalQueueList, sessionId);
    if( NULL != node)
    {
        return node;
    }

    node = GCMSCallNodeGet2(&pGCMSControl->callData.startList, sessionId);
    if( NULL != node)
    {
        return node;
    }

    return NULL;
}


int GCMSCallNodeDel(GCMSCallData  *pCallData, GCMSCallNode *pCallNode)
{
    switch(pCallNode->state)
    {
        case GCMSCallState_TransStart:
        {
            GCMSCallListDel(&pCallData->startList, pCallNode);
            break;
        }
        case GCMSCallState_TransQueue:
        {   
            if(0 == pCallNode->type)
            {
                GCMSCallListDel(&pCallData->normalQueueList, pCallNode);
            }
            else if(1 == pCallNode->type)
            {
                GCMSCallListDel(&pCallData->vipQueueList, pCallNode);
            }
            else if(2 == pCallNode->type)
            {
                GCMSCallListDel(&pCallData->abnormalQueueList, pCallNode);
            }
            break;
        }
        case GCMSCallState_TransSeatLock:
        {        
            GCMSCallListDel(&pCallData->transSeatLockList, pCallNode);
            break;
        }
        case GCMSCallState_TransSeat:
        {        
            GCMSCallListDel(&pCallData->transSeatList, pCallNode);
            break;
        }
        case GCMSCallState_TransOver:
        {
            break;
        }
        case GCMSCallState_TransResult:
        {
            break;
        }
        default:
        {
            break;
        }
    }

    return 0;
}

int GCMSCallNodeAdd(GCMSCallData  *pCallData, GCMSCallNode *pCallNode)
{
    switch(pCallNode->state)
    {
        case GCMSCallState_TransStart:
        {
            GCMSCallListAdd(&pCallData->startList, pCallNode);
            break;
        }
        case GCMSCallState_TransQueue:
        {   
            if(0 == pCallNode->type)
            {
                GCMSCallListAdd(&pCallData->normalQueueList, pCallNode);
            }
            else if(1 == pCallNode->type)
            {
                GCMSCallListAdd(&pCallData->vipQueueList, pCallNode);
            }
            else if(2 == pCallNode->type)
            {
                GCMSCallListAdd(&pCallData->abnormalQueueList, pCallNode);
            }
            break;
        }
        case GCMSCallState_TransSeatLock:
        {        
            GCMSCallListAdd(&pCallData->transSeatLockList, pCallNode);
            break;
        }
        case GCMSCallState_TransSeat:
        {        
            GCMSCallListAdd(&pCallData->transSeatList, pCallNode);
            break;
        }
        case GCMSCallState_TransOver:
        {
            break;
        }
        case GCMSCallState_TransResult:
        {
            break;
        }
        default:
        {
            break;
        }
    }

    return 0;
}


void GCMSCallNodeRelease(GCMSControl *pGCMSControl,GCMSCallNode *pCallNode)
{
    GCMSCallNodeDel(&(pGCMSControl->callData), pCallNode);
    FX_FREE(pCallNode);
    return ;
}

void GCMSCallListRelease(GCMSControl *pGCMSControl, GCMSCallList         *callList)
{
    GCMSCallNode *node = NULL, *next_node = NULL;
    int i = 0,count = callList->callCount;
 
    if(count > 0)
    {
        node = list_entry(callList->head.next, GCMSCallNode, e);        
        for (; i < count; ++i)
        {
            next_node = list_entry(node->e.next, GCMSCallNode, e);
            GCMSCallNodeRelease(pGCMSControl, node);
            node = next_node;
        }
    }
    
    return ;
}
