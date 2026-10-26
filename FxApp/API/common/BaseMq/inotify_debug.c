#include <errno.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/inotify.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "inotify_debug.h"

#define MONITORED_EVENT IN_CLOSE

static sInodifyHandler gInotifyHandler;

void initMonitorPaths(sMonitorPaths *mPath)
{
    memset(mPath, 0, sizeof(*mPath));
    pthread_mutex_init(&mPath->mutex, NULL);
    return;
}

/* create monitor file automatically if it isn't exist. */
int inotifyAddWatch(const char *addPath, pPrintCallBackFunc printFunc, void *printArg)
{
    sWatchPath *pWch= NULL;
    sInodifyHandler *handler = &gInotifyHandler;
    sMonitorPaths *mPath = NULL;
    int fd = 0;
    int tryCnt = 5;

    if (addPath == NULL)
        return -1;

    if (access(addPath, F_OK) && 
        (fd = open(addPath, O_RDWR | O_CREAT, 0666)) == -1)
    {
        INOTIFY_PRINT("create %s fail, error:%s\n", addPath, strerror(errno));
        return -1;
    }
    if (fd > 0)
        close(fd);

    /* wait inotify handle ready */
    while (tryCnt-- > 0 && handler->ready == FALSE)
        usleep(100);
    if (tryCnt <= 0)
    {
        INOTIFY_PRINT("wait inotify handler ready, timeout!\n");
        return -1;
    }
    
    mPath = handler->mPath;
    /* check watched num */
    if (mPath->pathNum >= INOTIFY_MAX_MONITOR_FILES)
    {
        INOTIFY_PRINT("watched files reached max %d, cann't add more!\n", INOTIFY_MAX_MONITOR_FILES);
        return -1;
    }

    if ((pWch = INOTIFY_MALLOC(sizeof(*pWch))) == NULL)
    {
        INOTIFY_PRINT("fatal error, malloc fail\n");
        return -1;
    }
    strncpy(pWch->path, addPath, INOTIFY_LEGNTH_OF_WATCHED_FILE);
    if ((pWch->wFd = inotify_add_watch(handler->fd, pWch->path, MONITORED_EVENT)) == -1)
    {
        INOTIFY_PRINT("inotify add watch fail:%s, fd=%d\n", strerror(errno), handler->fd);
        return -1;
    }
    pWch->printCallbackFunc = printFunc;
    pWch->printArg = printArg;
    mPath->path[mPath->pathNum++] = pWch;
    return 0;
}

static void swap_watch(sWatchPath *watchBuf[], int pos1, int pos2)
{
    sWatchPath *temp;
    if (pos1 == pos2)
        return;
        
    temp = watchBuf[pos1];
    watchBuf[pos1] = watchBuf[pos2];
    watchBuf[pos2] = temp;
}

int inotifyRemoveWatch(const char *path)
{
    sWatchPath *pWch= NULL;
    sMonitorPaths *mPath = NULL;
    sInodifyHandler *handler = &gInotifyHandler;
    int i = 0;
    int last = 0;
    
    if (path == NULL)
        return -1;

    mPath = handler->mPath;
    for (i = 0; i < mPath->pathNum; i++)
    {
        pWch = mPath->path[i];
        if (strncmp(path, pWch->path, INOTIFY_LEGNTH_OF_WATCHED_FILE) != 0)
            continue;        

        pthread_mutex_lock(&mPath->mutex);
        if (inotify_rm_watch(handler->fd, pWch->wFd) == -1)
        {
            pthread_mutex_unlock(&mPath->mutex);
            return -1;
        }
        last = mPath->pathNum - 1;
        swap_watch(mPath->path, i, last);
        INOTIFY_FREE(pWch);
        --mPath->pathNum;
        pthread_mutex_unlock(&mPath->mutex);
        break;            
    }
    return 0;
}

void initInotifyHandler(int fd, sMonitorPaths *mPath)
{
    gInotifyHandler.fd = fd;
    gInotifyHandler.mPath = mPath;
    gInotifyHandler.ready = TRUE;
    return;
}

static int executeWatch(int fd, int wd, sMonitorPaths *mPath)
{
    int i = 0;
    sWatchPath *pWch = NULL;
    int newWd = 0;

    pthread_mutex_lock(&mPath->mutex);
    for (i = 0; i < mPath->pathNum; i++)
    {
        pWch = mPath->path[i];
        if (pWch->wFd == wd)
        {
            //INOTIFY_PRINT("%s changed\n", pWch->path);
            if (pWch->printCallbackFunc)
            {
                //block event during the event-processing of monitored file.
                inotify_rm_watch(fd, wd);
                pWch->printCallbackFunc(pWch->printArg);
                if ((newWd = inotify_add_watch(fd, pWch->path, MONITORED_EVENT)) != -1)
                    pWch->wFd = newWd;
                else        
                    INOTIFY_PRINT("inotify add watch(%s) fail:%s\n", strerror(errno), pWch->path);
            }
        }
    }
    pthread_mutex_unlock(&mPath->mutex);
    return 0;
}

int handlerEvents(void)
{
    sInodifyHandler *handler = &gInotifyHandler;
    int fd = handler->fd;
    sMonitorPaths *mPath = handler->mPath;
    /* Some systems cannot read integer variables if they are not
      properly aligned. On other systems, incorrect alignment may
      decrease performance. Hence, the buffer used for reading from
      the inotify file descriptor should have the same alignment as
      struct inotify_event. */

    char buf[4096]
        __attribute__ ((aligned(__alignof__(struct inotify_event))));
    const struct inotify_event *event = NULL;
    ssize_t len;
    char *ptr;
    int tryCnt = 3;
    
    for (;;)
    {
        len = read(fd, buf, sizeof(buf));
        if (len == -1)
        {
            if (errno == EAGAIN && tryCnt-- > 0)
            {
                usleep(500);
                continue;
            }
            else
            {
                //INOTIFY_PRINT("read error\n");
                break;
            }
        }
        
        for (ptr = buf; ptr < buf + len; ptr += sizeof(struct inotify_event) + event->len)
        {
            event = (const struct inotify_event *) ptr;
            if (event->mask & MONITORED_EVENT)
                executeWatch(fd, event->wd, mPath);
        }
    }
    return 0;   
}

static void inotifyCleanUp(void *arg)
{
    sMonitorPaths *mPtr = (sMonitorPaths *)arg;
    sWatchPath * pWch = NULL;
    int i = 0;

    for (i = 0; i < mPtr->pathNum; i++)
    {
        pWch = mPtr->path[i];
        INOTIFY_FREE_PTR(pWch);
    }
    pthread_mutex_destroy(&mPtr->mutex);
}

void *inotifyManagerThr(void *arg)
{
    int iFd = 0;
    sMonitorPaths mPath;
    struct pollfd fds;
    nfds_t nfds = 1;
    int pollNum = 0;
    int execute = TRUE;

    //pthread_detach(pthread_self());
    iFd = inotify_init1(IN_NONBLOCK);
    if (iFd == -1)
    {
        INOTIFY_PRINT("inotify init fail");
        pthread_exit(NULL);
    }
    
    initMonitorPaths(&mPath);
    initInotifyHandler(iFd, &mPath);
    
    fds.fd = iFd;
    fds.events = POLLIN;
    
    pthread_cleanup_push(inotifyCleanUp, &mPath);
    while (1)
    {
        pollNum = poll(&fds, nfds, -1);
        if (pollNum == -1)
        {
            if (errno == EINTR)
                continue;
            INOTIFY_PRINT("poll error\n");
            pthread_exit(NULL);;
        }
        
       if (pollNum > 0)
       {
           if (fds.revents & POLLIN)
               handlerEvents();
       }
    }
    pthread_cleanup_pop(execute);
    return NULL;
}

int openInotifyModule(sInotifyInfo *thrInfo)
{
    int ret = 0;
    
    ret = pthread_create(&thrInfo->thread, NULL, inotifyManagerThr, NULL);
    if (ret)
    {
        INOTIFY_PRINT("create thread fail, ret=%d\n", ret);
        return -1;
    }
    
    return ret;
}

