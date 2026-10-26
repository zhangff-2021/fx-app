#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/time.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <fcntl.h>

#include "PXMSCore.h"
#include "PXMSHashTable.h"
#include "BaseDefinition.h"
#include "PXMSWorkProcess.h"
#include "thread_pool.h"
#include "hash_list.h"
#include "PXMSThreadRunning.h"

//#include <uuid/uuid.h>
#define MAX_EPOLL_SIZE  16
#define SOCK_BUF_LEN    4096
#define MIN_SIZE        32
#define IP_ADDR_LEN     16
#define HDR_BUF_LEN     128 

#define TCP_KEEPALIVE_TIME 600

int        g_UdpSockFd;

PXMSCoreData *gPXMSCoreData;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
typedef struct __PXMS_node_list__
{
    struct list_head node;
    int              taskType;
    char             msgKey[MAX_BUF_LENGTH_64];
    int              event;
    fx_msg_t         *msg;
}PXMSNodeList;
static struct list_head head_msg_notify = {
    &(head_msg_notify), &(head_msg_notify)
};

static int my_popen(const char * cmdstring)
{
    FILE *file = NULL;
    char buffer[4096] = {0};
    int status = 0;
    size_t s = 0;

    if(NULL != (file = popen(cmdstring,"r")))
    {
        s = fread(buffer,sizeof(char),sizeof(buffer),file);
        if(strlen(buffer) >0)
        {
            FxLog(LOG_LEVEL_INFO, PXMS_MODULE_NAME,"%s",buffer);
        }
        
        pclose(file);
        file = NULL; 
    }
    else
    {
       FxLog(LOG_LEVEL_INFO, PXMS_MODULE_NAME, "popen cmd [%s] error [%s]\n", cmdstring, strerror(errno));
       status = errno;
    }

    return status;
}

static int my_system(const char * cmdstring)
{
    pid_t pid;
    int status = 0;
    
    if(cmdstring == NULL)
    {    
        return (1);
    }

    pid = fork();
    if (pid < 0)
    {
       return (1);
    }
    else if (pid == 0)
    {
        pid = fork();
        if (pid < 0)
        {

        }
        else if (pid == 0)
        {
            my_popen(cmdstring);    
            exit(0); 
        }
        else
        {
            exit(0);
        }
    }
    else
    {
        waitpid(pid, NULL, 0);
        status = 0;
    }
    return status;
}

PXMSCoreData    * PXMSCoreDataGet()
{
    return gPXMSCoreData;
}

static void PXMSCoreDataPoolInit(Fxboot *bootcfg)
{
    int i = 0;
    gPXMSCoreData = NULL;
    gPXMSCoreData = (PXMSCoreData *)malloc(sizeof(PXMSCoreData));
    memset(gPXMSCoreData, 0, sizeof(PXMSCoreData));
    gPXMSCoreData->bootcfg = bootcfg;
}

static int PXMSDistributeThreadEnqueue(int taskType,char *msgKey, int event,fx_msg_t *msg)
{
    PXMSNodeList *p = (PXMSNodeList *)malloc(sizeof(PXMSNodeList));
    INIT_LIST_HEAD(&(p->node));
    p->msg = msg;
    p->taskType = taskType;
    FX_strncpy(p->msgKey, msgKey, sizeof(p->msgKey));
    p->event = event;
    list_add_tail(&(p->node), &head_msg_notify);
    return 0;
}

static void* PXMSDistributeThreadDequeue()
{
    struct list_head *p = head_msg_notify.next;
    void *ret = NULL;
    if (list_empty(&head_msg_notify)){
        return NULL;
    }
    list_del(p);
    return p;
}

int PXMSDistributeThreadWithLock(int taskType,char *msgKey, int event, fx_msg_t *msg)
{
    pthread_mutex_lock(&mutex);   
    PXMSDistributeThreadEnqueue(taskType,msgKey,event,msg);
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex); 
    return 0;
}

static void *PXMSDistributeThreadShedule(void *para)
{
    PXMSNodeList *node = NULL;
    int ret = 0;
    int t_index;
    int count, taskType, event;
    char msgKey[MAX_BUF_LENGTH_64] ={0};
    fx_msg_t *msg = NULL;
    
    /*
    *(1)读取通知队列获取上传消息
    *(2)调用hash对应的操作
    *(3)根据(2)判断是否需要new上传线程
    */
    pthread_detach(pthread_self());
    while(TRUE)
    {   
        node = NULL;
        pthread_mutex_lock(&mutex);
        while ((node = PXMSDistributeThreadDequeue()) == NULL){
            pthread_cond_wait(&cond, &mutex);
        }
        pthread_mutex_unlock(&mutex);
        taskType = node->taskType;
        event    = node->event;
        msg      = node->msg;
        FX_strncpy(msgKey, node->msgKey, sizeof(msgKey));
        free(node);

        FxLog( LOG_LEVEL_INFO, msgKey,
               "PXMS_shedule --- taskType:%d.",taskType);
        
        t_index = -1;
        
        /* 从hash表获取线程t_index值 */
        ret = PXMS_hash_get_t_index(msgKey, &t_index);
        if(ret == HashTableEntryNotExisted)
        {
            /* 如果不存在Hash表项，则插入1个新的Hash表项 */
            ret = PXMS_hash_insert(msgKey, -1);
            if(ret == HashTableDuplicateEntry)
            {
                /* 有重复表项，可能从别的途径插入，重新获取 */
                ret = PXMS_hash_get_t_index(msgKey, &t_index);
            }
        }
        if(ret != HashTableNoError)
        {
            FxLog( LOG_LEVEL_INFO, msgKey, "PXMS_hash_get_t_index ret:%d", ret);
            continue;
        }

        count = 0;
        do
        {
            if(t_index < 0)
            {
                /* 如果未找到线程，则试图获取1个新线程 */
                ret = PXMS_get_new_thread(&t_index);
                if(ret != THREAD_POOL_NO_ERROR)
                {
                    ret = PXMS_get_thread_by_rand(&t_index);
                    if(ret != THREAD_POOL_NO_ERROR)
                    {
                        FxLog( LOG_LEVEL_INFO, msgKey, "PXMS_get_thread_by_rand ret:%d", ret);
                        break;
                    }
                }
            }
            
            ret = PXMS_add_new_task(t_index, taskType, msgKey, event, msg);
            if(ret == THREAD_POOL_NO_ERROR)
            {
                /* 将t_index更新到hash表中 */
                ret = PXMS_hash_update_t_index(msgKey, t_index);
                if(ret != HashTableNoError)
                {
                    FxLog( LOG_LEVEL_INFO, msgKey, "PXMS_hash_update_t_index ret:%d", ret);
                }
                break;
            }

            FxLog( LOG_LEVEL_INFO, msgKey, "PXMS_add_new_task ret:%d", ret);
            if(ret != THREAD_POOL_THREAD_IS_FREE)
                break;

            /* 如果失败原因是本线程空闲，则返回重新获取线程 */
            count ++;
            t_index = -1;

            /*
             *  最多循环3次。但是事实上，如果是新获取的线程，肯定不会是free状态，
             *  因此正常情况下最多新获取1次，对于老的线程，是有可能处于free状态的
             */
        } while(count < 3);
    }
}

int PXMSSocketEpollInit(int *sockfd, int *epfd)
{
    int rc = -1;
    int opt = SO_REUSEADDR;
    socklen_t opt_len = 0;
    int recv_size = 0;
    int send_size = 0;
    struct sockaddr_in local_addr;
    struct epoll_event ev = {0};
    PXMSCoreData *pCoreData = PXMSCoreDataGet();

    *sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (-1 == *sockfd)
    {
        //EMI_PRINT("[Error]\tsocket: %s.\n", strerror(errno));
        return -1;
    }

    //rc = fcntl(*sockfd, F_SETFL, fcntl(*sockfd, F_GETFD, 0) | O_NONBLOCK);
    //TRACE_("set nonblock rc = %d\n", rc);
    setsockopt(*sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    getsockopt(*sockfd, SOL_SOCKET, SO_RCVBUF, &recv_size, &opt_len);
    getsockopt(*sockfd, SOL_SOCKET, SO_SNDBUF, &send_size, &opt_len);
    //TRACE_("recv_size = %d\n", recv_size);
    //TRACE_("send_size = %d\n", send_size);
    recv_size = 10 * 1024 * 1024;
    send_size = 10 * 1024 * 1024;
    setsockopt(*sockfd, SOL_SOCKET, SO_RCVBUF, &recv_size, sizeof(recv_size));
    getsockopt(*sockfd, SOL_SOCKET, SO_RCVBUF, &recv_size, &opt_len);
    setsockopt(*sockfd, SOL_SOCKET, SO_SNDBUF, &send_size, sizeof(send_size));
    getsockopt(*sockfd, SOL_SOCKET, SO_SNDBUF, &send_size, &opt_len);
    //TRACE_("recv_size = %d\n", recv_size);
    //TRACE_("send_size = %d\n", send_size);
   
    memset(&local_addr, 0, sizeof(struct sockaddr_in));
    local_addr.sin_family = AF_INET;
    local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    local_addr.sin_port = htons(pCoreData->bootcfg->PXMSPort);
   
    if (-1 == bind(*sockfd, (struct sockaddr *)&local_addr, sizeof(local_addr)))
    {
        //EMI_PRINT("[Error]\tbind: %s.\n", strerror(errno));
        close(*sockfd);
        return -1;
    }

    *epfd = epoll_create(MAX_EPOLL_SIZE);
    if (*epfd < 0)
    {
        //EMI_PRINT("[Error]\tepoll_create: %s.\n", strerror(errno));
        close(*sockfd);
        return -1;
    }

    ev.events = EPOLLIN;
    ev.data.fd = *sockfd;
    if (epoll_ctl(*epfd, EPOLL_CTL_ADD, *sockfd, &ev) < 0) 
    {
        //EMI_PRINT("[Error]\tepoll_ctl: %s.\n", strerror(errno));
        close(*epfd);
        close(*sockfd);
        return -1;
    }

    return 0;
}

static int PXMSRecvbufGetCallId(char *recv_buf, char **p_call_id_hdr, char *call_id_value_buf, int buf_len)
{
    char *p1 = NULL;
    static char *name  = "Call-ID";
    static char *sname = "\r\ni";
    int ret = -1;

    *p_call_id_hdr = NULL;
    memset(call_id_value_buf, 0, buf_len);

    p1 = strcasestr(recv_buf, name);
    if (!p1)
    {
        p1 = strcasestr(recv_buf, sname);
        if (!p1)
        {
            return -1;
        }
        
        p1 += 2;
    }

    *p_call_id_hdr = p1;

    ret = sscanf(p1, "%*[^:]:%*[ ]%128s", call_id_value_buf);
    if (1 != ret)
    {
        FxLog(LOG_LEVEL_ERROR,"","[ASSERT]sscanf call id failed ret: %d\n", ret);
        *p_call_id_hdr = NULL;
        return -1;
    }

    return strlen(call_id_value_buf) ? 0 : -1;
}

void PXMSRecvEventHandle(int sockfd, struct epoll_event *events, int nfds)
{
    int n = 0, rc = 0;
    struct sockaddr_in rmt_addr;   
    int addr_len = 0;
    int ret_len = 0;
    char recv_buf[SOCK_BUF_LEN] = {0};
    char call_id_value_buf[HDR_BUF_LEN] = {0};
    char *p_call_id_hdr = NULL;
    fx_msg_t *msg = NULL;
    
    for (n = 0; n < nfds; ++n)
    {
        if (sockfd != events[n].data.fd || !(EPOLLIN & events[n].events))
        {
            //FxLog(LOG_LEVEL_INFO,PXMS_MODULE_NAME,"ERR:sockfd[%d], event fd[%d]; events[%d], EPOLLIN[%d].", sockfd, events[n].data.fd, events[n].events, EPOLLIN);
            continue;
        }

        memset(&rmt_addr, 0, sizeof(struct sockaddr_in));
        addr_len = sizeof(struct sockaddr_in);
        memset(recv_buf, 0, SOCK_BUF_LEN);
        
        ret_len = recvfrom(sockfd, recv_buf, SOCK_BUF_LEN, 0, (struct sockaddr *)&rmt_addr, (socklen_t *)&addr_len);

        if (ret_len < 0)
        {
            FxLog(LOG_LEVEL_ERROR,PXMS_MODULE_NAME,"recvfrom: %s.\n", strerror(errno));
            continue;
        }
        else if (ret_len <= MIN_SIZE)
        {
//          FxLog(LOG_LEVEL_ERROR,PXMS_MODULE_NAME,"recvfrom: packet len[%d] less than min size[%d] drop packet.", ret_len, MIN_SIZE);
            continue;
        }

        PXMSRecvbufGetCallId(recv_buf, &p_call_id_hdr, call_id_value_buf, HDR_BUF_LEN);
        if (!p_call_id_hdr || '\0' == call_id_value_buf[0])
        {
            FxLog(LOG_LEVEL_ERROR,PXMS_MODULE_NAME,"Call-ID: get call id from recvbuf failed, drop packet.");
            continue;
        }
   
        msg = (fx_msg_t *)malloc(sizeof(fx_msg_t));
        memset(msg, 0x0, sizeof(fx_msg_t));
        msg->msgType = sockfd;
        snprintf(msg->msgAddr, sizeof(msg->msgAddr),"%s:%d", inet_ntoa(rmt_addr.sin_addr),  ntohs(rmt_addr.sin_port));
        Fx_strncpy(msg->msgKey, call_id_value_buf, sizeof(msg->msgKey));
        Fx_strncpy(msg->data.msg_buf, recv_buf, sizeof(msg->data.msg_buf));

        FxLog(LOG_LEVEL_INFO, call_id_value_buf, 
              "mesKey:%s <<< RX UDP from %s\n"\
              "========================================\n%s\n\n\n--end msg--\n", 
              call_id_value_buf, msg->msgAddr, (char *)recv_buf);
        
        PXMSDistributeThreadWithLock(TASK_TYPE_OutMsg,msg->msgKey,0,msg);
    }
}


static void *PXMSSocketThread(void *para)
{
    int sockfd = -1;
    int epfd = -1;
    struct epoll_event events[MAX_EPOLL_SIZE] = {{0}};
    int nfds = 0;

    pthread_detach(pthread_self());
    if (-1 == PXMSSocketEpollInit(&sockfd, &epfd))
    {
        return ;
    }

    g_UdpSockFd = sockfd;
    for (;;)
    {
        nfds = epoll_wait(epfd, events, MAX_EPOLL_SIZE, -1);

        if (nfds > 0)
        {
            PXMSRecvEventHandle(sockfd, events, nfds);
        }
    }

    close(epfd);
    close(sockfd);
}

#define TCP_MAX_EVENTS 1024

typedef struct _tcp_event_s
{
    int  index;
    int  status;                       // 1: in epoll wait list, 0 not in
    void *arg;

    int  fd;
    void (*call_back)(int fd, int events, void *arg);
    int  events; 
    char *send_buf;
    long last_active;                  // last active time
    char ipAddr[MAX_BUF_LENGTH_128];   // ip:port
    unsigned long recv_count;          // 每秒获取次数
}tcpEvent_s;

int        g_TcpSockFd;
int        g_EpollFd;
tcpEvent_s g_Events[TCP_MAX_EVENTS+1];
pthread_mutex_t g_TcpSockMutex = PTHREAD_MUTEX_INITIALIZER;

void PXMSTcpRecvData(int fd, int events, void *arg);

void PXMSTcpSendData(int fd, int events, void *arg);

void PXMSTcpEventAdd(int events, tcpEvent_s *ev)
{
    struct epoll_event epv = {0, {0}};
    int op;
    epv.data.ptr = ev;
    epv.events = ev->events = events;
    if(ev->status == 1){
        op = EPOLL_CTL_MOD;
        if(EPOLLIN == events)
        {
            ev->call_back = &PXMSTcpRecvData;
        }
        else if(EPOLLOUT == events)
        {
            ev->call_back = &PXMSTcpSendData;
        }
        ev->last_active = time(NULL);
    }
    else{
        op = EPOLL_CTL_ADD;
        ev->status = 1;
    }
    if(epoll_ctl(g_EpollFd, op, ev->fd, &epv) < 0)
        FxLog(LOG_LEVEL_INFO, "", "Event Mod failed[fd=%d], evnets[%d]\n", ev->fd, events);
    else
        FxLog(LOG_LEVEL_INFO, "", "Event Mod OK[fd=%d], op=%d, evnets[%0X]\n", ev->fd, op, events);
}

void PXMSTcpEventInit(tcpEvent_s *ev, int index, int fd, void (*call_back)(int, int, void*))
{
    ev->index = index;
    ev->fd = fd;
    ev->call_back = call_back;
    ev->events = 0;
    ev->arg = (void *)ev;
    ev->status = 0;
    ev->send_buf = NULL;
    ev->last_active = time(NULL);
    ev->recv_count = 0;
    
    struct epoll_event epv = {0, {0}};
    int op;
    epv.data.ptr = ev;
    epv.events = ev->events = EPOLLIN;
    op = EPOLL_CTL_ADD;
    ev->status = 1;

    if(epoll_ctl(g_EpollFd, op, ev->fd, &epv) < 0)
        FxLog(LOG_LEVEL_INFO, "", "Event Init failed[fd=%d], evnets[%d]\n", ev->fd, ev->events);
    else
        FxLog(LOG_LEVEL_INFO, "", "Event Init OK[fd=%d], op=%d, evnets[%0X]\n", ev->fd, op, ev->events);
}

void PXMSTcpEventDel(tcpEvent_s *ev)
{
    struct epoll_event epv = {0, {0}};
    
    pthread_mutex_lock(&g_TcpSockMutex);
    if(ev->status != 1) 
    {
        pthread_mutex_unlock(&g_TcpSockMutex);
        return;
    }
    epv.data.ptr = ev;
    ev->status = 0;
    epoll_ctl(g_EpollFd, EPOLL_CTL_DEL, ev->fd, &epv);
    close(ev->fd);
    FX_FREE(ev->send_buf);
    pthread_mutex_unlock(&g_TcpSockMutex);
}


void PXMSTcpSendData(int fd, int events, void *arg)
{
    tcpEvent_s *ev = (tcpEvent_s*)arg;
    int len;
    
    // send data
    len = send(fd, ev->send_buf, strlen(ev->send_buf), 0);
    if(len > 0)
    {
        FxLog(LOG_LEVEL_INFO, "", "send[fd=%d], [%d] %s success", fd, len, ev->send_buf);     
        FX_FREE(ev->send_buf);
        PXMSTcpEventAdd(EPOLLIN, ev);
    }
    else
    {
        FxLog(LOG_LEVEL_INFO, "", "send[fd=%d] error[%d]:%s", fd, errno, strerror(errno));        
        FX_FREE(ev->send_buf);
        PXMSTcpEventDel(ev);
    }    
}

#define PXMS_SIP_KEY "SIP/2.0"

void PXMSTcpRecvDataDoSend(char *recv_buf, tcpEvent_s *ev)
{ 
    fx_msg_t *msg = NULL;
    char call_id_value_buf[HDR_BUF_LEN] = {0}, tmp_call_id_value_buf[HDR_BUF_LEN] = {0}, line_buf[512] = {0};
    char *p_call_id_hdr = NULL, *p_tmp_call_id_hdr = NULL;
    char *p_call_id_hdr2 = NULL, *p_tmp_hdr = NULL;
    char *p = recv_buf;

    do
    {
        PXMSRecvbufGetCallId(p, &p_call_id_hdr, call_id_value_buf, HDR_BUF_LEN);
        if (!p_call_id_hdr || '\0' == call_id_value_buf[0])
        {
            FxLog(LOG_LEVEL_ERROR,PXMS_MODULE_NAME,"Call-ID: get call id from recvbuf failed, drop packet.");
            return;
        }

        p_call_id_hdr2 = strstr(p_call_id_hdr,"\r\n");
        if(p_call_id_hdr2 == NULL)
        {
            break;
        }

        p_call_id_hdr2 += 2;
        PXMSRecvbufGetCallId(p_call_id_hdr2, &p_tmp_call_id_hdr, tmp_call_id_value_buf, HDR_BUF_LEN);
        if (!p_tmp_call_id_hdr || '\0' == p_tmp_call_id_hdr[0])
        {
            break;
        }

        do{
            p_tmp_hdr = strstr(p_call_id_hdr2,"\r\n");
            if(p_tmp_hdr == NULL || p_tmp_hdr > p_tmp_call_id_hdr)
            {
                break;
            }
            snprintf(line_buf, sizeof(line_buf),"%.*s", (int)(p_tmp_hdr-p_call_id_hdr2), p_call_id_hdr2);
            if( NULL != strstr(line_buf, PXMS_SIP_KEY))
            {
                break;
            }
            p_call_id_hdr2 = p_tmp_hdr+2;
        }while(TRUE);

#if 0
        do{
            p_tmp_hdr = strstr(p_call_id_hdr2,"\r\n\r\n");
            if(p_tmp_hdr == NULL || p_tmp_hdr > p_tmp_call_id_hdr)
            {
                p_call_id_hdr2;
                break;
            }
            p_call_id_hdr2 = p_tmp_hdr + 4;
        }while(TRUE);
#endif

        msg = (fx_msg_t *)malloc(sizeof(fx_msg_t));
        memset(msg, 0x0, sizeof(fx_msg_t));
        msg->msgType = g_UdpSockFd;
        snprintf(msg->msgAddr, sizeof(msg->msgAddr),"%s", ev->ipAddr);
        Fx_strncpy(msg->msgKey, call_id_value_buf, sizeof(msg->msgKey));
        snprintf(msg->data.msg_buf,sizeof(msg->data.msg_buf), "%.*s", (int)(p_call_id_hdr2-p),p);
        msg->eid = TRUE;        // 是否为TCP
        msg->event = ev->index; // 数组下标
        FxLog(LOG_LEVEL_INFO, call_id_value_buf, 
              "mesKey:%s <<< RX from TCP %s\n"\
              "========================================\n%s\n\n\n--end msg--\n", 
              call_id_value_buf, msg->msgAddr, msg->data.msg_buf);
        
        PXMSDistributeThreadWithLock(TASK_TYPE_OutMsg,msg->msgKey,0,msg);
        
        p = p_call_id_hdr2;
        p_tmp_call_id_hdr = p_call_id_hdr = NULL;
        tmp_call_id_value_buf[0] = call_id_value_buf[0] = '\0';
    }while(TRUE);

    msg = (fx_msg_t *)malloc(sizeof(fx_msg_t));
    memset(msg, 0x0, sizeof(fx_msg_t));
    msg->msgType = g_UdpSockFd;
    snprintf(msg->msgAddr, sizeof(msg->msgAddr),"%s", ev->ipAddr);
    Fx_strncpy(msg->msgKey, call_id_value_buf, sizeof(msg->msgKey));
    Fx_strncpy(msg->data.msg_buf, p, sizeof(msg->data.msg_buf));
    msg->eid = TRUE;        // 是否为TCP
    msg->event = ev->index; // 数组下标
    FxLog(LOG_LEVEL_INFO, call_id_value_buf, 
          "mesKey:%s <<< RX from TCP %s\n"\
          "========================================\n%s\n\n\n--end msg--\n", 
          call_id_value_buf, msg->msgAddr, msg->data.msg_buf);
    
    PXMSDistributeThreadWithLock(TASK_TYPE_OutMsg,msg->msgKey,0,msg);
    return ;
}

void PXMSTcpRecvData(int fd, int events, void *arg)
{
    tcpEvent_s *ev = (tcpEvent_s*)arg;
    int len;
    char recv_buf[SOCK_BUF_LEN] = {0};

    long now = 0;
    char cmd[1024] = {0};
    
    // receive data
    len = read(fd, recv_buf, SOCK_BUF_LEN);
    if(len > 0)
    {
        now = time(NULL);
        if(ev->last_active == now)
        {
            ev->recv_count++;
            if(ev->recv_count > 100)
            {
                // 每秒超过100次，认为攻击
                // iptables -A INPUT -p tcp -m multiport -s 58.240.254.106 --dport 9991,9992 -j DROP
                // 查看规则信息
                // iptables -L -v --line-number
                // 删除规则
                // iptables -D INPUT 4
                snprintf(cmd, sizeof(cmd), "iptables -A INPUT -p tcp -m multiport -s %.*s --dport 9991,9992 -j DROP", 
                        (int)(strstr(ev->ipAddr,":")-ev->ipAddr), ev->ipAddr);
                my_system(cmd);                
                FxLog(LOG_LEVEL_INFO, "", "[fd=%d] pos[%d], ipAddr[%s] recv count > 100, and cmd:%s.", fd, ev->index, 
                ev->ipAddr, cmd);
                PXMSTcpEventDel(ev);
                return ;
            }
        }
        else
        {
            ev->recv_count = 0;
            ev->last_active = now;
        }

        if (len <= MIN_SIZE)
        {
            //FxLog(LOG_LEVEL_ERROR,PXMS_MODULE_NAME,"recvfrom: packet len[%d] less than min size[%d] drop packet.", len, MIN_SIZE);
            return;
        }

        // 分包处理 获取一次 有可能多个sip存在消息
        PXMSTcpRecvDataDoSend(recv_buf, ev);
#if 0
        PXMSRecvbufGetCallId(recv_buf, &p_call_id_hdr, call_id_value_buf, HDR_BUF_LEN);
        if (!p_call_id_hdr || '\0' == call_id_value_buf[0])
        {
            FxLog(LOG_LEVEL_ERROR,PXMS_MODULE_NAME,"Call-ID: get call id from recvbuf failed, drop packet.");
            return;
        }
   
        msg = (fx_msg_t *)malloc(sizeof(fx_msg_t));
        memset(msg, 0x0, sizeof(fx_msg_t));
        msg->msgType = g_UdpSockFd;
        snprintf(msg->msgAddr, sizeof(msg->msgAddr),"%s", ev->ipAddr);
        Fx_strncpy(msg->msgKey, call_id_value_buf, sizeof(msg->msgKey));
        Fx_strncpy(msg->data.msg_buf, recv_buf, sizeof(msg->data.msg_buf));
        msg->eid = TRUE;        // 是否为TCP
        msg->event = ev->index; // 数组下标
        FxLog(LOG_LEVEL_INFO, call_id_value_buf, 
              "mesKey:%s <<< RX from TCP %s\n"\
              "========================================\n%s\n\n\n--end msg--\n", 
              call_id_value_buf, msg->msgAddr, (char *)recv_buf);
        
        PXMSDistributeThreadWithLock(TASK_TYPE_OutMsg,msg->msgKey,0,msg);
#endif      
    }
    else if(len == 0)
    {        
        now = time(NULL);
        if(ev->last_active == now)
        {
            ev->recv_count++;
            if(ev->recv_count > 100)
            {
                // 每秒超过100次，认为攻击
                // iptables -A INPUT -p tcp -m multiport -s 58.240.254.106 --dport 9991,9992 -j DROP
                //snprintf(cmd, sizeof(cmd), "iptables -A INPUT -p tcp -m multiport -s %.*s --dport 9991,9992 -j DROP", 
                //        (int)(strstr(ev->ipAddr,":")-ev->ipAddr), ev->ipAddr);
                //my_system(cmd);            
                FxLog(LOG_LEVEL_INFO, "", "[fd=%d] pos[%d], ipAddr[%s] read len=0 recv count > 100, and EventDel.", fd, ev->index, ev->ipAddr);
                PXMSTcpEventDel(ev);                
                return ;
            }
        }
        else
        {
            ev->recv_count = 0;        
            ev->last_active = now;
        }
        
        FxLog(LOG_LEVEL_INFO, "", "[fd=%d] pos[%d], ipAddr[%s] read len=0, and retrun.", fd, ev->index, ev->ipAddr);
		return;
	
        //FxLog(LOG_LEVEL_INFO, "", "[fd=%d] pos[%d], closed gracefully.", fd, ev->index);
        //PXMSTcpEventDel(ev);
    }
    else
    {    
        FxLog(LOG_LEVEL_INFO, "", "recv[fd=%d] error[%d]:%s", fd, errno, strerror(errno));
        PXMSTcpEventDel(ev);
    }
}

void PXMSTcpAcceptConn(int fd, int events, void *arg)
{
    struct sockaddr_in sin;
    socklen_t len = sizeof(struct sockaddr_in);
    int nfd, i;
    // accept
    if((nfd = accept(fd, (struct sockaddr*)&sin, &len)) == -1)
    {
        if(errno != EAGAIN && errno != EINTR)
        {
        }
        FxLog(LOG_LEVEL_INFO, "", "%s: accept, error[%d]:%s", __func__, errno, strerror(errno));
        return;
    }
   
    pthread_mutex_lock(&g_TcpSockMutex);
    do
    {
        for(i = 0; i < TCP_MAX_EVENTS; i++)
        {
            if(g_Events[i].status == 0)
            {
                break;
            }
        }
        
        if(i == TCP_MAX_EVENTS)
        {
            FxLog(LOG_LEVEL_INFO, "", "%s:max connection limit[%d].", __func__, TCP_MAX_EVENTS);
            break;
        }
        
        // set nonblocking
        int iret = 0;
        if((iret = fcntl(nfd, F_SETFL, O_NONBLOCK)) < 0)
        {
            FxLog(LOG_LEVEL_INFO, "", "%s: fcntl nonblocking failed:%d", __func__, iret);
            break;
        }
        
        // add a read event for receive data
        PXMSTcpEventInit(&g_Events[i], i, nfd, PXMSTcpRecvData);
        snprintf(g_Events[i].ipAddr, sizeof(g_Events[i].ipAddr), 
                 "%s:%d", inet_ntoa(sin.sin_addr),ntohs(sin.sin_port));
        FxLog(LOG_LEVEL_INFO, "", "new conn[%s:%d][time:%ld], pos[%d]\n", inet_ntoa(sin.sin_addr),
                ntohs(sin.sin_port), g_Events[i].last_active, i); 
    }while(0);   
    pthread_mutex_unlock(&g_TcpSockMutex);
}

int PXMSTcpClientConn(char *serverAddr)
{
    struct sockaddr_in srv_addr;
    int nfd, i, ret;
    char ip[32];
    char port[16];
    char *p;

    nfd = socket(AF_INET, SOCK_STREAM, 0);
    if (nfd < 0)
    {
        if(errno != EAGAIN && errno != EINTR)
        {
        }
        FxLog(LOG_LEVEL_INFO, "", "%s: socket, error[%d]:%s", __func__, errno, strerror(errno));
        return -1;
    }

    memset(&srv_addr, 0, sizeof(srv_addr));

    p=strrchr(serverAddr, ':');
    strcpy(port, p+1);
    snprintf(ip, sizeof(ip), "%.*s",  (int)(p-serverAddr), serverAddr);

    srv_addr.sin_family = AF_INET;
    inet_pton(AF_INET, ip, &srv_addr.sin_addr.s_addr);
    srv_addr.sin_port   = htons(atoi(port));

    /* Connect to Server */
    ret = connect(nfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));
    if (ret < 0)
    {
        FxLog(LOG_LEVEL_INFO, "", "%s: connect %s %s, error[%d]:%s", __func__, ip, port, errno, strerror(errno));
        close(nfd);
        return -1;
    }

    pthread_mutex_lock(&g_TcpSockMutex);
    do
    {
        for(i = 0; i < TCP_MAX_EVENTS; i++)
        {
            if(g_Events[i].status == 0)
            {
                break;
            }
        }
        
        if(i == TCP_MAX_EVENTS)
        {
            FxLog(LOG_LEVEL_INFO, "", "%s:max connection limit[%d].", __func__, TCP_MAX_EVENTS);            
            i = -1;            
            close(nfd);
            break;
        }
        
        // set nonblocking
        if((ret = fcntl(nfd, F_SETFL, O_NONBLOCK)) < 0)
        {
            FxLog(LOG_LEVEL_INFO, "", "%s: fcntl nonblocking failed:%d", __func__, ret);
            i = -1;            
            close(nfd);
            break;
        }
        
        // add a read event for receive data
        PXMSTcpEventInit(&g_Events[i], i, nfd, PXMSTcpRecvData);
        snprintf(g_Events[i].ipAddr, sizeof(g_Events[i].ipAddr), 
                 "%s:%d", inet_ntoa(srv_addr.sin_addr),ntohs(srv_addr.sin_port));
        FxLog(LOG_LEVEL_INFO, "", "new conn[%s][time:%ld], pos[%d]\n", g_Events[i].ipAddr, g_Events[i].last_active, i); 
    }while(0);   
    pthread_mutex_unlock(&g_TcpSockMutex);
    return i;
}

int PXMSTcpSocketEpollInit(int *sockfd, int *epfd)
{
    int rc = -1;
    int opt = SO_REUSEADDR;
    socklen_t opt_len = 0;
    int recv_size = 0;
    int send_size = 0;
    struct sockaddr_in local_addr;
    struct epoll_event ev = {0};
    PXMSCoreData *pCoreData = PXMSCoreDataGet();

    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (-1 == *sockfd)
    {
        //EMI_PRINT("[Error]\tsocket: %s.\n", strerror(errno));
        return -1;
    }

    //rc = fcntl(*sockfd, F_SETFL, fcntl(*sockfd, F_GETFD, 0) | O_NONBLOCK);
    //TRACE_("set nonblock rc = %d\n", rc);
    setsockopt(*sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    getsockopt(*sockfd, SOL_SOCKET, SO_RCVBUF, &recv_size, &opt_len);
    getsockopt(*sockfd, SOL_SOCKET, SO_SNDBUF, &send_size, &opt_len);
    //TRACE_("recv_size = %d\n", recv_size);
    //TRACE_("send_size = %d\n", send_size);
    recv_size = 10 * 1024 * 1024;
    send_size = 10 * 1024 * 1024;
    setsockopt(*sockfd, SOL_SOCKET, SO_RCVBUF, &recv_size, sizeof(recv_size));
    getsockopt(*sockfd, SOL_SOCKET, SO_RCVBUF, &recv_size, &opt_len);
    setsockopt(*sockfd, SOL_SOCKET, SO_SNDBUF, &send_size, sizeof(send_size));
    getsockopt(*sockfd, SOL_SOCKET, SO_SNDBUF, &send_size, &opt_len);
    //TRACE_("recv_size = %d\n", recv_size);
    //TRACE_("send_size = %d\n", send_size);
   
    memset(&local_addr, 0, sizeof(struct sockaddr_in));
    local_addr.sin_family = AF_INET;
    //local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    local_addr.sin_port = htons(pCoreData->bootcfg->PXMSPort);   
    inet_aton("0.0.0.0", &(local_addr.sin_addr));
    
    if (-1 == bind(*sockfd, (struct sockaddr *)&local_addr, sizeof(local_addr)))
    {
        //EMI_PRINT("[Error]\tbind: %s.\n", strerror(errno));
        close(*sockfd);
        return -1;
    }

    //listen  
    if( -1 == listen(*sockfd, 64))  
    {  
        //CAPModLog(LOG_LEVEL_ERROR, "[Error]\t tbind: %s.\n",strerror(errno));
        close(*sockfd);
        return -1;  
    }


    *epfd = epoll_create(TCP_MAX_EVENTS);
    if (*epfd < 0)
    {
        //EMI_PRINT("[Error]\tepoll_create: %s.\n", strerror(errno));
        close(*sockfd);
        return -1;
    }

    return 0;
}

void PXMSTcpRecvEventHandle(int sockfd, struct epoll_event *events, int nfds)
{
    int n = 0;
    tcpEvent_s *ev = NULL;
    for (n = 0; n < nfds; ++n)
    {
        ev = (tcpEvent_s*)events[n].data.ptr;

        //FxLog(LOG_LEVEL_INFO, "", "%s: n:%d %d %d", __func__, n, events[n].events, ev->events);

        if((events[n].events&EPOLLIN)&&(ev->events&EPOLLIN))  // read event
        {
            ev->call_back(ev->fd, events[n].events, ev->arg);
        }
        if((events[n].events&EPOLLOUT)&&(ev->events&EPOLLOUT)) // write event
        {
            ev->call_back(ev->fd, events[n].events, ev->arg);
        }
    }
}

static void *PXMSTcpSocketThread(void *para)
{
    int sockfd = -1;
    int epfd = -1;
    struct epoll_event events[TCP_MAX_EVENTS+1] = {{0}};
    int nfds = 0;
    long now;
    int checkPos = 0, i = 0;

    pthread_detach(pthread_self());
    if (-1 == PXMSTcpSocketEpollInit(&sockfd, &epfd))
    {
        return ;
    }

    g_EpollFd = epfd;
    g_TcpSockFd = sockfd;
    PXMSTcpEventInit(&g_Events[TCP_MAX_EVENTS], TCP_MAX_EVENTS, sockfd, &PXMSTcpAcceptConn);
    
    for (;;)
    {
        now = time(NULL);
        for(i = 0; i < 64; i++, checkPos++)                                // doesn't check listen fd
        {
            if(checkPos == TCP_MAX_EVENTS) checkPos = 0;                   // recycle
            if(g_Events[checkPos].status != 1) continue;
            if(now - g_Events[checkPos].last_active >= TCP_KEEPALIVE_TIME) // 600s timeout
            {
                close(g_Events[checkPos].fd);
                FxLog(LOG_LEVEL_INFO, "","[fd=%d] timeout[%ld--%ld].\n", g_Events[checkPos].fd, g_Events[checkPos].last_active, now);
                PXMSTcpEventDel(&g_Events[checkPos]);
            }
        }
        
        nfds = epoll_wait(epfd, events, TCP_MAX_EVENTS, 1000);
        if (nfds > 0)
        {
            PXMSTcpRecvEventHandle(sockfd, events, nfds);
        }
    }

    close(epfd);
    close(sockfd);
}

int PXMSTcpSendTcpMsg(int index, char *buf, int len)
{
    tcpEvent_s *ev = &g_Events[index];
    if(ev->status == 1)
    {    
        ev->send_buf = (char *)malloc(len+1);
        strcpy(ev->send_buf, buf);
        PXMSTcpEventAdd(EPOLLOUT, ev);
        return 0;
    }
    else
    {
        return -1;
    }
}

int PXMSCoreInit(Fxboot *bootcfg, long index)
{
    int ret = 0;

    FxLog( LOG_LEVEL_INFO, PXMS_MODULE_NAME,
           "PXMSManager started, index:[%ld], LogLevel:[%d] PXMSPort:%d",
           index, (int)bootcfg->LogLevel, bootcfg->PXMSPort);
  
    // init cfg
    Fx_gethostname(bootcfg->hostname,BOOT_DB_HOST_SIZE);
    bootcfg->pIndex = index;

    //9999 暂时起多个服务时，将PXMSPort+进程序号，后续查询数据库表
    bootcfg->PXMSPort = bootcfg->PXMSPort+index;

    /* Timer init 
    ret = BaseTimerinit(100);
    if (0 != ret)
    {
        FxLog(LOG_LEVEL_ERROR, PXMS_MODULE_NAME, "Timerinit failed, ret=%d.",ret);
        exit(-1);
    }
    */

    /* Redis init */
    //fxRedisInit(bootcfg->redis_host,bootcfg->redis_user, bootcfg->redis_pass, bootcfg->redis_port);

    // init hash table
    InitPXMSThreadInfoHashTable();
    InitPXMSIpPortThreadInfoHashTable();
    
    // int pool
    PXMSCoreDataPoolInit(bootcfg);

    // start thread shedule
    ret = pthread_create(&gPXMSCoreData->distributeSheduleThreadId, NULL, &PXMSDistributeThreadShedule, NULL);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, PXMS_MODULE_NAME, "pthread_create PXMSDistributeThreadShedule error!");
        exit(-1);
    }
    
    // int thread pool
    ret = PXMS_thread_pool_init((void *)&PXMSThreadRuningMain, (void *)&PXMSThreadRuningFree);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, PXMS_MODULE_NAME, "call_record_upload_thread_pool_init error!");
        exit(-1);
    }   

    // start thread for UDP socket
    ret = pthread_create(&gPXMSCoreData->socketThreadId, NULL, &PXMSSocketThread, NULL);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, PXMS_MODULE_NAME, "pthread_create PXMSDistributeThreadShedule error!");
        exit(-1);
    }

    // start thread for TCP socket
    ret = pthread_create(&gPXMSCoreData->tcpSocketThreadId, NULL, &PXMSTcpSocketThread, NULL);
    if (ret != 0){
        FxLog( LOG_LEVEL_ERROR, PXMS_MODULE_NAME, "pthread_create PXMSDistributeThreadShedule error!");
        exit(-1);
    }

    return 0;
}

