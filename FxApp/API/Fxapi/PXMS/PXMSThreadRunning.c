#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>

#include "PXMSCore.h"
#include "PXMSHashTable.h"
#include "PXMSWorkProcess.h"
#include "PXMSThreadPool.h"
#include "redis_api.h"
#include "PXMSHashTable.h"
#include "PXMSIpPortHashTable.h"

#define PXMSHashTableRegsKATimeout       1800
#define PXMSHashTableRegsReleaseTimeout  32
#define PXMSHashTableInviteKATimeout     900
#define PXMSHashTableOtherKATimeout      32

#define REGS_HDR   "REGISTER sip:"
#define REGS_HDR_LEN 13

#define INV_HDR    "INVITE sip:"
#define INV_HDR_LEN 11

#define UPDATE_HDR "UPDATE sip:"
#define UPDATE_HDR_LEN 11

#define BYE_HDR "BYE sip:"
#define BYE_HDR_LEN 8

#define ACK_HDR "ACK sip:"
#define ACK_HDR_LEN 8

#define REGS_OK "SIP/2.0 200 OK"
#define REGS_OK_LEN 14

#define FX_TO_HDR "To: "

#define FX_CONTACT_HDR "Contact: "

#define FX_RECORD_ROUTE_HDR  "Record-Route: "
#define FX_ROUTE_HDR         "Route: "

#define FX_INFO_HDR "FX-Info: "

#define FX_ALLOW_EVENTS_HDR    "Allow-Events: "
#define FX_X_FS_SUPPORT_HDR    "X-FS-Support: "
#define FX_REMOTE_PARTY_ID_HDR "Remote-Party-ID: "


/* 获取配置项 */
#define FX_PROXY_INFO "47.100.96.231:9996"

/* 106.15.183.72  172.19.244.10  已经不用*/
/* 47.100.96.231  172.19.85.209  */

#define FX_MCCP_USE_SAME_NET  1

#define FX_MCCP_IP            "47.100.96.231"
#define FX_MCCP_PVT_IP        "172.19.85.209"
#define FX_MCCP_PORT          "9080"
#define FX_MCCP_PUB_IP_PORT   "47.100.96.231:9080"
#define FX_MCCP_PVT_IP_PORT   "172.19.85.209:9080"


#define FX_RCMS_USE_SAME_NET  1

#define FX_RCMS_IP            "47.100.96.231"
#define FX_RCMS_PVT_IP        "172.19.85.209"
#define FX_RCMS_PORT          "9060"
#define FX_RCMS_PUB_IP_PORT   "47.100.96.231:9060"
#define FX_RCMS_PVT_IP_PORT   "172.19.85.209:9060"


static int PXMSThreadRuningMsgFromCheck(char *msg_addr)
{
    PXMSCoreData *pCoreData = PXMSCoreDataGet();

    if( NULL != strstr(msg_addr, pCoreData->bootcfg->MCCPPubIP) ||
        NULL != strstr(msg_addr, pCoreData->bootcfg->MCCPPvtIP) ||
        NULL != strstr(msg_addr, pCoreData->bootcfg->RCMSPubIP) ||
        NULL != strstr(msg_addr, pCoreData->bootcfg->RCMSPvtIP) )
    {
        return TRUE;
    }
    return FALSE;
}

static int PXMSThreadRuningMsgFromTrunk(char *msg_addr)
{
    PXMSCoreData *pCoreData = PXMSCoreDataGet();

    if( pCoreData->bootcfg->TRUNKAddrList[0] != '\0' && 
        NULL != strstr(pCoreData->bootcfg->TRUNKAddrList, "58.240.254.106"))
    {
        return TRUE;
    }
    return FALSE;
}

static int PXMSThreadRuningContactUserGet(char *msg_buf, char *user)
{
    char *p  = strstr(msg_buf, FX_CONTACT_HDR);

    if( NULL == p )
    {
        return -1;    
    }

    char *p1 = strstr(p, "sip:");
    if( NULL == p1 )
    {
        return -1;    
    }

    char *p2 = strstr(p1, "@");
    if( NULL == p2 )
    {
        return -1;    
    }

    sprintf(user, "%.*s", (int)(p2 - p1 - 4), p1+4);
    return 0;
}

static int PXMSThreadRuningContactHostAddrGet(char *msg_buf, char *hostAddr)
{
    char *p  = strstr(msg_buf, FX_CONTACT_HDR);

    if( NULL == p )
    {
        return -1;    
    }

    char *p1 = strstr(p, "@");
    if( NULL == p1 )
    {
        return -1;    
    }

    char *p2 = strstr(p1+1, ";");
    if( NULL == p2 )
    {
        return -1;    
    }

    sprintf(hostAddr, "%.*s", (int)(p2 - p1 - 1), p1+1);
    return 0;
}


static int PXMSThreadRuningRequestUserGet(char *msg_buf, char *user)
{
    char *p1 = strstr(msg_buf, "sip:");
    if( NULL == p1 )
    {
        return -1;    
    }

    char *p2 = strstr(p1, "@");
    if( NULL == p2 )
    {
        return -1;    
    }

    sprintf(user, "%.*s", (int)(p2 - p1 - 4), p1+4);
    return 0;
}

static int PXMSThreadRuningToHostGet(char *msg_buf, char *host, char *ipHost)
{
    char *p  = strstr(msg_buf, FX_TO_HDR);

    if( NULL == p )
    {
        return -1;    
    }

    char *p1 = strstr(p, "@");

    if( NULL == p1 )
    {
        return -1;    
    }

    char *p2 = strstr(p, ">");

    if( NULL == p2 )
    {
        return -1;    
    }
    

    sprintf(host, "%.*s", (int)(p2 - p1 -1), p1+1);

    if( NULL == (p = strstr(host,":") ))
    {
        return -1;    
    }

    char url[64] = {0};
    char ip[64] = {0};
    char port[16] = {0};
    char str[INET_ADDRSTRLEN];
    
    sprintf(url, "%.*s", (int)(p - host), host);

    struct hostent *hptr = NULL;

    if ((hptr = gethostbyname(url)) == NULL)
    {
        strcpy(ipHost, host);
        return 0;
    }
 
    switch(hptr->h_addrtype)
    {
        case AF_INET:
        case AF_INET6:
        {
            sprintf(ipHost, "%s%s", inet_ntop(hptr->h_addrtype, hptr -> h_addr, str,sizeof(str)), p);         
            FxLog( LOG_LEVEL_DEBUG, "", "%s ===> %s", url, inet_ntop(hptr->h_addrtype, hptr -> h_addr, str,sizeof(str)));
            return 0;
        }
    }
    return -1;
}

/*
接口：获取sip消息头中ip和地址
例子1：
[2020-12-07 11:23:08] [INFO] [PXMSCore.c : 420] [19528 : 0x7fb5e839c700] [PXMS][-1][5a7ff7da-b2de-1239-a38a-
00163e04ea6b]mesKey:5a7ff7da-b2de-1239-a38a-00163e04ea6b <<< RX UDP from 106.15.183.72:9080
========================================
INVITE sip:1001@58.240.254.106:4486 SIP/2.0  // 获取ip和port   
Via: SIP/2.0/UDP 172.19.244.10:9080;rport;branch=z9hG4bK0S61B5ySB2KSH
Max-Forwards: 70
From: "1000" <sip:1000@47.100.96.231:9996>;tag=gjyc9vDNDSeKa
To: <sip:1001@58.240.254.106:4486>
Call-ID: 5a7ff7da-b2de-1239-a38a-00163e04ea6b
CSeq: 29101898 INVITE
Contact: <sip:1_1001@47.100.96.231:9996>

*/
static int PXMSThreadRuningRequestAddrGet(char *msg_buf, char *ipAddr)
{
    char *p = strstr(msg_buf, "@");

    if ( NULL == p)
    {
        return -1;
    }

    char *p1 = strstr(p, " ");

    if( NULL == p1)
    {
        return -1;
    }

    char tmpIpAddr[128] = {0};
    snprintf(tmpIpAddr, sizeof(tmpIpAddr), "%.*s", (int)(p1-p-1), p+1); 

    p = strstr(tmpIpAddr, ";");
    if( NULL == p )
    {
        strcpy(ipAddr, tmpIpAddr);
    }
    else
    {  
        sprintf(ipAddr,  "%.*s", (int)(p-tmpIpAddr), tmpIpAddr); 
    }
  
    if( NULL == (p = strstr(ipAddr, ":") ))
    {
        return -1;    
    }

    char url[256] = {0};
    
    sprintf(url, "%.*s", (int)(p - ipAddr), ipAddr);

    struct hostent *hptr = NULL;

    if ((hptr = gethostbyname(url)) == NULL)
    {
        return 0;
    }
 
    char str[INET_ADDRSTRLEN];
    switch(hptr->h_addrtype)
    {
        case AF_INET:
        case AF_INET6:
        {
            sprintf(ipAddr, "%s%s", inet_ntop(hptr->h_addrtype, hptr->h_addr, str,sizeof(str)), p);         
            FxLog( LOG_LEVEL_DEBUG, "", "%s ===> %s", url, inet_ntop(hptr->h_addrtype, hptr->h_addr, str,sizeof(str)));
            return 0;
        }
    }
 
    return 0;
}

static int PXMSThreadRuningStringReplace(char *msg_buf, char *oldString, char *newString, int replaceCnt)
{
    char tmp_buf[MAX_BUF_LENGTH_4096] = {0};
    char *p = NULL, *p1 = NULL;
    int  oldLen = strlen(oldString), len = 0;

    p1 = msg_buf;
    p = strstr(p1, oldString);
    while( NULL != p )
    {
        len += snprintf(tmp_buf+len, MAX_BUF_LENGTH_4096-1-len, "%.*s%s", (int)(p-p1), p1, newString);
        p1 = p+oldLen;

        if( replaceCnt > 0 )
        {
            --replaceCnt;
            if(replaceCnt == 0)
            {
                break;
            }
        }
        p = strstr(p1,oldString);
    }
    snprintf(tmp_buf+len, MAX_BUF_LENGTH_4096-1-len, "%s", p1);
    strcpy(msg_buf, tmp_buf);
    return 0;
}

static int PXMSThreadRuningRemoveHeader(char *msg_buf, char *headerString)
{
    char *p  = strstr(msg_buf, headerString);

    if(p == NULL)
    {
        return 0;
    }

    char *p1 = "\r\n";
    char *p2 = strstr(p, p1);

    if(p2 == NULL)
    {
        return 0;
    }
    
    char tmp_buf[MAX_BUF_LENGTH_4096] = {0};
    strcpy(tmp_buf, p2+2);
    strcpy(p, tmp_buf);
    return 0;
}


static int PXMSThreadRuningProcessTCPInitForRegs(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    int  ret_len = 0;
    char buf[64] = {0};
    char ip[16];
    char port[16];
    int  intport= 0;
    char *p = NULL;
    char FX_Info[256] = {0};
    PXMSCoreData *pCoreData = PXMSCoreDataGet();
    
    if( TRUE == (pPXMSControl->isOutDirection = PXMSThreadRuningMsgFromCheck(pTaskData->msg->msgAddr))  )
    {
        // from FS
        if( 0 != PXMSThreadRuningToHostGet(pTaskData->msg->data.msg_buf, pPXMSControl->ClientHost, pPXMSControl->ClientAddr))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s host unknown address failed", pTaskData->msg->msgKey);
            return -1;
        }
    
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
            return -1;
        }
    
        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT ==== REGISTER from %s.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" );
    
        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_REGS;        
        pPXMSControl->isTcp       = TRUE;

        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));
        
        pPXMSControl->evFxIndex = pTaskData->msg->event;
        FX_strncpy(pPXMSControl->FxAddr, pTaskData->msg->msgAddr, sizeof(pPXMSControl->FxAddr));
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);
    
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);        
        pPXMSControl->evClientIndex = PXMSTcpClientConn(pPXMSControl->ClientAddr);

        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPubIPAndPort, pPXMSControl->ClientHost, 1);
        
        char contactHostAddr[256] = {0};
        PXMSThreadRuningContactHostAddrGet(pTaskData->msg->data.msg_buf, contactHostAddr);
        if(contactHostAddr[0] != '\0')
        {
            PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, contactHostAddr, pCoreData->bootcfg->PXMSPubIPAndPort, 0);        
            Fx_strncpy(pPXMSControl->ClientContactHostAddr, contactHostAddr, sizeof(pPXMSControl->ClientContactHostAddr));
        }
#if 0
        char fromIpPort[64] = {0};
        snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->RCMSPvtIP, pCoreData->bootcfg->RCMSPort);    
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
#endif   
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);
    
        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evClientIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    else
    {
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
            return -1;
        }
 
        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT REGISTER ==== msg from %s.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" );

        // from CLIENT
        pPXMSControl->useful      = TRUE;
        pPXMSControl->sockfd      = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_REGS;
        pPXMSControl->isTcp       = TRUE;

        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));  

        pPXMSControl->evClientIndex = pTaskData->msg->event;
        FX_strncpy(pPXMSControl->ClientAddr, pTaskData->msg->msgAddr, sizeof(pPXMSControl->ClientAddr));
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);

        if(pCoreData->bootcfg->rcmsServerNum > 0)
        {
            srand((unsigned)time(NULL) + rand());
            int i = rand() % pCoreData->bootcfg->rcmsServerNum;
            if(pCoreData->bootcfg->rcmsServer[i].internalNet)
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->rcmsServer[i].pvtIP,pCoreData->bootcfg->rcmsServer[i].port);
            }
            else
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->rcmsServer[i].pubIP,pCoreData->bootcfg->rcmsServer[i].port);
            }
        }
        else
        {
            if(pCoreData->bootcfg->PXMSAndRCMSInternalNet)
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->RCMSPvtIP,pCoreData->bootcfg->RCMSPort);
            }
            else
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->RCMSPubIP,pCoreData->bootcfg->RCMSPort);
            }
        }
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);
        pPXMSControl->evFxIndex = PXMSTcpClientConn(pPXMSControl->FxAddr);
   
        snprintf(FX_Info, sizeof(FX_Info), "%s%s;transport=tcp, %s;transport=tcp\r\n\r\n", 
                 FX_INFO_HDR, pPXMSControl->ClientAddr, pCoreData->bootcfg->PXMSPubIPAndPort);
    
        pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
        strcat(pTaskData->msg->data.msg_buf, FX_Info);

        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evFxIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    return 0;
}

static int PXMSThreadRuningProcessTCPWorkForRegs(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    int  ret_len = 0, need_check_flag = 0, is_from_fx = 0;  
    PXMSCoreData *pCoreData = PXMSCoreDataGet();

    if( TRUE == pPXMSControl->isOutDirection )
    {
        // 注册来自 平台
        if(0 != strcmp(pPXMSControl->FxAddr,pTaskData->msg->msgAddr))
        {
            need_check_flag = 1;
        }
        else
        {
            is_from_fx = 1;
        }
    }
    else
    {
        // 注册来自客户端
        if(0 == strcmp(pPXMSControl->FxAddr,pTaskData->msg->msgAddr))
        {
            need_check_flag = 1;
            is_from_fx = 1;       
        } 
    }

    FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== WORK REGISTER ==== msg from %s.", is_from_fx == TRUE ? "FS":"CLIENT");

    if(need_check_flag)
    {
         //1. 解析消息体一行
        if( 0 == strncmp(pTaskData->msg->data.msg_buf, REGS_OK, REGS_OK_LEN))
        {
            char *pExprises = strstr(pTaskData->msg->data.msg_buf, "expires="), *p = NULL;
            int   kaTimeout = PXMSHashTableRegsKATimeout;
            char  exprisesBuf[16] = {0};
            
            if( NULL != pExprises)
            {
                p = pExprises + strlen("expires=");
                while(p[0] >= '0' && p[0] <= '9')
                {
                    p++;
                }
                snprintf(exprisesBuf,sizeof(exprisesBuf),"%.*s", (p - pExprises- strlen("expires=")),pExprises + strlen("expires="));                
                FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== WORK REGISTER expriseBuf=%s.", exprisesBuf);
                if(exprisesBuf[0] != '\0')
                {
                    kaTimeout = FxAtoi(exprisesBuf);
                }
            }

            PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, kaTimeout);

            //将客户端的ip和port 做hash值 更新
            if(HashTableEntryNotExisted == PXMSIpPort_hash_update_KA_TimerInterval(pPXMSControl->contactUser, pPXMSControl->ClientAddr, kaTimeout))
            {
                PXMSIpPort_hash_insert(pPXMSControl->contactUser, pPXMSControl->ClientAddr, pPXMSControl->callid, kaTimeout);
            }
        }
        else
        {
            PXMS_hash_update_InitTimeout(pPXMSControl->callid);

            // 将客户端的ip和port 做hash值 清掉
            PXMSIpPort_hash_delete(pPXMSControl->contactUser, pPXMSControl->ClientAddr);
        } 
    }
    
    if(!is_from_fx)
    {    
        char FX_Info[256] = {0};

        if( FALSE == pPXMSControl->isOutDirection)
        {
            snprintf(FX_Info, sizeof(FX_Info), "%s%s;transport=tcp, %s;transport=tcp\r\n\r\n", 
                     FX_INFO_HDR, pPXMSControl->ClientAddr, pCoreData->bootcfg->PXMSPubIPAndPort);
            pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
            strcat(pTaskData->msg->data.msg_buf, FX_Info);
        }
        
        // from client == gw server
        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evFxIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    else
    {
        // from FS client
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPubIPAndPort, pPXMSControl->ClientHost, 1);
        if('\0' != pPXMSControl->ClientContactHostAddr[0])
        {
            PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pPXMSControl->ClientContactHostAddr, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
        }
#if 0
        char fromIpPort[64] = {0};
        snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->RCMSPvtIP, pCoreData->bootcfg->RCMSPort);   
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
#endif
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);

        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evClientIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    return 0;
}

static int PXMSThreadRuningProcessTCPInitForInvite(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    if( TRUE == (pPXMSControl->isOutDirection = PXMSThreadRuningMsgFromCheck(pTaskData->msg->msgAddr)) )
    {
        int isTrunkCallout = FALSE;
    
        // from FS
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
            return -1;
        }

        char requestIpAddr[128] = {0};
        if( 0 != PXMSThreadRuningRequestAddrGet(pTaskData->msg->data.msg_buf, requestIpAddr))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s request addr get failed", pTaskData->msg->msgKey);
            return -1;
        }
        
        /* 根据消息来源的ip和端口获取对应注册callid */
        PXMSIpPortThreadInfoStoreData data;
        if( 0 != PXMSIpPort_hash_get_data(pPXMSControl->contactUser, requestIpAddr, &data))
        {
            if(0 == strcmp(requestIpAddr, "47.94.206.50:7001"))
            {
                isTrunkCallout = TRUE;
            }
            else
            {
                FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "Recv %s %s is illegal!!!", 
                       pPXMSControl->contactUser, requestIpAddr);       
                return -1;
            }
        }

        PXMSThreadInfoStoreData callidData;  
        memset(&callidData, 0x0, sizeof(callidData));
        if(isTrunkCallout == FALSE)
        {
            if( 0 != PXMS_hash_get_data(data.callid, &callidData))
            {
                FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s is illegal!!!", data.callid);
                return -1;
            }
        }
      
        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT ==== INVITE from %s isTrunkCallout=%d.", 
               pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" ,isTrunkCallout );

        int  ret_len = 0;
        char buf[64] = {0};
        char ip[16];
        char port[16];
        int  intport= 0;
        char *p = NULL;
        char FX_Info[256] = {0};
        static char *sname = "\r\n";
        static char *dname = "@";
        static char *dname1 = ";";
        static char *dname2 = " ";

        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_INVITE;        
        pPXMSControl->isTcp       = TRUE;

        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));

        pPXMSControl->evFxIndex = pTaskData->msg->event;
        FX_strncpy(pPXMSControl->FxAddr, pTaskData->msg->msgAddr, sizeof(pPXMSControl->FxAddr));
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);

        if(isTrunkCallout == FALSE)
        {
            FX_strncpy(pPXMSControl->ClientHost, callidData.pPXMSControl->ClientHost, sizeof(pPXMSControl->ClientHost));
            FX_strncpy(pPXMSControl->ClientAddr, callidData.pPXMSControl->ClientAddr, sizeof(pPXMSControl->ClientAddr));
        }
        else
        {
            FX_strncpy(pPXMSControl->ClientAddr, requestIpAddr, sizeof(pPXMSControl->ClientAddr));
        }
        
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);       
        if(isTrunkCallout == FALSE)
        {
            pPXMSControl->evClientIndex = callidData.pPXMSControl->evClientIndex;
        }
        else
        {
            pPXMSControl->evClientIndex = PXMSTcpClientConn(pPXMSControl->ClientAddr);
        }
        
        PXMSCoreData *pCoreData = PXMSCoreDataGet();
        char fromIpPort[64] = {0};
        if(0)
        {
            snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->MCCPPvtIP, pCoreData->bootcfg->MCCPPort);        
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "old debug fromIpPort:%s --> %s", fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort);
        }
        else
        {
            snprintf(fromIpPort,sizeof(fromIpPort),"%s", pTaskData->msg->msgAddr);
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "new debug fromIpPort:%s %s:%d--> %s", fromIpPort, 
                   pCoreData->bootcfg->MCCPPvtIP, pCoreData->bootcfg->MCCPPort, pCoreData->bootcfg->PXMSPubIPAndPort);
        }
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);
        PXMSThreadRuningRemoveHeader(pTaskData->msg->data.msg_buf, FX_ALLOW_EVENTS_HDR);
        PXMSThreadRuningRemoveHeader(pTaskData->msg->data.msg_buf, FX_X_FS_SUPPORT_HDR);
        PXMSThreadRuningRemoveHeader(pTaskData->msg->data.msg_buf, FX_REMOTE_PARTY_ID_HDR);

        /* 如果是invite呼叫，则需要将 hash 超时时间 */
        PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, PXMSHashTableInviteKATimeout);
 
        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evClientIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    else
    {
        // from CLIENT
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
            return -1;
        }
        
        /* 根据消息来源的ip和端口获取对应注册callid */
        PXMSIpPortThreadInfoStoreData data;
        if( 0 != PXMSIpPort_hash_get_data(pPXMSControl->contactUser, pTaskData->msg->msgAddr, &data))
        {
            if(0 != PXMSThreadRuningRequestUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
            {
                FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
                return -1;
            }

            if( 0 != PXMSIpPort_hash_get_data(pPXMSControl->contactUser, pTaskData->msg->msgAddr, &data))
            {
                FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "Recv %s %s is illegal!!!", 
                       pPXMSControl->contactUser, pTaskData->msg->msgAddr);
                return -1;
            }
        }
        
        PXMSThreadInfoStoreData callidData;  
        memset(&callidData, 0x0, sizeof(callidData));
        if( 0 != PXMS_hash_get_data(data.callid, &callidData))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s is illegal!!!", data.callid);
            return -1;
        }
        
        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT ==== INVITE from %s.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" );
        
        int  ret_len = 0;
        char buf[64] = {0};
        char ip[16];
        char port[16];
        int  intport= 0;
        char *p = NULL;
        char FX_Info[256] = {0};
        PXMSCoreData *pCoreData = PXMSCoreDataGet();
    
        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_INVITE;        
        pPXMSControl->isTcp       = TRUE;

        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));

        if(pCoreData->bootcfg->mccpServerNum > 0)
        {
            srand((unsigned)time(NULL) + rand());
            int i = rand() % pCoreData->bootcfg->mccpServerNum;
            if(pCoreData->bootcfg->mccpServer[i].internalNet)
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->mccpServer[i].pvtIP,pCoreData->bootcfg->mccpServer[i].port);
            }
            else
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->mccpServer[i].pubIP,pCoreData->bootcfg->mccpServer[i].port);
            }
        }
        else
        {
            if(pCoreData->bootcfg->PXMSAndMCCPInternalNet)
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->MCCPPvtIP,pCoreData->bootcfg->MCCPPort);
            }
            else
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->MCCPPubIP,pCoreData->bootcfg->MCCPPort);
            }
        }
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);
        pPXMSControl->evFxIndex = PXMSTcpClientConn(pPXMSControl->FxAddr);
        
        FX_strncpy(pPXMSControl->ClientHost, callidData.pPXMSControl->ClientHost, sizeof(buf));
        FX_strncpy(pPXMSControl->ClientAddr, callidData.pPXMSControl->ClientAddr, sizeof(buf));
        
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);
        pPXMSControl->evClientIndex = pTaskData->msg->event;
        
        /* 如果是invite呼叫，则需要将 hash 超时时间 */
        PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, PXMSHashTableInviteKATimeout);

        char msg_buf[MAX_BUF_LENGTH_4096] = {0};
        char contactHostAddr[256] = {0};

        PXMSThreadRuningContactHostAddrGet(pTaskData->msg->data.msg_buf, contactHostAddr);
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, contactHostAddr, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
        Fx_strncpy(pPXMSControl->ClientContactHostAddr, contactHostAddr, sizeof(pPXMSControl->ClientContactHostAddr));

        if( NULL != (p = strstr(pTaskData->msg->data.msg_buf,FX_RECORD_ROUTE_HDR)))
        {
            /* 如果存在record-route字段，转发是也加上一条字段，并响应是100 180 200删除此*/
            snprintf(FX_Info, sizeof(FX_Info), "%s<sip:%s;transport=TCP;lr>\r\n", 
                     FX_RECORD_ROUTE_HDR, pCoreData->bootcfg->PXMSPubIPAndPort);
            snprintf(msg_buf, sizeof(msg_buf),"%.*s%s%s", (int)(p-pTaskData->msg->data.msg_buf), pTaskData->msg->data.msg_buf, FX_Info, p);
            Fx_strncpy(pTaskData->msg->data.msg_buf, msg_buf, sizeof(pTaskData->msg->data.msg_buf));
        }
        
        snprintf(FX_Info, sizeof(FX_Info), "%s%s;transport=tcp, %s;transport=tcp\r\n", 
                 FX_INFO_HDR, pPXMSControl->ClientAddr, pCoreData->bootcfg->PXMSPubIPAndPort);
        p = strstr(pTaskData->msg->data.msg_buf, "User-Agent:");
        snprintf(msg_buf, sizeof(msg_buf),"%.*s%s%s", (int)(p-pTaskData->msg->data.msg_buf), pTaskData->msg->data.msg_buf, FX_Info, p);

        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evFxIndex,msg_buf, strlen(msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    return 0;
}

static int PXMSThreadRuningProcessTCPWorkForInvite(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    int  ret_len = 0, is_from_fx = 0;

    if(0 == strcmp(pPXMSControl->FxAddr,pTaskData->msg->msgAddr))
    {
        is_from_fx = 1;       
    }
    else if( TRUE == PXMSThreadRuningMsgFromCheck(pTaskData->msg->msgAddr))
    {    
        is_from_fx = 1;       
    }
    
    PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, PXMSHashTableInviteKATimeout);

    FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== WORK INVITE ==== msg from %s.", is_from_fx == TRUE ? "FS":"CLIENT");

    if(!is_from_fx)
    {     
        char contactHostAddr[128] = {0};

        if( 0 == PXMSThreadRuningContactHostAddrGet(pTaskData->msg->data.msg_buf, contactHostAddr) && '\0' != contactHostAddr[0])
        {        
            PXMSCoreData *pCoreData = PXMSCoreDataGet();
            PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, contactHostAddr, pCoreData->bootcfg->PXMSPubIPAndPort, 0);

            if(TRUE == pPXMSControl->isOutDirection)
            {
                Fx_strncpy(pPXMSControl->ClientContactHostAddr, contactHostAddr, sizeof(pPXMSControl->ClientContactHostAddr));
            }
        }
        else
        {
#if 0 //ACK中没有contact字段，加上字段
            if(FALSE == pPXMSControl->isOutDirection &&
               0 == strncmp(pTaskData->msg->data.msg_buf, ACK_HDR, ACK_HDR_LEN))
            {
                char FX_contact_hdr[256] = {0};
                PXMSCoreData *pCoreData = PXMSCoreDataGet();
                char *p = NULL;
                char msg_buf[MAX_BUF_LENGTH_4096] = {0};
                
                snprintf(FX_contact_hdr, sizeof(FX_contact_hdr), "%s<sip:02557926526@%s;transport=TCP;ob>\r\n", 
                         FX_CONTACT_HDR, pCoreData->bootcfg->PXMSPubIPAndPort);
                p = strstr(pTaskData->msg->data.msg_buf, "Call-ID:");
                snprintf(msg_buf, sizeof(msg_buf),"%.*s%s%s", (int)(p-pTaskData->msg->data.msg_buf), pTaskData->msg->data.msg_buf, FX_contact_hdr, p);
                Fx_strncpy(pTaskData->msg->data.msg_buf, msg_buf, sizeof(pTaskData->msg->data.msg_buf));
            }
#endif
        }
        
        // from client == gw server
        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evFxIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    else
    {
        PXMSCoreData *pCoreData = PXMSCoreDataGet();
        char fromIpPort[64] = {0};
        if(0)
        {
            snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->MCCPPvtIP, pCoreData->bootcfg->MCCPPort);        
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "old debug fromIpPort:%s --> %s", fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort);
        }
        else
        {
            snprintf(fromIpPort,sizeof(fromIpPort),"%s", pTaskData->msg->msgAddr);
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "new debug fromIpPort:%s %s:%d--> %s", fromIpPort, 
                   pCoreData->bootcfg->MCCPPvtIP, pCoreData->bootcfg->MCCPPort, pCoreData->bootcfg->PXMSPubIPAndPort);
        }   
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);

        if( TRUE == pPXMSControl->isOutDirection)
        {
            if(0 == strncmp(pTaskData->msg->data.msg_buf, BYE_HDR, BYE_HDR_LEN) ||
               0 == strncmp(pTaskData->msg->data.msg_buf, INV_HDR, INV_HDR_LEN) ||
               0 == strncmp(pTaskData->msg->data.msg_buf, ACK_HDR, ACK_HDR_LEN) ||
               0 == strncmp(pTaskData->msg->data.msg_buf, UPDATE_HDR, UPDATE_HDR_LEN))
            {
                PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPubIPAndPort, pPXMSControl->ClientContactHostAddr, 1);
            }
        }
        else
        {            
            char *p = NULL;
        
            if(0 == strncmp(pTaskData->msg->data.msg_buf, BYE_HDR, BYE_HDR_LEN) ||
               0 == strncmp(pTaskData->msg->data.msg_buf, INV_HDR, INV_HDR_LEN) ||
               0 == strncmp(pTaskData->msg->data.msg_buf, ACK_HDR, ACK_HDR_LEN) ||
               0 == strncmp(pTaskData->msg->data.msg_buf, UPDATE_HDR, UPDATE_HDR_LEN))
            {
                PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPubIPAndPort, pPXMSControl->ClientContactHostAddr, 1);
            }

            {
                char del_route_hdr[256] = {0};

                snprintf(del_route_hdr, sizeof(del_route_hdr), "%s<sip:%s", FX_RECORD_ROUTE_HDR, pCoreData->bootcfg->PXMSPubIPAndPort);
                if( NULL != strstr(pTaskData->msg->data.msg_buf,del_route_hdr))
                {
                    PXMSThreadRuningRemoveHeader(pTaskData->msg->data.msg_buf, FX_RECORD_ROUTE_HDR);    
                }

                snprintf(del_route_hdr, sizeof(del_route_hdr), "%s<sip:%s", FX_ROUTE_HDR, pCoreData->bootcfg->PXMSPubIPAndPort);
                if( NULL != strstr(pTaskData->msg->data.msg_buf,del_route_hdr))
                {
                    PXMSThreadRuningRemoveHeader(pTaskData->msg->data.msg_buf, FX_ROUTE_HDR);
                }
            }
        }

        // from FS client    
        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evClientIndex, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    return 0;
}

static int PXMSThreadRuningProcessTCPInitForOther(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    if( TRUE == (pPXMSControl->isOutDirection = PXMSThreadRuningMsgFromCheck(pTaskData->msg->msgAddr)) )
    {
        // from FS
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
            return -1;
        }

        char requestIpAddr[128] = {0};
        if( 0 != PXMSThreadRuningRequestAddrGet(pTaskData->msg->data.msg_buf, requestIpAddr))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s request addr get failed", pTaskData->msg->msgKey);
            return -1;
        }
        
        /* 根据消息来源的ip和端口获取对应注册callid */
        PXMSIpPortThreadInfoStoreData data;
        if( 0 != PXMSIpPort_hash_get_data(pPXMSControl->contactUser, requestIpAddr, &data))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "Recv %s %s is illegal!!!", 
                   pPXMSControl->contactUser, pTaskData->msg->msgAddr);
            return -1;
        }

        PXMSThreadInfoStoreData callidData;  
        memset(&callidData, 0x0, sizeof(callidData));
        if( 0 != PXMS_hash_get_data(data.callid, &callidData))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s is illegal!!!", data.callid);
            return -1;
        }

        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT ==== Other msg from %s.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" );

        int  ret_len = 0;
        char buf[64] = {0};
        char ip[16];
        char port[16];
        int  intport= 0;
        char *p = NULL;
        char FX_Info[256] = {0};
        static char *sname = "\r\n";
        static char *dname = "@";
        static char *dname1 = ";";
        static char *dname2 = " ";

        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_OTHER;
        pPXMSControl->isTcp       = TRUE;
        
        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));

        pPXMSControl->evFxIndex = pTaskData->msg->event;
        FX_strncpy(pPXMSControl->FxAddr, pTaskData->msg->msgAddr, sizeof(pPXMSControl->FxAddr));
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);

        FX_strncpy(pPXMSControl->ClientHost, callidData.pPXMSControl->ClientHost, sizeof(buf));
        FX_strncpy(pPXMSControl->ClientAddr, callidData.pPXMSControl->ClientAddr, sizeof(buf));
        
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);   
        pPXMSControl->evClientIndex = callidData.pPXMSControl->evClientIndex;

        PXMSCoreData *pCoreData = PXMSCoreDataGet();
 
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPubIPAndPort, pPXMSControl->ClientHost, 1);

        char contactHostAddr[256] = {0};
        PXMSThreadRuningContactHostAddrGet(pTaskData->msg->data.msg_buf, contactHostAddr);
        if(contactHostAddr[0] != '\0')
        {
            PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, contactHostAddr, pCoreData->bootcfg->PXMSPubIPAndPort, 0);        
            Fx_strncpy(pPXMSControl->ClientContactHostAddr, contactHostAddr, sizeof(pPXMSControl->ClientContactHostAddr));
        }
#if 0
        char fromIpPort[64] = {0};
        snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->RCMSPvtIP, pCoreData->bootcfg->RCMSPort);       
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
#endif
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);

        /* 如果是invite呼叫，则需要将 hash 超时时间 */
        PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, PXMSHashTableOtherKATimeout);
 
        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evClientIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    else
    {
        // from CLIENT
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            if(0 != PXMSThreadRuningRequestUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
            {
                FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
                return -1;
            }
        }

        /* 根据消息来源的ip和端口获取对应注册callid */
        PXMSIpPortThreadInfoStoreData data;
        if( 0 != PXMSIpPort_hash_get_data(pPXMSControl->contactUser, pTaskData->msg->msgAddr, &data))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "Recv %s %s is illegal!!!", 
                   pPXMSControl->contactUser, pTaskData->msg->msgAddr);
            return -1;
        }
        
        PXMSThreadInfoStoreData callidData;  
        memset(&callidData, 0x0, sizeof(callidData));
        if( 0 != PXMS_hash_get_data(data.callid, &callidData))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s is illegal!!!", data.callid);
            return -1;
        }
        
        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT ==== Other msg from %s.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" );
        
        int  ret_len = 0;
        char buf[64] = {0};
        char ip[16];
        char port[16];
        int  intport= 0;
        char *p = NULL;
        char FX_Info[256] = {0};
        static char *sname = "\r\n";
        static char *dname = "@";
        static char *dname1 = ";";
        static char *dname2 = " ";
        
        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_OTHER; 
        pPXMSControl->isTcp       = TRUE;
        
        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));
        
        FX_strncpy(pPXMSControl->FxAddr, callidData.pPXMSControl->FxAddr, sizeof(pPXMSControl->FxAddr));
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);
        pPXMSControl->evFxIndex = callidData.pPXMSControl->evFxIndex;
         
        FX_strncpy(pPXMSControl->ClientHost, callidData.pPXMSControl->ClientHost, sizeof(buf));
        FX_strncpy(pPXMSControl->ClientAddr, callidData.pPXMSControl->ClientAddr, sizeof(buf));
        
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);
        pPXMSControl->evClientIndex = pTaskData->msg->event;
         
        /* 如果是invite呼叫，则需要将 hash 超时时间 */
        PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, PXMSHashTableOtherKATimeout);
        
        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evFxIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    return 0;

}

static int PXMSThreadRuningProcessTCPWorkForOther(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    int  ret_len = 0, is_from_fx = 0;

    if(0 == strcmp(pPXMSControl->FxAddr,pTaskData->msg->msgAddr))
    {
        is_from_fx = 1;       
    }
    
    FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== WORK OTHER ==== msg from %s.", is_from_fx == TRUE ? "FS":"CLIENT");

    if(!is_from_fx)
    {     
        // from client == gw server
        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evFxIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    else
    {
        // from FS client
        PXMSCoreData *pCoreData = PXMSCoreDataGet();
        if('\0' != pPXMSControl->ClientContactHostAddr[0])
        {
            PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pPXMSControl->ClientContactHostAddr, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
        }
#if 0
        char fromIpPort[64] = {0};
        snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->RCMSPvtIP, pCoreData->bootcfg->RCMSPort);   
        //PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPubIPAndPort, pPXMSControl->ClientHost, 1);
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
#endif
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);
        
        ret_len = PXMSTcpSendTcpMsg(pPXMSControl->evClientIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    return 0;
}

static int PXMSThreadRuningProcessTCP(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    if( pPXMSControl->useful )
    {
        if(pPXMSControl->callid_type == PXMS_CALLID_TYPE_REGS)
        {
            return PXMSThreadRuningProcessTCPWorkForRegs(pPXMSControl, pTaskData);
        }
        else if(pPXMSControl->callid_type == PXMS_CALLID_TYPE_INVITE)
        {
            return PXMSThreadRuningProcessTCPWorkForInvite(pPXMSControl, pTaskData);
        }
        else
        {
            return PXMSThreadRuningProcessTCPWorkForOther(pPXMSControl, pTaskData);
        }
    }
    else
    {
        /* 初始化创建，    INVITE sip:    REGISTER sip:   */
        if( 0 == strncmp(pTaskData->msg->data.msg_buf, REGS_HDR, REGS_HDR_LEN))
        {
            return PXMSThreadRuningProcessTCPInitForRegs(pPXMSControl, pTaskData);
        }
        else if( 0 == strncmp(pTaskData->msg->data.msg_buf, INV_HDR, INV_HDR_LEN) )
        {
            return PXMSThreadRuningProcessTCPInitForInvite(pPXMSControl, pTaskData);
        }
        else
        {
            return PXMSThreadRuningProcessTCPInitForOther(pPXMSControl, pTaskData);
        }
    }
}

static int PXMSThreadRuningProcessUDPInitForRegs(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    int  ret_len = 0;
    char buf[64] = {0};
    char ip[16];
    char port[16];
    int  intport= 0;
    char *p = NULL;
    char FX_Info[256] = {0};
    PXMSCoreData *pCoreData = PXMSCoreDataGet();

    if( TRUE == (pPXMSControl->isOutDirection = PXMSThreadRuningMsgFromCheck(pTaskData->msg->msgAddr))  )
    {
        // from FS
        if( 0 != PXMSThreadRuningToHostGet(pTaskData->msg->data.msg_buf, pPXMSControl->ClientHost, pPXMSControl->ClientAddr))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s host unknown address failed", pTaskData->msg->msgKey);
            return -1;
        }
    
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
            return -1;
        }
    
        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT ==== REGISTER from %s.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" );
    
        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_REGS;
        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));
        
        FX_strncpy(pPXMSControl->FxAddr, pTaskData->msg->msgAddr, sizeof(pPXMSControl->FxAddr));
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);
    
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);

        PXMSCoreData *pCoreData = PXMSCoreDataGet();
 
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPubIPAndPort, pPXMSControl->ClientHost, 1);

        char contactHostAddr[256] = {0};
        PXMSThreadRuningContactHostAddrGet(pTaskData->msg->data.msg_buf, contactHostAddr);
        if(contactHostAddr[0] != '\0')
        {
            PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, contactHostAddr, pCoreData->bootcfg->PXMSPubIPAndPort, 0);        
            Fx_strncpy(pPXMSControl->ClientContactHostAddr, contactHostAddr, sizeof(pPXMSControl->ClientContactHostAddr));
        }
#if 0
        char fromIpPort[64] = {0};
        snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->RCMSPvtIP, pCoreData->bootcfg->RCMSPort);   
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
#endif
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);
    
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pPXMSControl->ClientSocketAddr, pPXMSControl->ClientSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    else
    {
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
            return -1;
        }
 
        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT REGISTER ==== msg from %s.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" );

        // from CLIENT
        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_REGS;
        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));  

        if(pCoreData->bootcfg->rcmsServerNum > 0)
        {
            srand((unsigned)time(NULL) + rand());
            int i = rand() % pCoreData->bootcfg->rcmsServerNum;
            if(pCoreData->bootcfg->rcmsServer[i].internalNet)
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->rcmsServer[i].pvtIP,pCoreData->bootcfg->rcmsServer[i].port);
            }
            else
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->rcmsServer[i].pubIP,pCoreData->bootcfg->rcmsServer[i].port);
            }
        }
        else
        {
            if(pCoreData->bootcfg->PXMSAndRCMSInternalNet)
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->RCMSPvtIP,pCoreData->bootcfg->RCMSPort);
            }
            else
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->RCMSPubIP,pCoreData->bootcfg->RCMSPort);
            }
        }
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);
    
        FX_strncpy(pPXMSControl->ClientAddr, pTaskData->msg->msgAddr, sizeof(pPXMSControl->ClientAddr));
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);
    
        snprintf(FX_Info, sizeof(FX_Info), "%s%s;transport=udp, %s;transport=udp\r\n\r\n", 
                 FX_INFO_HDR, pPXMSControl->ClientAddr, pCoreData->bootcfg->PXMSPubIPAndPort);
    
        pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
        strcat(pTaskData->msg->data.msg_buf, FX_Info);
    
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pPXMSControl->FxSocketAddr, pPXMSControl->FxSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    return 0;
}

static int PXMSThreadRuningProcessUDPWorkForRegs(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    int  ret_len = 0, need_check_flag = 0, is_from_fx = 0;
    PXMSCoreData *pCoreData = PXMSCoreDataGet();

    if( TRUE == pPXMSControl->isOutDirection )
    {
        // 注册来自 平台
        if(0 != strcmp(pPXMSControl->FxAddr,pTaskData->msg->msgAddr))
        {
            need_check_flag = 1;
        }
        else
        {
            is_from_fx = 1;
        }
    }
    else
    {
        // 注册来自客户端
        if(0 == strcmp(pPXMSControl->FxAddr,pTaskData->msg->msgAddr))
        {
            need_check_flag = 1;
            is_from_fx = 1;       
        } 
    }

    FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== WORK REGISTER ==== msg from %s.", is_from_fx == TRUE ? "FS":"CLIENT");

    if(need_check_flag)
    {
         //1. 解析消息体一行
        if( 0 == strncmp(pTaskData->msg->data.msg_buf, REGS_OK, REGS_OK_LEN))
        {
            // 获取注册响应
            char *pExprises = strstr(pTaskData->msg->data.msg_buf, "expires="), *p = NULL;
            int   kaTimeout = PXMSHashTableRegsKATimeout;
            char  exprisesBuf[16] = {0};
            
            if( NULL != pExprises)
            {
                p = pExprises + strlen("expires=");
                while(p[0] >= '0' && p[0] <= '9')
                {
                    p++;
                }
                snprintf(exprisesBuf,sizeof(exprisesBuf),"%.*s", (p - pExprises- strlen("expires=")),pExprises + strlen("expires="));                
                FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== WORK REGISTER expriseBuf=%s.", exprisesBuf);
                if(exprisesBuf[0] != '\0')
                {
                    kaTimeout = FxAtoi(exprisesBuf);
                }
            }
        
            PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, kaTimeout);

            //将客户端的ip和port 做hash值 更新
            if(HashTableEntryNotExisted == PXMSIpPort_hash_update_KA_TimerInterval(pPXMSControl->contactUser, pPXMSControl->ClientAddr, kaTimeout))
            {
                PXMSIpPort_hash_insert(pPXMSControl->contactUser, pPXMSControl->ClientAddr, pPXMSControl->callid, kaTimeout);
            }
        }
        else
        {
            PXMS_hash_update_InitTimeout(pPXMSControl->callid);

            // 将客户端的ip和port 做hash值 清掉
            PXMSIpPort_hash_delete(pPXMSControl->contactUser, pPXMSControl->ClientAddr);
        } 
    }
    
    if(!is_from_fx)
    {    
        char FX_Info[256] = {0};

        if( FALSE == pPXMSControl->isOutDirection)
        {
            snprintf(FX_Info, sizeof(FX_Info), "%s%s;transport=udp, %s;transport=udp\r\n\r\n", 
                     FX_INFO_HDR, pPXMSControl->ClientAddr, pCoreData->bootcfg->PXMSPubIPAndPort);
            pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
            strcat(pTaskData->msg->data.msg_buf, FX_Info);
        }
        
        // from client == gw server
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pPXMSControl->FxSocketAddr, pPXMSControl->FxSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    else
    {
        // from FS client

 
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPubIPAndPort, pPXMSControl->ClientHost, 1);

        if('\0' != pPXMSControl->ClientContactHostAddr[0])
        {
            PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pPXMSControl->ClientContactHostAddr, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
        }
#if 0
        char fromIpPort[64] = {0};
        snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->RCMSPvtIP, pCoreData->bootcfg->RCMSPort);  
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
#endif
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);
        
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                     (struct sockaddr *)&pPXMSControl->ClientSocketAddr, pPXMSControl->ClientSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    return 0;
}


static int PXMSThreadRuningProcessUDPInitForInvite(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    if( TRUE == (pPXMSControl->isOutDirection = PXMSThreadRuningMsgFromCheck(pTaskData->msg->msgAddr)) )
    {
        int isTrunkCallout = FALSE;
    
        // from FS
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
            return -1;
        }

        char requestIpAddr[128] = {0};
        if( 0 != PXMSThreadRuningRequestAddrGet(pTaskData->msg->data.msg_buf, requestIpAddr))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s request addr get failed", pTaskData->msg->msgKey);
            return -1;
        }
        
        /* 根据消息来源的ip和端口获取对应注册callid */
        PXMSIpPortThreadInfoStoreData data;
        if( 0 != PXMSIpPort_hash_get_data(pPXMSControl->contactUser, requestIpAddr, &data))
        {
            if(0 == strcmp(requestIpAddr, "47.94.206.50:7001"))
            {
                isTrunkCallout = TRUE;
            }
            else
            {
                FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "Recv %s %s is illegal!!!", 
                       pPXMSControl->contactUser, requestIpAddr);
                return -1;
            }
        }

        PXMSThreadInfoStoreData callidData;  
        memset(&callidData, 0x0, sizeof(callidData));
        if(isTrunkCallout == FALSE)
        {
            if( 0 != PXMS_hash_get_data(data.callid, &callidData))
            {
                FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s is illegal!!!", data.callid);
                return -1;
            }
        }
      
        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT ==== INVITE from %s.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" );

        int  ret_len = 0;
        char buf[64] = {0};
        char ip[16];
        char port[16];
        int  intport= 0;
        char *p = NULL;
        char FX_Info[256] = {0};
        static char *sname = "\r\n";
        static char *dname = "@";
        static char *dname1 = ";";
        static char *dname2 = " ";

        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_INVITE;
        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));

        FX_strncpy(pPXMSControl->FxAddr, pTaskData->msg->msgAddr, sizeof(pPXMSControl->FxAddr));
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);

        if(isTrunkCallout == FALSE)
        {
            FX_strncpy(pPXMSControl->ClientHost, callidData.pPXMSControl->ClientHost, sizeof(pPXMSControl->ClientHost));
            FX_strncpy(pPXMSControl->ClientAddr, callidData.pPXMSControl->ClientAddr, sizeof(pPXMSControl->ClientAddr));
        }
        else
        {
            FX_strncpy(pPXMSControl->ClientAddr, requestIpAddr, sizeof(pPXMSControl->ClientAddr));
        }
 
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);

        PXMSCoreData *pCoreData = PXMSCoreDataGet();
        char fromIpPort[64] = {0};
        if(0)
        {
            snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->MCCPPvtIP, pCoreData->bootcfg->MCCPPort);        
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "old debug fromIpPort:%s --> %s", fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort);
        }
        else
        {
            snprintf(fromIpPort,sizeof(fromIpPort),"%s", pTaskData->msg->msgAddr);
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "new debug fromIpPort:%s %s:%d--> %s", fromIpPort, 
                   pCoreData->bootcfg->MCCPPvtIP, pCoreData->bootcfg->MCCPPort, pCoreData->bootcfg->PXMSPubIPAndPort);
        } 
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);
        PXMSThreadRuningRemoveHeader(pTaskData->msg->data.msg_buf, FX_ALLOW_EVENTS_HDR);
        PXMSThreadRuningRemoveHeader(pTaskData->msg->data.msg_buf, FX_X_FS_SUPPORT_HDR);
        PXMSThreadRuningRemoveHeader(pTaskData->msg->data.msg_buf, FX_REMOTE_PARTY_ID_HDR);

        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "new debug stringReplace: %s--> %s", 
               pCoreData->bootcfg->PXMSPvtIP, pCoreData->bootcfg->PXMSPubIP);
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPvtIP, pCoreData->bootcfg->PXMSPubIP, 0);


        /* 如果是invite呼叫，则需要将 hash 超时时间 */
        PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, PXMSHashTableInviteKATimeout);
 
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pPXMSControl->ClientSocketAddr, pPXMSControl->ClientSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    else
    {
        int is_from_trunk = PXMSThreadRuningMsgFromTrunk(pTaskData->msg->msgAddr);
        PXMSThreadInfoStoreData callidData;

        if( FALSE == is_from_trunk )
        {
            // from CLIENT
            if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
            {
                FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
                return -1;
            }
            
            /* 根据消息来源的ip和端口获取对应注册callid */
            PXMSIpPortThreadInfoStoreData data;
            if( 0 != PXMSIpPort_hash_get_data(pPXMSControl->contactUser, pTaskData->msg->msgAddr, &data))
            {
                if(0 != PXMSThreadRuningRequestUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
                {
                    FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
                    return -1;
                }

                if( 0 != PXMSIpPort_hash_get_data(pPXMSControl->contactUser, pTaskData->msg->msgAddr, &data))
                {
                    FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "Recv %s %s is illegal!!!", 
                           pPXMSControl->contactUser, pTaskData->msg->msgAddr);
                    return -1;
                }
            }
 
            memset(&callidData, 0x0, sizeof(callidData));
            if( 0 != PXMS_hash_get_data(data.callid, &callidData))
            {
                FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s is illegal!!!", data.callid);
                return -1;
            }
        }
        
        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT ==== INVITE from %s, is_from_trunk:%d.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT", is_from_trunk );
        
        int  ret_len = 0;
        char buf[64] = {0};
        char ip[16];
        char port[16];
        int  intport= 0;
        char *p = NULL;
        char FX_Info[256] = {0};
        PXMSCoreData *pCoreData = PXMSCoreDataGet();
        
        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_INVITE;
        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));

        if(pCoreData->bootcfg->mccpServerNum > 0)
        {
            srand((unsigned)time(NULL) + rand());
            int i = rand() % pCoreData->bootcfg->mccpServerNum;
            if(pCoreData->bootcfg->mccpServer[i].internalNet)
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->mccpServer[i].pvtIP,pCoreData->bootcfg->mccpServer[i].port);
            }
            else
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->mccpServer[i].pubIP,pCoreData->bootcfg->mccpServer[i].port);
            }
        }
        else
        {
            if(pCoreData->bootcfg->PXMSAndMCCPInternalNet)
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->MCCPPvtIP,pCoreData->bootcfg->MCCPPort);
            }
            else
            {
                snprintf(pPXMSControl->FxAddr,sizeof(pPXMSControl->FxAddr),"%s:%d",pCoreData->bootcfg->MCCPPubIP,pCoreData->bootcfg->MCCPPort);
            }
        }
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);
        
        if( FALSE == is_from_trunk )
        {
            FX_strncpy(pPXMSControl->ClientHost, callidData.pPXMSControl->ClientHost, sizeof(buf));
            FX_strncpy(pPXMSControl->ClientAddr, callidData.pPXMSControl->ClientAddr, sizeof(buf));
        }
        else
        {
            FX_strncpy(pPXMSControl->ClientAddr, pTaskData->msg->msgAddr, sizeof(buf));
        }
        
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);
          
        /* 如果是invite呼叫，则需要将 hash 超时时间 */
        PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, PXMSHashTableInviteKATimeout);

        char msg_buf[MAX_BUF_LENGTH_4096] = {0};

        snprintf(FX_Info, sizeof(FX_Info), "%s%s;transport=udp, %s;transport=udp\r\n", 
                 FX_INFO_HDR, pPXMSControl->ClientAddr, pCoreData->bootcfg->PXMSPubIPAndPort);
        p = strstr(pTaskData->msg->data.msg_buf, "User-Agent:");
        if(p == NULL)
        {
            p = strstr(pTaskData->msg->data.msg_buf, "Content-Type:");
        }
        snprintf(msg_buf, sizeof(msg_buf),"%.*s%s%s", (int)(p-pTaskData->msg->data.msg_buf), pTaskData->msg->data.msg_buf, FX_Info, p);

        ret_len = sendto(pPXMSControl->sockfd, msg_buf, strlen(msg_buf), 0, 
                         (struct sockaddr *)&pPXMSControl->FxSocketAddr, pPXMSControl->FxSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    return 0;
}

static int PXMSThreadRuningProcessUDPWorkForInvite(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    int  ret_len = 0, is_from_fx = 0;

    if(0 == strcmp(pPXMSControl->FxAddr,pTaskData->msg->msgAddr))
    {
        is_from_fx = 1;       
    }

    PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, PXMSHashTableInviteKATimeout);

    FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== WORK INVITE ==== msg from %s.", is_from_fx == TRUE ? "FS":"CLIENT");

    if(!is_from_fx)
    {     
        // from client == gw server
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pPXMSControl->FxSocketAddr, pPXMSControl->FxSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    else
    {    
        PXMSCoreData *pCoreData = PXMSCoreDataGet();
        char fromIpPort[64] = {0};
        if(0)
        {
            snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->MCCPPvtIP, pCoreData->bootcfg->MCCPPort);        
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "old debug fromIpPort:%s --> %s", fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort);
        }
        else
        {
            snprintf(fromIpPort,sizeof(fromIpPort),"%s", pTaskData->msg->msgAddr);
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "new debug fromIpPort:%s %s:%d--> %s", fromIpPort, 
                   pCoreData->bootcfg->MCCPPvtIP, pCoreData->bootcfg->MCCPPort, pCoreData->bootcfg->PXMSPubIPAndPort);
        } 
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);

        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "new debug stringReplace: %s--> %s", 
               pCoreData->bootcfg->PXMSPvtIP, pCoreData->bootcfg->PXMSPubIP);
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPvtIP, pCoreData->bootcfg->PXMSPubIP, 0);

        // from FS client    
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                     (struct sockaddr *)&pPXMSControl->ClientSocketAddr, pPXMSControl->ClientSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    return 0;
}

static int PXMSThreadRuningProcessUDPInitForOther(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    if( TRUE == (pPXMSControl->isOutDirection = PXMSThreadRuningMsgFromCheck(pTaskData->msg->msgAddr)) )
    {
        // from FS
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
            return -1;
        }

        char requestIpAddr[128] = {0};
        if( 0 != PXMSThreadRuningRequestAddrGet(pTaskData->msg->data.msg_buf, requestIpAddr))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s request addr get failed", pTaskData->msg->msgKey);
            return -1;
        }
        
        /* 根据消息来源的ip和端口获取对应注册callid */
        PXMSIpPortThreadInfoStoreData data;
        if( 0 != PXMSIpPort_hash_get_data(pPXMSControl->contactUser, requestIpAddr, &data))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "Recv %s %s is illegal!!!", 
                   pPXMSControl->contactUser, pTaskData->msg->msgAddr);
            return -1;
        }

        PXMSThreadInfoStoreData callidData;  
        memset(&callidData, 0x0, sizeof(callidData));
        if( 0 != PXMS_hash_get_data(data.callid, &callidData))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s is illegal!!!", data.callid);
            return -1;
        }

        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT ==== Other msg from %s.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" );

        int  ret_len = 0;
        char buf[64] = {0};
        char ip[16];
        char port[16];
        int  intport= 0;
        char *p = NULL;
        char FX_Info[256] = {0};
        static char *sname = "\r\n";
        static char *dname = "@";
        static char *dname1 = ";";
        static char *dname2 = " ";

        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_OTHER;
        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));

        FX_strncpy(pPXMSControl->FxAddr, pTaskData->msg->msgAddr, sizeof(pPXMSControl->FxAddr));
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);

        FX_strncpy(pPXMSControl->ClientHost, callidData.pPXMSControl->ClientHost, sizeof(buf));
        FX_strncpy(pPXMSControl->ClientAddr, callidData.pPXMSControl->ClientAddr, sizeof(buf));
        
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);

        PXMSCoreData *pCoreData = PXMSCoreDataGet();

        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPubIPAndPort, pPXMSControl->ClientHost, 1);
        char contactHostAddr[256] = {0};
        PXMSThreadRuningContactHostAddrGet(pTaskData->msg->data.msg_buf, contactHostAddr);
        if(contactHostAddr[0] != '\0')
        {
            PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, contactHostAddr, pCoreData->bootcfg->PXMSPubIPAndPort, 0);        
            Fx_strncpy(pPXMSControl->ClientContactHostAddr, contactHostAddr, sizeof(pPXMSControl->ClientContactHostAddr));
        }
        
#if 0
        char fromIpPort[64] = {0};
        snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->RCMSPvtIP, pCoreData->bootcfg->RCMSPort);   
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
#endif
        
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);

        /* 如果是invite呼叫，则需要将 hash 超时时间 */
        PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, PXMSHashTableOtherKATimeout);
 
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pPXMSControl->ClientSocketAddr, pPXMSControl->ClientSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    else
    {
        // from CLIENT
        if( 0 != PXMSThreadRuningContactUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
        {
            if(0 != PXMSThreadRuningRequestUserGet(pTaskData->msg->data.msg_buf, pPXMSControl->contactUser))
            {
                FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "callid %s contact user get failed", pTaskData->msg->msgKey);
                return -1;
            }
        }
        
        /* 根据消息来源的ip和端口获取对应注册callid */
        PXMSIpPortThreadInfoStoreData data;
        if( 0 != PXMSIpPort_hash_get_data(pPXMSControl->contactUser, pTaskData->msg->msgAddr, &data))
        {
            FxLog( LOG_LEVEL_ERROR, pPXMSControl->callid, "Recv %s %s is illegal!!!", 
                   pPXMSControl->contactUser, pTaskData->msg->msgAddr);
            return -1;
        }
        
        PXMSThreadInfoStoreData callidData;  
        memset(&callidData, 0x0, sizeof(callidData));
        if( 0 != PXMS_hash_get_data(data.callid, &callidData))
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "callid %s is illegal!!!", data.callid);
            return -1;
        }
        
        FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== INIT ==== Other msg from %s.", pPXMSControl->isOutDirection == TRUE ? "FS":"CLIENT" );
        
        int  ret_len = 0;
        char buf[64] = {0};
        char ip[16];
        char port[16];
        int  intport= 0;
        char *p = NULL;
        char FX_Info[256] = {0};
        static char *sname = "\r\n";
        static char *dname = "@";
        static char *dname1 = ";";
        static char *dname2 = " ";
        
        pPXMSControl->useful = TRUE;
        pPXMSControl->sockfd = pTaskData->msg->msgType;
        pPXMSControl->callid_type = PXMS_CALLID_TYPE_OTHER;
        FX_strncpy(pPXMSControl->callid,pTaskData->msg->msgKey, sizeof(pPXMSControl->callid));
        
        FX_strncpy(pPXMSControl->FxAddr, callidData.pPXMSControl->FxAddr, sizeof(pPXMSControl->FxAddr));
        FX_strncpy(buf, pPXMSControl->FxAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port);         
        pPXMSControl->FxSocketAddr.sin_family = AF_INET;
        pPXMSControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->FxSocketAddr.sin_port = htons(intport);
        pPXMSControl->FxSocketAddrLen = sizeof(pPXMSControl->FxSocketAddr);
        
        FX_strncpy(pPXMSControl->ClientHost, callidData.pPXMSControl->ClientHost, sizeof(buf));
        FX_strncpy(pPXMSControl->ClientAddr, callidData.pPXMSControl->ClientAddr, sizeof(buf));
        
        FX_strncpy(buf, pPXMSControl->ClientAddr, sizeof(buf));
        sscanf(buf, "%[^:]:%[^:]", ip, port);
        intport = atoi(port); 
        pPXMSControl->ClientSocketAddr.sin_family = AF_INET;
        pPXMSControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
        pPXMSControl->ClientSocketAddr.sin_port = htons(intport);
        pPXMSControl->ClientSocketAddrLen = sizeof(pPXMSControl->ClientSocketAddr);
    
        /* 如果是invite呼叫，则需要将 hash 超时时间 */
        PXMS_hash_update_KA_TimerInterval(pPXMSControl->callid, PXMSHashTableOtherKATimeout);
        
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pPXMSControl->FxSocketAddr, pPXMSControl->FxSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid,"sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    return 0;

}

static int PXMSThreadRuningProcessUDPWorkForOther(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    int  ret_len = 0, is_from_fx = 0;

    if(0 == strcmp(pPXMSControl->FxAddr,pTaskData->msg->msgAddr))
    {
        is_from_fx = 1;       
    }
    
    FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "==== WORK OTHER ==== msg from %s.", is_from_fx == TRUE ? "FS":"CLIENT");

    if(!is_from_fx)
    {     
        // from client == gw server
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pPXMSControl->FxSocketAddr, pPXMSControl->FxSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->FxAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->FxAddr);
        }
    }
    else
    {
        // from FS client

        PXMSCoreData *pCoreData = PXMSCoreDataGet();
        if('\0' != pPXMSControl->ClientContactHostAddr[0])
        {
            PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pPXMSControl->ClientContactHostAddr, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
        }
        #if 0
        char fromIpPort[64] = {0};
        snprintf(fromIpPort,sizeof(fromIpPort),"%s:%d", pCoreData->bootcfg->RCMSPvtIP, pCoreData->bootcfg->RCMSPort);   
        //PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, pCoreData->bootcfg->PXMSPubIPAndPort, pPXMSControl->ClientHost, 1);
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, fromIpPort, pCoreData->bootcfg->PXMSPubIPAndPort, 0);
        #endif
        PXMSThreadRuningStringReplace(pTaskData->msg->data.msg_buf, "FX-SIP", "X-Lite release 1104o stamp 56125", 0);
        
        ret_len = sendto(pPXMSControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pPXMSControl->ClientSocketAddr, pPXMSControl->ClientSocketAddrLen);
        if (ret_len < 0)
        {
            FxLog( LOG_LEVEL_ERROR,  pPXMSControl->callid, "sendto %s %d failed, %s.", 
                    pPXMSControl->ClientAddr, ret_len, strerror(errno));
        }  
        else
        {
            FxLog( LOG_LEVEL_DEBUG, pPXMSControl->callid, "sendto %s Success", pPXMSControl->ClientAddr);
        }
    }
    return 0;
}

static int PXMSThreadRuningProcessUDP(PXMSControl *pPXMSControl, fx_task_data_t *pTaskData)
{
    if( pPXMSControl->useful )
    {
        if(pPXMSControl->callid_type == PXMS_CALLID_TYPE_REGS)
        {
            return PXMSThreadRuningProcessUDPWorkForRegs(pPXMSControl, pTaskData);
        }
        else if(pPXMSControl->callid_type == PXMS_CALLID_TYPE_INVITE)
        {
            return PXMSThreadRuningProcessUDPWorkForInvite(pPXMSControl, pTaskData);
        }
        else
        {
            return PXMSThreadRuningProcessUDPWorkForOther(pPXMSControl, pTaskData);
        }
    }
    else
    {
        /* 初始化创建，    INVITE sip:    REGISTER sip:   */
        if( 0 == strncmp(pTaskData->msg->data.msg_buf, REGS_HDR, REGS_HDR_LEN))
        {
            return PXMSThreadRuningProcessUDPInitForRegs(pPXMSControl, pTaskData);
        }
        else if( 0 == strncmp(pTaskData->msg->data.msg_buf, INV_HDR, INV_HDR_LEN) )
        {
            return PXMSThreadRuningProcessUDPInitForInvite(pPXMSControl, pTaskData);
        }
        else
        {
            return PXMSThreadRuningProcessUDPInitForOther(pPXMSControl, pTaskData);
        }
    }
}

int PXMSThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data)
{    
    PXMSThreadPoolPara *p_data = (PXMSThreadPoolPara *)thread_data;
    fx_task_data_t *pTaskData = (fx_task_data_t *)data;
    PXMSThreadInfoStoreData storeData;
    int i = 0;
    
    /* �жϲ�����msgKey */
    memset(&storeData,0x0,sizeof(PXMSThreadInfoStoreData));
    PXMS_hash_get_data(pTaskData->msgKey, &storeData);
    if(storeData.pPXMSControl == NULL)
    {
        FxLog( LOG_LEVEL_ERROR, pTaskData->msgKey, "PXMS_hash_get_data not failed.");
        return -1;
    }

    //FxLog( LOG_LEVEL_INFO, "MAIN", "thread_data=%p.",p_data);
   
    for(;i<p_data->count;i++)
    {
        if( 0 == strcmp(p_data->node[i]->msgKey, pTaskData->msgKey) )
        {
            break;
        }
    }
    
    if(i == p_data->count)
    {
        p_data->node[i] = (PXMSThreadPoolParaNode *)malloc(sizeof(PXMSThreadPoolParaNode));
        strcpy(p_data->node[i]->msgKey, pTaskData->msgKey);
        p_data->count++;        
        //FxLog( LOG_LEVEL_INFO, pTaskData->msgKey, "save to p_data count=%d, i=%d, msgKey=%s success.", p_data->count, i, p_data->node[i]->msgKey);
    }

    if(pTaskData->msg->eid)
    {
        PXMSThreadRuningProcessTCP(storeData.pPXMSControl, (fx_task_data_t *)pTaskData);
    }
    else
    {
        PXMSThreadRuningProcessUDP(storeData.pPXMSControl, (fx_task_data_t *)pTaskData);
    }
    FX_FREE(pTaskData->msg);
    return 0;
}

int PXMSThreadRuningFree(int thread_index, char *thread_data)
{
    PXMSThreadPoolPara *p_data = (PXMSThreadPoolPara *)thread_data;
    int ret = 0, i = 0;

    //FxLog( LOG_LEVEL_INFO, "Debug", "thread_data=%p.",p_data);

    for(;i<p_data->count;i++)
    {      
        /* ���¸մ�����ϵ���ҵ��t_index */
        ret = PXMS_hash_reset_t_index(p_data->node[i]->msgKey, thread_index);
        if(ret != HashTableNoError)
        {
            FxLog(LOG_LEVEL_ERROR, p_data->node[i]->msgKey, "PXMS_reset_t_index, ret:%d", ret);
        }
        free(p_data->node[i]);
    }
    p_data->count = 0;
    return 0;
}
