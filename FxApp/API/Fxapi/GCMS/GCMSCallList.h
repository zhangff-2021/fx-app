#ifndef __GCMS_CALL_LIST_H__
#define __GCMS_CALL_LIST_H__

#include "hash_list.h"
#include "BaseDefinition.h"
#include "GCMSCommon.h"

void GCMSCallListInit(
    GCMSCallList *callList);


void GCMSCallListAdd(
    GCMSCallList          *callList,
    GCMSCallNode       *callNode);


void GCMSCallListDel(
    GCMSCallList           *callList,
    GCMSCallNode        *callNode);

GCMSCallNode *GCMSCallNodeInit(char *groupId,char *sessionId, char *customerNumber, 
                                      int queueTime, int refuseNum, int refuseTime, 
                                      int refuseCurNum, char *refuseAccList, char *ccmsMqId);    

GCMSCallNode *GCMSCallNodeGetFristStartList(GCMSControl *pGCMSControl);
GCMSCallNode *GCMSCallNodeGetQueueList(GCMSControl *pGCMSControl);

GCMSCallNode *GCMSCallNodeGet(GCMSControl *pGCMSControl, char *sessionId);
int GCMSCallNodeDel(GCMSCallData  *pCallData, GCMSCallNode *pCallNode);
int GCMSCallNodeAdd(GCMSCallData  *pCallData, GCMSCallNode *pCallNode);

#endif
