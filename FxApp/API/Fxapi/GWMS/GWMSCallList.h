#ifndef __GWMS_CALL_LIST_H__
#define __GWMS_CALL_LIST_H__

#include "hash_list.h"
#include "BaseDefinition.h"
#include "GWMSCommon.h"

void GWMSCallListInit(
    GWMSCallList *callList);


void GWMSCallListAdd(
    GWMSCallList          *callList,
    GWMSCallNode       *callNode);


void GWMSCallListDel(
    GWMSCallList           *callList,
    GWMSCallNode        *callNode);

    
GWMSCallNode *GWMSCallNodeInit(char *gatewayId,char *sessionId, int index, char *number, char *ccmsMqId);

GWMSCallNode *GWMSCallNodeGet(GWMSCallList          *callList, char *sessionId);

void GWMSCallNodeRelease(GWMSCallList           *callList, GWMSCallNode *callNode);

void GWMSCallListRelease(GWMSCallList           *callList);

#endif
