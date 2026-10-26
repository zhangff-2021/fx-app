#include <iostream>
#include <string>
#include "addlib/TextCompare.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>
#include <stdarg.h>
#include <strings.h>

#include <sys/un.h>     
#include <pthread.h>   
#include <sys/ioctl.h>  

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

using namespace std;

#define WORK_MAX_NUM  64
#define LISTEN_MAX    12
#define SLICE_LENGTH  4096

#define uInt64  unsigned long

typedef struct _NLP_ACCESS_THREAD_DATA_ {
    int       index;  
    pthread_t ThreadId;
}NLP_ACCESS_THREAD_DATA;

typedef struct __nlpCoreData_s__
{
	NLP_ACCESS_THREAD_DATA pthreadData[WORK_MAX_NUM];
} NLP_CORE_DATA;

typedef enum
{
    BASE_COMM_SERVER_SYNC_MODE,
    BASE_COMM_SERVER_ASYNC_MODE,
} NLP_BASE_COMM_SERVER_MODE;

typedef struct __nlp_base_comm_channel_param__
{
    NLP_BASE_COMM_SERVER_MODE   mode;
    int channel_index;
    int (*SyncCallBack)(int, int, char *, int, char **, int *);
    int (*AsyncCallBack)(int, int, char *, int);
} NLP_BASE_COMM_CHANNEL_PARAM;

typedef enum
{
    NLP_UNIX_SOCKET_CHANNEL_TYPE,
    NLP_TCP_SOCKET_CHANNEL_TYPE,
    NLP_MESSAGE_QUEUE_CHANNEL_TYPE,
    NLP_UDP_SOCKET_CHANNEL_TYPE,
} NLP_BASE_COMM_CHANNEL_TYPE;

typedef struct __NLP_ENCAPSULATION_DATA__
{
    uInt64  length;
    char    data[];
}NLP_ENCAPSULATION_DATA;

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

static int NLPAccessReceiveAndResponse(int server_fd, int conn_fd,
                                          char *request, int req_len,
                                          char **response, int *resp_len)
{

    if(NULL == request || 0 == req_len ||  NULL == response || NULL == resp_len)
    {
        return -1;
    }

    char buf1[1024] = {0};
    char buf2[1024] = {0};
    char *p = strstr(request, ":");

    snprintf(buf1,sizeof(buf1),"%.*s", (int)(p-request),request);
    snprintf(buf2,sizeof(buf2),"%s", p+1);
    float score = GetCompareResultTest(buf1, buf2);

    //printf("RECV MSG:%s [%s:%s score=%f]\n", request, buf1, buf2, score);

    char *rp = (char *)malloc(9);

    snprintf(rp, 9, "%f", score);

    *response = rp;
    *resp_len = 9;
    return 0;
}

int NLPBaseCommChannelBootup(char *ServerId, NLP_BASE_COMM_CHANNEL_TYPE type, int (*print_func)(int, const char *, 
va_list))
{
    int listen_fd = 0, ret = 0;


    if (ServerId == NULL)
    {    
        printf("1================%s\n", ServerId);
        return -BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    switch (type)
    {
        case NLP_UNIX_SOCKET_CHANNEL_TYPE:
            {
                struct sockaddr_un srv_addr;
                
                listen_fd = socket(AF_UNIX, SOCK_STREAM, 0);
                if (listen_fd < 0)
                {                
                    printf("2================%s\n", ServerId);
                    return -BASE_COMM_CHANNEL_CREATE_UNIX_SOCKET_FAILED;
                }
                
                srv_addr.sun_family = AF_UNIX;
                strncpy(srv_addr.sun_path, ServerId, sizeof(srv_addr.sun_path) -1);
                unlink(ServerId);

                ret = bind(listen_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));
                if (ret < 0)
                {                
                    printf("3================%s\n", ServerId);
                    close(listen_fd);
                    unlink(ServerId);
                    return -BASE_COMM_CHANNEL_BIND_UNIX_SOCKET_FAILED;
                }
                
                chmod(srv_addr.sun_path, 0777);
                ret = listen(listen_fd, LISTEN_MAX);
                if(ret < 0)
                {                
                    printf("4================%s\n", ServerId);
                    close(listen_fd);
                    unlink(ServerId);
                    return -BASE_COMM_CHANNEL_LISTEN_UNIX_SOCKET_FAILED;
                }

                return listen_fd;
            }
            
            break;
            
        default:
            return -BASE_COMM_CHANNEL_INVALID_TYPE;
    }
    
    return ret;
}

int GetDataLengthFromOtherEnd(int fd, uInt64 *length)
{
    uInt64 package_length = 0;
    int recv_len = 0, i = 0;
    int left = sizeof(uInt64);
    char *ptr = (char *)&package_length;
    int zero_num = 0;

    if (length == NULL)
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    
    while (left > 0)
    {
        recv_len = read(fd, ptr, left);
        if (recv_len < 0)
        {
            if (errno == EINTR)
            {
                continue;
            }
            else if ((errno == EAGAIN) || (i < 10))
            {
                ++i;
                continue;
            }
            else
            {
                if(errno > 0)
                    return errno;
                else
                    return BASE_COMM_CHANNEL_READ_DATA_FAILED;
            }
        }
        else if(recv_len == 0)
        {
            zero_num ++;
            if(zero_num > 16)
                return BASE_COMM_CHANNEL_NO_DATA_CAN_BE_READ;
        }
        else
        {
            zero_num = 0;
            ptr += recv_len;
            left -= recv_len;
        }
    }

    *length = (uInt64)package_length;

    return 0;
}

static inline void swap(unsigned char *x, unsigned char *y)
{
    if (*x == *y)
        return;
    *y ^= *x;
    *x ^= *y;
    *y ^= *x;
    
    return;
}

static inline void reverse_uInt64(uInt64 *p_ui, int cnt)
{
    int first = 0, last = cnt -1;
    unsigned char *pdata = (unsigned char *)p_ui;
    
    for ( ; first < last; ++first, --last)
        swap(pdata + first, pdata + last);
        
    return;
}

int MyLoopRead(int fd, char *buf, int slice_length, int length)
{
    char *ptr = buf;
    int i = 0, recv_size = 0, left = length;
    int zero_num = 0;

    if (buf == NULL)
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;

    while (left > 0)
    {
        if (left <= slice_length)
            recv_size = read(fd, ptr, left);
        else
            recv_size = read(fd, ptr, slice_length);
        if (recv_size < 0)
        {
            if (errno == EINTR)
                continue;
            else if ((errno == EAGAIN) && (i < 10))
            {
                ++i;
                continue;
            }
            else
            {
                if(errno > 0)
                    return errno;
                else
                    return BASE_COMM_CHANNEL_READ_DATA_FAILED;
            }
        }
        else if(recv_size == 0)
        {
            zero_num ++;
            if(zero_num > 16)
                return BASE_COMM_CHANNEL_NO_DATA_CAN_BE_READ;
        }
        else
        {
            zero_num = 0;
            ptr += recv_size;
            left -= recv_size;
        }
    }

    return 0;
}

int MyLoopWrite(int fd, char *buf, int slice_length, int length)
{
    char *ptr = buf;
    int i = 0, write_size = 0, left = length;

    if (buf == NULL)
    {
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    while (left > 0) {
        if (left <= slice_length)
            write_size = write(fd, ptr, left);
        else
            write_size = write(fd, ptr, slice_length);
        if (write_size < 0)
        {
            if (errno == EINTR)
                continue;
            else if ((errno == EAGAIN) && (i < 10))
            {
                ++i;
                continue;
            }
            else
            {
                if(errno > 0)
                    return errno;
                else
                    return BASE_COMM_CHANNEL_WRITE_DATA_FAILED;
            }
        }
        else
        {
            ptr += write_size;
            left -= write_size;
        }
    }

    return 0;
}

int NLPBaseCommChannelAsyncWriteBack(int channel_index, int connfd, char *response, int resp_len)
{
    int ret = 0;
    NLP_ENCAPSULATION_DATA *encap_data = NULL;
    encap_data = (NLP_ENCAPSULATION_DATA *)malloc(resp_len + sizeof(NLP_ENCAPSULATION_DATA) + 1);
    if (NULL == encap_data)
    {
        close(connfd);
        return 0;
    }
    
    (void *)channel_index;
    encap_data->length = resp_len;
    if (__BYTE_ORDER == __BIG_ENDIAN)
        reverse_uInt64(&encap_data->length, sizeof(uInt64));
    memcpy((void *)encap_data->data,(void *)response, resp_len);

    ret = MyLoopWrite(connfd, (char *)encap_data, SLICE_LENGTH, resp_len + sizeof(NLP_ENCAPSULATION_DATA));

    if(ret != 0)
    {
        ;
    }
    if(encap_data)
    { 
        free(encap_data);
        encap_data = NULL;
    }

    /* close the fd while the other end had close it */
    close(connfd);
    return ret;
}


int NLPBaseCommChannelWaitLoop(char *ServerId, int listen_fd,NLP_BASE_COMM_CHANNEL_PARAM param)
{
    int connfd, ret, flag, req_len, resp_len;
    uInt64 length = 0;
    struct sockaddr_in cli_addr;
    socklen_t cliaddr_len = sizeof(cli_addr);
    char *request = NULL;

    if (ServerId == NULL || (param.SyncCallBack == NULL && param.AsyncCallBack == NULL))
    {
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    signal(SIGPIPE, SIG_IGN);
               
    while (1)
    {
        connfd = accept(listen_fd, (struct sockaddr *)&cli_addr, &cliaddr_len);
        if(connfd < 0)
        {
            if (EINTR == errno)
            {
                continue;
            }
            else 
            {
                return BASE_COMM_CHANNEL_ACCEPT_UNIX_SOCKET_FAILED;
            }
        }

        /* NON_BLOCK setting */
        flag = fcntl(connfd, F_GETFL, 0);
        fcntl(connfd, F_SETFL, O_NONBLOCK | flag);

        /* recv data from client */
        ret = GetDataLengthFromOtherEnd(connfd, &length); // must consider the network character sequence
        if(ret != 0)
        {
            close(connfd);
            continue;
        }
        
        if (__BYTE_ORDER == __BIG_ENDIAN)
            reverse_uInt64(&length, sizeof(length));

        req_len = (int)length;
        request = (char *)malloc(req_len + 1);
        if(request == NULL)
        {
            close(connfd);
            continue;
        }

        ret = MyLoopRead(connfd, request, SLICE_LENGTH, req_len);
        if(ret != 0)
        {
            close(connfd);
            if(request)
            { 
                free(request);
                request = NULL;
            }
            continue;
        }
        
        if(NULL != param.SyncCallBack)
        {
            char *response = NULL;
            ret = param.SyncCallBack(param.channel_index, connfd, request, req_len, &response, &resp_len);
            if (ret < 0)
            {
                close(connfd);
                if(request)
                { 
                    free(request);
                    request = NULL;
                }
            }
            else
            {
                NLPBaseCommChannelAsyncWriteBack(param.channel_index, connfd, response, resp_len);
                if(response)
                { 
                    free(response);
                    response = NULL;
                }
            }
        }
        else
        {
            ret = param.AsyncCallBack(param.channel_index, connfd, request, req_len);
            if (ret < 0)
            {
                close(connfd);
            }
        }
        if(request)
        { 
            free(request);
            request = NULL;
        }
    }

    return 0;
}

int NLPBaseCommChannelStop(char *ServerId, int server_fd)
{
    if (ServerId == NULL)
    {
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    close(server_fd);
    return 0;
}

int NLPAccessServerBootAndLoop(int index) 
{
    int  server_fd = -1, ret;
    char ServerId[1024];
    NLP_BASE_COMM_CHANNEL_PARAM ChannelParam;
    ChannelParam.mode = BASE_COMM_SERVER_SYNC_MODE;
    ChannelParam.channel_index = index;
    ChannelParam.SyncCallBack = &NLPAccessReceiveAndResponse; 
    ChannelParam.AsyncCallBack = NULL;

    snprintf(ServerId, sizeof(ServerId), "/usr/local/FxDev/comm/nlp/NLPAccessServer_%02d", index);

    while(1)
    {
        server_fd = NLPBaseCommChannelBootup(ServerId, NLP_UNIX_SOCKET_CHANNEL_TYPE, NULL);
        if(server_fd < 0)
        {           
            printf("2========ServerId========%s\n", ServerId);
            exit(0);
        }

        NLPBaseCommChannelWaitLoop(ServerId, server_fd, ChannelParam);
        NLPBaseCommChannelStop(ServerId, server_fd);
    }

    return 0;
}


void *NLPAccessThreadStart(void *para) /*start thread which used for database operation;*/
{
    int ret = -1;
    NLP_ACCESS_THREAD_DATA *t_data = (NLP_ACCESS_THREAD_DATA*)para;

    if(NULL == t_data )
    {
        return NULL;
    }

    ret = pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);
    if(ret != 0)
    {
    }

    ret = pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);
    if(ret != 0)
    {
    }
     
    NLPAccessServerBootAndLoop(t_data->index);
    pthread_exit(NULL);
}


int main(){
  int i = 0;
  NLP_CORE_DATA coreData;

  for(i = 0;i < WORK_MAX_NUM; i++)
  {
      coreData.pthreadData[i].index = i;
      pthread_create(&(coreData.pthreadData[i].ThreadId), NULL, &NLPAccessThreadStart, (void*)&coreData.pthreadData[i]);
      usleep(100000);
  }

  while(1)
  {
      sleep(60);
  }
  return 0;
}
