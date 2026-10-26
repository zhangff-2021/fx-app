#include "VCMSCallList.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "VCMSCore.h"

#define VCMS_CALL_LIST "callList"

void VCMSCallListInit(
    VCMSCallList *callList)
{
    INIT_LIST_HEAD(&callList->head);
    callList->callCount = 0;
    
    FxLog(LOG_LEVEL_DEBUG, VCMS_CALL_LIST, "callListInit, callList=%p[%d].", callList, callList->callCount);
    return;
}

void VCMSCallListAdd(
    VCMSCallList          *callList,
    VCMSCallNode       *callNode)
{
    list_add_head(&callNode->e, &callList->head);
    callList->callCount++;
    
    FxLog(LOG_LEVEL_DEBUG, VCMS_CALL_LIST, "callNodeAdd, callNode=%p to callList=%p[%d].", callNode, callList, callList->callCount);
    return;
}

void VCMSCallListDel(
    VCMSCallList           *callList,
    VCMSCallNode        *callNode)
{
    list_del(&callNode->e);
    callList->callCount--;  
    
    FxLog(LOG_LEVEL_DEBUG, VCMS_CALL_LIST, "callNodeDel, callNode=%p from callList=%p[%d].", callNode, callList, callList->callCount);
    return;
}

VCMSCallNode *VCMSCallNodeInit(char *sessionId, char *ivrFlowId, char *specMqId, ivr_node_data *pNode)
{
    VCMSCallNode *node = NULL;

    node = FX_MALLOC(VCMSCallNode);
    memset(node, 0x0, sizeof(VCMSCallNode));
    Fx_strncpy(node->sessionId,sessionId,sizeof(node->sessionId));
    Fx_strncpy(node->ivrFlowId,ivrFlowId,sizeof(node->ivrFlowId));
    Fx_strncpy(node->specMqId,specMqId,sizeof(node->specMqId));
    node->pNode = pNode;

    return node;
}

VCMSCallNode *VCMSCallNodeGet(VCMSCallList          *callList, char *sessionId)
{
    VCMSCallNode *node = NULL;

    int i = 0,count = callList->callCount;
 
    if(count > 0)
    {
        node = list_entry(callList->head.next, VCMSCallNode, e);        
        for (; i < count; ++i)
        {
            if( NULL != node && 0 == strcmp(node->sessionId,sessionId))
            { 
                break;
            }        
            node = list_entry(node->e.next, VCMSCallNode, e);
        }
    }

    return node;
}


void VCMSCallNodeRelease(VCMSCallList           *callList, VCMSCallNode *callNode)
{
    VCMSCallListDel(callList, callNode);
    FX_FREE(callNode);
    return ;
}

void VCMSCallListRelease(VCMSCallList           *callList)
{
    VCMSCallNode *node = NULL, *next_node = NULL;
    int i = 0,count = callList->callCount;
 
    if(count > 0)
    {
        node = list_entry(callList->head.next, VCMSCallNode, e);        
        for (; i < count; ++i)
        {
            next_node = list_entry(node->e.next, VCMSCallNode, e);
            VCMSCallNodeRelease(callList, node);
            node = next_node;
        }
    }
    
    return ;
}
