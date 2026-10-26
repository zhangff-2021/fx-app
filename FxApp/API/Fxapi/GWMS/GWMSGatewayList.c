#include "GWMSGatewayList.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GWMSCore.h"

#define GWMS_Gateway_LIST "GatewayList"

void GWMSGatewayListInit(
    GWMSGatewayList *GatewayList)
{
    INIT_LIST_HEAD(&GatewayList->head);
    GatewayList->gatewayCount = 0;
    
    FxLog(LOG_LEVEL_DEBUG, GWMS_Gateway_LIST, "GatewayListInit, GatewayList=%p[%d].", GatewayList, GatewayList->gatewayCount);
    return;
}

void GWMSGatewayListAdd(
    GWMSGatewayList          *GatewayList,
    GWMSGatewayNode       *GatewayNode)
{
    list_add_head(&GatewayNode->e, &GatewayList->head);
    GatewayList->gatewayCount++;
    
    FxLog(LOG_LEVEL_DEBUG, GWMS_Gateway_LIST, "GatewayNodeAdd, GatewayNode=%p to GatewayList=%p[%d].", GatewayNode, GatewayList, GatewayList->gatewayCount);
    return;
}

void GWMSGatewayListDel(
    GWMSGatewayList           *GatewayList,
    GWMSGatewayNode        *GatewayNode)
{
    list_del(&GatewayNode->e);
    GatewayList->gatewayCount--;  
    
    FxLog(LOG_LEVEL_DEBUG, GWMS_Gateway_LIST, "GatewayNodeDel, GatewayNode=%p from GatewayList=%p[%d].", GatewayNode, GatewayList, GatewayList->gatewayCount);
    return;
}

GWMSGatewayNode *GWMSGatewayNodeInit(DB_EXTERNAL_NUMBER *pDbExternalNumber)
{
    GWMSGatewayNode *node = NULL;

    node = FX_MALLOC(GWMSGatewayNode);
    memset(node, 0x0, sizeof(GWMSGatewayNode));
    memcpy(&node->dbExternalNumber, pDbExternalNumber, sizeof(DB_EXTERNAL_NUMBER));
    node->state = -1; // 初始化为-1
    return node;
}

static GWMSGatewayNode *GWMSGatewayNodeGet2(GWMSGatewayList          *GatewayList, char *pubName)
{
    GWMSGatewayNode *node = NULL;

    int i = 0,count = GatewayList->gatewayCount;
 
    if(count > 0)
    {
        node = list_entry(GatewayList->head.next, GWMSGatewayNode, e);        
        for (; i < count; ++i)
        {
            if( NULL != node && 0 == strcmp(node->dbExternalNumber.pub_name,pubName))
            { 
                break;
            }        
            node = list_entry(node->e.next, GWMSGatewayNode, e);
        }
    }

    return node;
}


GWMSGatewayNode *GWMSGatewayNodeGet(GWMSControl *pGWMSControl, char *pubName)
{
    GWMSGatewayNode *node = NULL;

    node = GWMSGatewayNodeGet2(&(pGWMSControl->gatewayData.initList), pubName);
    if( NULL != node )
    {
        goto on_return;
    }

    node = GWMSGatewayNodeGet2(&(pGWMSControl->gatewayData.usefulList), pubName);
    if( NULL != node )
    {
        goto on_return;
    }

    node = GWMSGatewayNodeGet2(&(pGWMSControl->gatewayData.notUsefulList), pubName);
    if( NULL != node )
    {
        goto on_return;
    }

    node = GWMSGatewayNodeGet2(&(pGWMSControl->gatewayData.noAnswerList), pubName);
    if( NULL != node )
    {
        goto on_return;
    }

on_return:
    return node;
}


void GWMSGatewayNodeRelease(GWMSGatewayList           *GatewayList, GWMSGatewayNode *GatewayNode)
{
    GWMSGatewayListDel(GatewayList, GatewayNode);
    FX_FREE(GatewayNode);
    return ;
}

void GWMSGatewayListRelease(GWMSGatewayList           *GatewayList)
{
    GWMSGatewayNode *node = NULL, *next_node = NULL;
    int i = 0,count = GatewayList->gatewayCount;
 
    if(count > 0)
    {
        node = list_entry(GatewayList->head.next, GWMSGatewayNode, e);        
        for (; i < count; ++i)
        {
            next_node = list_entry(node->e.next, GWMSGatewayNode, e);
            GWMSGatewayNodeRelease(GatewayList, node);
            node = next_node;
        }
    }
    
    return ;
}
