#ifndef __INCLUDE_BASE_COMM_CHANNEL_H__
#define __INCLUDE_BASE_COMM_CHANNEL_H__

#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE  700
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <strings.h>
#include <malloc.h>
#include <sys/types.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/select.h>
#include <unistd.h>
#include <termios.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <signal.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/un.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <syslog.h>
#include <sys/epoll.h>

#define SLICE_LENGTH    8192
#define PATH_LENGTH     256
#define LISTEN_MAX      12
#define ARRAY_LENGTH    64
#define BCC_MSGMAX      2048
#define IP_ADDR                      "127.0.0.1"
#define EPOLL_FD_MAX    2048

#ifndef TRUE
#define TRUE    1
#endif

#ifndef FALSE
#define FALSE   0
#endif

#ifndef BOOL
#define BOOL    int
#endif

/* __WORDSIZE == 32 or __WORDSIZE == 64 beyond the 32bits/64bits host */
#if __WORDSIZE == 32
#define Int64   long long
#define uInt64  unsigned long long
#elif __WORDSIZE == 64
#define Int64   long
#define uInt64  unsigned long
#endif

typedef enum
{
    BASE_COMM_SERVER_SYNC_MODE,
    BASE_COMM_SERVER_ASYNC_MODE,
} BASE_COMM_SERVER_MODE;

#define BASE_COMM_CHANNEL_BASE_NO 500
enum
{
    BASE_COMM_CHANNEL_INVALID_TYPE = BASE_COMM_CHANNEL_BASE_NO,
    BASE_COMM_CHANNEL_INVALID_ARGUMENT,
    BASE_COMM_CHANNEL_INVALID_SERVER_ID,
    BASE_COMM_CHANNEL_MEMORY_ALLOC_FAILED,
    BASE_COMM_CHANNEL_NO_ENOUGH_CHANNEL,
    BASE_COMM_CHANNEL_CREATE_UNIX_SOCKET_FAILED,    /* 505 */
    BASE_COMM_CHANNEL_CONNECT_UNIX_SOCKET_FAILED,
    BASE_COMM_CHANNEL_BIND_UNIX_SOCKET_FAILED,
    BASE_COMM_CHANNEL_LISTEN_UNIX_SOCKET_FAILED,
    BASE_COMM_CHANNEL_ACCEPT_UNIX_SOCKET_FAILED,
    BASE_COMM_CHANNEL_CREATE_MESSAGE_FILE_FAILED,   /* 510 */
    BASE_COMM_CHANNEL_GET_MESSAGE_FD_FAILED,
    BASE_COMM_CHANNEL_CREATE_TCP_SOCKET_FAILED,
    BASE_COMM_CHANNEL_CONNECT_TCP_SOCKET_FAILED,
    BASE_COMM_CHANNEL_BIND_TCP_SOCKET_FAILED,
    BASE_COMM_CHANNEL_LISTEN_TCP_SOCKET_FAILED,     /* 515 */
    BASE_COMM_CHANNEL_ACCEPT_TCP_SOCKET_FAILED,
    BASE_COMM_CHANNEL_WRITE_DATA_FAILED,
    BASE_COMM_CHANNEL_NO_DATA_CAN_BE_READ,
    BASE_COMM_CHANNEL_READ_DATA_FAILED,
    BASE_COMM_CHANNEL_EPOLL_CREATE_FAILED,          /* 520 */
    BASE_COMM_CHANNEL_EPOLL_CTL_FAILED,
    BASE_COMM_CHANNEL_EPOLL_WAIT_FAILED,
};

typedef struct __base_comm_channel_param__
{
    BASE_COMM_SERVER_MODE   mode;
    int channel_index;
    int (*SyncCallBack)(int, int, char *, int, char **, int *);
    int (*AsyncCallBack)(int, int, char *, int);
} BASE_COMM_CHANNEL_PARAM;

typedef enum
{
    BASE_UNIX_SOCKET_CHANNEL_TYPE,
    BASE_TCP_SOCKET_CHANNEL_TYPE,
    BASE_MESSAGE_QUEUE_CHANNEL_TYPE,
    BASE_UDP_SOCKET_CHANNEL_TYPE,

} BASE_COMM_CHANNEL_TYPE;

typedef struct base_common_message_buf
{
    Int64       mtype;
    int         mes_type;
    char        mdata[BCC_MSGMAX];
}BASE_COMMON_MESSAGE_BUF;

typedef struct __encapsulation_data__
{
    uInt64  length;
    char    data[];
}ENCAPSULATION_DATA;

typedef struct __pushsocket_data__
{
    uInt64  length;
    char    data[];
}PUSH_SOCKET_DATA;

enum
{
    BASE_COMM_CHANNEL_TRACE_LOG = 0,
    BASE_COMM_CHANNEL_DEBUG_LOG,
    BASE_COMM_CHANNEL_INFO_LOG,
    BASE_COMM_CHANNEL_ERROR_LOG,
};

/* Server Interface Function */
int BaseCommChannelInit(int (*print_func)(int, const char *, va_list));
int BaseCommChannelBootup(char *ServerId, BASE_COMM_CHANNEL_TYPE type, int (*print_func)(int, const char *, va_list));
int BaseCommChannelAsyncWriteBack(int channel_index, int connfd, char *response, int resp_len);
int BaseCommChannelWaitLoop(char *ServerId, BASE_COMM_CHANNEL_PARAM param);             // UNIX DOMAIN SOCKET
int BaseCommChannelTcpSocketWaitLoopNormal(char *ServerId, BASE_COMM_CHANNEL_PARAM param); // TCP SOCKET( not epoll)
int BaseCommChannelTcpSocketWaitLoop(char *ServerId, BASE_COMM_CHANNEL_PARAM param);    // TCP SOCKET
int BaseCommChannelUDPSocketWaitLoop(char *ServerId, BASE_COMM_CHANNEL_PARAM param);    // UDP SOCKET
int BaseCommChannelMesQueueLoop(char *ServerId, BASE_COMM_CHANNEL_PARAM param);         // MESSAGE QUEUE
int BaseCommChannelStop(char *ServerId);
int BaseCommChannelResponse(int fd, char *response, int resp_len);

/* Client Interface Function */
int BaseCommChannelConnect(char *ServerId, BASE_COMM_CHANNEL_TYPE type);
int BaseCommChannelConnectWithErrorLog(char *ServerId, BASE_COMM_CHANNEL_TYPE type, char **log);
int BaseCommChannelSendAndReceive(int fd, char *request, int req_len, char **response, int *resp_len);
int BaseCommChannelUdpSend(char *ServerId, char *request, int req_len, char **response, int *resp_len);
int BaseCommChannelUdpSendByIpAndPort(char *ip, unsigned int port,  char *request, int req_len, char **response, int *resp_len);
int BaseCommChannelSendAndReceiveWithErrorLog(int fd, char *request, int req_len, char **response, int *resp_len, char **log);
int BaseCommChannelMesQueueSendAndReceive(int id, char *request, int req_len, char **response, int *resp_len);
int BaseCommChannelClose(int fd);

int NLPChannelConnectToServer(int index, char *request,int request_len, 
                             char **response, int *resp_len, char **error_log);

#endif
