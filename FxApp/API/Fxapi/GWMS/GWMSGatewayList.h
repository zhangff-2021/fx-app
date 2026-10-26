#ifndef __GWMS_GATEWAY_LIST_H__
#define __GWMS_GATEWAY_LIST_H__

#include "hash_list.h"
#include "BaseDefinition.h"
#include "GWMSCommon.h"

void GWMSGatewayListInit(
    GWMSGatewayList *GatewayList);


void GWMSGatewayListAdd(
    GWMSGatewayList          *GatewayList,
    GWMSGatewayNode       *GatewayNode);


void GWMSGatewayListDel(
    GWMSGatewayList           *GatewayList,
    GWMSGatewayNode        *GatewayNode);


GWMSGatewayNode *GWMSGatewayNodeInit(DB_EXTERNAL_NUMBER *pDbExternalNumber);

GWMSGatewayNode *GWMSGatewayNodeGet(GWMSControl *pGWMSControl, char *pubName);

void GWMSGatewayNodeRelease(GWMSGatewayList           *GatewayList, GWMSGatewayNode *GatewayNode);


#endif
