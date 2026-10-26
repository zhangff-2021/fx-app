#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include "thread_pool.h"
#include "LogApi.h"
#include "GWMSCore.h"
#include "GWMSCommon.h"
#include "GWMSTimerProcess.h"
#include "GWMSGatewayList.h"


int GWMSCommonGatewayDataInit(GWMSControl *pGWMSControl)
{
    gateway_data  *pGatewayData = &pGWMSControl->gatewayData;

    GWMSGatewayListInit(&pGatewayData->initList);
    GWMSGatewayListInit(&pGatewayData->usefulList);
    GWMSGatewayListInit(&pGatewayData->notUsefulList);
    GWMSGatewayListInit(&pGatewayData->noAnswerList);

    GWMSGatewayNode *pGatewayNode = NULL;
    DB_EXTERNAL_NUMBER *pDbExternalNumber = NULL;
    int count = 0, i = 0;

    DbAccessExternalNumberGet(pGWMSControl->seid, &pDbExternalNumber, &count);

    for(;i < count; i++)
    {
        pGatewayNode = GWMSGatewayNodeInit(&pDbExternalNumber[i]);
        
        GWMSSetGatewayState(pGWMSControl, pGatewayNode, GWMSGatewayState_INIT);
    }

    FX_FREE(pDbExternalNumber);
    return 0;
}

int GWMSCommonCallDataInit(GWMSControl *pGWMSControl)
{
    call_data *pCallData = &pGWMSControl->callData; 

    GWMSCallListInit(&pCallData->callList);

    return 0;
}

void GWMSCommonSetGatewayStateListDel(gateway_data  *pGatewayData, GWMSGatewayNode *pGatewayNode, int state)
{
    switch(state)
    {
        case GWMSGatewayState_INIT:
        {
            GWMSGatewayListDel(&pGatewayData->initList, pGatewayNode);
            break;
        }
        case GWMSGatewayState_USEFUL:
        {
            GWMSGatewayListDel(&pGatewayData->usefulList, pGatewayNode);
            break;
        }
        case GWMSGatewayState_NOUSEFUL:
        {
            GWMSGatewayListDel(&pGatewayData->notUsefulList, pGatewayNode);
            break;
        }
        case GWMSGatewayState_NOANSWER:
        {
            GWMSGatewayListDel(&pGatewayData->noAnswerList, pGatewayNode);
            break;
        }
    }
    return ;
}

int GWMSCommonSetGatewayState(GWMSControl *pGWMSControl, GWMSGatewayNode *pGatewayNode, int state, const char *function)
{
    if(pGatewayNode->state == state)
    {
        return 0;
    }    
    gateway_data  *pGatewayData = &pGWMSControl->gatewayData;
    int oldState = pGatewayNode->state;
    FxLog(LOG_LEVEL_DEBUG, pGWMSControl->gatewayId, 
          "[%s]SetGatewayState:%s {%d -> %d}, success.", function, pGatewayNode->dbExternalNumber.pub_name, 
          oldState, state);
       
    pGatewayNode->state = state;
    switch(state)
    {
        case GWMSGatewayState_INIT:
        {
            GWMSCommonSetGatewayStateListDel(pGatewayData, pGatewayNode, oldState);
            GWMSGatewayListAdd(&pGatewayData->initList, pGatewayNode);

            // 9999 向fs发送AddGateway消息,  查看  网关模式  ( 注册出去、注册进来、proxy )
            GWMSSendMsg(pGWMSControl, pGatewayNode, FX_MSG_TYPE_TO_FS_gateway_control, NULL);
            
            GWMSTimerStart(pGWMSControl, pGatewayNode, GWMS_TIMER_TYPE_ADD_GATEWAY_WAIT_RESPONSE);
            break;
        }
        case GWMSGatewayState_USEFUL:
        case GWMSGatewayState_NOUSEFUL:
        {           
            GWMSCommonSetGatewayStateListDel(pGatewayData, pGatewayNode, oldState);
            if(state == GWMSGatewayState_USEFUL)
            {
                GWMSGatewayListAdd(&pGatewayData->usefulList, pGatewayNode);
            }
            else
            {
                GWMSGatewayListAdd(&pGatewayData->notUsefulList, pGatewayNode);
            }
            
            GWMSTimerStart(pGWMSControl, pGatewayNode, GWMS_TIMER_TYPE_GATEWAY_KA);
            break;
        }
        case GWMSGatewayState_NOANSWER:
        {        
            GWMSCommonSetGatewayStateListDel(pGatewayData, pGatewayNode, oldState);
            GWMSGatewayListAdd(&pGatewayData->noAnswerList, pGatewayNode);

            
            GWMSTimerStart(pGWMSControl, pGatewayNode, GWMS_TIMER_TYPE_TRY_ADD_GATEWAY);
            break;
        }
    }
    return 0;
}

int GWMSCommonSetCallState(GWMSControl *pGWMSControl, GWMSCallNode *pCallNode, int state, const char *function)
{
    if(pCallNode->state == state && state != GWMSCallState_GatewayQuery)
    {
        return 0;
    }

    call_data  *pCallData = &pGWMSControl->callData;    
    int oldState = pCallNode->state;
    FxLog(LOG_LEVEL_DEBUG, pGWMSControl->gatewayId, 
          "[%s]SetCallState:%s %d %s {%d -> %d}, success.", function, pCallNode->sessionId, pCallNode->index, 
          pCallNode->number, oldState, state);

    pCallNode->state = state;
    switch(state)
    {
        case GWMSCallState_GatewayQuery:
        {
            if(oldState != state)
            {
                GWMSCallListAdd(&pCallData->callList, pCallNode);
            }

            gateway_data  *pGatewayData = &pGWMSControl->gatewayData;

            if( pGatewayData->usefulList.gatewayCount > 0)
            {
                // 将可用的网关获取一条

                //9999 发送响应消息 成功

                
                GWMSSetCallState(pGWMSControl, pCallNode, GWMSCallState_GatewayQueryRsp);
            }
            /* GWMS 初始化应该由企业管理服务来控制ECMS
            else if( pGatewayData->initList.gatewayCount > 0)
            {
                // 再初始化阶段 
                pCallNode->tryCount++;
                if(pCallNode->tryCount > 3)
                {
                    GWMSCommonSetCallState(pGWMSControl, pCallNode, GWMSCallState_GatewayQueryErr);
                }
                else
                {
                    GWMSTimerStart(pGWMSControl, pCallNode, GWMS_TIMER_TYPE_TRY_QUERY_GATEWAY);
                }
            }*/
            else
            {
                // 直接响应失败
                GWMSSetCallState(pGWMSControl, pCallNode, GWMSCallState_GatewayQueryErr);
            }
            break;
        }
        case GWMSCallState_GatewayQueryRsp:
        {
            GWMSCallNodeRelease(&pCallData->callList, pCallNode);
            break;
        }
        case GWMSCallState_GatewayQueryErr:
        {
            //9999 发送响应消息 错误


            GWMSCallNodeRelease(&pCallData->callList, pCallNode);
            break;
        }
        case GWMSCallState_GatewayCallStart:
        {           

            break;
        }
        case GWMSCallState_GatewayCallEnd:
        {        

            break;
        }
    }
    return 0;    

}
