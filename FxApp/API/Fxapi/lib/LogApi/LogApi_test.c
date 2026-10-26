#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "FXLogApi.h"

extern zlog_category_t *account_category;
extern zlog_category_t *FxDev_sys_category;

int main(int argc, char **argv)
{
    if(argc != 2)
    {
        printf("Useage : \n\tFX_log_test log_config_path\n");
        return -1;
    }
    
    char conf[256];
    char c;
    snprintf(conf, sizeof(conf), "%s", argv[1]);    
	printf("conf: %s\n", conf);
	
    int ret = FxDev_log_init(conf, 0);
    if(ret)
    {
        printf("FxDev_log_init() error %d\n", ret);
        return -1;
    }
    printf("Log account and system category \n");
    while(1)
    {
        emi_account_log(LOG_LEVEL_DEBUG, "accid: 1", "account debug log.");
        emi_account_log(LOG_LEVEL_INFO, "accid: 1", "account info log.");
        emi_account_log(LOG_LEVEL_WARN, "accid: 1", "account warning log.");
        emi_account_log(LOG_LEVEL_ERROR, "accid: 1", "account error log.");
		emi_account_log(LOG_LEVEL_FATAL, "accid: 1", "account fatal log.");

        FxDev_sys_log(LOG_LEVEL_DEBUG, "test", "system debug log.");
        FxDev_sys_log(LOG_LEVEL_INFO, "test", "system info log.");
        FxDev_sys_log(LOG_LEVEL_WARN, "test", "system warning log.");
        FxDev_sys_log(LOG_LEVEL_ERROR, "test", "system error log.");
		
		emi_app_log(LOG_LEVEL_INFO, "appid: 123456", "app info log.");
		
		emi_enterp_log(LOG_LEVEL_INFO, "eid: 8032", "enterprise info log.");
		
		emi_account_log(LOG_LEVEL_INFO, "accid: x86", "enterprise info log.");
		
		FxDev_database_log(LOG_LEVEL_INFO, "database info log.");
		
		FxDev_call_log(LOG_LEVEL_INFO, "callid: 0x456789", "call info log.");
		
		emi_pbxapi_log(LOG_LEVEL_INFO, "module: test", "pbxapi info log");

        sleep(1);
    }

    emas_log_fini();

    return 0;
}
