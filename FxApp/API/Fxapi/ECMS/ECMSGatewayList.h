#ifndef __ECMS_GATEWAY_LIST_H__
#define __ECMS_GATEWAY_LIST_H__

#include "hash_list.h"
#include "BaseDefinition.h"
#include "ECMSCommon.h"

void ECMSGatewayListInit(
    gatewayList *GatewayList);


void ECMSGatewayListAdd(
    gatewayList          *GatewayList,
    gatewayNode          *GatewayNode);


void ECMSGatewayListDel(
    gatewayList           *GatewayList,
    gatewayNode        *GatewayNode);


gatewayNode *ECMSGatewayNodeInit(void *pECMSControl,unsigned long eid,DB_FX_GATEWAY2 *pDbGatewayData);

gatewayNode *ECMSGatewayNodeGet(gatewayList            *GatewayList, char *pubName);

void ECMSGatewayNodeRelease(gatewayList           *GatewayList, gatewayNode *GatewayNode);


#endif
