#include "LogApi.h"
#include "thread_pool.h"

zlog_category_t *FxDev_sys_category;
zlog_category_t *enterprise_category;
zlog_category_t *account_category;
zlog_category_t *application_category;
zlog_category_t *call_category;
zlog_category_t *database_category;
zlog_category_t *pbxapi_category;
zlog_category_t *dnuser_category;
zlog_category_t *voice_category;
zlog_category_t *callCenter_category;


log_level FxDevLogLevel = LOG_LEVEL_DEBUG;
int FxDevLogInit = 0;
static struct FxDev_log_message log_array[]=
{
    { LOG_LEVEL_NO_CHANGE, "NO_CHANGE" },
    { LOG_LEVEL_TRACE, "TRACE" },
    { LOG_LEVEL_DEBUG, "DEBUG" },
    { LOG_LEVEL_INFO, "INFO" },
    { LOG_LEVEL_NOTICE, "NOTICE" },
    { LOG_LEVEL_WARN, "WARNING" },
    { LOG_LEVEL_ERROR, "ERROR" },
    { LOG_LEVEL_FATAL, "FATAL" },
} ;

char moduleName[16]    = {0};
char moduleVersion[16] = {0};
int  process_index     = 0;

log_level LogLevelValue(int level)
{
    int num = sizeof(log_array)/sizeof(struct FxDev_log_message);
    if(level > num-1)
        return log_array[0].LogLevel;
    else
        return log_array[level].LogLevel;
}
char *LogLevelName(int level)
{
    int num = sizeof(log_array)/sizeof(struct FxDev_log_message);
    if(level > num-1)
        return log_array[0].level_name;
    else
        return log_array[level].level_name;
}
char *GetNameByLogLevel(log_level LogLevel)
{
    int num = sizeof(log_array)/sizeof(struct FxDev_log_message);
    int i;
    for(i=1; i<num; i++)
    {
        if(LogLevel == log_array[i].LogLevel)
            return log_array[i].level_name;
    }

    return log_array[0].level_name;
}

static pthread_mutex_t  FxDev_zlog_mutex = PTHREAD_MUTEX_INITIALIZER;

int FxDev_log_init(const char *confpath, log_level LogLevel)
{
    int ret;
    
    pthread_mutex_lock(&FxDev_zlog_mutex);
    
    if(FxDevLogInit)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        return 0;
    }
    
    ret = zlog_init(confpath);
    if(ret)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_init() error %d\n", ret);

        ret = FxDev_log_reload(confpath, LogLevel);
        if(ret)
        {
            printf("FxDev_log_reload error %d", ret);
            return ret;
        }
    }

    FxDev_sys_category = zlog_get_category(LOG_SYS_NAME);
    if(!FxDev_sys_category)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_get_category(%s) failed.\n", LOG_SYS_NAME);
        return 1;
    }
    
    enterprise_category = zlog_get_category(LOG_ENTERP_NAME);
    if(!enterprise_category)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_get_category(%s) failed.\n", LOG_ENTERP_NAME);
        return 2;
    }
    
    account_category = zlog_get_category(LOG_ACCOUNT_NAME);
    if(!account_category)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_get_category(%s) failed.\n", LOG_ACCOUNT_NAME);
        return 3;
    }
    
    application_category = zlog_get_category(LOG_APPLICATION_NAME);
    if(!application_category)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_get_category(%s) failed.\n", LOG_APPLICATION_NAME);
        return 4;
    }
    
    call_category = zlog_get_category(LOG_CALL_NAME);
    if(!call_category)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_get_category(%s) failed.\n", LOG_CALL_NAME);
        return 5;
    }
    
    database_category = zlog_get_category(LOG_DATABASE_NAME);
    if(!database_category)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_get_category(%s) failed.\n", LOG_DATABASE_NAME);
        return 6;
    }

    pbxapi_category = zlog_get_category(LOG_PBXAPI_NAME);
    if(!pbxapi_category)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_get_category(%s) failed.\n", LOG_PBXAPI_NAME);
        return 7;
    }

    dnuser_category = zlog_get_category(LOG_DNUSER_NAME);
    if(!dnuser_category)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_get_category(%s) failed.\n", LOG_DNUSER_NAME);
        return 8;
    }    

    voice_category = zlog_get_category(LOG_VOICE_NAME);
    if(!voice_category)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_get_category(%s) failed.\n", LOG_VOICE_NAME);
        return 9;
    }    

    callCenter_category = zlog_get_category(LOG_CALLCENTER_NAME);
    if(!callCenter_category)
    {
        pthread_mutex_unlock(&FxDev_zlog_mutex);
        printf("zlog_get_category(%s) failed.\n", LOG_CALLCENTER_NAME);
        return 10;
    } 


    if(LogLevel > LOG_LEVEL_NO_CHANGE)
        FxDevLogLevel = LogLevel;
    FxDevLogInit = 1;
    pthread_mutex_unlock(&FxDev_zlog_mutex);
    
    return 0;
}

int FxDev_log_reload(const char *confpath, log_level LogLevel)
{
    int ret;
    pthread_mutex_lock(&FxDev_zlog_mutex);
    if(LogLevel > LOG_LEVEL_NO_CHANGE)
        FxDevLogLevel = LogLevel;
    ret = zlog_reload(confpath);
    pthread_mutex_unlock(&FxDev_zlog_mutex);
    return ret;
}

void FxDev_set_log_level(log_level LogLevel)
{
    pthread_mutex_lock(&FxDev_zlog_mutex);
    if(LogLevel > LOG_LEVEL_NO_CHANGE)
        FxDevLogLevel = LogLevel;
    pthread_mutex_unlock(&FxDev_zlog_mutex);
}

void FxDev_log_fini(void)
{
    //zlog_fini();
    //FxDevLogInit = 0;
}

static inline log_level ThreadPoolLogLevel(int log_type)
{
    log_level level = LOG_LEVEL_DEBUG;
    if(log_type == THREAD_POOL_TRACE)
        level = LOG_LEVEL_TRACE;
    else if(log_type == THREAD_POOL_DEBUG)
        level = LOG_LEVEL_DEBUG;
    else if(log_type == THREAD_POOL_INFO)
        level = LOG_LEVEL_INFO;
    else if(log_type == THREAD_POOL_WARN)
        level = LOG_LEVEL_WARN;
    else if(log_type == THREAD_POOL_ERROR)
        level = LOG_LEVEL_ERROR;
    else if(log_type == THREAD_POOL_FATAL)
        level = LOG_LEVEL_FATAL;
    return level;
}

int LogForThreadPool(int log_type, char *mark, const char *fmt, va_list ap)
{
    char buf[LOG_MAX_SIZE+1];
    int length;

    length = vsnprintf(buf, LOG_MAX_SIZE, fmt, ap);
    if(length < 0)
        length = LOG_MAX_SIZE;
    buf[length]='\0';

    FxDev_sys_log(ThreadPoolLogLevel(log_type), mark, "%s", buf);
    return length;
}


