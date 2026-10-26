#ifndef __INOTIFY_DEBUG_H__
#define __INOTIFY_DEBUG_H__

#include <pthread.h>
#include <syslog.h>


#define INOTIFY_MAX_MONITOR_FILES 32
#define INOTIFY_LEGNTH_OF_WATCHED_FILE 128
#define INOTIFY_FREE_PTR(x) {if (x) {free(x); x = NULL;}}

#define INOTIFY_MALLOC(x) malloc(x)
#define INOTIFY_FREE(x) if (x) {free(x); x = NULL;}

#ifdef MQLIB_SYSLOG_DEBUG
    #define INOTIFY_PRINT(fmt, ...) syslog(LOG_ERR, fmt, ##__VA_ARGS__)
#else
    #define INOTIFY_PRINT(fmt, ...) printf("[%s:%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#endif

#ifndef BOOL
#define BOOL int
#endif

#ifndef TRUE
#define TRUE    1
#endif

#ifndef FALSE
#define FALSE   0
#endif

#define INOTIFY_DEBUG_DIR "/tmp/inotify_debug"


typedef struct {
    pthread_t thread;
} sInotifyInfo;

typedef struct {
    char path[INOTIFY_LEGNTH_OF_WATCHED_FILE];
    int wFd;
    int (*printCallbackFunc)(void *arg);
    void *printArg;
} sWatchPath;

typedef struct {
    sWatchPath *path[INOTIFY_MAX_MONITOR_FILES];
    int pathNum;
    pthread_mutex_t mutex;
} sMonitorPaths;

typedef struct {
    int fd;
    sMonitorPaths *mPath;
    BOOL ready;
} sInodifyHandler;

typedef int (*pPrintCallBackFunc)(void *arg);

int inotifyAddWatch(const char *addPath, pPrintCallBackFunc printFunc, void *printArg);
int inotifyRemoveWatch(const char *path);
int openInotifyModule(sInotifyInfo *thrInfo);
#endif
