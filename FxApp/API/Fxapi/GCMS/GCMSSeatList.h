#ifndef __GCMS_SEAT_LIST_H__
#define __GCMS_SEAT_LIST_H__

#include "hash_list.h"
#include "BaseDefinition.h"
#include "GCMSCommon.h"

void GCMSSeatListInit(
    GCMSSeatList *SeatList);


void GCMSSeatListAdd(
    GCMSSeatList          *SeatList,
    GCMSSeatNode       *SeatNode);


void GCMSSeatListDel(
    GCMSSeatList           *SeatList,
    GCMSSeatNode        *SeatNode);

GCMSSeatNode *GCMSSeatNodeInit(char *groupId, DB_FX_ACCOUNT *pDbAccount);

GCMSSeatNode *GCMSSeatNodeGet(GCMSControl *pGCMSControl, char *number);
GCMSSeatNode *GCMSSeatNodeFreeSeatGet(GCMSControl *pGCMSControl);

#endif
