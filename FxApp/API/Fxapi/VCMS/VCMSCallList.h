#ifndef __VCMS_CALL_LIST_H__
#define __VCMS_CALL_LIST_H__

#include "hash_list.h"
#include "BaseDefinition.h"
#include "VCMSCommon.h"

void VCMSCallListInit(
    VCMSCallList *callList);


void VCMSCallListAdd(
    VCMSCallList          *callList,
    VCMSCallNode       *callNode);


void VCMSCallListDel(
    VCMSCallList           *callList,
    VCMSCallNode        *callNode);

VCMSCallNode *VCMSCallNodeInit(char *sessionId, char *ivrFlowId, char *specMqId, ivr_node_data *pNode);

VCMSCallNode *VCMSCallNodeGet(VCMSCallList          *callList, char *sessionId);

void VCMSCallNodeRelease(VCMSCallList           *callList, VCMSCallNode *callNode);


#endif
