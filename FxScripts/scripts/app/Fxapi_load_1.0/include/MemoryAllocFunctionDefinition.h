/*
 *  MemoryAllocFunctionDefinition.h
 */

#ifndef __MEMORY_ALLOC_FUNCTION_DEFINITION_H__
#define __MEMORY_ALLOC_FUNCTION_DEFINITION_H__

#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>

#define FxMalloc(size) malloc(size)
#define FxFree(ptr) free(ptr)
#define FxCalloc(n, size) calloc(n, size)
#define FxRealloc(ptr, size) realloc(ptr, size)
#define FREE_IF_NOT_NULL(x) do { if(x) { FxFree(x); x = NULL; } } while(0)

#define FxGroupNum(total, g_size) ((total+g_size-1)/g_size)

static inline char *FxStrdup(const char *str)
{
    if(str)
        return strdup(str);
    else
        return NULL;
}
static inline char *FxStrndup(const char *str, int n)
{
    if(str)
        return strndup(str, n);
    else
        return NULL;
}

static inline int Fx_mssleep(unsigned long interval_ms)
{
    int ret;
    struct timespec ns_time, nl_time;

    ns_time.tv_sec = interval_ms/1000;
    ns_time.tv_nsec = (interval_ms%1000)*1000*1000;
    
    while(1)
    {
        ret = nanosleep(&ns_time, &nl_time);
        if(ret == 0 || errno != EINTR)
            break;

        ns_time.tv_sec = nl_time.tv_sec;
        ns_time.tv_nsec = nl_time.tv_nsec;
    }

    return ret;
}

#endif
