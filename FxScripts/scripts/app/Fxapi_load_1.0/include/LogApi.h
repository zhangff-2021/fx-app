#ifndef _FXDEV_LOG_H_
#define _FXDEV_LOG_H_
#include "zlog.h"
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <pthread.h>

#define LOG_SYS_NAME             "system"
#define LOG_ENTERP_NAME          "enterprise" 
#define LOG_ACCOUNT_NAME         "account"
#define LOG_APPLICATION_NAME     "application"
#define LOG_CALL_NAME            "call"
#define LOG_DATABASE_NAME        "database"
#define LOG_PBXAPI_NAME          "pbxapi"
#define LOG_DNUSER_NAME          "dnuser"
#define LOG_VOICE_NAME           "voice"
#define LOG_APPAPI_NAME          "appapi"
#define LOG_CALLCENTER_NAME      "callCenter"
#define LOG_ADMIN_NAME           "admin"
#define LOG_SMS_NAME             "sms"
#define LOG_BATCH_CALLS_NAME     "batchCalls" 
#define LOG_GETSECRETKEY_NAME    "getsecretkey"


typedef enum {
    LOG_LEVEL_NO_CHANGE = 0,
    LOG_LEVEL_TRACE = 10,
    LOG_LEVEL_DEBUG = 20,
    LOG_LEVEL_INFO = 40,
    LOG_LEVEL_NOTICE = 60,
    LOG_LEVEL_WARN = 80,
    LOG_LEVEL_ERROR = 100,
    LOG_LEVEL_FATAL = 120
} log_level; 

int LogForThreadPool(int log_type, char *mark, const char *fmt, va_list ap);

struct FxDev_log_message
{
    log_level   LogLevel;
    char        level_name[16];
} ;

int FxDev_log_init(const char *confpath, log_level LogLevel);
int FxDev_log_reload(const char *confpath, log_level LogLevel);
void FxDev_log_fini(void);
void FxDev_set_log_level(log_level LogLevel);

/* log macros */
#define LOG_MAX_SIZE    (2048 * 5)

extern zlog_category_t *FxDev_sys_category;
extern zlog_category_t *enterprise_category;
extern zlog_category_t *account_category;
extern zlog_category_t *application_category;
extern zlog_category_t *call_category;
extern zlog_category_t *database_category;
extern zlog_category_t *pbxapi_category;
extern zlog_category_t *dnuser_category;
extern zlog_category_t *voice_category;
extern zlog_category_t *callCenter_category;
extern log_level FxDevLogLevel;
extern int FxDevLogInit;

#define CurrentLogLevel FxDevLogLevel;
log_level LogLevelValue(int level);
char *LogLevelName(int level);
char *GetNameByLogLevel(log_level LogLevel);

#if defined __STDC_VERSION__ && __STDC_VERSION__ >= 199901L

#define FxDev_cr_log(log_level, module, index, key, ...) \
	do { \
		if(log_level >= FxDevLogLevel) {\
			char log_buf[LOG_MAX_SIZE+1]; \
			int level = log_level; \
			if(!FxDevLogInit) { \
				printf(__VA_ARGS__); \
				printf("\n"); \
				break; \
			} \
			if(level < LOG_LEVEL_DEBUG) \
				level = LOG_LEVEL_DEBUG; \
			snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
			zlog(database_category, __FILE__, sizeof(__FILE__)-1, __func__, \
					sizeof(__func__)-1, __LINE__, level, "[%s][%d][%s]%s", \
					module,index,key,log_buf); \
		} \
	} while(0)

#define FxDev_sys_log(log_level, name, ...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(__VA_ARGS__); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
            zlog(FxDev_sys_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    name, log_buf); \
        } \
    } while(0)
#define FxDev_app_log(log_level, appid, ...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(__VA_ARGS__); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
            zlog(application_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    appid, log_buf); \
        } \
    } while(0)
#define FxDev_enterp_log(log_level, module, ...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(__VA_ARGS__); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
            zlog(enterprise_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)
#define FxDev_account_log(log_level, accid, ...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(__VA_ARGS__); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
            zlog(account_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    accid, log_buf); \
        } \
    } while(0)
#define FxDev_call_log(log_level, callid, ...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(__VA_ARGS__); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
            zlog(call_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    callid, log_buf); \
        } \
    } while(0)
#define FxDev_database_log(log_level,  ...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(__VA_ARGS__); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
            zlog(database_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ database ] %s", \
                    log_buf); \
        } \
    } while(0)
#define FxDev_pbxapi_log(log_level, module, ...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(__VA_ARGS__); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
            zlog(pbxapi_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, " [ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)

#define FxDev_dnuser_log(log_level, module, ...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(__VA_ARGS__); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
            zlog(dnuser_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, " [ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)

#define FxDev_voice_log(log_level, module, ...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(__VA_ARGS__); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
            zlog(voice_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, " [ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)
            
#define FxDev_callCenter_log(log_level, module, ...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(__VA_ARGS__); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,__VA_ARGS__); \
            zlog(callCenter_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, " [ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)


#elif defined __GNUC__

#define FxDev_cr_log(log_level, module, index, key, format, args...) \
	do { \
		if(log_level >= FxDevLogLevel) {\
			char log_buf[LOG_MAX_SIZE+1]; \
			int level = log_level; \
			if(!FxDevLogInit) { \
				printf(format,##args); \
				printf("\n"); \
				break; \
			} \
			if(level < LOG_LEVEL_DEBUG) \
				level = LOG_LEVEL_DEBUG; \
			snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
			zlog(database_category, __FILE__, sizeof(__FILE__)-1, __func__, \
					sizeof(__func__)-1, __LINE__, level, "[%s][%d][%s]%s", \
					module,index,key,log_buf); \
		} \
	} while(0)


#define FxDev_sys_log(log_level, name, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(FxDev_sys_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    name, log_buf); \
        } \
    } while(0)
#define FxDev_app_log(log_level, appid, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(application_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    appid, log_buf); \
        } \
    } while(0)
#define FxDev_enterp_log(log_level, module, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(enterprise_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)
#define FxDev_account_log(log_level, accid, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(account_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    accid, log_buf); \
        } \
    } while(0)
#define FxDev_call_log(log_level, callid, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(call_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    callid, log_buf); \
        } \
    } while(0)
#define FxDev_database_log(log_level, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(database_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ database ] %s", \
                    log_buf); \
        } \
    } while(0)
#define FxDev_pbxapi_log(log_level, module, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(pbxapi_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, " [ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)

#define FxDev_dnuser_log(log_level, module, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(dnuser_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, " [ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)

#define FxDev_voice_log(log_level, module, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(voice_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, " [ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)

#define FxDev_callCenter_log(log_level, module, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(callCenter_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, " [ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)

#define FxDev_sms_log(log_level, module, format, args...) \
    do { \
        if(log_level >= FxDevLogLevel) {\
            char log_buf[LOG_MAX_SIZE+1]; \
            int level = log_level; \
            if(!FxDevLogInit) { \
                printf(format,##args); \
                printf("\n"); \
                break; \
            } \
            if(level < LOG_LEVEL_DEBUG) \
                level = LOG_LEVEL_DEBUG; \
            snprintf(log_buf,LOG_MAX_SIZE,format,##args); \
            zlog(call_category, __FILE__, sizeof(__FILE__)-1, __func__, \
                    sizeof(__func__)-1, __LINE__, level, "[ %s ] %s", \
                    module, log_buf); \
        } \
    } while(0)
#endif

extern char moduleName[16];
extern int process_index;

#define FxDevLog(level, key, format, args...) \
    do {\
            FxDev_cr_log(level, moduleName, process_index, key, format, ##args);\
        } while(0)

#define FxDevLogErr(key, errCode, format, args...) \
    do {\
            FxDev_cr_log(LOG_LEVEL_ERROR, moduleName, process_index, key, format, ##args);\
        } while(0)


#define FxLog(level, key, format, args...) \
    do {\
            FxDev_cr_log(level, moduleName, process_index, key, format, ##args);\
        } while(0)
    
#define FxLogErr(key, errCode, format, args...) \
    do {\
            FxDev_cr_log(LOG_LEVEL_ERROR, moduleName, process_index, key, errCode, format, ##args);\
        } while(0)

#endif

