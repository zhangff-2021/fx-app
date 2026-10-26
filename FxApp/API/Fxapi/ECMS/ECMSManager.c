
#include <syslog.h>
#include <pthread.h>
#include <signal.h>
#include "FxapiBaseDefinition.h"
#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "ECMSCore.h"

static BOOL ECMS_bExit=FALSE;
static void ECMS_exit_notify(int signo)
{
    ECMS_bExit = TRUE;
    signal(SIGTERM, ECMS_exit_notify);
}

static int parseHostname()
{
    int p_index = 0;
    char hostname[256] = {0};
    Fx_gethostname(hostname,256); 
    
    char *p = strstr(hostname,"-");
    if( NULL != p )
    {
        int len = strlen(hostname);
        int i = 1;
        while( hostname[len - i] >= '0' && hostname[len - i] <= '9' )
        {
            i++;
            if( i >= len)
            {
                break;
            }
        }
    
        if( '-' == hostname[len - i] && i >= 2 )
        {
            p_index = FxAtoi( &hostname[len - i + 1] );
        }
    }

    process_index = p_index;
    return p_index;
}

int main(int argc, char *argv[])
{
    int ret = 0;
    long pool_index = -1;
    Fxboot *bootcfg = NULL;
    
    signal(SIGHUP, SIG_IGN);
    signal(SIGUSR1, SIG_IGN);
    signal(SIGUSR2, SIG_IGN);
    signal(SIGTERM, ECMS_exit_notify);

    openlog(CAP_MODULE_NAME, LOG_PID|LOG_CONS, LOG_USER);
    if (argc > 1)
    {
        pool_index = FxAtol(argv[1]);
        if (pool_index < 0)
            pool_index = 0;
    }
    else
    {
        pool_index = parseHostname();
    }

    process_index = pool_index;
    FX_strncpy(moduleName, ECMS_MODULE_NAME, 16);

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

    ret = ECMSCoreInit(bootcfg, pool_index);
    if (0 != ret)
    {
        exit(-1);
    }

    while (TRUE)
    {
        sleep(1);
        if (ECMS_bExit)
        {
            FxFree(bootcfg);
            exit(0);
        }
    }

    return 0;
}

