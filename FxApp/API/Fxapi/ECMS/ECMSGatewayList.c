#include "ECMSGatewayList.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ECMSCore.h"
#include "ECMSCommon.h"

#define ECMS_Gateway_LIST "GatewayList"

void ECMSGatewayListInit(gatewayList *GatewayList)
{
    INIT_LIST_HEAD(&GatewayList->head);
    GatewayList->gatewayCount = 0;
    
    FxLog(LOG_LEVEL_DEBUG, ECMS_Gateway_LIST, "GatewayListInit, GatewayList=%p[%d].", GatewayList, GatewayList->gatewayCount);
    return;
}

void ECMSGatewayListAdd(gatewayList          *GatewayList,gatewayNode       *GatewayNode)
{
    list_add_head(&GatewayNode->e, &GatewayList->head);
    GatewayList->gatewayCount++;
    
    FxLog(LOG_LEVEL_DEBUG, ECMS_Gateway_LIST, "GatewayNodeAdd, GatewayNode=%p to GatewayList=%p[%d].", GatewayNode, GatewayList, GatewayList->gatewayCount);
    return;
}

void ECMSGatewayListDel(gatewayList           *GatewayList,gatewayNode        *GatewayNode)
{
    list_del(&GatewayNode->e);
    GatewayList->gatewayCount--;  
    
    FxLog(LOG_LEVEL_DEBUG, ECMS_Gateway_LIST, "GatewayNodeDel, GatewayNode=%p from GatewayList=%p[%d].", GatewayNode, GatewayList, GatewayList->gatewayCount);
    return;
}

gatewayNode *ECMSGatewayNodeInit(void *pECMSControl, unsigned long eid,DB_FX_GATEWAY2 *pDbGatewayData)
{
    gatewayNode *node = NULL;

    node = FX_MALLOC(gatewayNode);
    memset(node, 0x0, sizeof(gatewayNode));
    memcpy(&node->dbGatewayData, pDbGatewayData, sizeof(DB_FX_GATEWAY2));
    node->eid   = eid; 
    node->state = -1; // 初始化为-1
    node->pECMSControl = pECMSControl;
    return node;
}

gatewayNode *ECMSGatewayNodeGet(gatewayList            *GatewayList, char *pubName)
{
    gatewayNode *node = NULL;

    int i = 0,count = GatewayList->gatewayCount;
 
    if(count > 0)
    {
        node = list_entry(GatewayList->head.next, gatewayNode, e);        
        for (; i < count; ++i)
        {
            if( NULL != node && 0 == strcmp(node->dbGatewayData.name,pubName))
            { 
                break;
            }        
            node = list_entry(node->e.next, gatewayNode, e);
        }
    }

    return node;
}

void ECMSGatewayNodeRelease(gatewayList           *GatewayList, gatewayNode *GatewayNode)
{
    ECMSTimerDelete(GatewayNode->kaTimer);
    ECMSTimerDelete(GatewayNode->stateTimer);
    ECMSGatewayListDel(GatewayList, GatewayNode);
    FX_FREE(GatewayNode);
    return ;
}

