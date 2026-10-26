#include "GCMSSeatList.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GCMSCore.h"

#define GCMS_SEAT_LIST "SeatList"

void GCMSSeatListInit(
    GCMSSeatList *SeatList)
{
    INIT_LIST_HEAD(&SeatList->head);
    SeatList->seatCount = 0;
    
    FxLog(LOG_LEVEL_DEBUG, GCMS_SEAT_LIST, "SeatListInit, SeatList=%p[%d].", SeatList, SeatList->seatCount);
    return;
}

void GCMSSeatListAdd(
    GCMSSeatList          *SeatList,
    GCMSSeatNode       *SeatNode)
{
    list_add_head(&SeatNode->e, &SeatList->head);
    SeatList->seatCount++;
    
    FxLog(LOG_LEVEL_DEBUG, GCMS_SEAT_LIST, "SeatNodeAdd, SeatNode=%p to SeatList=%p[%d].", SeatNode, SeatList, SeatList->seatCount);
    return;
}

void GCMSSeatListDel(
    GCMSSeatList           *SeatList,
    GCMSSeatNode        *SeatNode)
{
    list_del(&SeatNode->e);
    SeatList->seatCount--;  
    
    FxLog(LOG_LEVEL_DEBUG, GCMS_SEAT_LIST, "SeatNodeDel, SeatNode=%p from SeatList=%p[%d].", SeatNode, SeatList, SeatList->seatCount);
    return;
}

GCMSSeatNode *GCMSSeatNodeInit(char *groupId, DB_FX_ACCOUNT *pDbAccount)
{
    GCMSSeatNode *node = NULL;

    node = FX_MALLOC(GCMSSeatNode);
    memset(node, 0x0, sizeof(GCMSSeatNode));
    Fx_strncpy(node->groupId, groupId, sizeof(node->groupId));
    memcpy(&node->dbAccount, pDbAccount, sizeof(DB_FX_ACCOUNT));
    snprintf(node->accNumber, sizeof(node->accNumber),"%lu_%s", pDbAccount->eid, pDbAccount->number);
    node->state = -1; // 初始化为-1
    return node;
}

static GCMSSeatNode *GCMSSeatNodeGet2(GCMSSeatList          *SeatList, char *number)
{
    GCMSSeatNode *node = NULL;
    int i = 0,count = SeatList->seatCount;
 
    if(count > 0)
    {
        node = list_entry(SeatList->head.next, GCMSSeatNode, e);        
        for (; i < count; ++i)
        {
            if( NULL != node && 0 == strcmp(node->dbAccount.number,number))
            { 
                return node;
            }        
            node = list_entry(node->e.next, GCMSSeatNode, e);
        }
    }
    return NULL;
}

GCMSSeatNode *GCMSSeatNodeGet(GCMSControl *pGCMSControl, char *number)
{
    GCMSSeatNode *node = NULL;

    node = GCMSSeatNodeGet2(&pGCMSControl->groupData.initList, number);
    if( NULL != node)
    {
        return node;
    }

    node = GCMSSeatNodeGet2(&pGCMSControl->groupData.freeList, number);
    if( NULL != node)
    {
        return node;
    }

    node = GCMSSeatNodeGet2(&pGCMSControl->groupData.doLockingList, number);
    if( NULL != node)
    {
        return node;
    }

    node = GCMSSeatNodeGet2(&pGCMSControl->groupData.notFreeList, number);
    if( NULL != node)
    {
        return node;
    }
    return NULL;
}

GCMSSeatNode *GCMSSeatNodeFreeSeatGet(GCMSControl *pGCMSControl)
{
    return list_entry(pGCMSControl->groupData.freeList.head.next, GCMSSeatNode, e);  
}


int GCMSSeatNodeDel(GCMSGroupData  *pGroupData, GCMSSeatNode *pSeatNode)
{
    switch(pSeatNode->state)
    {
        case GCMSSeatState_INIT:
        {
            GCMSSeatListDel(&pGroupData->initList, pSeatNode);
            break;
        }
        case GCMSSeatState_FREE:
        {   
            GCMSSeatListDel(&pGroupData->freeList, pSeatNode);
            break;
        }
        case GCMSSeatState_DOLOCKING:
        {        
            GCMSSeatListDel(&pGroupData->doLockingList, pSeatNode);
            break;
        }
        case GCMSSeatState_NOFREE:
        {        
            GCMSSeatListDel(&pGroupData->notFreeList, pSeatNode);
            break;
        }
        default:
        {
            break;
        }
    }

    return 0;
}

int GCMSSeatNodeAdd(GCMSGroupData  *pGroupData, GCMSSeatNode *pSeatNode)
{
    switch(pSeatNode->state)
    {
        case GCMSSeatState_INIT:
        {
            GCMSSeatListAdd(&pGroupData->initList, pSeatNode);
            break;
        }
        case GCMSSeatState_FREE:
        {   
            GCMSSeatListAdd(&pGroupData->freeList, pSeatNode);
            break;
        }
        case GCMSSeatState_DOLOCKING:
        {        
            GCMSSeatListAdd(&pGroupData->doLockingList, pSeatNode);
            break;
        }
        case GCMSSeatState_NOFREE:
        {        
            GCMSSeatListAdd(&pGroupData->notFreeList, pSeatNode);
            break;
        }
        default:
        {
            break;
        }
    }

    return 0;
}

void GCMSSeatNodeRelease(GCMSControl *pGCMSControl, GCMSSeatList           *SeatList, GCMSSeatNode *SeatNode)
{
    // 发送坐席加载消息
    GCMSSendMsg(pGCMSControl, SeatNode, FX_MSG_TYPE_GCMS_TO_ACMS_group_unload, NULL);
    
    GCMSSeatListDel(SeatList, SeatNode);
    FX_FREE(SeatNode);
    return ;
}

void GCMSSeatListRelease(GCMSControl *pGCMSControl, GCMSSeatList           *SeatList)
{
    GCMSSeatNode *node = NULL, *next_node = NULL;
    int i = 0,count = SeatList->seatCount;
 
    if(count > 0)
    {
        node = list_entry(SeatList->head.next, GCMSSeatNode, e);        
        for (; i < count; ++i)
        {
            next_node = list_entry(node->e.next, GCMSSeatNode, e);
            GCMSSeatNodeRelease(pGCMSControl, SeatList, node);
            node = next_node;
        }
    }
    
    return ;
}
