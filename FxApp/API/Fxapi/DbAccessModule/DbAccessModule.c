/*
 *  Database Access module Main Routine
 */
#include <unistd.h>
#include <syslog.h>
#include <pthread.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/file.h>
#include <errno.h>
#include <getopt.h>

#include "DbAccessThread.h"
#include "DbAccessEncapsulation.h"


#define DB_ACCESS_MODULE_TASK_NAME  "DbAccessModule"
char *pid_file = "/var/run/DbAccessModule.pid";
static char g_config_path[1024] = {0};

pthread_mutex_t g_mutex_db;
static BOOL atm_bExit=FALSE;

static void atm_exit_notify(int signo) 
{   
    atm_bExit = TRUE;
} 

static int single_instance(const char *pid_file)
{    
    int pfile = open(pid_file, O_CREAT | O_RDWR, 0666);
    int rc = flock(pfile, LOCK_EX | LOCK_NB);
    if (rc)
    {
        if (EWOULDBLOCK == errno)
        {
            return 1; // another instance is running
        }
    }
    else
    {
        return 0;
    }
    return 0;
}

static int parseargs(int argc, char** argv)
{
    const char* short_options = "p:";
    struct option long_options[] = 
    {
        { "path", 0, NULL, 'p'},
        { 0, 0, 0, 0}
    };

    char c;
    while ((c = getopt_long(argc, argv, short_options, long_options, NULL)) != -1)
    {
        switch (c)
        {
            case 'p':
                snprintf(g_config_path, 1024, "%s", optarg);
                break;
            default:
                break;
        }
    }
    return 0;
}


int main(int argc, char **argv)
{
    int ret, i;
    Fxboot *bootcfg = NULL;
    DB_ACCESS_THREAD_DATA *threadData;
    pthread_mutex_init(&g_mutex_db, NULL);

    signal(SIGHUP, SIG_IGN);
    signal(SIGUSR1, SIG_IGN);
    signal(SIGUSR2, SIG_IGN);
    signal(SIGINT, atm_exit_notify);
    signal(SIGTERM, atm_exit_notify);

    openlog(DB_ACCESS_MODULE_TASK_NAME, LOG_PID|LOG_CONS, LOG_USER);

    snprintf(g_config_path, 1024, "%s", FX_BOOT_CFG_FILE);

    if(single_instance(pid_file))
    {
        syslog(LOG_ERR, "another DbAccessModule is running!");
        exit(0);
    }
    parseargs(argc, argv);
    bootcfg = ReadFxboot(g_config_path);
    if(NULL == bootcfg)
    {
        syslog(LOG_ALERT, "Failed to parse config file(%s)\n", FX_BOOT_CFG_FILE);
        exit(-1);
    }

    ret = FxDev_log_init(FX_LOG_CONF_FILE, bootcfg->LogLevel);
    if(ret != 0)
    {   
        syslog(LOG_ALERT, "FxDev_log_init failed, ret=%d, file=%s, LogLevel: %d",
               ret, FX_LOG_CONF_FILE, bootcfg->LogLevel);
        exit(-1);
    }

    FxDev_sys_log(LOG_LEVEL_INFO, DB_ACCESS_MODULE_TASK_NAME,
                "DbAccessModule process started, LogLevel: %d", (int)bootcfg->LogLevel);
    
    DbAccessThreadDataInit();

    DbAccessServerMutexInit();

    for(i = 0;i < DB_ACCESS_THREAD_MAX_NUM; i++)
    {
        DbAccessGetThreadData(i, &threadData);
        threadData->index = i;
        threadData->bootcfg = bootcfg;
        ret = pthread_create(&(threadData->ThreadId), NULL, &StartDatabaseAccessThread, (void*)threadData);
        usleep(100000);
    }

    while(1)
    {
        sleep(1);
        if(atm_bExit)
        {
            FxDev_sys_log(LOG_LEVEL_INFO, DB_ACCESS_MODULE_TASK_NAME,
                        "EmicCc DbAccessModule exiting ......");
            exit(0);
        }
    }

    return ret;
}

