#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include "thread_pool.h"
#include "LogApi.h"
#include "ECMSCore.h"
#include "ECMSCommon.h"
#include "ECMSTimerProcess.h"
#include "ECMSGatewayList.h"

EnterpriseData *ECMSCommonGetEnterpriseData(ECMSControl *pECMSControl, unsigned long eid)
{
    int j = 0;
    for(; j < ECMS_ENTERPRISE_MAX_NUMBER; j++)
    {
        if(NULL != pECMSControl->ecData.eData[j] && pECMSControl->ecData.eData[j]->dbEnterpriseData.id == eid)
        {
            return pECMSControl->ecData.eData[j];
        }
    }
    return NULL;
}

int ECMSCommonGetGatewayConfig(ECMSControl *pECMSControl, EnterpriseData *pEnterpriseData, gatewayNode *pGatewayNode)
{
    DB_FX_GATEWAY_CONFIG *pDbGatewayConfig = NULL;
    int count = 0, i = 0;

    DbAccessGatewayConfigGetByGwid(pECMSControl->seid, pEnterpriseData->dbEnterpriseData.id, 
                                   pGatewayNode->dbGatewayData.id,&pDbGatewayConfig, &count);
    for(;i<count;i++)
    {
        if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_USERNAME))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.username, pDbGatewayConfig[i].value, sizeof(pGatewayNode->dbConfigData.username));
        }
        else if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_PASSWORD))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.password, pDbGatewayConfig[i].value, sizeof(pGatewayNode->dbConfigData.password));
        }
        else if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_FROM_USER))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.from_user, pDbGatewayConfig[i].value, sizeof(pGatewayNode->dbConfigData.from_user));
        }
        else if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_FROM_DOMAIN))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.from_domain, pDbGatewayConfig[i].value, sizeof(pGatewayNode->dbConfigData.from_domain));
        }
        else if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_PROXY))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.proxy, pDbGatewayConfig[i].value, sizeof(pGatewayNode->dbConfigData.proxy));
        }
        else if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_REALM))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.realm, pDbGatewayConfig[i].value, sizeof(pGatewayNode->dbConfigData.realm));        
        }
        else if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_EXPIRE_SECONDS))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.expire_seconds, pDbGatewayConfig[i].value, sizeof(pGatewayNode->dbConfigData.expire_seconds));        
        }
        else if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_RETRY_SECONDS))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.retry_seconds, pDbGatewayConfig[i].value, sizeof(pGatewayNode->dbConfigData.retry_seconds));        
        }
        else if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_EXTENSION_IN_CONTACT))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.extension_in_contact, pDbGatewayConfig[i].value, sizeof(pGatewayNode->dbConfigData.extension_in_contact));        
        }
        else if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_REGISTER))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.register1, pDbGatewayConfig[i].value, 
            sizeof(pGatewayNode->dbConfigData.register1));
        }
        else if(0 == strcmp(pDbGatewayConfig[i].key,GATEWAY_CONFIG_REGISTER_TRANSPORT))
        {
            Fx_strncpy(pGatewayNode->dbConfigData.register_transport, pDbGatewayConfig[i].value, sizeof(pGatewayNode->dbConfigData.register_transport));
        } 
    }

    FREE_IF_NOT_NULL(pDbGatewayConfig);
    return 0;
}

int ECMSCommonSetGatewayState(ECMSControl *pECMSControl, EnterpriseData *pEnterpriseData, gatewayNode *pGatewayNode, int state, const char *function)
{    
    int oldState = pGatewayNode->state;
    FxLog(LOG_LEVEL_DEBUG, pECMSControl->ecId, 
          "[%s]SetGatewayState:%s {%d -> %d}, success.", function, pGatewayNode->dbGatewayData.name, 
          oldState, state);
       
    pGatewayNode->state = state;
    switch(state)
    {
        case GatewayState_Init:
        {
            ECMSCommonGetGatewayConfig(pECMSControl, pEnterpriseData, pGatewayNode);

            // 向fs发送AddGateway消息,  查看  网关模式  ( 注册出去、注册进来、proxy )
            ECMSSendMsg(pECMSControl, pGatewayNode, FX_MSG_TYPE_TO_FS_gateway_control, "AddGateway");
            
            ECMSTimerStart(pECMSControl, pGatewayNode, ECMS_TIMER_TYPE_ADD_GATEWAY_WAIT_RESPONSE);

            if(oldState == -1)
            {
                ECMSTimerStart(pECMSControl, pGatewayNode, ECMS_TIMER_TYPE_GATEWAY_KA);
            }
            break;
        }
        case GatewayState_Reged:
        {
            // 1. 将数据库表fx_gateway.gw_state修改为1, 并更新gw_state_timestamp
            DbAccessGatewayUpdate(pECMSControl->seid, pGatewayNode->eid, pGatewayNode->dbGatewayData.id, TRUE, pGatewayNode->expires);
            
            // 停止状态定时器
            ECMSTimerDelete(pGatewayNode->stateTimer);

            // 向fs发送KaGateway消息
            ECMSSendMsg(pECMSControl, pGatewayNode, FX_MSG_TYPE_TO_FS_gateway_control, "KaGateway");
            break;
        }
        case GatewayState_Unreged:
        case GatewayState_Noreg:
        case GatewayState_Noanswer:
        {
            // 1. 将数据库表fx_gateway.gw_state修改为0
            DbAccessGatewayUpdate(pECMSControl->seid, pGatewayNode->eid, pGatewayNode->dbGatewayData.id, FALSE, 0);

            if ( GatewayState_Noanswer == state )
            {
                // 向fs发送DelGateway消息
                ECMSSendMsg(pECMSControl, pGatewayNode, FX_MSG_TYPE_TO_FS_gateway_control, "DelGateway");
            }

            // 重新启动定时器
            ECMSTimerStart(pECMSControl, pGatewayNode, ECMS_TIMER_TYPE_TRY_ADD_GATEWAY);
            break;
        }
        case GatewayState_Release:
        {
            // 向fs发送DelGateway消息
            ECMSSendMsg(pECMSControl, pGatewayNode, FX_MSG_TYPE_TO_FS_gateway_control, "DelGateway");
            ECMSGatewayNodeRelease(&pEnterpriseData->gwList, pGatewayNode);
            break;
        }
    }
    return 0;
}

/*
*  子企业网关刷新流程
*   
*/
int ECMSCommonEnterpriseGatewayRefresh(ECMSControl *pECMSControl, EnterpriseData *pEnterpriseData)
{
    // 9999
    return 0;
}

/*
*  子企业启动流程
*   
*/
int ECMSCommonEnterpriseStart(ECMSControl *pECMSControl, EnterpriseData *pEnterpriseData)
{
    DB_FX_GATEWAY2 *pDbGateway = NULL;
    int count = 0, i = 0;
    gatewayNode *pGatewayNode = NULL;

    pEnterpriseData->isRefresh = TRUE;

    // 1. 获取数据库中网关表
    DbAccessGateway2Get(pECMSControl->seid, pEnterpriseData->dbEnterpriseData.id, &pDbGateway, &count);

    // 2. 初始化网关列表
    for(;i < count; i++)
    {
        pGatewayNode = ECMSGatewayNodeInit(pECMSControl, pEnterpriseData->dbEnterpriseData.id,&pDbGateway[i]);
        ECMSGatewayListAdd(&pEnterpriseData->gwList, pGatewayNode);
        ECMSSetGatewayState(pECMSControl, pEnterpriseData, pGatewayNode, GatewayState_Init);
    }
  
    FREE_IF_NOT_NULL(pDbGateway);
    return 0;
}


/*
*  子企业停止流程
*/
int ECMSCommonEnterpriseStop(ECMSControl *pECMSControl, EnterpriseData *pEnterpriseData)
{
    gatewayNode *node = NULL, *next_node = NULL;    
    gatewayList *gwList = &(pEnterpriseData->gwList);      
    int i = 0,count = gwList->gatewayCount;

    pEnterpriseData->isRefresh = TRUE;
 
    if(count > 0)
    {
        node = list_entry(gwList->head.next, gatewayNode, e);        
        for (; i < count; ++i)
        {
            next_node = list_entry(node->e.next, gatewayNode, e);
            ECMSSetGatewayState(pECMSControl, pEnterpriseData, node, GatewayState_Release);
            node = next_node;
        }
    }

    return 0;
}


/*
*  子企业初始化流程
*/
int ECMSCommonEnterpriseInit(ECMSControl *pECMSControl, DB_FX_ENTERPRISE *pDbEnterprise)
{
    int j  = 0;
    EnterpriseData  *pEnterpriseData = NULL;

    // 1. 找出子企业index
    for(; j < ECMS_ENTERPRISE_MAX_NUMBER; j++)
    {
        if(NULL == pECMSControl->ecData.eData[j])
        {
            break;
        }
    }

    if(j == ECMS_ENTERPRISE_MAX_NUMBER)
    {
        return -1;// 超级企业数已经超过了最大支持数
    }

    // 2. 申请子企业内存
    pEnterpriseData = (EnterpriseData *)FxMalloc(sizeof(EnterpriseData));
    memset(pEnterpriseData, 0x0, sizeof(EnterpriseData));
    pECMSControl->ecData.eData[j] = pEnterpriseData;
    pEnterpriseData->index = j;
    memcpy(&pEnterpriseData->dbEnterpriseData, pDbEnterprise, sizeof(DB_FX_ENTERPRISE));

    // 初始化gw list
    ECMSGatewayListInit(&pEnterpriseData->gwList);

    // 3. 启动子企业处理
    if(pDbEnterprise->status == TRUE)
    {
        return ECMSCommonEnterpriseStart(pECMSControl, pEnterpriseData);
    }
    else
    {
        return ECMSCommonEnterpriseStop(pECMSControl, pEnterpriseData);
    }
}

/*
*   子企业释放流程
*/
int ECMSCommonEnterpriseRelease(ECMSControl *pECMSControl, EnterpriseData *pEnterpriseData)
{
    int j  = pEnterpriseData->index;

    ECMSCommonEnterpriseStop(pECMSControl, pEnterpriseData);

    pECMSControl->ecData.eData[j] = NULL;
    FREE_IF_NOT_NULL(pEnterpriseData);
    return 0;
}

/*
1. 通过seid获取超级企业状态， 如果停止则进入释放流程

2. 通过seid获取企业列表，循环比较，并处理加载企业或者释放企业流程
*/
int ECMSCommonSuperEnterpriseRefresh(ECMSControl *pECMSControl)
{
    if(0 != DbAccessSuperEnterpriseGetById(&(pECMSControl->ecData.dbSuperEnterpriseData)))
    {
        // 未获取到超级企业表，已经被删除，需要进入超级企业释放流程    
        goto release_super_enterprise_handle;
    }

    if(TRUE != pECMSControl->ecData.dbSuperEnterpriseData.status)
    {
        // 超级企业未启动进入超级企业释放流程
        goto release_super_enterprise_handle;
    }

    DB_FX_ENTERPRISE *pDbEnterprise = NULL;
    int count = 0, i = 0, j = 0;

    DbAccessEnterpriseGetBySeid(pECMSControl->ecData.dbSuperEnterpriseData.id, &pDbEnterprise, &count);

    for(j = 0; j < ECMS_ENTERPRISE_MAX_NUMBER; j++)
    {
        if(NULL != pECMSControl->ecData.eData[j])
        {
            pECMSControl->ecData.eData[j]->isRefresh = FALSE;
        }
    }

    for(i = 0; i < count; i++ )
    {
        for(j = 0; j < ECMS_ENTERPRISE_MAX_NUMBER; j++)
        {
            if(NULL != pECMSControl->ecData.eData[j] && pDbEnterprise[i].id == pECMSControl->ecData.eData[j]->dbEnterpriseData.id)
            {
                if(pECMSControl->ecData.eData[j]->dbEnterpriseData.status != pDbEnterprise[i].status )
                {
                    pECMSControl->ecData.eData[j]->dbEnterpriseData.status = pDbEnterprise[i].status;
                    if(pDbEnterprise[i].status == TRUE)
                    {
                        ECMSCommonEnterpriseStart(pECMSControl, pECMSControl->ecData.eData[j]);
                    }
                    else
                    {
                        ECMSCommonEnterpriseStop(pECMSControl, pECMSControl->ecData.eData[j]);
                    }
                }
                else
                {                
                    pECMSControl->ecData.eData[j]->isRefresh = TRUE;
                    if( TRUE ==pDbEnterprise[i].status )
                    {
                        ECMSCommonEnterpriseGatewayRefresh(pECMSControl, pECMSControl->ecData.eData[j]);
                    }
                }
                break;
            }
        }

        if(j == ECMS_ENTERPRISE_MAX_NUMBER)
        {
            // 加载子企业
            ECMSCommonEnterpriseInit(pECMSControl, &pDbEnterprise[i]);
        }
    }

    for(j = 0; j < ECMS_ENTERPRISE_MAX_NUMBER; j++)
    {
        if(NULL != pECMSControl->ecData.eData[j] && FALSE == pECMSControl->ecData.eData[j]->isRefresh )
        {
            //释放子企业
            ECMSCommonEnterpriseRelease(pECMSControl, pECMSControl->ecData.eData[j]);
        }
    }    
    
    FREE_IF_NOT_NULL(pDbEnterprise);
    return 0;
    
release_super_enterprise_handle:
    for(j = 0; j < ECMS_ENTERPRISE_MAX_NUMBER; j++)
    {
        if(NULL != pECMSControl->ecData.eData[j])
        {
            //释放子企业
            ECMSCommonEnterpriseRelease(pECMSControl, pECMSControl->ecData.eData[j]);
        }
    }     
    ECMS_hash_delete(pECMSControl->ecId);
    return 0;
}

