
#include "ConfigApi.h"

static int format(char *src, char **key, char **value)
{
    char *savePtr = NULL;
    if(!src)
    {
        return -1;
    }
    str_cut_space(src, src, '=', 128);
    if((*key = strtok_r(src, "=", &savePtr)) == NULL)
    {
        return -1;
    }
    if((*value = strtok_r(NULL, "=", &savePtr)) == NULL)
    {
        return -1;
    }
    return 0;
}

static int ReadFxEnvboot(Fxboot *bootcfg)
{
    char *fxDomainId = getenv("FX_DOMAIN_ID");
    if (NULL != fxDomainId)
    {
        bootcfg->areaId = atoi(fxDomainId);
    }

    char *logLevel = getenv("LOG_LEVEL");
    if (NULL != logLevel)
    {
        if (!strcasecmp(logLevel, "Trace"))
        {
            bootcfg->LogLevel = LOG_LEVEL_TRACE;
        }
        else if (!strcasecmp(logLevel, "Debug"))
        {
            bootcfg->LogLevel = LOG_LEVEL_DEBUG;
        }
        else if (!strcasecmp(logLevel, "Info"))
        {
            bootcfg->LogLevel = LOG_LEVEL_INFO;
        }
        else if (!strcasecmp(logLevel, "Notice"))
        {
            bootcfg->LogLevel = LOG_LEVEL_NOTICE;
        }
        else if (!strcasecmp(logLevel, "Warning"))
        {
            bootcfg->LogLevel = LOG_LEVEL_WARN;
        }
        else if (!strcasecmp(logLevel, "Error"))
        {
            bootcfg->LogLevel = LOG_LEVEL_ERROR;
        }
        else if (!strcasecmp(logLevel, "Fatal"))
        {
            bootcfg->LogLevel = LOG_LEVEL_FATAL;
        }
    }

    char *DbHost = getenv("DB_HOST");
    if (NULL != DbHost)
    {
        Fx_strncpy(bootcfg->Db_host, DbHost, BOOT_DB_HOST_SIZE);
    }
    char *DbPort = getenv("DB_PORT");
    if (NULL != DbPort)
    {
        bootcfg->Db_port = atoi(DbPort);
    }
    char *DbUser = getenv("DB_USER");
    if (NULL != DbUser)
    {
        Fx_strncpy(bootcfg->Db_user, DbUser, BOOT_DB_USER_SIZE);
    }
    char *DbPass = getenv("DB_PASS");
    if (NULL != DbPass)
    {
        Fx_strncpy(bootcfg->Db_pass, DbPass, BOOT_DB_PASS_SIZE);
    }

    char *RedisHost = getenv("REDIS_HOST");
    if (NULL != RedisHost)
    {
        Fx_strncpy(bootcfg->redis_host, RedisHost, BOOT_DB_HOST_SIZE);
    }    
    char *RedisPort = getenv("REDIS_PORT");
    if (NULL != RedisPort)
    {
        bootcfg->redis_port = atoi(RedisPort);
    }  
    char *RedisUser = getenv("REDIS_USER");
    if (NULL != RedisUser)
    {
        Fx_strncpy(bootcfg->redis_user, RedisUser, BOOT_DB_USER_SIZE);
    }
    char *RedisPass = getenv("REDIS_PASS");
    if (NULL != RedisPass)
    {
        Fx_strncpy(bootcfg->redis_pass, RedisPass, BOOT_DB_PASS_SIZE);
    }

    char *RebbitMqHost = getenv("RMQ_HOST");
    if (NULL != RebbitMqHost)
    {
        Fx_strncpy(bootcfg->Rb_Mq_host, RebbitMqHost, BOOT_RB_MQ_HOST_SIZE);
    }
    char *RebbitMqPort = getenv("RMQ_PORT");
    if (NULL != RebbitMqPort)
    {
        bootcfg->Rb_Mq_port = atoi(RebbitMqPort);
    }
    char *RebbitMqUser = getenv("RMQ_USER");
    if (NULL != RebbitMqUser)
    {
        Fx_strncpy(bootcfg->Rb_Mq_user, RebbitMqUser, BOOT_RB_MQ_USER_SIZE);
    }
    char *RebbitMqPass = getenv("RMQ_PASS");
    if (NULL != RebbitMqPass)
    {
        Fx_strncpy(bootcfg->Rb_Mq_pass, RebbitMqPass, BOOT_RB_MQ_PASS_SIZE);
    }

    char *pxmsPubIp = getenv("PXMS_PUB_IP");
    if (NULL != pxmsPubIp)
    {
        Fx_strncpy(bootcfg->PXMSPubIP, pxmsPubIp, BOOT_RB_MQ_USER_SIZE);
    }
    
    char *pxmsPvtIp = getenv("PXMS_PVT_IP");
    if (NULL != pxmsPvtIp)
    {
        Fx_strncpy(bootcfg->PXMSPvtIP, pxmsPvtIp, BOOT_RB_MQ_USER_SIZE);
    }

    char *pxmsPvtPort = getenv("PXMS_PVT_PORT");
    if (NULL != pxmsPvtPort)
    {
        bootcfg->PXMSPort = FxAtoi(pxmsPvtPort);
    }
    
    char *pxmsAndMccpInternalNet = getenv("PXMS_AND_MCCP_INTERNAL_NET");    
    if (NULL != pxmsAndMccpInternalNet)
    {
        bootcfg->PXMSAndMCCPInternalNet = FxAtoi(pxmsAndMccpInternalNet);
    }
   
    char *pxmsAndRcmsInternalNet = getenv("PXMS_AND_RCMS_INTERNAL_NET");
    if (NULL != pxmsAndRcmsInternalNet)
    {
        bootcfg->PXMSAndRCMSInternalNet = FxAtoi(pxmsAndRcmsInternalNet);
    }
    
    char *mccpPubIp = getenv("MCCP_PUB_IP");    
    if (NULL != mccpPubIp)
    {
        Fx_strncpy(bootcfg->MCCPPubIP, mccpPubIp, BOOT_RB_MQ_USER_SIZE);
    }

    char *mccpPvtIp = getenv("MCCP_PVT_IP");    
    if (NULL != mccpPvtIp)
    {
        Fx_strncpy(bootcfg->MCCPPvtIP, mccpPvtIp, BOOT_RB_MQ_USER_SIZE);
    }
    
    char *mccpPort = getenv("MCCP_PORT");
    if (NULL != mccpPort)
    {
        bootcfg->MCCPPort = FxAtoi(mccpPort);
    }

    char *mccpServer = getenv("MCCP_SERVER");
    if(NULL != mccpServer) // 192.168.1.1:192.168.1.2:9080:1;192.168.1.1:192.168.1.2:9080
    {
        int i = 0;
        char *del = ";", *sav = NULL, port[16] = {0}, internalNet[16] = {0};
        char *p = strtok_r(mccpServer, del, &sav);
        if( NULL == p )
        {
            sscanf(mccpServer, "%[^:]:%[^:]:%[^:]:%[^:]", bootcfg->mccpServer[i].pubIP, bootcfg->mccpServer[i].pvtIP, 
                    port, internalNet);
            bootcfg->mccpServer[i].port = atoi(port);
            bootcfg->mccpServer[i].internalNet = atoi(internalNet);
            i++;
        }
        else
        {
            while( p )
            {
                sscanf(p, "%[^:]:%[^:]:%[^:]:%[^:]", bootcfg->mccpServer[i].pubIP, bootcfg->mccpServer[i].pvtIP, 
                        port, internalNet); 
                bootcfg->mccpServer[i].port = atoi(port);
                bootcfg->mccpServer[i].internalNet = atoi(internalNet);
                i++;
                p = strtok_r(NULL, del, &sav);
            }
        }
        bootcfg->mccpServerNum = i;
    }

    char *rcmsServer = getenv("RCMS_SERVER");
    if(NULL != rcmsServer) // 192.168.1.1:192.168.1.2:9080;192.168.1.1:192.168.1.2:9080
    {
        int i = 0;
        char *del = ";", *sav = NULL, port[16] = {0}, internalNet[16] = {0};
        char *p = strtok_r(rcmsServer, del, &sav);
        if( NULL == p )
        {
            sscanf(rcmsServer, "%[^:]:%[^:]:%[^:]:%[^:]", bootcfg->rcmsServer[i].pubIP, bootcfg->rcmsServer[i].pvtIP, 
                   port, internalNet);    
            bootcfg->rcmsServer[i].port = atoi(port);
            bootcfg->rcmsServer[i].internalNet = atoi(internalNet);
            i++;
        }
        else
        {
            while( p )
            {
                sscanf(p, "%[^:]:%[^:]:%[^:]:%[^:]", bootcfg->rcmsServer[i].pubIP, bootcfg->rcmsServer[i].pvtIP, 
                       port, internalNet);    
                bootcfg->rcmsServer[i].port = atoi(port);
                bootcfg->rcmsServer[i].internalNet = atoi(internalNet);                  
                i++;
                p = strtok_r(NULL, del, &sav);
            }
        }
        bootcfg->rcmsServerNum = i;
    }
       
    char *rcmsPubIp = getenv("RCMS_PUB_IP");
    if (NULL != rcmsPubIp)
    {
        Fx_strncpy(bootcfg->RCMSPubIP, rcmsPubIp, BOOT_RB_MQ_USER_SIZE);
    }
  
    char *rcmsPvtIp = getenv("RCMS_PVT_IP");
    if (NULL != rcmsPvtIp)
    {
        Fx_strncpy(bootcfg->RCMSPvtIP, rcmsPvtIp, BOOT_RB_MQ_USER_SIZE);
    }
    
    char *rcmsPort = getenv("RCMS_PVT_PORT");
    if (NULL != rcmsPort)
    {
        bootcfg->RCMSPort = FxAtoi(rcmsPort);
    }

    char *trunkAddrList = getenv("TRUNK_ADDR_LIST");
    if (NULL != trunkAddrList)
    {
        Fx_strncpy(bootcfg->TRUNKAddrList, trunkAddrList, sizeof(bootcfg->TRUNKAddrList));
    }

    return 0;
}

Fxboot *ReadFxboot( char *path)
{
    if(path == NULL)
    {
        return NULL;
    }
    FILE *fp;
    Fxboot *bootcfg;
    char s[128];
    int len = 0;
    char *key;
    char *value;
    if((bootcfg = (Fxboot *) FxMalloc(sizeof(Fxboot)))==NULL)
    {
        return NULL;
    }

    memset((void *)bootcfg, 0, sizeof(Fxboot));
    bootcfg->LogLevel = LOG_LEVEL_TRACE;
    bootcfg->HttpServer = HTTP_SERVER_APACHE;
    bootcfg->AsyncTaskNum = 2;
    bootcfg->AsyncCallPushNum = ASYNC_CALL_PUSH_MANAGER_DEFAULT_NUM;
    bootcfg->NginxMode = NGINX_MODE_FRONT;
    bootcfg->DatabaseServer = FALSE;
    bootcfg->Db_port = 3306;
    strcpy(bootcfg->Db_host,"127.0.0.1");
    strcpy(bootcfg->Db_user,"root");
    strcpy(bootcfg->Db_pass, "123456");
    strcpy(bootcfg->redis_host,"127.0.0.1");
    bootcfg->redis_port = 6379;
    strcpy(bootcfg->TTS_Server_host, "127.0.0.1");
    bootcfg->TTS_Server_port = 8600;
    bootcfg->Log_Db_port = 3306;
    bootcfg->Log_Db_host[0] = '\0';
    strcpy(bootcfg->Log_Db_user,"root");
    strcpy(bootcfg->Log_Db_pass, "123456");
    bootcfg->Db_Config_Cache_Thread_Num = 1;
    bootcfg->Db_Log_Access_Thread_num = 1;

    if((fp = fopen(path, "r")) == NULL)
    {
        return NULL;
    }
    while(fgets(s, 128, fp) != NULL)
    {
        if(format(s, &key, &value) == 0)
        {
            if(key[0] == '#')
            {
                continue;
            }

            if(!strcasecmp(key, "LOG_LEVEL"))
            {
                if(!strcasecmp(value, "Trace"))
                {
                    bootcfg->LogLevel = LOG_LEVEL_TRACE;
                }
                else if(!strcasecmp(value, "Debug"))
                {
                    bootcfg->LogLevel = LOG_LEVEL_DEBUG;
                }
                else if(!strcasecmp(value, "Info"))
                {
                    bootcfg->LogLevel = LOG_LEVEL_INFO;
                }
                else if(!strcasecmp(value, "Notice"))
                {
                    bootcfg->LogLevel = LOG_LEVEL_NOTICE;
                }
                else if(!strcasecmp(value, "Warning"))
                {
                    bootcfg->LogLevel = LOG_LEVEL_WARN;
                }
                else if(!strcasecmp(value, "Error"))
                {
                    bootcfg->LogLevel = LOG_LEVEL_ERROR;
                }
                else if(!strcasecmp(value, "Fatal"))
                {
                    bootcfg->LogLevel = LOG_LEVEL_FATAL;
                }
            }
            else if(!strcasecmp(key, "HTTP_SERVER"))
            {
                if(!strcasecmp(value, "Apache"))
                {
                    bootcfg->HttpServer = HTTP_SERVER_APACHE;
                }
                else if(!strcasecmp(value, "Nginx"))
                {
                    bootcfg->HttpServer = HTTP_SERVER_NGINX;
                }
                else
                {
                    bootcfg->HttpServer = HTTP_SERVER_NONE;
                }
            }
            else if(!strcasecmp(key, "NGINX_MODE"))
            {
                if(!strcasecmp(value, "Front"))
                {
                    bootcfg->NginxMode = NGINX_MODE_FRONT;
                }
                else
                {
                    bootcfg->NginxMode = NGINX_MODE_END;
                }
            }
            else if(!strcmp(key, "ASYNC_TASK_NUM"))
            {
                bootcfg->AsyncTaskNum = FxAtoi(value);
                if(bootcfg->AsyncTaskNum < ASYNC_TASK_MANAGER_MIN_NUM)
                    bootcfg->AsyncTaskNum = ASYNC_TASK_MANAGER_MIN_NUM;
                else if(bootcfg->AsyncTaskNum > ASYNC_TASK_MANAGER_MAX_NUM)
                    bootcfg->AsyncTaskNum = ASYNC_TASK_MANAGER_MAX_NUM;
            }
            else if (!strcasecmp(key, "ASYNC_CALLPUSH_NUM"))
            {
                bootcfg->AsyncCallPushNum = FxAtoi(value);
                if (bootcfg->AsyncCallPushNum < ASYNC_CALL_PUSH_MANAGER_MIN_NUM)
                    bootcfg->AsyncCallPushNum = ASYNC_CALL_PUSH_MANAGER_MIN_NUM;
                else if (bootcfg->AsyncCallPushNum > ASYNC_CALL_PUSH_MANAGER_MAX_NUM)
                    bootcfg->AsyncCallPushNum = ASYNC_CALL_PUSH_MANAGER_MAX_NUM;
            }
            else if(!strcasecmp(key, "DATABASE_SERVER"))
            {
                if(!strcasecmp(value, "Y"))
                {
                    bootcfg->DatabaseServer = TRUE;
                }
                else
                {
                    bootcfg->DatabaseServer = FALSE;
                }
            }
            else if(!strcasecmp(key, "DB_HOST"))
            {
                Fx_strncpy(bootcfg->Db_host, value, BOOT_DB_HOST_SIZE);
            }
            else if(!strcasecmp(key, "DB_PORT"))
            {
                bootcfg->Db_port = atoi(value);
            }
            else if(!strcasecmp(key, "DB_USER"))
            {
                Fx_strncpy(bootcfg->Db_user, value, BOOT_DB_USER_SIZE);
            }
            else if(!strcasecmp(key, "DB_PASS"))
            {
                Fx_strncpy(bootcfg->Db_pass, value, BOOT_DB_PASS_SIZE);
            }
            else if(!strcasecmp(key, "BACK_DATABASE"))
            {
                if(!strcasecmp(value, "Y"))
                {
                    bootcfg->BackDbExisted = TRUE;
                }
                else
                {
                    bootcfg->BackDbExisted = FALSE;
                }
            }
            else if(!strcasecmp(key, "BACK_DB_HOST"))
            {
                Fx_strncpy(bootcfg->Back_Db_host, value, BOOT_DB_HOST_SIZE);
            }
            else if(!strcasecmp(key, "BACK_DB_PORT"))
            {
                bootcfg->Back_Db_port = atoi(value);
            }
            else if(!strcasecmp(key, "BACK_DB_USER"))
            {
                Fx_strncpy(bootcfg->Back_Db_user, value, BOOT_DB_USER_SIZE);
            }
            else if(!strcasecmp(key, "BACK_DB_PASS"))
            {
                Fx_strncpy(bootcfg->Back_Db_pass, value, BOOT_DB_PASS_SIZE);
            }
            else if(!strcasecmp(key, "REDIS_HOST"))
            {
                Fx_strncpy(bootcfg->redis_host, value, BOOT_DB_HOST_SIZE);
            }
            else if(!strcasecmp(key, "REDIS_PORT"))
            {
                bootcfg->redis_port = atoi(value);
            }
            else if(!strcasecmp(key, "REDIS_USER"))
            {
                Fx_strncpy(bootcfg->redis_user, value, BOOT_DB_USER_SIZE);
            }
            else if(!strcasecmp(key, "REDIS_PASS"))
            {
                Fx_strncpy(bootcfg->redis_pass, value, BOOT_DB_PASS_SIZE);
            }
            else if(!strcasecmp(key, "TTS_SERVER_HOST"))
            {
                Fx_strncpy(bootcfg->TTS_Server_host, value, BOOT_DB_HOST_SIZE);
            }
            else if(!strcasecmp(key, "TTS_SERVER_PORT"))
            {
                bootcfg->TTS_Server_port = atoi(value);
            }
            else if(!strcasecmp(key, "LOG_DB_HOST"))
            {
                Fx_strncpy(bootcfg->Log_Db_host, value, BOOT_DB_HOST_SIZE);
            }
            else if(!strcasecmp(key, "LOG_DB_PORT"))
            {
                bootcfg->Log_Db_port = atoi(value);
            }
            else if(!strcasecmp(key, "LOG_DB_USER"))
            {
                Fx_strncpy(bootcfg->Log_Db_user, value, BOOT_DB_USER_SIZE);
            }
            else if(!strcasecmp(key, "LOG_DB_PASS"))
            {
                Fx_strncpy(bootcfg->Log_Db_pass, value, BOOT_DB_PASS_SIZE);
            }
            else if(!strcasecmp(key, "DB_CONFIG_CACHE_THREAD_NUM"))
            {
                bootcfg->Db_Config_Cache_Thread_Num = atoi(value);
                if(bootcfg->Db_Config_Cache_Thread_Num < 1)
                    bootcfg->Db_Config_Cache_Thread_Num = 1;
                else if(bootcfg->Db_Config_Cache_Thread_Num > DB_CONFIG_CACHE_THREAD_MAX_NUM)
                    bootcfg->Db_Config_Cache_Thread_Num = DB_CONFIG_CACHE_THREAD_MAX_NUM;
            }
            else if(!strcasecmp(key, "DB_LOG_ACCESS_THREAD_NUM"))
            {
                bootcfg->Db_Log_Access_Thread_num= atoi(value);
                if(bootcfg->Db_Log_Access_Thread_num < 1)
                    bootcfg->Db_Log_Access_Thread_num = 1;
                else if(bootcfg->Db_Log_Access_Thread_num > DB_LOG_ACCESS_THREAD_MAX_NUM)
                    bootcfg->Db_Log_Access_Thread_num = DB_LOG_ACCESS_THREAD_MAX_NUM;
            }
			else if(!strcasecmp(key, "RABBIT_MQ_HOST"))
            {
                Fx_strncpy(bootcfg->Rb_Mq_host, value, BOOT_RB_MQ_HOST_SIZE);
            }
            else if(!strcasecmp(key, "RABBIT_MQ_PORT"))
            {
                bootcfg->Rb_Mq_port = atoi(value);
            }
            else if(!strcasecmp(key, "RABBIT_MQ_USER"))
            {
                Fx_strncpy(bootcfg->Rb_Mq_user, value, BOOT_RB_MQ_USER_SIZE);
            }
            else if(!strcasecmp(key, "RABBIT_MQ_PASS"))
            {
                Fx_strncpy(bootcfg->Rb_Mq_pass, value, BOOT_RB_MQ_PASS_SIZE);
            }
			else if(!strcmp(key, "ACMS_MANAGER_NUM"))
            {
                bootcfg->ACMSManagerNum= FxAtoi(value);
            }
            else if(!strcmp(key, "ACMS_MANAGER_SID_BEGIN"))
            {
                bootcfg->ACMSManagerSidBegin = FxAtoi(value);
            }
            else if(!strcmp(key, "CCMS_MANAGER_NUM"))
            {
                bootcfg->CCMSManagerNum= FxAtoi(value);
            }
            else if(!strcmp(key, "CCMS_MANAGER_SID_BEGIN"))
            {
                bootcfg->CCMSManagerSidBegin = FxAtoi(value);
            }
            else if(!strcmp(key, "GCMS_MANAGER_NUM"))
            {
                bootcfg->GCMSManagerNum= FxAtoi(value);
            }
            else if(!strcmp(key, "GCMS_MANAGER_SID_BEGIN"))
            {
                bootcfg->GCMSManagerSidBegin = FxAtoi(value);
            }
            else if(!strcmp(key, "VCMS_MANAGER_NUM"))
            {
                bootcfg->VCMSManagerNum= FxAtoi(value);
            }
            else if(!strcmp(key, "VCMS_MANAGER_SID_BEGIN"))
            {
                bootcfg->VCMSManagerSidBegin = FxAtoi(value);
            }
            else if(!strcmp(key, "GWMS_MANAGER_NUM"))
            {
                bootcfg->GWMSManagerNum= FxAtoi(value);
            }
            else if(!strcmp(key, "GWMS_MANAGER_SID_BEGIN"))
            {
                bootcfg->GWMSManagerSidBegin = FxAtoi(value);
            }
            else if(!strcmp(key, "ECMS_MANAGER_NUM"))
            {
                bootcfg->ECMSManagerNum= FxAtoi(value);
            }
            else if(!strcmp(key, "ECMS_MANAGER_SID_BEGIN"))
            {
                bootcfg->ECMSManagerSidBegin = FxAtoi(value);
            }
            else if(!strcmp(key, "PCMS_MANAGER_NUM"))
            {
                bootcfg->PCMSManagerNum= FxAtoi(value);
            }
            else if(!strcmp(key, "PCMS_MANAGER_SID_BEGIN"))
            {
                bootcfg->PCMSManagerSidBegin = FxAtoi(value);
            }
            else if(!strcmp(key, "CIMS_MANAGER_NUM"))
            {
                bootcfg->CIMSManagerNum= FxAtoi(value);
            }
            else if(!strcmp(key, "CIMS_MANAGER_SID_BEGIN"))
            {
                bootcfg->CIMSManagerSidBegin = FxAtoi(value);
            }
            else if(!strcmp(key, "PXMS_PUB_IP"))
            {
                Fx_strncpy(bootcfg->PXMSPubIP, value, BOOT_RB_MQ_USER_SIZE);
            }
            else if(!strcmp(key, "PXMS_PVT_IP"))
            {
                Fx_strncpy(bootcfg->PXMSPvtIP, value, BOOT_RB_MQ_USER_SIZE);
            }
            else if(!strcmp(key, "PXMS_PVT_PORT"))
            {
                bootcfg->PXMSPort = FxAtoi(value);
            }
            else if(!strcmp(key, "PXMS_AND_MCCP_INTERNAL_NET"))
            {
                bootcfg->PXMSAndMCCPInternalNet = FxAtoi(value);
            }
            else if(!strcmp(key, "PXMS_AND_RCMS_INTERNAL_NET"))
            {
                bootcfg->PXMSAndRCMSInternalNet = FxAtoi(value);
            }
            else if(!strcmp(key, "MCCP_PUB_IP"))
            {
                Fx_strncpy(bootcfg->MCCPPubIP, value, BOOT_RB_MQ_USER_SIZE);
            }
            else if(!strcmp(key, "MCCP_PVT_IP"))
            {
                Fx_strncpy(bootcfg->MCCPPvtIP, value, BOOT_RB_MQ_USER_SIZE);
            }
            else if(!strcmp(key, "MCCP_PVT_PORT"))
            {
                bootcfg->MCCPPort = FxAtoi(value);
            }
            else if(!strcmp(key, "RCMS_PUB_IP"))
            {
                Fx_strncpy(bootcfg->RCMSPubIP, value, BOOT_RB_MQ_USER_SIZE);
            }
            else if(!strcmp(key, "RCMS_PVT_IP"))
            {
                Fx_strncpy(bootcfg->RCMSPvtIP, value, BOOT_RB_MQ_USER_SIZE);
            }
            else if(!strcmp(key, "RCMS_PVT_PORT"))
            {
                bootcfg->RCMSPort = FxAtoi(value);
            }
            else if(!strcmp(key, "TRUNK_ADDR_LIST"))
            {
                Fx_strncpy(bootcfg->TRUNKAddrList, value, sizeof(bootcfg->TRUNKAddrList));
            }
        }
    }

    ReadFxEnvboot(bootcfg);
    
    if( bootcfg->Log_Db_host[0] == '\0' ||
        0 == strcmp(bootcfg->Log_Db_host, bootcfg->Db_host) )
    {
        strcpy(bootcfg->Log_Db_host, bootcfg->Db_host);
        strcpy(bootcfg->Log_Db_user, bootcfg->Db_user);
        strcpy(bootcfg->Log_Db_pass, bootcfg->Db_pass);
        bootcfg->Log_Db_port = bootcfg->Db_port;
    }

    snprintf(bootcfg->PXMSPubIPAndPort, sizeof(bootcfg->PXMSPubIPAndPort), "%s:%d", bootcfg->PXMSPubIP,bootcfg->PXMSPort);
    fclose(fp);
    return bootcfg;
}


