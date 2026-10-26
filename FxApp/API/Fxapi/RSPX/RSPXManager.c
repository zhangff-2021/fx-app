
#include <syslog.h>
#include <pthread.h>
#include <signal.h>
#include "FxapiBaseDefinition.h"
#include "LogApi.h"
#include "ConfigApi.h"
#include "RSPXCore.h"

static BOOL RSPX_bExit=FALSE;
static void RSPX_exit_notify(int signo)
{
    RSPX_bExit = TRUE;
    signal(SIGTERM, RSPX_exit_notify);
}

int main(int argc, char *argv[])
{
    int ret = 0;
    long pool_index = -1;
    Fxboot *bootcfg = NULL;
    
    signal(SIGHUP, SIG_IGN);
    signal(SIGUSR1, SIG_IGN);
    signal(SIGUSR2, SIG_IGN);
    signal(SIGTERM, RSPX_exit_notify);

    openlog(RSPX_MODULE_NAME, LOG_PID|LOG_CONS, LOG_USER);
    if (argc > 1)
    {
        pool_index = FxAtol(argv[1]);
        if (pool_index < 0)
            pool_index = 0;
    }

    process_index = pool_index;
    FX_strncpy(moduleName, RSPX_MODULE_NAME, 16);

    bootcfg = ReadFxboot(FX_BOOT_CFG_FILE);
    if (NULL == bootcfg)
    {
        syslog(LOG_ALERT, "Failed to parse config file:[%s]\n", FX_BOOT_CFG_FILE);
        exit(-1);
    }

    ret = FxDev_log_init(FX_LOG_CONF_FILE, bootcfg->LogLevel);
    if (0 != ret)
    {
        syslog(LOG_ALERT,
                "FxDev_log_init failed, ret:[%d], file:[%s], LogLevel:[%d]",
                ret, FX_LOG_CONF_FILE, bootcfg->LogLevel);
        exit(-1);
    }

    ret = RSPXCoreInit(bootcfg, pool_index);
    if (0 != ret)
    {
        exit(-1);
    }

    while (TRUE)
    {
        sleep(1);
        if (RSPX_bExit)
        {
            FxFree(bootcfg);
            exit(0);
        }
    }

    return 0;
}

