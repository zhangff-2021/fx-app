#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <syslog.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <pthread.h>
#include <json-c/json.h>
#include "monitor_module.h"
#include "ConfigApi.h"
#include "Fxapi_version.h"
#include "LogApi.h"

#define FX_PID_FILE_NAME    "/usr/local/FxDev/var/run/monitor.pid"
#define FX_VERSION_FILE     "/usr/local/FxDev/var/run/FxDev_version"
#define VALGRIND_DEBUG  0

Fxboot *g_bootcfg =   NULL;

static BOOL bExit = FALSE;

static BOOL process_running(char *pid_file, char *pname);
static void exit_notify(int signo);
static void daemon_init(void);


static void exit_notify(int signo)
{
    bExit = TRUE;
    signal(SIGTERM, exit_notify);
}
static void daemon_init(void)
{
    pid_t   pid;

    pid = fork();
    if(pid != 0)
        exit(0);

    setsid();
    signal(SIGHUP,SIG_IGN);

    pid = fork();
    if(pid != 0)
        exit(0);
}

int main(int argc, char *argv[])
{
    FILE           *fp                                                 = NULL;
    int             ret                                                = 0;
    pid_t           pid                                                = 0;
	pthread_t       tid1;
    int             err;
    char            host_name[128]                                     = {0};  

    if(process_running(FX_PID_FILE_NAME, "FxDev"))
    {
        printf("Another monitor is running .... \n");
        exit(0);
    }

    daemon_init();

    signal(SIGHUP, SIG_IGN);
    signal(SIGUSR1, SIG_IGN);
    signal(SIGUSR2, SIG_IGN);
    signal(SIGTERM, exit_notify);
    
    openlog("EmicMonitor", LOG_PID|LOG_CONS, LOG_USER);

    pid = getpid();
    fp = fopen(FX_PID_FILE_NAME, "w");
    if(fp)
    {
        fprintf(fp, "%d", pid);
        fclose(fp);
    }

    syslog(LOG_INFO, "EmicallCr monitor daemon started.\n");
    
    g_bootcfg = ReadFxboot(FX_BOOT_CFG_FILE);
    if(NULL == g_bootcfg)
    {
        syslog(LOG_ALERT, "Failed to parse config file(%s)\n", FX_BOOT_CFG_FILE);
        exit(-1);
    }
    
    ret = FxDev_log_init(FX_LOG_CONF_FILE, g_bootcfg->LogLevel);
    if(ret != 0)
    {
        syslog(LOG_ALERT, "FxDev_log_init failed, ret=%d, file=%s, LogLevel: %d",
                ret, FX_LOG_CONF_FILE, g_bootcfg->LogLevel);
        exit(-1);
    }
    
    Fx_gethostname(host_name, 128);

    FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME,
                    "\n+-----------------------------------------"
                    "\n|    EmicallCr monitor daemon started"
                    "\n|    Version: %d.%d.%d.%d, LogLevel: %d"
                    "\n|    Host Name : %s"
                    "\n+-----------------------------------------",
                    FX_MAJOR_VERSION,
                    FX_SUB_VERSION,
                    FX_MINOR_VERSION,
                    FX_SVN_REVISION,
                    (int)g_bootcfg->LogLevel, host_name);

    chmod(FX_SYS_DEBUG_LOG, 0777);
    chmod(FX_SYS_LOG_FILE, 0777);

	err = pthread_create(&tid1, NULL, thr_recv_command, NULL); 

    if (CC_PLATFORM_CR == g_bootcfg->CcPlatform)
    {
        StartCRModule();
    }
    else if(CC_PLATFORM_CM == g_bootcfg->CcPlatform)
    {
        //StartCMModule();
    }

    while(TRUE)
    {
        if(bExit)
        {
            if (CC_PLATFORM_CR == g_bootcfg->CcPlatform)
            {
                StopCRModule();
            }
            else if (CC_PLATFORM_CM == g_bootcfg->CcPlatform)
            {
                StopCMModule();
            }

            FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "EmicallCr monitor exiting ......\n\n");
            FxFree(g_bootcfg);
            unlink(FX_PID_FILE_NAME);
            exit(0);
        }

        if (CC_PLATFORM_CR == g_bootcfg->CcPlatform)
        {
            WatchCRModule();
        }
        else if (CC_PLATFORM_CM == g_bootcfg->CcPlatform)
        {
            //WatchCMModule();
        }

        sleep(1);
    }
}



