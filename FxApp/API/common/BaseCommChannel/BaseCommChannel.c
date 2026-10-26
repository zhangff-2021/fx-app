#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE  700
#endif

#include <pthread.h>
#include <strings.h>
#include "../include/MemoryAllocFunctionDefinition.h"
#include "BaseCommChannel.h"
#include <string.h>

#define FX_BASE_COMM_CHANNEL    "CommChannel"
#define FX_UNIX_DOMAIN_CHANNEL  "UnixDomainChannel"
#define FX_BASE_MESSAGE_QUEUE  "MessageQueueChannel"
#define FX_BASE_TCP_CHANNEL        "TcpChannel"

#define TCP_SOCKET_BUFFER_SIZE      (1*128*1024)

static int (*print_callback)(int, const char *, va_list) = NULL;
#define MAX_LOG_SIZE  1024
static BOOL log_callback_defined = FALSE;
static pthread_mutex_t BaseChannelMutex = PTHREAD_MUTEX_INITIALIZER;

static inline int BaseChannelLog(int log_type, const char *fmt, ...)
{
    int ret = 0;
    if(print_callback != NULL)
    {
        va_list ap;
        va_start(ap,fmt);
        ret = print_callback(log_type, fmt, ap);
        va_end(ap);
    }

    return ret;
}

static inline int BaseChannelSysLog(int log_type, const char *fmt, ...)
{
    int len = 0;
    va_list ap;
    va_start(ap,fmt);
    if(print_callback)
    {
        len = print_callback(log_type, fmt, ap);
    }
    else
    {
        char log_str[MAX_LOG_SIZE+1];
        len = vsnprintf(log_str, MAX_LOG_SIZE, fmt, ap);
        if(len < 0)
            len = MAX_LOG_SIZE;
        log_str[len]='\0';
        openlog(FX_BASE_COMM_CHANNEL, LOG_PID|LOG_CONS, LOG_USER);
        if(log_type >= BASE_COMM_CHANNEL_ERROR_LOG)
            syslog(LOG_ERR, "%s", log_str);
        else
            syslog(LOG_INFO, "%s", log_str);
        closelog();
    }
    va_end(ap);

    return len;
}

typedef struct
{
    int sock_fd;
    char ServerId[PATH_LENGTH];
}SOCKET_CONTROL_T;

static SOCKET_CONTROL_T serverids[ARRAY_LENGTH];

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

static inline unsigned long long FxDev_ntohll(unsigned long long val)
{
    if (__BYTE_ORDER == __LITTLE_ENDIAN)
        return (((unsigned long long )htonl((int)((val << 32) >> 32))) << 32) | (unsigned int)htonl((int)(val >> 32));
    else if (__BYTE_ORDER == __BIG_ENDIAN)
        return val;
}

static inline unsigned long long FxDev_htonll(unsigned long long val)
{
    if (__BYTE_ORDER == __LITTLE_ENDIAN)
        return (((unsigned long long )htonl((int)((val << 32) >> 32))) << 32) | (unsigned int)htonl((int)(val >> 32));
    else if (__BYTE_ORDER == __BIG_ENDIAN)
        return val;
}

static inline int TraverseInsertArray(int sock_fd, char *ServerId)
{
    int i;

    for (i = 0; i < ARRAY_LENGTH; i++)
    {
        if (0 == serverids[i].sock_fd)
        {
            serverids[i].sock_fd = sock_fd;
            strcpy(serverids[i].ServerId, ServerId);
            return 0;
        }
    }

    return -BASE_COMM_CHANNEL_NO_ENOUGH_CHANNEL;
}

static inline int TraverseCheckArray(int *sock_fd, char *ServerId)
{
    int i;

    for (i = 0; i < ARRAY_LENGTH; i++)
    {
        if (0 == strcmp(ServerId, serverids[i].ServerId))
        {
            *sock_fd = serverids[i].sock_fd;
            return 0;
        }
    }

    return BASE_COMM_CHANNEL_INVALID_SERVER_ID;
}

int SendDataLengthToOtherEnd(int fd, uInt64 length)
{
    int write_size = 0, i = 0;
    //unsigned long long len = 0;
    
    openlog(FX_BASE_COMM_CHANNEL, LOG_PID|LOG_CONS, LOG_USER);
    
    // len = FxDev_htonll((unsigned long long)length);
    
    while (1)
    {
        write_size = write(fd, &length, sizeof(uInt64));
        if (write_size < 0)
        {
            if (errno == EINTR) {
                continue;
            }
            else if (errno == EINVAL || errno == EBADF)
            {
                syslog(LOG_ERR, "[%s:%d]write failed, errno:%d, strerror(errno):%s", __func__, __LINE__, errno, strerror(errno));
                return -1;
            }
            else if ((errno == EAGAIN) || (i < 10))
            {
                ++i;
                continue;
            }
            else
            {
                syslog(LOG_ERR, "[%s:%d]errno:%d, strerror(errno):%s", __func__, __LINE__, errno, strerror(errno));
                close(fd);
                return -1;
            }
        }
        else if (write_size == sizeof(uInt64) || write_size == 0)
        {
            break;
        }
        else
        {
            // usleep(50000);
            continue;
        }
    }
    closelog();
    
    return 0;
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

/* Message Queue Channel type */
int create_file(char *file)
{
    struct stat statbuf;
    int ret = stat(file, &statbuf);
    
    if (ret < 0 && errno == ENOENT)
    {
        FILE *fp;
        
        fp = fopen(file, "w");
        if (fp)
        {
            fclose(fp);
            chmod(file, 0666);
        }
        else
            return -1;
    }
    
    return 0;
}

int FxMessageQueueInit(char *commFile)
{
    int ret = 0, id = 0;
    openlog(FX_BASE_MESSAGE_QUEUE, LOG_PID|LOG_CONS, LOG_USER);
    
    ret = create_file(commFile);
    if (ret < 0)
        return -BASE_COMM_CHANNEL_CREATE_MESSAGE_FILE_FAILED;
    
    id = msgget(ftok(commFile, 0), 0666 | IPC_CREAT);
    if (id < 0)
        return -BASE_COMM_CHANNEL_GET_MESSAGE_FD_FAILED;

    //syslog(LOG_INFO, "[%s:%d]id:%d", __func__, __LINE__, id);    
    return id;
}

int FxReadFromMessageQueue(int mId, void *rcv_buf, BOOL no_wait)
{
    int n, msgflag = 0;
    
    openlog(FX_BASE_MESSAGE_QUEUE, LOG_PID|LOG_CONS, LOG_USER);
    
    if (no_wait)
        msgflag = IPC_NOWAIT;
    
    n = msgrcv(mId, rcv_buf, BCC_MSGMAX, 0, msgflag);
    if (n < 0)
    {
        if (errno == ENOMSG || errno == EINTR)
            return 0;
        syslog(LOG_ERR, "[%s:%d]msgrcv failed, errno:%d, strerror(errno):%s", __func__, __LINE__, errno, strerror(errno));
        if (errno ==E2BIG)
            return -1;
        return -2;
    }
    
    return n;
}

int FxReadFromMessageQueueByMtype(int mId, void *rcv_buf, BOOL no_wait, long mtype)
{
    int n, msgflag = 0;
    
    openlog(FX_BASE_MESSAGE_QUEUE, LOG_PID|LOG_CONS, LOG_USER);
    
    if(no_wait)
        msgflag = IPC_NOWAIT;
    
    n = msgrcv(mId, rcv_buf, BCC_MSGMAX, mtype, msgflag);
    if(n < 0)
    {
        if(errno == ENOMSG || errno == EINTR)
            return 0;
        syslog(LOG_ERR, "[%s:%d]msgrcv failed, errno:%d, strerror(errno):%s", __func__, __LINE__, errno, strerror(errno));
        if(errno == E2BIG)
            return -1;
        
        return -2;
    }

    return n;
}

int FxSendToMessageQueue(int mId, void *snd_buf, int snd_size)
{
    int ret = 0, i = 0;
    
    openlog(FX_BASE_MESSAGE_QUEUE, LOG_PID|LOG_CONS, LOG_USER);
    
    while (1)
    {
        ret = msgsnd(mId, (void *)snd_buf, snd_size, IPC_NOWAIT);
        if (ret >= 0)
            break;
        if (errno == EINTR)
            continue;
        else if ((errno == EAGAIN) && i < 10)
        {
            syslog(LOG_ERR, "[%s:%d]msgsnd failed, errno:%d, strerror(errno):%s", __func__, __LINE__, errno, strerror(errno));
            ++i;
            continue;
        }
        syslog(LOG_ERR, "[%s:%d]FxSendToMessageQueue failed, errno:%d, strerror(errno):%s", __func__, __LINE__, errno, strerror(errno));
        return -1;
    }
    
    return 0;
}

int BaseCommChannelInit(int (*print_func)(int, const char *, va_list))
{
    pthread_mutex_lock(&BaseChannelMutex);
    if(!log_callback_defined)
    {
        openlog(FX_BASE_COMM_CHANNEL, LOG_PID|LOG_CONS, LOG_USER);
        syslog(LOG_INFO, "BaseCommChannelInit, try to set log function");
        if(print_func != NULL)
        {
            print_callback = print_func;
            syslog(LOG_INFO, "BaseCommChannelInit, setting log function");
            BaseChannelSysLog(BASE_COMM_CHANNEL_INFO_LOG,
                              "BaseCommChannelInit, log function: %016lx", (unsigned long)print_callback);
            log_callback_defined = TRUE;
        }
        closelog();
    }
    pthread_mutex_unlock(&BaseChannelMutex);
    return 0;
}

/* Server Interface Functions */
int BaseCommChannelBootup(char *ServerId, BASE_COMM_CHANNEL_TYPE type, int (*print_func)(int, const char *, va_list))
{
    int listen_fd = 0, ret = 0;

    pthread_mutex_lock(&BaseChannelMutex);
    if(!log_callback_defined)
    {
        openlog(FX_BASE_COMM_CHANNEL, LOG_PID|LOG_CONS, LOG_USER);
        syslog(LOG_INFO, "BaseCommChannel %s, try to set log function", ServerId);
        if(print_func != NULL)
        {
            print_callback = print_func;
            syslog(LOG_INFO, "BaseCommChannel %s, setting log function", ServerId);
            BaseChannelSysLog(BASE_COMM_CHANNEL_INFO_LOG,
                              "BaseCommChannel %s, log function: %016lx", ServerId, (unsigned long)print_callback);
            log_callback_defined = TRUE;
        }
        closelog();
    }
    pthread_mutex_unlock(&BaseChannelMutex);

    if (ServerId == NULL)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG, "[%s:%d] ServerId is NULL", __func__, __LINE__);
        return -BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    switch (type)
    {
        case BASE_UNIX_SOCKET_CHANNEL_TYPE:
            {
                struct sockaddr_un srv_addr;

                BaseChannelLog(BASE_COMM_CHANNEL_INFO_LOG,
                               "[%s:%d] Start to boot unix socket server: %s",
                               __func__, __LINE__, ServerId);
                
                listen_fd = socket(AF_UNIX, SOCK_STREAM, 0);
                if (listen_fd < 0)
                {
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] Failed to create unix socket, errno: %d(%s)",
                                      __func__, __LINE__, errno, strerror(errno));
                    return -BASE_COMM_CHANNEL_CREATE_UNIX_SOCKET_FAILED;
                }
                
                srv_addr.sun_family = AF_UNIX;
                strncpy(srv_addr.sun_path, ServerId, sizeof(srv_addr.sun_path) -1);
                unlink(ServerId);

                ret = bind(listen_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));
                if (ret < 0)
                {
                    close(listen_fd);
                    unlink(ServerId);
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] Failed to bind unix socket(%s), errno: %d(%s)",
                                      __func__, __LINE__, ServerId, errno, strerror(errno));
                    return -BASE_COMM_CHANNEL_BIND_UNIX_SOCKET_FAILED;
                }
                
                chmod(srv_addr.sun_path, 0777);
                ret = listen(listen_fd, LISTEN_MAX);
                if(ret < 0)
                {
                    close(listen_fd);
                    unlink(ServerId);
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] Failed to listen unix socket, errno: %d(%s)",
                                      __func__, __LINE__, errno, strerror(errno));
                    return -BASE_COMM_CHANNEL_LISTEN_UNIX_SOCKET_FAILED;
                }
                
                ret = TraverseInsertArray(listen_fd, ServerId);
                if(ret == 0)
                {
                    BaseChannelLog(BASE_COMM_CHANNEL_INFO_LOG,
                                   "[%s:%d] Successfully boot up unix socket server: %s, fd=%d",
                                   __func__, __LINE__, ServerId, listen_fd);
                    return listen_fd;
                }
                
                close(listen_fd);
                unlink(ServerId);
                BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                  "[%s:%d] No enough channel to be allocated",
                                  __func__, __LINE__);
                return ret;
            }
            
            break;
            
        case BASE_TCP_SOCKET_CHANNEL_TYPE:
            {
                struct sockaddr_in srv_addr;
                int opt = 1;
                int len = sizeof(opt);
                
                BaseChannelLog(BASE_COMM_CHANNEL_INFO_LOG,
                               "[%s:%d] Start to boot tcp socket server: %s",
                               __func__, __LINE__, ServerId);
                
                listen_fd = socket(AF_INET, SOCK_STREAM, 0);
                if (listen_fd < 0)
                {
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] Failed to create tcp socket, errno: %d(%s)",
                                      __func__, __LINE__, errno, strerror(errno));
                    return -BASE_COMM_CHANNEL_CREATE_TCP_SOCKET_FAILED;
                }
                memset(&srv_addr, 0, sizeof(srv_addr));
                srv_addr.sin_family         = AF_INET;
                srv_addr.sin_addr.s_addr    = htonl(INADDR_ANY);
                srv_addr.sin_port           = htons(atoi(ServerId));
                
                ret = setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, len);
                if (ret < 0)
                {
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] setsockopt failed, errno:%d, strerror(errno):%s",
                                      __func__, __LINE__, errno, strerror(errno));
                }
                
                ret = bind(listen_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));
                if (ret < 0)
                {
                    close(listen_fd);
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] Failed to bind unix socket, errno: %d(%s)",
                                      __func__, __LINE__, errno, strerror(errno));
                    return -BASE_COMM_CHANNEL_BIND_TCP_SOCKET_FAILED;
                }

                ret = listen(listen_fd, LISTEN_MAX);
                if(ret < 0)
                {
                    close(listen_fd);
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] Failed to listen tcp socket, errno: %d(%s)",
                                      __func__, __LINE__, errno, strerror(errno));
                    return -BASE_COMM_CHANNEL_LISTEN_TCP_SOCKET_FAILED;
                }
                
                ret = TraverseInsertArray(listen_fd, ServerId);
                if(ret == 0)
                {
                    BaseChannelLog(BASE_COMM_CHANNEL_INFO_LOG,
                                   "[%s:%d] Successfully boot up tcp socket server: %s, fd=%d",
                                   __func__, __LINE__, ServerId, listen_fd);
                    return listen_fd;
                }
                
                close(listen_fd);
                BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                  "[%s:%d] No enough channel to be allocated",
                                  __func__, __LINE__);
                return ret;
            }
        
            break;
            
        case BASE_MESSAGE_QUEUE_CHANNEL_TYPE:
            {
                int id = FxMessageQueueInit(ServerId);
                if (id < 0)
                {
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] FxMessageQueueInit failed, errno:%d(%s)",
                                      __func__, __LINE__, errno, strerror(errno));
                    return id;
                }
                
                ret = TraverseInsertArray(id, ServerId);
                if(ret == 0)
                    return id;
                    
                BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                  "[%s:%d] No enough channel to be allocated",
                                  __func__, __LINE__);
                return ret;
            }
        
            break;
        
        case BASE_UDP_SOCKET_CHANNEL_TYPE:
            {
                struct sockaddr_in srv_addr;
                //int opt = 1;
                //int len = sizeof(opt);
                
                BaseChannelLog(BASE_COMM_CHANNEL_INFO_LOG,
                               "[%s:%d] Start to boot udp socket server: %s",
                               __func__, __LINE__, ServerId);
                
                listen_fd = socket(AF_INET, SOCK_DGRAM, 0);
                if (listen_fd < 0)
                {
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] Failed to create tcp socket, errno: %d(%s)",
                                      __func__, __LINE__, errno, strerror(errno));
                    return -BASE_COMM_CHANNEL_CREATE_TCP_SOCKET_FAILED;
                }
                memset(&srv_addr, 0, sizeof(srv_addr));
                srv_addr.sin_family         = AF_INET;
                srv_addr.sin_addr.s_addr    = htonl(INADDR_ANY);
                srv_addr.sin_port           = htons(atoi(ServerId));
#if 0
                ret = setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, len);
                if (ret < 0)
                {
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] setsockopt failed, errno:%d, strerror(errno):%s",
                                      __func__, __LINE__, errno, strerror(errno));
                }
#endif
                
                ret = bind(listen_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));
                if (ret < 0)
                {
                    close(listen_fd);
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] Failed to bind unix socket, errno: %d(%s)",
                                      __func__, __LINE__, errno, strerror(errno));
                    return -BASE_COMM_CHANNEL_BIND_TCP_SOCKET_FAILED;
                }
                
                ret = TraverseInsertArray(listen_fd, ServerId);
                if(ret == 0)
                {
                    BaseChannelLog(BASE_COMM_CHANNEL_INFO_LOG,
                                   "[%s:%d] Successfully boot up udp socket server: %s, fd=%d",
                                   __func__, __LINE__, ServerId, listen_fd);
                    return listen_fd;
                }
                
                close(listen_fd);
                BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                  "[%s:%d] No enough channel to be allocated",
                                  __func__, __LINE__);
                return ret;
            }
        
            break;    
            
        default:
            BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                              "[%s:%d] Invalid channel type: %d",
                              __func__, __LINE__, (int)type);
            return -BASE_COMM_CHANNEL_INVALID_TYPE;
    }
    
    return ret;
}


int BaseCommChannelAsyncWriteBack(int channel_index, int connfd, char *response, int resp_len)
{
    int ret = 0;
    ENCAPSULATION_DATA *encap_data = NULL;
    encap_data = (ENCAPSULATION_DATA *)FxMalloc(resp_len + sizeof(ENCAPSULATION_DATA) + 1);
    if (NULL == encap_data)
    {
        close(connfd);
        BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                       "[%s:%d] Memory alloc failed for encap_data",
                       __func__, __LINE__);
        return 0;
    }
    
    (void *)channel_index;
    encap_data->length = resp_len;
    if (__BYTE_ORDER == __BIG_ENDIAN)
        reverse_uInt64(&encap_data->length, sizeof(uInt64));
    memcpy((void *)encap_data->data,(void *)response, resp_len);

    ret = MyLoopWrite(connfd, (char *)encap_data, SLICE_LENGTH, resp_len + sizeof(ENCAPSULATION_DATA));

    if(ret != 0)
    {
        BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                       "[%s:%d] MyLoopWrite failed, errno: %d",
                       __func__, __LINE__, ret);
    }

    FREE_IF_NOT_NULL(encap_data);

    /* close the fd while the other end had close it */
    close(connfd);
    return ret;
}


int BaseCommChannelWaitLoop(char *ServerId, BASE_COMM_CHANNEL_PARAM param)
{
    int connfd, listen_fd, ret, flag, req_len, resp_len;
    uInt64 length = 0;
    struct sockaddr_in cli_addr;
    socklen_t cliaddr_len = sizeof(cli_addr);
    char *request = NULL;

    openlog(FX_BASE_COMM_CHANNEL, LOG_PID|LOG_CONS, LOG_USER);

    if (ServerId == NULL || (param.SyncCallBack == NULL && param.AsyncCallBack == NULL))
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] Invalid argument, ServerId: %016lx, param.SyncCallBack: %016lx",
                          __func__, __LINE__, (unsigned long)ServerId, (unsigned long)param.SyncCallBack);
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    signal(SIGPIPE, SIG_IGN);
    ret = TraverseCheckArray(&listen_fd, ServerId);
    if (ret != 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] TraverseCheckArray failed", __func__, __LINE__);
        return ret;
    }

    BaseChannelLog(BASE_COMM_CHANNEL_INFO_LOG,
                   "[%s:%d] Start loop waiting for data from client on unix socket server: %s",
                   __func__, __LINE__, ServerId);
                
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
                BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                  "[%s:%d] Accept failed on unix scoket: %s, errno:%d, strerror(errno):%s",
                                  __func__, __LINE__, ServerId, errno, strerror(errno));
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
            BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                           "[%s:%d] GetDataLengthFromOtherEnd failed, errno: %d",
                           __func__, __LINE__, ret);
            continue;
        }
        
        if (__BYTE_ORDER == __BIG_ENDIAN)
            reverse_uInt64(&length, sizeof(length));

        req_len = (int)length;
        request = (char *)FxMalloc(req_len + 1);
        if(request == NULL)
        {
            close(connfd);
            BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                           "[%s:%d] Memory alloc failed for request data",
                           __func__, __LINE__);
            continue;
        }

        ret = MyLoopRead(connfd, request, SLICE_LENGTH, req_len);
        if(ret != 0)
        {
            close(connfd);
            FxFree(request);
            BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                           "[%s:%d] MyLoopRead failed, errno: %d",
                           __func__, __LINE__, ret);
            continue;
        }
        
        if(NULL != param.SyncCallBack)
        {
            char *response = NULL;
            ret = param.SyncCallBack(param.channel_index, connfd, request, req_len, &response, &resp_len);
            if (ret < 0)
            {
                close(connfd);
                FxFree(request);
                BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                               "[%s:%d] SyncCallBack failed, errno: %d",
                               __func__, __LINE__, ret);
            }
            else
            {
                BaseCommChannelAsyncWriteBack(param.channel_index, connfd, response, resp_len);
                FREE_IF_NOT_NULL(response);
            }
        }
        else
        {
            ret = param.AsyncCallBack(param.channel_index, connfd, request, req_len);
            if (ret < 0)
            {
                close(connfd);
                BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                               "[%s:%d] AsyncCallBack failed, errno: %d",
                               __func__, __LINE__, ret);
            }
        }
        FREE_IF_NOT_NULL(request);
    }

    return 0;
}

int BaseCommChannelTcpSocketWaitLoop(char *ServerId, BASE_COMM_CHANNEL_PARAM param)
{
    int ret = 0, listen_fd = 0, connfd = 0, sockfd = 0, i = 0;
    int efd = 0, nready = 0;
    int req_len = 0, resp_len = 0;
    uInt64 length = 0;
    char *request = NULL, *response = NULL;
    struct sockaddr_in cli_addr;
    socklen_t   cliaddr_len = sizeof(cli_addr);
    ENCAPSULATION_DATA *encap_data = NULL;
    struct epoll_event tep, ep[EPOLL_FD_MAX];

    openlog(FX_BASE_TCP_CHANNEL, LOG_PID|LOG_CONS, LOG_USER);

    if (ServerId == NULL || param.SyncCallBack == NULL)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] Invalid argument, ServerId: %016lx, param.SyncCallBack: %016lx",
                          __func__, __LINE__, (unsigned long)ServerId, (unsigned long)param.SyncCallBack);
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    signal(SIGPIPE, SIG_IGN);
    ret = TraverseCheckArray(&listen_fd, ServerId);
    if (ret != 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] TraverseCheckArray failed", __func__, __LINE__);
        return ret;
    }

    efd = epoll_create(EPOLL_FD_MAX);
    if (efd < 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] epoll_create failed", __func__, __LINE__);
        return BASE_COMM_CHANNEL_EPOLL_CREATE_FAILED;
    }
    tep.events = EPOLLIN;
    tep.data.fd = listen_fd;
    ret = epoll_ctl(efd, EPOLL_CTL_ADD, listen_fd, &tep);
    if (ret < 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] epoll_ctl failed", __func__, __LINE__);
        return BASE_COMM_CHANNEL_EPOLL_CTL_FAILED;
    }
    
    while (1)
    {
        nready = epoll_wait(efd, ep, EPOLL_FD_MAX,-1);
        if (nready == 0)
        {
            /* TIME_OUT */
            continue;
        }
        else if (nready < 0)
        {
            if (EINTR == errno)
            {
                continue;
            }
            else
            {
                BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                          "[%s:%d] epoll_ctl failed", __func__, __LINE__);
                close(efd);
                return BASE_COMM_CHANNEL_EPOLL_WAIT_FAILED;
            }
        }
        
        for (i = 0; i < nready; ++i)
        {
            if (!(ep[i].events & EPOLLIN))
                continue;
                
            if (ep[i].data.fd == listen_fd)
            {
                connfd = accept(listen_fd, (struct sockaddr *)&cli_addr, &cliaddr_len);
                if (connfd < 0)
                {
                    if (EINTR == errno)
                    {
                        continue;
                    }
                    else 
                    {
                        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                          "[%s:%d] Accept failed on TCP scoket: %s, errno:%d, strerror(errno):%s",
                                          __func__, __LINE__, ServerId, errno, strerror(errno));
                        close(efd);
                        return BASE_COMM_CHANNEL_ACCEPT_TCP_SOCKET_FAILED;
                    }
                }
                tep.events = EPOLLIN;
                tep.data.fd = connfd;
                ret = epoll_ctl(efd, EPOLL_CTL_ADD, connfd, &tep);
                if (ret < 0)
                {
                    BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                      "[%s:%d] epoll_ctl failed, errno: %d, strerror(errno):%s", __func__, __LINE__, errno, strerror(errno));
                    close(connfd);
                    continue;
                }
            }
            else
            {
                sockfd = ep[i].data.fd;
                /* recv data from client */
                ret = GetDataLengthFromOtherEnd(sockfd, &length);
                if(ret != 0)
                {
                    if (epoll_ctl(efd, EPOLL_CTL_DEL, sockfd, NULL) < 0)
                    {
                        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                          "[%s:%d] epoll_ctl failed, errno: %d, strerror(errno):%s", __func__, __LINE__, errno, strerror(errno));
                    }
                    close(sockfd);
                    BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                   "[%s:%d] GetDataLengthFromOtherEnd failed, ret: %d",
                                   __func__, __LINE__, ret);
                    continue;
                }
                else
                {
                    if (__BYTE_ORDER == __BIG_ENDIAN)
                        reverse_uInt64(&length, sizeof(uInt64));

                    req_len = (int)length;
                    request = (char *)FxMalloc(req_len + 1);
                    if(request == NULL)
                    {              
                        BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                       "[%s:%d] Memory alloc failed for request data",
                                       __func__, __LINE__);
                        goto tcpSocketWaitLoopEnd;
                    }

                    ret = MyLoopRead(sockfd, request, SLICE_LENGTH, req_len);
                    if(ret != 0)
                    {
                        BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                       "[%s:%d] MyLoopRead failed, errno: %d",
                                       __func__, __LINE__, ret);
                        goto tcpSocketWaitLoopEnd;
                    }

                    ret = param.SyncCallBack(param.channel_index, sockfd, request, req_len, &response, &resp_len);
                    if (ret < 0)
                    {
                        BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                       "[%s:%d] SyncCallBack failed, errno: %d",
                                       __func__, __LINE__, ret);
                        goto tcpSocketWaitLoopEnd;
                    }

                    encap_data = (ENCAPSULATION_DATA *)FxMalloc(resp_len + sizeof(ENCAPSULATION_DATA) + 1);
                    if (NULL == encap_data)
                    {
                        BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                       "[%s:%d] Memory alloc failed for encap_data",
                                       __func__, __LINE__);
                        goto tcpSocketWaitLoopEnd;
                    }

                    encap_data->length = resp_len;
                    if (__BYTE_ORDER == __BIG_ENDIAN)
                        reverse_uInt64(&encap_data->length, sizeof(uInt64));
                    memcpy((void *)encap_data->data,(void *)response, resp_len);

                    ret = MyLoopWrite(sockfd, (char *)encap_data, SLICE_LENGTH, resp_len + sizeof(ENCAPSULATION_DATA));
                    if(ret != 0)
                    {
                        BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                       "[%s:%d] MyLoopWrite failed, ret: %d",
                                       __func__, __LINE__, ret);
                    }


tcpSocketWaitLoopEnd:
                    if (epoll_ctl(efd, EPOLL_CTL_DEL, sockfd, NULL) < 0)
                    {
                        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                                          "[%s:%d] epoll_ctl failed, errno: %d, strerror(errno):%s", __func__, __LINE__, errno, strerror(errno));                
                    }
                    
                    FREE_IF_NOT_NULL(response);
                    FREE_IF_NOT_NULL(request);
                    FREE_IF_NOT_NULL(encap_data);

                    /* close the fd while the other end had close it */
                    if (sockfd)
                        close(sockfd);
                }
            }
        }
    }
    close(efd);
    return 0;
}

int BaseCommChannelTcpSocketWaitLoopNormal(char *ServerId, BASE_COMM_CHANNEL_PARAM param)
{
    int                    ret                            = 0;
    int                    listen_fd                      = 0;
    struct  sockaddr_in    remote_addr;
    socklen_t              len                            = sizeof(struct sockaddr_in);
    int                    sock                           = 0;
    char                   rbuf[TCP_SOCKET_BUFFER_SIZE];
    ssize_t                recv_data_len                  = 0;

    openlog(FX_BASE_TCP_CHANNEL, LOG_PID|LOG_CONS, LOG_USER);

    if (ServerId == NULL || param.SyncCallBack == NULL)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] Invalid argument, ServerId: %016lx, param.SyncCallBack: %016lx",
                          __func__, __LINE__, (unsigned long)ServerId, (unsigned long)param.SyncCallBack);
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    signal(SIGPIPE, SIG_IGN);
    ret = TraverseCheckArray(&listen_fd, ServerId);
    if (ret != 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] TraverseCheckArray failed", __func__, __LINE__);
        return ret;
    }

    while(1)
    {
        sock = accept(listen_fd, (struct sockaddr*)&remote_addr, &len);
        if(sock < 0)
        {
            BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] accept failed", __func__, __LINE__);
            continue;
        }
        memset(rbuf, 0x0, sizeof(rbuf));
        recv_data_len = read(sock, rbuf, sizeof(rbuf)-1);
        if(-1 == recv_data_len)
        {
            BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG, "[%s:%d] read failed%d", __func__, __LINE__);
            continue;
        }
        else
        {
            ret = param.SyncCallBack(param.channel_index, 0, rbuf, recv_data_len, NULL, 0);
            if (ret < 0)
            {
                BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG, "[%s:%d] SyncCallBack failed, errno: %d", __func__, __LINE__, ret);               
            }
        }
    }
    
    return 0;
}

int BaseCommChannelUDPSocketWaitLoop(char *ServerId, BASE_COMM_CHANNEL_PARAM param)
{
    int ret = 0;
    int sock_fd = 0;
    #define UDP_SOCKET_BUFFER_SIZE 1*128*1024
    char rbuf[UDP_SOCKET_BUFFER_SIZE];
    int len = 0;
    struct sockaddr_in raddr; 

    memset(rbuf, 0, UDP_SOCKET_BUFFER_SIZE);
    if (ServerId == NULL || param.SyncCallBack == NULL)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] Invalid argument, ServerId: %016lx, param.SyncCallBack: %016lx",
                          __func__, __LINE__, (unsigned long)ServerId, (unsigned long)param.SyncCallBack);
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    signal(SIGPIPE, SIG_IGN);
    ret = TraverseCheckArray(&sock_fd, ServerId);
    if (ret != 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] TraverseCheckArray failed", __func__, __LINE__);
        return ret;
    }           

    len = sizeof(struct sockaddr);
    while(1){
        memset(rbuf, 0, UDP_SOCKET_BUFFER_SIZE);
        ret = recvfrom(sock_fd, rbuf, UDP_SOCKET_BUFFER_SIZE, 0, (struct sockaddr*)&raddr, (socklen_t *)&len);
        if (ret == -1){
            BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG, "[%s:%d] recvfrom failed, ret: %d", __func__, __LINE__, ret);
            continue;
        }
        else {
            ret = param.SyncCallBack(param.channel_index, 0, rbuf, ret, NULL, 0);
            if (ret < 0){
                BaseChannelLog(BASE_COMM_CHANNEL_ERROR_LOG, "[%s:%d] SyncCallBack failed, errno: %d", __func__, __LINE__, ret);               
            }
        }
    }

}

int BaseCommChannelMesQueueLoop(char *ServerId, BASE_COMM_CHANNEL_PARAM param)
{
    int mId = 0, ret = 0, n = 0;
    long mtype = 1;
    // char *rcv_buf = NULL, *snd_buf = NULL;
    BASE_COMMON_MESSAGE_BUF rcv_buf;
    BOOL no_wait = FALSE;
    // ENCAPSULATION_DATA *encap_data = NULL;
    
    openlog(FX_BASE_MESSAGE_QUEUE, LOG_PID|LOG_CONS, LOG_USER);
    
    if (ServerId == NULL || param.SyncCallBack == NULL)
    {
        syslog(LOG_ERR, "[%s:%d]Null == ServerId || NULL == param.SyncCallBack", __func__, __LINE__);
        printf(">>>>>>>>>>>>>>NULL param in BaseCommChannelMesQueueLoop...\n");
        return -1;
    }

    ret = TraverseCheckArray(&mId, ServerId);
    if (ret != 0)
    {
        syslog(LOG_ERR, "[%s:%d]TraverseCheckArray failed", __func__, __LINE__);
        printf(">>>>>>>>>>>>>TraverseCheckArray called error...\n");
        return ret;
    }
    
    // while (1) {}
    n = FxReadFromMessageQueueByMtype(mId, (void *)&rcv_buf, no_wait, mtype);
    if (n < 0)
    {
        syslog(LOG_ERR, "[%s:%d]FxReadFromMessageQueueByMtype failed", __func__, __LINE__);
        return n;
    }
    
    return 0;
}

/* Terminate the loop */
int BaseCommChannelStop(char *ServerId)
{
    int ret = 0, sock_fd = 0;

    if (ServerId == NULL)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] Invalid argument, ServerId: %016lx",
                          __func__, __LINE__, (unsigned long)ServerId);
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    ret = TraverseCheckArray(&sock_fd, ServerId);
    if (ret != 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] TraverseCheckArray failed", __func__, __LINE__);
        return ret;
    }
    close(sock_fd);

    BaseChannelLog(BASE_COMM_CHANNEL_DEBUG_LOG, "Close BaseCommChannel: %s", ServerId);
    
    return 0;
}

/* Client Interface Functions */
int BaseCommChannelConnect(char *ServerId, BASE_COMM_CHANNEL_TYPE type)
{
    return BaseCommChannelConnectWithErrorLog(ServerId, type, (char **)NULL);
}

int BaseCommChannelConnectWithErrorLog(char *ServerId, BASE_COMM_CHANNEL_TYPE type, char **log)
{
    int connect_fd = 0, ret = -BASE_COMM_CHANNEL_INVALID_TYPE;
    static char error_log[MAX_LOG_SIZE+1];
    char ip[32];
    char port[16];
    char *p;

    memset(ip, 0, sizeof(ip));
    memset(port, 0, sizeof(port));

    error_log[0] = '\0';
    if (ServerId == NULL)
    {
        sprintf(error_log, "[%s:%d] ServerId is NULL", __func__, __LINE__);
        ret = -BASE_COMM_CHANNEL_INVALID_ARGUMENT;
        goto __error_exit__;
    }

    switch(type)
    {
        case BASE_UNIX_SOCKET_CHANNEL_TYPE:
            {
                struct sockaddr_un srv_addr;
                /* Create Unix Domain Socket */
                connect_fd = socket(AF_UNIX, SOCK_STREAM, 0);
                if (connect_fd < 0)
                {
                    sprintf(error_log, "[%s:%d] Create unix socket failed, errno:%d(%s)",
                                        __func__, __LINE__, errno, strerror(errno));
                    ret = -BASE_COMM_CHANNEL_CREATE_UNIX_SOCKET_FAILED;
                    goto __error_exit__;
                }
                srv_addr.sun_family = AF_UNIX;
                strcpy(srv_addr.sun_path, ServerId);

                /* Connect to Server */
                ret = connect(connect_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));
                if(ret >= 0)
                    return connect_fd;

                close(connect_fd);
                sprintf(error_log, "[%s:%d] Failed to connect to unix server, errno:%d(%s)",
                                    __func__, __LINE__, errno, strerror(errno));
                ret = -BASE_COMM_CHANNEL_CONNECT_UNIX_SOCKET_FAILED;
            }
            break;
            
        case BASE_MESSAGE_QUEUE_CHANNEL_TYPE:
            {
                int id = FxMessageQueueInit(ServerId);
                if(id >= 0)
                    return id;

                sprintf(error_log, "[%s:%d] FxMessageQueueInit failed, errno:%d(%s)",
                                    __func__, __LINE__, errno, strerror(errno));
                ret = id;
            }
            break;
            
        case BASE_TCP_SOCKET_CHANNEL_TYPE:
            {
                struct sockaddr_in srv_addr;
                connect_fd = socket(AF_INET, SOCK_STREAM, 0);
                if (connect_fd < 0)
                {
                    sprintf(error_log, "[%s:%d] Create TCP socket failed, errno:%d(%s)",
                                        __func__, __LINE__, errno, strerror(errno));
                    ret = -BASE_COMM_CHANNEL_CREATE_TCP_SOCKET_FAILED;
                    goto __error_exit__;
                }
                
                memset(&srv_addr, 0, sizeof(srv_addr));
                
                p=strrchr(ServerId, ':');
                strcpy(port, p+1);
                strncpy(ip, ServerId, p-ServerId);

                srv_addr.sin_family = AF_INET;
                inet_pton(AF_INET, ip, &srv_addr.sin_addr.s_addr);
                srv_addr.sin_port   = htons(atoi(port));

                /* Connect to Server */
                ret = connect(connect_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));
                if (ret >= 0)
                    return connect_fd;

                close(connect_fd);
                sprintf(error_log, "[%s:%d] Failed to connect to tcp server, errno:%d(%s)",
                                    __func__, __LINE__, errno, strerror(errno));
                ret = -BASE_COMM_CHANNEL_CONNECT_TCP_SOCKET_FAILED;
            }
            break;
            
        default:
            sprintf(error_log, "Invalid channel type: %d", (int)type);
            ret = -BASE_COMM_CHANNEL_INVALID_TYPE;
    }

__error_exit__:
    if(NULL != log)
        *log = error_log;
    else
    {
        openlog(FX_BASE_COMM_CHANNEL, LOG_PID|LOG_CONS, LOG_USER);
        syslog(LOG_ERR, "%s", error_log);
        closelog();
    }
    return ret;
}

int BaseCommChannelSendAndReceive(int fd, char *request, int req_len, char **response, int *resp_len)
{
    return BaseCommChannelSendAndReceiveWithErrorLog(fd, request, req_len, response, resp_len, (char **)NULL);
}

/**/
int BaseCommChannelUdpSend(char *ServerId, char *request, int req_len, char **response, int *resp_len)
{
    int ret = 0;
    int sock_fd = 0;

    if (ServerId == NULL || request ==NULL)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] Invalid argument, ServerId: %016lx, request: %016lx",
                          __func__, __LINE__, (unsigned long)ServerId, request);
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    (void)resp_len;
    struct sockaddr_in srv_addr;
    int opt = 1;
    int len = sizeof(opt);
                
    BaseChannelLog(BASE_COMM_CHANNEL_INFO_LOG, "[%s:%d] Start to boot udp socket server: %s",
                               __func__, __LINE__, ServerId);
                
    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_fd < 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
            "[%s:%d] Failed to create tcp socket, errno: %d(%s)",
                __func__, __LINE__, errno, strerror(errno));
        return -BASE_COMM_CHANNEL_CREATE_TCP_SOCKET_FAILED;
    }
    memset(&srv_addr, 0, sizeof(srv_addr));
    srv_addr.sin_family         = AF_INET;
    srv_addr.sin_addr.s_addr    = htonl(INADDR_ANY);
    srv_addr.sin_port           = htons(atoi(ServerId));
                
    ret = setsockopt(sock_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, len);
    if (ret < 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
            "[%s:%d] setsockopt failed, errno:%d, strerror(errno):%s",
                __func__, __LINE__, errno, strerror(errno));
    }

    ret = sendto(sock_fd, request, req_len, 0, (struct sockaddr*)&srv_addr, sizeof(struct sockaddr));
    if (ret < 0){
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG, "sendto error, %s, %d", __FUNCTION__, __LINE__);
    }

    if (response != NULL){
        //TODO
        
    }
    close(sock_fd);
    return ret;
}

/**/
int BaseCommChannelUdpSendByIpAndPort(char *ip, unsigned int port,  char *request, int req_len, char **response, int *resp_len)
{
    int ret = 0;
    int sock_fd = 0;

    if (ip == NULL || request ==NULL)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
                          "[%s:%d] Invalid argument, ip: %016lx, request: %016lx",
                          __func__, __LINE__, (unsigned long)ip, request);
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    (void)resp_len;
    struct sockaddr_in srv_addr;
    int opt = 1;
    int len = sizeof(opt);
                
    BaseChannelLog(BASE_COMM_CHANNEL_INFO_LOG, "[%s:%d] Start to boot udp socket server: %s:%d",
                               __func__, __LINE__, ip, port);
                
    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_fd < 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
            "[%s:%d] Failed to create tcp socket, errno: %d(%s)",
                __func__, __LINE__, errno, strerror(errno));
        return -BASE_COMM_CHANNEL_CREATE_TCP_SOCKET_FAILED;
    }
    memset(&srv_addr, 0, sizeof(srv_addr));
    srv_addr.sin_family         = AF_INET;
    srv_addr.sin_addr.s_addr    = inet_addr(ip);
    srv_addr.sin_port           = htons(port);
                
    ret = setsockopt(sock_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, len);
    if (ret < 0)
    {
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG,
            "[%s:%d] setsockopt failed, errno:%d, strerror(errno):%s",
                __func__, __LINE__, errno, strerror(errno));
    }

    ret = sendto(sock_fd, request, req_len, 0, (struct sockaddr*)&srv_addr, sizeof(struct sockaddr));
    if (ret < 0){
        BaseChannelSysLog(BASE_COMM_CHANNEL_ERROR_LOG, "sendto error, %s, %d", __FUNCTION__, __LINE__);
    }

    if (response != NULL){
        //TODO
        
    }
    close(sock_fd);
    return ret;
}

int BaseCommChannelSendAndReceiveWithErrorLog(int fd, char *request, int req_len, char **response, int *resp_len, char **log)
{
    int ret = 0;
    uInt64 length = 0;
    ENCAPSULATION_DATA *encap_data = NULL;
    static char error_log[MAX_LOG_SIZE+1];

    error_log[0] = '\0';

    if (request == NULL || response == NULL || resp_len == NULL)
    {
        sprintf(error_log, "[%s:%d] Invalid argument: request: %016lx, response: %016lx, resp_len: %016lx, fd: %d",
                            __func__, __LINE__, (unsigned long)request, (unsigned long)response, (unsigned long)resp_len, fd);
        ret = BASE_COMM_CHANNEL_INVALID_ARGUMENT;
        goto __error_exit__;
    }

#if 1
    encap_data = (ENCAPSULATION_DATA *)FxMalloc(sizeof(ENCAPSULATION_DATA)+ req_len + 1);
    if (NULL == encap_data)
    {
        sprintf(error_log, "[%s:%d] Memory alloc for encap_data failed.", __func__, __LINE__);
        ret = BASE_COMM_CHANNEL_MEMORY_ALLOC_FAILED;
        goto __error_exit__;
    }
    encap_data->length = req_len;
    if (__BYTE_ORDER == __BIG_ENDIAN)
        reverse_uInt64(&encap_data->length, sizeof(uInt64));
    memcpy((void *)encap_data->data, (void *)request, req_len);

    ret = MyLoopWrite(fd, (char *)encap_data, SLICE_LENGTH, req_len + sizeof(ENCAPSULATION_DATA));
#else
    // printf(">>>>>>>>>>>> req_len=%d\n", req_len);
    length = req_len;
    if (__BYTE_ORDER == __BIG_ENDIAN)
        reverse_uInt64(&length, sizeof(uInt64));
    ret = MyLoopWrite(fd, (char *)&length, SLICE_LENGTH, sizeof(uInt64));
    if (ret != 0)
    {
        FREE_IF_NOT_NULL(encap_data);
        sprintf(error_log, "[%s:%d] MyLoopWrite failed, errno: %d", __func__, __LINE__, ret);
        if(ret < BASE_COMM_CHANNEL_BASE_NO)
            ret = BASE_COMM_CHANNEL_WRITE_FAILED;
        goto __error_exit__;
    }
    
    ret = MyLoopWrite(fd, (char *)request, SLICE_LENGTH, req_len);
#endif
    if (ret != 0)
    {
        FREE_IF_NOT_NULL(encap_data);
        sprintf(error_log, "[%s:%d] MyLoopWrite failed, errno: %d", __func__, __LINE__, ret);
        if(ret < BASE_COMM_CHANNEL_BASE_NO)
            ret = BASE_COMM_CHANNEL_WRITE_DATA_FAILED;
        goto __error_exit__;
    }

    ret = GetDataLengthFromOtherEnd(fd, &length);
    if(ret != 0)
    {
        FREE_IF_NOT_NULL(encap_data);
        sprintf(error_log, "[%s:%d] GetDataLengthFromOtherEnd failed, errno: %d", __func__, __LINE__, ret);
        if(ret < BASE_COMM_CHANNEL_BASE_NO)
            ret = BASE_COMM_CHANNEL_READ_DATA_FAILED;
        goto __error_exit__;
    }
    
    if (__BYTE_ORDER == __BIG_ENDIAN)
        reverse_uInt64(&length, sizeof(uInt64));

    *response = (char *)FxMalloc(length + 1);
    if(*response == NULL)
    {
        FREE_IF_NOT_NULL(encap_data);
        sprintf(error_log, "[%s:%d] Memory alloc for response buffer failed.", __func__, __LINE__);
        ret = BASE_COMM_CHANNEL_MEMORY_ALLOC_FAILED;
        goto __error_exit__;
    }

    ret = MyLoopRead(fd, *response, SLICE_LENGTH, length);
    if(ret != 0)
    {
        FREE_IF_NOT_NULL(encap_data);
        FxFree(*response);
        *response = NULL;
        sprintf(error_log, "[%s:%d] MyLoopRead failed, errno: %d", __func__, __LINE__, ret);
        if(ret < BASE_COMM_CHANNEL_BASE_NO)
            ret = BASE_COMM_CHANNEL_READ_DATA_FAILED;
        goto __error_exit__;
    }
    
    FREE_IF_NOT_NULL(encap_data);
    *resp_len = length;
    return 0;

__error_exit__:
    if(NULL != log)
        *log = error_log;
    else
    {
        openlog(FX_BASE_COMM_CHANNEL, LOG_PID|LOG_CONS, LOG_USER);
        syslog(LOG_ERR, "%s", error_log);
        closelog();
    }
    return ret;
}

int BaseCommChannelMesQueueSendAndReceive(int id, char *request, int req_len, char **response, int *resp_len)
{
    int ret = 0;
    // unsigned long length = 0;
    long mtype = 1;
    BOOL no_wait = FALSE;
    BASE_COMMON_MESSAGE_BUF snd_buf, rcv_buf;
    // ENCAPSULATION_DATA *encap_data = NULL;

    openlog(FX_BASE_MESSAGE_QUEUE, LOG_PID|LOG_CONS, LOG_USER);
    syslog(LOG_INFO, "[%s:%d]BaseCommChannelMesQueueSendAndReceive start...", __func__, __LINE__);
    
    if (request == NULL || response == NULL || resp_len == NULL)
    {
        syslog(LOG_ERR, "[%s:%d]Null == request || NULL == response || NULL == resp_len", __func__, __LINE__);
        printf(">>>>>>>>>>>>>>>NULL param in BaseCommChannelSendAndReceive...\n");
        return -1;
    }
    /* BASE_COMMON_MESSAGE_BUF
    long    mtype;
    int     mes_type;
    char    mdata[BCC_MSGMAX]; */
    snd_buf.mtype = 1;
    snd_buf.mes_type = 1;
    memcpy((void *)snd_buf.mdata, (void *)request, req_len);
    
    ret = FxSendToMessageQueue(id, (void *)&snd_buf, req_len);
    if (ret < 0)
    {
        syslog(LOG_ERR, "[%s:%d]FxSendToMessageQueue", __func__, __LINE__);
        printf(">>>>>>>>>>>>>>FxSendToMessageQueue...\n");
        return ret;
    }
    
    ret = FxReadFromMessageQueueByMtype(id, (void *)&rcv_buf, no_wait, mtype);
    if (ret < 0)
    {
        syslog(LOG_ERR, "[%s:%d]FxReadFromMessageQueueByMtype", __func__, __LINE__);
        printf(">>>>>>>>>>>>>>FxReadFromMessageQueueByMtype...\n");
        return ret;
    }
    *response = (char *)FxMalloc(BCC_MSGMAX);
    memcpy(*response, rcv_buf.mdata, BCC_MSGMAX);
    *resp_len = BCC_MSGMAX;
    
    return 0;
}

int BaseCommChannelClose(int fd)
{
    close(fd);

    return 0;
}

int NLPBaseCommChannelConnectWithErrorLog(char *ServerId, BASE_COMM_CHANNEL_TYPE type, char **log)
{
    int connect_fd = 0, ret = -BASE_COMM_CHANNEL_INVALID_TYPE;
    static char error_log[MAX_LOG_SIZE+1];
    char ip[32];
    char port[16];
    char *p;

    memset(ip, 0, sizeof(ip));
    memset(port, 0, sizeof(port));

    error_log[0] = '\0';
    if (ServerId == NULL)
    {
        sprintf(error_log, "[%s:%d] ServerId is NULL", __func__, __LINE__);
        ret = -BASE_COMM_CHANNEL_INVALID_ARGUMENT;
        goto __error_exit__;
    }

    switch(type)
    {
        case BASE_UNIX_SOCKET_CHANNEL_TYPE:
            {
                struct sockaddr_un srv_addr;
                /* Create Unix Domain Socket */
                connect_fd = socket(AF_UNIX, SOCK_STREAM, 0);
                if (connect_fd < 0)
                {
                    sprintf(error_log, "[%s:%d] Create unix socket failed, errno:%d(%s)",
                                        __func__, __LINE__, errno, strerror(errno));
                    ret = -BASE_COMM_CHANNEL_CREATE_UNIX_SOCKET_FAILED;
                    goto __error_exit__;
                }
                srv_addr.sun_family = AF_UNIX;
                strcpy(srv_addr.sun_path, ServerId);

                /* Connect to Server */
                ret = connect(connect_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));
                if(ret >= 0)
                    return connect_fd;

                close(connect_fd);
                sprintf(error_log, "[%s:%d]Failed to connect to unix server, errno:%d(%s) ServerId:%s",
                                    __func__, __LINE__, errno, strerror(errno), ServerId);
                ret = -BASE_COMM_CHANNEL_CONNECT_UNIX_SOCKET_FAILED;
            }
            break;
              
        default:
            sprintf(error_log, "Invalid channel type: %d", (int)type);
            ret = -BASE_COMM_CHANNEL_INVALID_TYPE;
    }

__error_exit__:
    if(NULL != log)
        *log = error_log;
    return ret;
}

int NLPBaseCommChannelSendAndReceiveWithErrorLog(int fd, char *request, int req_len, char **response, int *resp_len, 
char **log)
{
    int ret = 0;
    uInt64 length = 0;
    ENCAPSULATION_DATA *encap_data = NULL;
    static char error_log[MAX_LOG_SIZE+1];

    error_log[0] = '\0';

    if (request == NULL || response == NULL || resp_len == NULL)
    {
        sprintf(error_log, "[%s:%d] Invalid argument: request: %016lx, response: %016lx, resp_len: %016lx, fd: %d",
                            __func__, __LINE__, (unsigned long)request, (unsigned long)response, (unsigned long)
resp_len, fd);
        ret = BASE_COMM_CHANNEL_INVALID_ARGUMENT;
        goto __error_exit__;
    }

    encap_data = (ENCAPSULATION_DATA *)malloc(sizeof(ENCAPSULATION_DATA)+ req_len + 1);
    if (NULL == encap_data)
    {
        sprintf(error_log, "[%s:%d] Memory alloc for encap_data failed.", __func__, __LINE__);
        ret = BASE_COMM_CHANNEL_MEMORY_ALLOC_FAILED;
        goto __error_exit__;
    }
    encap_data->length = req_len;
    if (__BYTE_ORDER == __BIG_ENDIAN)
        reverse_uInt64(&encap_data->length, sizeof(uInt64));
    memcpy((void *)encap_data->data, (void *)request, req_len);

    ret = MyLoopWrite(fd, (char *)encap_data, SLICE_LENGTH, req_len + sizeof(ENCAPSULATION_DATA));
    if (ret != 0)
    {
        FREE_IF_NOT_NULL(encap_data);
        sprintf(error_log, "[%s:%d] MyLoopWrite failed, errno: %d", __func__, __LINE__, ret);
        if(ret < BASE_COMM_CHANNEL_BASE_NO)
            ret = BASE_COMM_CHANNEL_WRITE_DATA_FAILED;
        goto __error_exit__;
    }

    ret = GetDataLengthFromOtherEnd(fd, &length);
    if(ret != 0)
    {
        FREE_IF_NOT_NULL(encap_data);
        sprintf(error_log, "[%s:%d] GetDataLengthFromOtherEnd failed, errno: %d", __func__, __LINE__, ret);
        if(ret < BASE_COMM_CHANNEL_BASE_NO)
            ret = BASE_COMM_CHANNEL_READ_DATA_FAILED;
        goto __error_exit__;
    }
    
    if (__BYTE_ORDER == __BIG_ENDIAN)
        reverse_uInt64(&length, sizeof(uInt64));

    *response = (char *)malloc(length + 1);
    if(*response == NULL)
    {
        FREE_IF_NOT_NULL(encap_data);
        sprintf(error_log, "[%s:%d] Memory alloc for response buffer failed.", __func__, __LINE__);
        ret = BASE_COMM_CHANNEL_MEMORY_ALLOC_FAILED;
        goto __error_exit__;
    }

    ret = MyLoopRead(fd, *response, SLICE_LENGTH, length);
    if(ret != 0)
    {
        FREE_IF_NOT_NULL(encap_data);
        free(*response);
        *response = NULL;
        sprintf(error_log, "[%s:%d] MyLoopRead failed, errno: %d", __func__, __LINE__, ret);
        if(ret < BASE_COMM_CHANNEL_BASE_NO)
            ret = BASE_COMM_CHANNEL_READ_DATA_FAILED;
        goto __error_exit__;
    }
    
    FREE_IF_NOT_NULL(encap_data);
    *resp_len = length;
    return 0;

__error_exit__:
    if(NULL != log)
        *log = error_log;
    return ret;
}

int NLPChannelConnectToServer(int index, char *request,int request_len, 
                             char **response, int *resp_len, char **error_log)
{
    int ret, fd;
    char ServerId[1024];

    if(NULL == response || NULL == resp_len)
    {
        return -1;
    }

    snprintf(ServerId, sizeof(ServerId), "/usr/local/FxDev/comm/nlp/NLPAccessServer_%02d", index);
    
    fd = NLPBaseCommChannelConnectWithErrorLog(ServerId, BASE_UNIX_SOCKET_CHANNEL_TYPE, NULL);
    if(fd < 0)
    {
        ret = 0 - fd;
        return ret;
    }
    
    ret = NLPBaseCommChannelSendAndReceiveWithErrorLog(fd, (char *)request, request_len,
                                                        (char **)response, resp_len, error_log);
    if(0 != ret)
    {
        BaseCommChannelClose(fd); 
        return ret;
    }

    if(*response == NULL)
    {
        BaseCommChannelClose(fd); 
        return -1;
    }
    
    BaseCommChannelClose(fd); 
    return 0;
}

int ApiBaseCommChannelAsyncWriteBack(int channel_index, int connfd, char *response, int resp_len)
{
    int ret = 0;
    ENCAPSULATION_DATA *encap_data = NULL;
    encap_data = (ENCAPSULATION_DATA *)malloc(resp_len + sizeof(ENCAPSULATION_DATA) + 1);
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

    ret = MyLoopWrite(connfd, (char *)encap_data, SLICE_LENGTH, resp_len + sizeof(ENCAPSULATION_DATA));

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

int ApiBaseCommChannelBootup(char *ServerId, BASE_COMM_CHANNEL_TYPE type, int (*print_func)(int, const char *, 
va_list))
{
    int listen_fd = 0, ret = 0;


    if (ServerId == NULL)
    {    
        return -BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    switch (type)
    {
        case BASE_UNIX_SOCKET_CHANNEL_TYPE:
            {
                struct sockaddr_un srv_addr;
                
                listen_fd = socket(AF_UNIX, SOCK_STREAM, 0);
                if (listen_fd < 0)
                {                
                    return -BASE_COMM_CHANNEL_CREATE_UNIX_SOCKET_FAILED;
                }
                
                srv_addr.sun_family = AF_UNIX;
                strncpy(srv_addr.sun_path, ServerId, sizeof(srv_addr.sun_path) -1);
                unlink(ServerId);

                ret = bind(listen_fd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));
                if (ret < 0)
                {                
                    close(listen_fd);
                    unlink(ServerId);
                    return -BASE_COMM_CHANNEL_BIND_UNIX_SOCKET_FAILED;
                }
                
                chmod(srv_addr.sun_path, 0777);
                ret = listen(listen_fd, LISTEN_MAX);
                if(ret < 0)
                {                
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

int ApiBaseCommChannelStop(char *ServerId, int server_fd)
{
    if (ServerId == NULL)
    {
        return BASE_COMM_CHANNEL_INVALID_ARGUMENT;
    }

    close(server_fd);
    return 0;
}

int ApiBaseCommChannelWaitLoop(char *ServerId, int listen_fd,BASE_COMM_CHANNEL_PARAM param)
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
            else if(ret == 0) 
            {
                ApiBaseCommChannelAsyncWriteBack(param.channel_index, connfd, response, resp_len);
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

int ApiAccessServerBootAndLoop(int index, int (*SyncCallBack)(int, int, char *, int, char **, int *)) 
{
    int  server_fd = -1, ret;
    char ServerId[1024];
    BASE_COMM_CHANNEL_PARAM ChannelParam;
    ChannelParam.mode = BASE_COMM_SERVER_SYNC_MODE;
    ChannelParam.channel_index = index;
    ChannelParam.SyncCallBack  = SyncCallBack; 
    ChannelParam.AsyncCallBack = NULL;

    snprintf(ServerId, sizeof(ServerId), "/usr/local/FxDev/comm/api/ApiAccessServer_%02d", index);

    while(1)
    {
        server_fd = ApiBaseCommChannelBootup(ServerId, BASE_UNIX_SOCKET_CHANNEL_TYPE, NULL);
        if(server_fd < 0)
        {           
            exit(0);
        }

        ApiBaseCommChannelWaitLoop(ServerId, server_fd, ChannelParam);
        ApiBaseCommChannelStop(ServerId, server_fd);
    }

    return 0;
}

