#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>

#include "RSPXCore.h"
#include "RSPXHashTable.h"
#include "RSPXWorkProcess.h"
#include "RSPXThreadPool.h"
#include "redis_api.h"
#include "RSPXHashTable.h"
#include "RSPXIpPortHashTable.h"

#define REGS_HDR   "REGISTER sip:"
#define REGS_HDR_LEN 13

#define INV_HDR    "INVITE sip:"
#define INV_HDR_LEN 11

#define UPDATE_HDR "UPDATE sip:"
#define UPDATE_HDR_LEN 11

#define REGS_OK "SIP/2.0 200 OK"
#define REGS_OK_LEN 14

#define FX_INFO_HDR "FX-Info: "

/* 获取配置项 */
#define FX_PROXY_INFO "47.100.96.231:9991"

#define FX_MCCP_IP   "106.15.183.72"
#define FX_MCCP_PORT "9080"

#define FX_RCMS_IP   "106.15.183.72"
#define FX_RCMS_PORT "9060"

static int RSPXThreadRuningProcessForTCP(RSPXControl *pRSPXControl, fx_task_data_t *pTaskData)
{
    int  ret_len = 0;

    if( pRSPXControl->useful )
    {
        if(pRSPXControl->callid_type == RSPX_CALLID_TYPE_REGS)
        {
            // 来自客户端
            char FX_Info[256] = {0};
            char *p = NULL;
            int upd_cnt = 0, max_cnt = 0;

            /* 更新contact */
            if( 0 != strcmp(pTaskData->msg->msgAddr, pRSPXControl->ClientAddr))
            {
                pRSPXControl->evIndex = pTaskData->msg->event;
                FX_strncpy(pRSPXControl->ClientAddr, pTaskData->msg->msgAddr, sizeof(pRSPXControl->ClientAddr));   
            }
            
            snprintf(FX_Info, sizeof(FX_Info), "%s%s, %s\r\n\r\n", FX_INFO_HDR, pRSPXControl->ClientAddr, FX_PROXY_INFO);
            pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
            strcat(pTaskData->msg->data.msg_buf, FX_Info);

            p = pTaskData->msg->data.msg_buf;
            while( (p = strcasestr(p,"TCP")) != NULL)
            {
                max_cnt++;
                p++;
            }
            max_cnt--;            
            p = pTaskData->msg->data.msg_buf;
            while( (p = strcasestr(p,"TCP")) != NULL && upd_cnt<max_cnt)
            {
                upd_cnt++;
                p[0]='U';
                p[1]='D';
                p[2]='P';
            }
            
            ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pRSPXControl->FxSocketAddr, pRSPXControl->FxSocketAddrLen);
            if (ret_len < 0)
            {
                FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid, "sendto %s %d failed, %s.", 
                        pRSPXControl->FxAddr, ret_len, strerror(errno));
            }  
            else
            {
                FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->FxAddr);
            }
        }
        else //if(pRSPXControl->callid_type == RSPX_CALLID_TYPE_INVITE)
        {
            char *p = NULL;
        
            p = pTaskData->msg->data.msg_buf;
            while( (p = strcasestr(p,"TCP")) != NULL)
            {
                p[0]='U';
                p[1]='D';
                p[2]='P';
            }

            ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                         (struct sockaddr *)&pRSPXControl->FxSocketAddr, pRSPXControl->FxSocketAddrLen);
            if (ret_len < 0)
            {
                FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid, "sendto %s %d failed, %s.", 
                        pRSPXControl->FxAddr, ret_len, strerror(errno));
            }  
            else
            {
                FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->FxAddr);
            }
        }
    }
    else
    {
        if( 0 == strncmp(pTaskData->msg->data.msg_buf, REGS_HDR, REGS_HDR_LEN))
        {
            /* 获取注册服务的地址   */
            char buf[64] = {0};
            char ip[16];
            char port[16];
            int  intport= 0, upd_cnt = 0, max_cnt = 0;
            char *p = NULL;
            char FX_Info[256] = {0};

            pRSPXControl->useful = TRUE;
            pRSPXControl->sockfd = pTaskData->msg->msgType;
            pRSPXControl->callid_type = RSPX_CALLID_TYPE_REGS;

            pRSPXControl->isTcp = TRUE;
            pRSPXControl->evIndex = pTaskData->msg->event;
            
            FX_strncpy(pRSPXControl->callid,pTaskData->msg->msgKey, sizeof(pRSPXControl->callid));
            snprintf(pRSPXControl->FxAddr,sizeof(pRSPXControl->FxAddr),"%s:%s",FX_RCMS_IP,FX_RCMS_PORT);
            FX_strncpy(buf, pRSPXControl->FxAddr, sizeof(buf));
            sscanf(buf, "%[^:]:%[^:]", ip, port);
            intport = atoi(port);         
            pRSPXControl->FxSocketAddr.sin_family = AF_INET;
            pRSPXControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
            pRSPXControl->FxSocketAddr.sin_port = htons(intport);
            pRSPXControl->FxSocketAddrLen = sizeof(pRSPXControl->FxSocketAddr);
            
            FX_strncpy(pRSPXControl->ClientAddr, pTaskData->msg->msgAddr, sizeof(pRSPXControl->ClientAddr));
            FX_strncpy(buf, pRSPXControl->ClientAddr, sizeof(buf));
            sscanf(buf, "%[^:]:%[^:]", ip, port);
            intport = atoi(port); 
            pRSPXControl->ClientSocketAddr.sin_family = AF_INET;
            pRSPXControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
            pRSPXControl->ClientSocketAddr.sin_port = htons(intport);
            pRSPXControl->ClientSocketAddrLen = sizeof(pRSPXControl->ClientSocketAddr);
            
            snprintf(FX_Info, sizeof(FX_Info), "%s%s, %s\r\n\r\n", FX_INFO_HDR, pRSPXControl->ClientAddr, FX_PROXY_INFO);
            
            pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
            strcat(pTaskData->msg->data.msg_buf, FX_Info);

            p = pTaskData->msg->data.msg_buf;
            while( (p = strcasestr(p,"TCP")) != NULL)
            {
                max_cnt++;            
                p++;
            }
            max_cnt--;            
            p = pTaskData->msg->data.msg_buf;
            while( (p = strcasestr(p,"TCP")) != NULL && upd_cnt<max_cnt)
            {
                upd_cnt++;
                p[0]='U';
                p[1]='D';
                p[2]='P';
            }
            
            ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                             (struct sockaddr *)&pRSPXControl->FxSocketAddr, pRSPXControl->FxSocketAddrLen);
            if (ret_len < 0)
            {
                FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid,"sendto %s %d failed, %s.", 
                        pRSPXControl->FxAddr, ret_len, strerror(errno));
            }  
            else
            {
                FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->FxAddr);
            }
        }
        else if( 0 == strncmp(pTaskData->msg->data.msg_buf, INV_HDR, INV_HDR_LEN))
        {
            RSPXIpPortThreadInfoStoreData data;

            memset(&data, 0x0, sizeof(RSPXIpPortThreadInfoStoreData));
            if( 0 == RSPXIpPort_hash_get_data( pTaskData->msg->msgAddr, &data))
            {
				/* 来自客户端，主动呼出的情况 */
				char buf[64] = {0};
				char ip[16];
				char port[16];
				int  intport= 0;
				char *p = NULL;
				char FX_Info[256] = {0};
                char msg_buf[MAX_BUF_LENGTH_4096] = {0};
                
				pRSPXControl->useful = TRUE;
				pRSPXControl->sockfd = pTaskData->msg->msgType;
				pRSPXControl->callid_type = RSPX_CALLID_TYPE_INVITE;

				pRSPXControl->isTcp = TRUE;
				pRSPXControl->evIndex = pTaskData->msg->event;
				
				FX_strncpy(pRSPXControl->callid,pTaskData->msg->msgKey, sizeof(pRSPXControl->callid));

				snprintf(pRSPXControl->FxAddr,sizeof(pRSPXControl->FxAddr),"%s:%s",FX_MCCP_IP,FX_MCCP_PORT);
				FX_strncpy(buf, pRSPXControl->FxAddr, sizeof(buf));
				sscanf(buf, "%[^:]:%[^:]", ip, port);
				intport = atoi(port);		  
				pRSPXControl->FxSocketAddr.sin_family = AF_INET;
				pRSPXControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
				pRSPXControl->FxSocketAddr.sin_port = htons(intport);
				pRSPXControl->FxSocketAddrLen = sizeof(pRSPXControl->FxSocketAddr);
				
				FX_strncpy(pRSPXControl->ClientAddr, pTaskData->msg->msgAddr, sizeof(pRSPXControl->ClientAddr));
				FX_strncpy(buf, pRSPXControl->ClientAddr, sizeof(buf));
				sscanf(buf, "%[^:]:%[^:]", ip, port);
				intport = atoi(port); 
				pRSPXControl->ClientSocketAddr.sin_family = AF_INET;
				pRSPXControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
				pRSPXControl->ClientSocketAddr.sin_port = htons(intport);
				pRSPXControl->ClientSocketAddrLen = sizeof(pRSPXControl->ClientSocketAddr);
				
				//snprintf(FX_Info, sizeof(FX_Info), "%s%s, %s\r\n\r\n", FX_INFO_HDR, pRSPXControl->ClientAddr, FX_PROXY_INFO);
				
				//pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
				//strcat(pTaskData->msg->data.msg_buf, FX_Info);
				
				p = pTaskData->msg->data.msg_buf;
				while( (p = strcasestr(p,"TCP")) != NULL)
				{
					p[0]='U';
					p[1]='D';
					p[2]='P';
				}
				
                snprintf(FX_Info, sizeof(FX_Info), "%s%s, %s\r\n", FX_INFO_HDR, pRSPXControl->ClientAddr, FX_PROXY_INFO);

                p = strstr(pTaskData->msg->data.msg_buf, "User-Agent:");
                snprintf(msg_buf, sizeof(msg_buf),"%.*s%s%s", (int)(p-pTaskData->msg->data.msg_buf), pTaskData->msg->data.msg_buf, FX_Info, p);

				/* 如果是invite呼叫，则需要将 hash 超时时间 */
                RSPX_hash_update_KA_TimerInterval(pRSPXControl->callid);
				
				ret_len = sendto(pRSPXControl->sockfd, msg_buf, strlen(msg_buf), 0, 
								 (struct sockaddr *)&pRSPXControl->FxSocketAddr, pRSPXControl->FxSocketAddrLen);
				if (ret_len < 0)
				{
					FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid,"sendto %s %d failed, %s.", 
							pRSPXControl->FxAddr, ret_len, strerror(errno));
				}  
				else
				{
					FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->FxAddr);
				}
            }
			else
			{
            	FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "Recv %s is illegal!!!", pTaskData->msg->msgAddr);
			}
        }
        else
        {
            /* 1. 根据消息来源的ip和端口获取对应注册callid */
            RSPXIpPortThreadInfoStoreData data;
            
            memset(&data, 0x0, sizeof(RSPXIpPortThreadInfoStoreData));
            if( 0 == RSPXIpPort_hash_get_data( pTaskData->msg->msgAddr, &data))
            {
                RSPXThreadInfoStoreData callidData;
            
                memset(&callidData, 0x0, sizeof(callidData));
                if( 0 == RSPX_hash_get_data(data.callid, &callidData))
                {
                    char buf[64] = {0};
                    char ip[16];
                    char port[16];
                    int  intport= 0;
                    char *p = NULL;
                    //char FX_Info[256] = {0};
                    
                    pRSPXControl->useful = TRUE;
                    pRSPXControl->sockfd = pTaskData->msg->msgType;
                    pRSPXControl->callid_type = RSPX_CALLID_TYPE_OTHER;

                    pRSPXControl->isTcp = TRUE;
                    pRSPXControl->evIndex = pTaskData->msg->event;

                    FX_strncpy(pRSPXControl->callid,pTaskData->msg->msgKey, sizeof(pRSPXControl->callid));
                    
                    FX_strncpy(pRSPXControl->FxAddr, callidData.pRSPXControl->FxAddr, sizeof(pRSPXControl->FxAddr));
                    memcpy(&pRSPXControl->FxSocketAddr,&callidData.pRSPXControl->FxSocketAddr, sizeof(struct 
                    sockaddr_in));
                    pRSPXControl->FxSocketAddrLen = callidData.pRSPXControl->FxSocketAddrLen;
            
                    FX_strncpy(pRSPXControl->ClientAddr, pTaskData->msg->msgAddr, sizeof(pRSPXControl->ClientAddr));
                    FX_strncpy(buf, pRSPXControl->ClientAddr, sizeof(buf));
                    sscanf(buf, "%[^:]:%[^:]", ip, port);
                    intport = atoi(port); 
                    pRSPXControl->ClientSocketAddr.sin_family = AF_INET;
                    pRSPXControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
                    pRSPXControl->ClientSocketAddr.sin_port = htons(intport);
                    pRSPXControl->ClientSocketAddrLen = sizeof(pRSPXControl->ClientSocketAddr);
                    
                    //snprintf(FX_Info, sizeof(FX_Info), "%s%s, %s\r\n\r\n", FX_INFO_HDR, pRSPXControl->ClientAddr, FX_PROXY_INFO);
                    
                    //pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
                    //strcat(pTaskData->msg->data.msg_buf, FX_Info);

                    p = pTaskData->msg->data.msg_buf;
                    while( (p = strcasestr(p,"TCP")) != NULL)
                    {
                        p[0]='U';
                        p[1]='D';
                        p[2]='P';
                    }

                    ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                                     (struct sockaddr *)&pRSPXControl->FxSocketAddr, pRSPXControl->FxSocketAddrLen);
                    if (ret_len < 0)
                    {
                        FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid,"sendto %s %d failed, %s.", 
                                pRSPXControl->FxAddr, ret_len, strerror(errno));
                    }  
                    else
                    {
                        FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->FxAddr);
                    }
                }
                else
                {
                    FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "Recv %s callid %s find not hash timeout!!!", 
                           pTaskData->msg->msgAddr, data.callid);
                }     
            }
            else
            {
                FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "Recv %s is illegal!!!", pTaskData->msg->msgAddr);
            }
        }
    }
}

static int RSPXThreadRuningProcess(RSPXControl *pRSPXControl, fx_task_data_t *pTaskData)
{    
    int  ret_len = 0;

    if( pRSPXControl->useful )
    {
        if(pRSPXControl->callid_type == RSPX_CALLID_TYPE_REGS)
        {
            if(0 == strcmp(pRSPXControl->FxAddr,pTaskData->msg->msgAddr))
            {
                // 来自平台
                //1. 解析消息体一行
                if( 0 == strncmp(pTaskData->msg->data.msg_buf, REGS_OK, REGS_OK_LEN))
                {
                    RSPX_hash_update_KA_TimerInterval(pRSPXControl->callid);

                    //将客户端的ip和port 做hash值 更新
                    if(HashTableEntryNotExisted == RSPXIpPort_hash_update_KA_TimerInterval(pRSPXControl->ClientAddr))
                    {
                        RSPXIpPort_hash_insert(pRSPXControl->ClientAddr, pRSPXControl->callid);
                    }
                }
                else
                {
                    RSPX_hash_update_InitTimeout(pRSPXControl->callid);

                    // 将客户端的ip和port 做hash值 清掉
                    RSPXIpPort_hash_delete(pRSPXControl->ClientAddr);
                }

                if(pRSPXControl->isTcp)
                {
                    char *p = pTaskData->msg->data.msg_buf;
                    while( (p = strcasestr(p,"UDP")) != NULL)
                    {
                        p[0]='T';
                        p[1]='C';
                        p[2]='P';
                    }
                
                    ret_len = RSPXTcpSendTcpMsg(pRSPXControl->evIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
                }
                else 
                {
                    ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                                     (struct sockaddr *)&pRSPXControl->ClientSocketAddr, pRSPXControl->ClientSocketAddrLen);
                }
                if (ret_len < 0)
                {
                    FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid, "sendto %s %d failed, %s.", 
                            pRSPXControl->FxAddr, ret_len, strerror(errno));
                }  
                else
                {
                    FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->ClientAddr);
                }
            }
            else
            {
                // 来自客户端
                char FX_Info[256] = {0};

                /* 更新contact */
                if( 0 != strcmp(pTaskData->msg->msgAddr, pRSPXControl->ClientAddr))
                {
                    char buf[64] = {0};
                    char ip[16];
                    char port[16];
                    int  intport= 0;
                    
                    FX_strncpy(pRSPXControl->ClientAddr, pTaskData->msg->msgAddr, sizeof(pRSPXControl->ClientAddr));
                    FX_strncpy(buf, pRSPXControl->ClientAddr, sizeof(buf));
                    sscanf(buf, "%[^:]:%[^:]", ip, port);
                    intport = atoi(port); 
                    pRSPXControl->ClientSocketAddr.sin_family = AF_INET;
                    pRSPXControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
                    pRSPXControl->ClientSocketAddr.sin_port = htons(intport);
                    pRSPXControl->ClientSocketAddrLen = sizeof(pRSPXControl->ClientSocketAddr);
                }

                snprintf(FX_Info, sizeof(FX_Info), "%s%s, %s\r\n\r\n", FX_INFO_HDR, pRSPXControl->ClientAddr, FX_PROXY_INFO);
                pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
                strcat(pTaskData->msg->data.msg_buf, FX_Info);
                ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                             (struct sockaddr *)&pRSPXControl->FxSocketAddr, pRSPXControl->FxSocketAddrLen);
                if (ret_len < 0)
                {
                    FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid, "sendto %s %d failed, %s.", 
                            pRSPXControl->FxAddr, ret_len, strerror(errno));
                }  
                else
                {
                    FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->FxAddr);
                }
            }
        }
        else if(pRSPXControl->callid_type == RSPX_CALLID_TYPE_INVITE)
        {
            if(0 == strcmp(pRSPXControl->FxAddr,pTaskData->msg->msgAddr))
            {
                // 收到呼叫过程中update消息，需要更新hash超时时间
                if( 0 == strncmp(pTaskData->msg->data.msg_buf, UPDATE_HDR, UPDATE_HDR_LEN))
                {
                    RSPX_hash_update_KA_TimerInterval(pRSPXControl->callid);
                }
  
                // 来自平台
                if(pRSPXControl->isTcp)
                {
                    char *p = pTaskData->msg->data.msg_buf;
                    while( (p = strcasestr(p,"UDP")) != NULL)
                    {
                        p[0]='T';
                        p[1]='C';
                        p[2]='P';
                    }

                    ret_len = RSPXTcpSendTcpMsg(pRSPXControl->evIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
                }
                else 
                {
                    ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                                     (struct sockaddr *)&pRSPXControl->ClientSocketAddr, pRSPXControl->ClientSocketAddrLen);
                }
                if (ret_len < 0)
                {
                    FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid, "sendto %s %d failed, %s.", 
                            pRSPXControl->FxAddr, ret_len, strerror(errno));
                }  
                else
                {
                    FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->ClientAddr);
                }
            }
            else
            {
                // 来自客户端
                //char FX_Info[256] = {0};
            
                //snprintf(FX_Info, sizeof(FX_Info), "%s%s, %s\r\n\r\n", FX_INFO_HDR, pRSPXControl->ClientAddr, FX_PROXY_INFO);
                //pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
                //strcat(pTaskData->msg->data.msg_buf, FX_Info);
                ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                             (struct sockaddr *)&pRSPXControl->FxSocketAddr, pRSPXControl->FxSocketAddrLen);
                if (ret_len < 0)
                {
                    FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid, "sendto %s %d failed, %s.", 
                            pRSPXControl->FxAddr, ret_len, strerror(errno));
                }  
                else
                {
                    FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->FxAddr);
                }
            }
        }
        else
        {
            if(0 == strcmp(pRSPXControl->FxAddr,pTaskData->msg->msgAddr))
            {
                // 来自平台
                if(pRSPXControl->isTcp)
                {
                    char *p = pTaskData->msg->data.msg_buf;
                    while( (p = strcasestr(p,"UDP")) != NULL)
                    {
                        p[0]='T';
                        p[1]='C';
                        p[2]='P';
                    }

                    ret_len = RSPXTcpSendTcpMsg(pRSPXControl->evIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
                }
                else 
                {
                    ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                                     (struct sockaddr *)&pRSPXControl->ClientSocketAddr, pRSPXControl->ClientSocketAddrLen);
                }
                if (ret_len < 0)
                {
                    FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid, "sendto %s %d failed, %s.", 
                            pRSPXControl->FxAddr, ret_len, strerror(errno));
                }  
                else
                {
                    FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->ClientAddr);
                }
            }
            else
            {
                // 来自客户端
                //char FX_Info[256] = {0};
            
                //snprintf(FX_Info, sizeof(FX_Info), "%s%s, %s\r\n\r\n", FX_INFO_HDR, pRSPXControl->ClientAddr, FX_PROXY_INFO);
                //pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
                //strcat(pTaskData->msg->data.msg_buf, FX_Info);
                ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                             (struct sockaddr *)&pRSPXControl->FxSocketAddr, pRSPXControl->FxSocketAddrLen);
                if (ret_len < 0)
                {
                    FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid, "sendto %s %d failed, %s.", 
                            pRSPXControl->FxAddr, ret_len, strerror(errno));
                }  
                else
                {
                    FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->FxAddr);
                }
            }
        }
    }
    else
    {
        /* 初始化创建，    INVITE sip:    REGISTER sip:   */
        if( 0 == strncmp(pTaskData->msg->data.msg_buf, REGS_HDR, REGS_HDR_LEN))
        {
            /* 获取注册服务的地址   */
            char buf[64] = {0};
            char ip[16];
            char port[16];
            int  intport= 0;
            char *p = NULL;
            char FX_Info[256] = {0};

            pRSPXControl->useful = TRUE;
            pRSPXControl->sockfd = pTaskData->msg->msgType;
            pRSPXControl->callid_type = RSPX_CALLID_TYPE_REGS;

            FX_strncpy(pRSPXControl->callid,pTaskData->msg->msgKey, sizeof(pRSPXControl->callid));         
            snprintf(pRSPXControl->FxAddr,sizeof(pRSPXControl->FxAddr),"%s:%s",FX_RCMS_IP,FX_RCMS_PORT);
            FX_strncpy(buf, pRSPXControl->FxAddr, sizeof(buf));
            sscanf(buf, "%[^:]:%[^:]", ip, port);
            intport = atoi(port);         
            pRSPXControl->FxSocketAddr.sin_family = AF_INET;
            pRSPXControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
            pRSPXControl->FxSocketAddr.sin_port = htons(intport);
            pRSPXControl->FxSocketAddrLen = sizeof(pRSPXControl->FxSocketAddr);

            FX_strncpy(pRSPXControl->ClientAddr, pTaskData->msg->msgAddr, sizeof(pRSPXControl->ClientAddr));
            FX_strncpy(buf, pRSPXControl->ClientAddr, sizeof(buf));
            sscanf(buf, "%[^:]:%[^:]", ip, port);
            intport = atoi(port); 
            pRSPXControl->ClientSocketAddr.sin_family = AF_INET;
            pRSPXControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
            pRSPXControl->ClientSocketAddr.sin_port = htons(intport);
            pRSPXControl->ClientSocketAddrLen = sizeof(pRSPXControl->ClientSocketAddr);

            snprintf(FX_Info, sizeof(FX_Info), "%s%s, %s\r\n\r\n", FX_INFO_HDR, pRSPXControl->ClientAddr, FX_PROXY_INFO);

            pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
            strcat(pTaskData->msg->data.msg_buf, FX_Info);

            ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                             (struct sockaddr *)&pRSPXControl->FxSocketAddr, pRSPXControl->FxSocketAddrLen);
            if (ret_len < 0)
            {
                FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid,"sendto %s %d failed, %s.", 
                        pRSPXControl->FxAddr, ret_len, strerror(errno));
            }  
            else
            {
                FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->FxAddr);
            }
        }
        else if( 0 == strncmp(pTaskData->msg->data.msg_buf, INV_HDR, INV_HDR_LEN) )
        {
            /* 1. 根据消息来源的ip和端口获取对应注册callid */
            RSPXIpPortThreadInfoStoreData data;

            memset(&data, 0x0, sizeof(RSPXIpPortThreadInfoStoreData));
            if( 0 == RSPXIpPort_hash_get_data( pTaskData->msg->msgAddr, &data))
            {
                /* 呼叫来自客户端 */

            }
            else if( 0 == strncmp(pTaskData->msg->msgAddr, FX_MCCP_IP, strlen(FX_MCCP_IP)) ) // 比较来自平台的IP / 可能存在多个
            {
                /* 呼叫来自平台 INVITE sip:1001@58.240.254.106:62932;transport=udp SIP/2.0  or INVITE sip:1001@58.240.254.106:62932 SIP/2.0*/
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

                pRSPXControl->useful = TRUE;
                pRSPXControl->sockfd = pTaskData->msg->msgType;
                pRSPXControl->callid_type = RSPX_CALLID_TYPE_INVITE; 
                FX_strncpy(pRSPXControl->callid,pTaskData->msg->msgKey, sizeof(pRSPXControl->callid));
                
                FX_strncpy(pRSPXControl->FxAddr, pTaskData->msg->msgAddr, sizeof(pRSPXControl->FxAddr));
                FX_strncpy(buf, pRSPXControl->FxAddr, sizeof(buf));
                sscanf(buf, "%[^:]:%[^:]", ip, port);
                intport = atoi(port);         
                pRSPXControl->FxSocketAddr.sin_family = AF_INET;
                pRSPXControl->FxSocketAddr.sin_addr.s_addr = inet_addr(ip);
                pRSPXControl->FxSocketAddr.sin_port = htons(intport);
                pRSPXControl->FxSocketAddrLen = sizeof(pRSPXControl->FxSocketAddr);
                
                char INV_HDR_BUF[512] = {0};
                char *p1 = strstr(pTaskData->msg->data.msg_buf, sname);
                snprintf(INV_HDR_BUF,sizeof(INV_HDR_BUF),"%.*s", (int)(p1-pTaskData->msg->data.msg_buf),pTaskData->msg->data.msg_buf);
                p1 = strstr(INV_HDR_BUF, dname);
                p = strstr(p1,  dname1);
                if(p == NULL)
                {
                    p = strstr(p1,  dname2);
                }
                snprintf(pRSPXControl->ClientAddr, sizeof(pRSPXControl->ClientAddr), "%.*s", (int)(p - p1 - 1),p1+1);
                FX_strncpy(buf, pRSPXControl->ClientAddr, sizeof(buf));
                sscanf(buf, "%[^:]:%[^:]", ip, port);
                intport = atoi(port); 
                pRSPXControl->ClientSocketAddr.sin_family = AF_INET;
                pRSPXControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
                pRSPXControl->ClientSocketAddr.sin_port = htons(intport);
                pRSPXControl->ClientSocketAddrLen = sizeof(pRSPXControl->ClientSocketAddr);

                /* 如果是invite呼叫，则需要将 hash 超时时间 */
                RSPX_hash_update_KA_TimerInterval(pRSPXControl->callid);

                memset(&data, 0x0, sizeof(RSPXIpPortThreadInfoStoreData));
                if( 0 == RSPXIpPort_hash_get_data( pRSPXControl->ClientAddr, &data))
                {
                    RSPXThreadInfoStoreData callidData;

                    memset(&callidData, 0x0, sizeof(callidData));
                    if( 0 == RSPX_hash_get_data(data.callid, &callidData))
                    {
                         // 来自平台
                        if(callidData.pRSPXControl->isTcp)
                        {
                            pRSPXControl->isTcp = TRUE;
                            pRSPXControl->evIndex = callidData.pRSPXControl->evIndex;
                            ret_len = RSPXTcpSendTcpMsg(callidData.pRSPXControl->evIndex,pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf));
                        }
                        else 
                        {
                            ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                                             (struct sockaddr *)&pRSPXControl->ClientSocketAddr, pRSPXControl->ClientSocketAddrLen);
                        }
                        if (ret_len < 0)
                        {
                            FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid, "sendto %s %d failed, %s.", 
                                    pRSPXControl->FxAddr, ret_len, strerror(errno));
                        }  
                        else
                        {
                            FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->ClientAddr);
                        }               
                    }
                }
                else
                {
                    FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "client addr %s is illegal!!!", pRSPXControl->ClientAddr);
                }
            }
            else
            {
                FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "Recv %s is illegal!!!", pTaskData->msg->msgAddr);
            } 
        }
        else
        {
            /* 1. 根据消息来源的ip和端口获取对应注册callid */
            RSPXIpPortThreadInfoStoreData data;

            memset(&data, 0x0, sizeof(RSPXIpPortThreadInfoStoreData));
            if( 0 == RSPXIpPort_hash_get_data( pTaskData->msg->msgAddr, &data))
            {
                RSPXThreadInfoStoreData callidData;

                memset(&callidData, 0x0, sizeof(callidData));
                if( 0 == RSPX_hash_get_data(data.callid, &callidData))
                {
                    char buf[64] = {0};
                    char ip[16];
                    char port[16];
                    int  intport= 0;
                    char *p = NULL;
                    char FX_Info[256] = {0};
                    
                    pRSPXControl->useful = TRUE;
                    pRSPXControl->sockfd = pTaskData->msg->msgType;
                    pRSPXControl->callid_type = RSPX_CALLID_TYPE_OTHER;
                    
                    FX_strncpy(pRSPXControl->callid,pTaskData->msg->msgKey, sizeof(pRSPXControl->callid));
                    
                    FX_strncpy(pRSPXControl->FxAddr, callidData.pRSPXControl->FxAddr, sizeof(pRSPXControl->FxAddr));
                    memcpy(&pRSPXControl->FxSocketAddr,&callidData.pRSPXControl->FxSocketAddr, sizeof(struct 
                    sockaddr_in));
                    pRSPXControl->FxSocketAddrLen = callidData.pRSPXControl->FxSocketAddrLen;

                    FX_strncpy(pRSPXControl->ClientAddr, pTaskData->msg->msgAddr, sizeof(pRSPXControl->ClientAddr));
                    FX_strncpy(buf, pRSPXControl->ClientAddr, sizeof(buf));
                    sscanf(buf, "%[^:]:%[^:]", ip, port);
                    intport = atoi(port); 
                    pRSPXControl->ClientSocketAddr.sin_family = AF_INET;
                    pRSPXControl->ClientSocketAddr.sin_addr.s_addr = inet_addr(ip);
                    pRSPXControl->ClientSocketAddr.sin_port = htons(intport);
                    pRSPXControl->ClientSocketAddrLen = sizeof(pRSPXControl->ClientSocketAddr);
                    
                    snprintf(FX_Info, sizeof(FX_Info), "%s%s, %s\r\n\r\n", FX_INFO_HDR, pRSPXControl->ClientAddr, FX_PROXY_INFO);
                    
                    pTaskData->msg->data.msg_buf[strlen(pTaskData->msg->data.msg_buf)-2] = '\0';
                    strcat(pTaskData->msg->data.msg_buf, FX_Info);
                    
                    ret_len = sendto(pRSPXControl->sockfd, pTaskData->msg->data.msg_buf, strlen(pTaskData->msg->data.msg_buf), 0, 
                                     (struct sockaddr *)&pRSPXControl->FxSocketAddr, pRSPXControl->FxSocketAddrLen);
                    if (ret_len < 0)
                    {
                        FxLog( LOG_LEVEL_ERROR,  pRSPXControl->callid,"sendto %s %d failed, %s.", 
                                pRSPXControl->FxAddr, ret_len, strerror(errno));
                    }  
                    else
                    {
                        FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "sendto %s Success", pRSPXControl->FxAddr);
                    }
                }
                else
                {
                    FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "Recv %s callid %s find not hash timeout!!!", 
                           pTaskData->msg->msgAddr, data.callid);
                }

            }
            else
            {
                FxLog( LOG_LEVEL_DEBUG, pRSPXControl->callid, "Recv %s is illegal!!!", pTaskData->msg->msgAddr);
            }
        }
    }
}

int RSPXThreadRuningMain(int thread_index, char *thread_data, unsigned long key, char *data)
{    
    RSPXThreadPoolPara *p_data = (RSPXThreadPoolPara *)thread_data;
    fx_task_data_t *pTaskData = (fx_task_data_t *)data;
    RSPXThreadInfoStoreData storeData;
    int i = 0;
    
    /* �жϲ�����msgKey */
    memset(&storeData,0x0,sizeof(RSPXThreadInfoStoreData));
    RSPX_hash_get_data(pTaskData->msgKey, &storeData);
    if(storeData.pRSPXControl == NULL)
    {
        FxLog( LOG_LEVEL_ERROR, pTaskData->msgKey, "RSPX_hash_get_data not failed.");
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
        p_data->node[i] = (RSPXThreadPoolParaNode *)malloc(sizeof(RSPXThreadPoolParaNode));
        strcpy(p_data->node[i]->msgKey, pTaskData->msgKey);
        p_data->count++;        
        //FxLog( LOG_LEVEL_INFO, pTaskData->msgKey, "save to p_data count=%d, i=%d, msgKey=%s success.", p_data->count, i, p_data->node[i]->msgKey);
    }

    if(pTaskData->msg->eid)
    {
        RSPXThreadRuningProcessForTCP(storeData.pRSPXControl, (fx_task_data_t *)pTaskData);
    }
    else
    {
        RSPXThreadRuningProcess(storeData.pRSPXControl, (fx_task_data_t *)pTaskData);
    }
    FX_FREE(pTaskData->msg);
    return 0;
}

int RSPXThreadRuningFree(int thread_index, char *thread_data)
{
    RSPXThreadPoolPara *p_data = (RSPXThreadPoolPara *)thread_data;
    int ret = 0, i = 0;

    //FxLog( LOG_LEVEL_INFO, "Debug", "thread_data=%p.",p_data);

    for(;i<p_data->count;i++)
    {      
        /* ���¸մ�����ϵ���ҵ��t_index */
        ret = RSPX_hash_reset_t_index(p_data->node[i]->msgKey, thread_index);
        if(ret != HashTableNoError)
        {
            FxLog(LOG_LEVEL_ERROR, p_data->node[i]->msgKey, "RSPX_reset_t_index, ret:%d", ret);
        }
        free(p_data->node[i]);
    }
    p_data->count = 0;
    return 0;
}
