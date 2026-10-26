#include "GWMSCallList.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWMSCore.h"

#define GWMS_CALL_LIST "callList"

void GWMSCallListInit(
    GWMSCallList *callList)
{
    INIT_LIST_HEAD(&callList->head);
    callList->callCount = 0;
    
    FxLog(LOG_LEVEL_DEBUG, GWMS_CALL_LIST, "callListInit, callList=%p[%d].", callList, callList->callCount);
    return;
}

void GWMSCallListAdd(
    GWMSCallList          *callList,
    GWMSCallNode       *callNode)
{
    list_add_head(&callNode->e, &callList->head);
    callList->callCount++;
    
    FxLog(LOG_LEVEL_DEBUG, GWMS_CALL_LIST, "callNodeAdd, callNode=%p to callList=%p[%d].", callNode, callList, callList->callCount);
    return;
}

void GWMSCallListDel(
    GWMSCallList           *callList,
    GWMSCallNode        *callNode)
{
    list_del(&callNode->e);
    callList->callCount--;  
    
    FxLog(LOG_LEVEL_DEBUG, GWMS_CALL_LIST, "callNodeDel, callNode=%p from callList=%p[%d].", callNode, callList, callList->callCount);
    return;
}

GWMSCallNode *GWMSCallNodeInit(char *gatewayId,char *sessionId, int index, char *number, char *ccmsMqId)
{
    GWMSCallNode *node = NULL;

    node = FX_MALLOC(GWMSCallNode);
    memset(node, 0x0, sizeof(GWMSCallNode));
    Fx_strncpy(node->gatewayId,gatewayId,sizeof(node->gatewayId));
    Fx_strncpy(node->sessionId,sessionId,sizeof(node->sessionId));
    Fx_strncpy(node->number,number,sizeof(node->number));
    Fx_strncpy(node->ccmsMqId,ccmsMqId,sizeof(node->ccmsMqId));
    node->index = index;
    node->state = -1;

    return node;
}

GWMSCallNode *GWMSCallNodeGet(GWMSCallList          *callList, char *sessionId)
{
    GWMSCallNode *node = NULL;

    int i = 0,count = callList->callCount;
 
    if(count > 0)
    {
        node = list_entry(callList->head.next, GWMSCallNode, e);        
        for (; i < count; ++i)
        {
            if( NULL != node && 0 == strcmp(node->sessionId,sessionId))
            { 
                break;
            }        
            node = list_entry(node->e.next, GWMSCallNode, e);
        }
    }

    return node;
}


void GWMSCallNodeRelease(GWMSCallList           *callList, GWMSCallNode *callNode)
{
    GWMSCallListDel(callList, callNode);
    FX_FREE(callNode);
    return ;
}

void GWMSCallListRelease(GWMSCallList           *callList)
{
    GWMSCallNode *node = NULL, *next_node = NULL;
    int i = 0,count = callList->callCount;
 
    if(count > 0)
    {
        node = list_entry(callList->head.next, GWMSCallNode, e);        
        for (; i < count; ++i)
        {
            next_node = list_entry(node->e.next, GWMSCallNode, e);
            GWMSCallNodeRelease(callList, node);
            node = next_node;
        }
    }
    
    return ;
}
