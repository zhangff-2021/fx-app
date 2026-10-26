/*
 *  Header file on udp client/server api: FXUdpApi.h
 */
#ifndef __FX_UDP_API_H__
#define __FX_UDP_API_H__

#include <sys/types.h>
#include <sys/socket.h>
#include <errno.h>
#include "FxapiBaseDefinition.h"

#define FX_UDP_API_MODULE_NAME     "UdpApi"
static inline int UdpClientSentData(char *ip, int port,  void *sendbuf, int buflen)
{
    int ret;
    struct timeval tv_out;
    static int sockfd = -1;
    static char UdpIp[DATABASE_CONFIG_VALUE_MAX_LEN] = {0};
    static int  Udpport = -1;
    static struct sockaddr_in servaddr;
        
    tv_out.tv_sec = 1;
    tv_out.tv_usec = 0;

    if(0 != strncmp(UdpIp, ip, DATABASE_CONFIG_VALUE_MAX_LEN) || Udpport != port)
    {
        Udpport = port; 
        Fx_strncpy(UdpIp, ip, DATABASE_CONFIG_VALUE_MAX_LEN);
        if(sockfd >= 0) close(sockfd);

        sockfd = socket(PF_INET, SOCK_DGRAM, 0);
        if(sockfd < 0)
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, FX_UDP_API_MODULE_NAME,
                        "UdpClientCreateSokect failed, failed errno %d, error %s",
                        errno, strerror(errno));
            return sockfd;
        }

        memset(&servaddr, 0, sizeof(servaddr));
        servaddr.sin_family = AF_INET;
        servaddr.sin_port = htons(Udpport);
        servaddr.sin_addr.s_addr = inet_addr(UdpIp);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv_out, sizeof(tv_out));
    ret = sendto(sockfd, sendbuf, buflen, 0,
                 (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (ret < 0)
        return ret;
    
    return 0;
}


static inline int UdpClientSentAndRecvData(char *ip, int port, void *sendbuf, int buflen,
                                                      void *recvbuf, int recvlen)
{
    int ret;
    struct timeval tv_out;
    static int sockfd = -1;
    static char UdpIp[DATABASE_CONFIG_VALUE_MAX_LEN] = {0};
    static int  Udpport = -1;
    static struct sockaddr_in servaddr;
        
    tv_out.tv_sec = 5;
    tv_out.tv_usec = 0;

    if(0 != strncmp(UdpIp, ip, DATABASE_CONFIG_VALUE_MAX_LEN) || Udpport != port)
    {
        Udpport = port; 
        Fx_strncpy(UdpIp, ip, DATABASE_CONFIG_VALUE_MAX_LEN);
        if(sockfd >= 0) 
            close(sockfd);

        sockfd = socket(PF_INET, SOCK_DGRAM, 0);
        if(sockfd < 0)
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, FX_UDP_API_MODULE_NAME,
                        "UdpClientCreateSokect failed, failed errno %d, error %s",
                        errno, strerror(errno));
            return sockfd;
        }

        memset(&servaddr, 0, sizeof(servaddr));
        servaddr.sin_family = AF_INET;
        servaddr.sin_port = htons(Udpport);
        servaddr.sin_addr.s_addr = inet_addr(UdpIp);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv_out, sizeof(tv_out));
    ret = sendto(sockfd, sendbuf, buflen, 0,
                 (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (ret < 0)
        return ret;

    ret = recvfrom(sockfd, recvbuf, recvlen, 0, NULL, 0);
    if (ret < 0)
        return ret;
    
    return 0;
}


static inline int UdpServerCreateSokectAndBind(int port, char *ip)
{
    int sockfd;
    int try_times = 0;
    struct sockaddr_in servaddr;  

    //创建服务器socket  
    while(1)
    {
        sockfd = socket(PF_INET, SOCK_DGRAM, 0);
        if(sockfd < 0) 
        {
            if(try_times >= 5)
            {
                FxDev_sys_log(LOG_LEVEL_ERROR, FX_UDP_API_MODULE_NAME,
                            "socket error, sockfd=%d, errno: %d (%s)",
                            sockfd, errno, strerror(errno));
                return -1;
            }
            else
            {
                usleep(200000);
                try_times++;
            }
        }
        else
        {
            FxDev_sys_log(LOG_LEVEL_TRACE, FX_UDP_API_MODULE_NAME,
                        "new sockfd: %d", sockfd);
            break;
        }
    }

    //设置服务器socket参数  
    memset(&servaddr, 0, sizeof(servaddr));  
    //设置socket的协议、端口以及地址  
    servaddr.sin_family = AF_INET;  
    servaddr.sin_port = htons(port); 
    if(NULL != ip && ip[0] != '\0')
    {
        servaddr.sin_addr.s_addr = inet_addr(ip);
    }
    else
    {
        servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    }
    
    BOOL bReuseaddr = TRUE;
    setsockopt( sockfd, SOL_SOCKET, SO_REUSEPORT,
                ( const char* )&bReuseaddr, sizeof(BOOL) );

    //将socket绑定地址  
    if(bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {  
        FxDev_sys_log(LOG_LEVEL_ERROR, FX_UDP_API_MODULE_NAME, 
                    "bind error, errno: %d (%s)",  errno, strerror(errno));
        return -1;
    }

    return sockfd;
}


#endif
