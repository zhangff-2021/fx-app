/*
 *  BaseTimer.c
 */
#include<pthread.h>
#include<unistd.h>
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include <sys/time.h>
#include <errno.h>
#include "BaseRbTree.h"
#include "MemoryAllocFunctionDefinition.h"
#include "BaseTimer.h"


#define TIMER_ID_MAX_LEN    64
#define TIMER_LOOP_MIN_MS   100
typedef struct
{
    char    timer_id[TIMER_ID_MAX_LEN];
    unsigned long para1;
    unsigned long para2;
    unsigned long aging_time;
    time_t  add_time;
    int     (*timeout_callback)(unsigned long, unsigned long);
} BASE_TIMER_DATA;

static BOOL isBaseTimerInitialized = FALSE;
static pthread_mutex_t base_timer_global_mutex = PTHREAD_MUTEX_INITIALIZER;
static int tree_index = 0;

static int timer_id_match(unsigned long key, const char *data)
{
    BASE_TIMER_DATA *timer_data = (BASE_TIMER_DATA *)data;
    char *timer_id = (char *)key;

    return strcmp(timer_id, timer_data->timer_id);
}

enum
{
    UPDATE_TIMER_AGING_TIME = 0,
};
static int timer_update(unsigned long key, int update_method, unsigned long u_data, char *data)
{
    BASE_TIMER_DATA *timer_data = (BASE_TIMER_DATA *)data;
    int ret_v = 0;

    (void)key;
    switch(update_method)
    {
        case UPDATE_TIMER_AGING_TIME :
            timer_data->aging_time = u_data;
            break;
            
        default :
            ret_v = 1;
    }

    return ret_v;
}

static int timer_traversal(unsigned long private_key, const char *data)
{
    BASE_TIMER_DATA *timer_data = (BASE_TIMER_DATA *)data;
    unsigned long c_time_ms = private_key;

    if(c_time_ms > timer_data->aging_time)
    {
        timer_data->timeout_callback(timer_data->para1, timer_data->para2);
        return 1;
    }
    else
        return 0;
}

typedef struct
{
    unsigned long loop_interval_ms;
} TIMER_THREAD_PARA;

static void *StartTimerThread(void *para)
{
    TIMER_THREAD_PARA *pData = (TIMER_THREAD_PARA *)para;
    //unsigned long u_time = pData->loop_interval_ms * 1000;
    struct timeval c_time;
    unsigned long c_time_ms;

    pthread_detach(pthread_self());
    
    do
    {
//        usleep(u_time);
        Fx_mssleep(pData->loop_interval_ms);
        gettimeofday(&c_time, NULL);
        c_time_ms = c_time.tv_sec*1000 + c_time.tv_usec/1000;

        BaseRbTreeTraversal(tree_index, (unsigned long)c_time_ms, &timer_traversal);
    } while(isBaseTimerInitialized);

    return NULL;
}

/*
 *  初始化Timer:
 *  参数:
 *      loop_interval_ms - 定时检测间隔毫秒数
 */
int BaseTimerinit(int loop_interval_ms)
{
    int ret_v = BASE_TIMER_NO_ERROR;

    pthread_mutex_lock(&base_timer_global_mutex);
    if(!isBaseTimerInitialized)
    {
        int timer_data_len = sizeof(BASE_TIMER_DATA);
        int ret;
        
        ret = CreateNewBaseRbTree(timer_data_len, &tree_index, &timer_id_match, NULL, &timer_update);
        if(ret != BASE_RBTREE_NO_ERROR)
            ret_v = BASE_TIMER_CREATE_TREE_FAILED;
        else
        {
            pthread_t tid;
            static TIMER_THREAD_PARA para = {0};
            
            para.loop_interval_ms = loop_interval_ms;
            if(para.loop_interval_ms < TIMER_LOOP_MIN_MS)
               para.loop_interval_ms = TIMER_LOOP_MIN_MS;
            ret = pthread_create(&tid, NULL, &StartTimerThread, (void *)&para);
            if(ret != 0)
                ret_v = BASE_TIMER_START_THREAD_FAILED;
        }

        if(ret_v == BASE_TIMER_NO_ERROR)
            isBaseTimerInitialized = TRUE;

        srandom(time(NULL));
    }

    pthread_mutex_unlock(&base_timer_global_mutex);
    return ret_v;
}

/*
 *  添加一个新的Timer:
 *  参数:
 *      para1 - 用户自定义参数1,用作回调函数参数
 *      para2 - 用户自定义参数2,用作回调函数参数
 *      timeout_callback - 到期回调函数
 *      timer_id - 返回定时器id
 *      timeout_secs - 定时器超时时间(s)
 */
int AddNewBaseTimer(unsigned long para1, 
                    unsigned long para2,
                    int (*timeout_callback)(unsigned long, unsigned long),
                    char *timer_id, 
                    int timeout_secs)
{
    BASE_TIMER_DATA timer_data;
    int ret, ret_v = BASE_TIMER_NO_ERROR;
    struct timeval c_time;

    if(!isBaseTimerInitialized)
        return BASE_TIMER_NOT_INITIALIZED;

    if(NULL == timeout_callback || NULL == timer_id || timeout_secs <= 0)
        return BASE_TIMER_INVALID_ARGUMENT;

    gettimeofday(&c_time, NULL);
    timer_data.para1 = para1;
    timer_data.para2 = para2;
    timer_data.timeout_callback = timeout_callback;
    timer_data.aging_time = (c_time.tv_sec + timeout_secs) * 1000;
    timer_data.add_time = time(NULL);

    while(TRUE)
    {
        sprintf(timer_data.timer_id, "BaseTimer_%lu_%08x", c_time.tv_sec, (unsigned int)random());
        ret = InsertNewDataToBaseRbTree(tree_index, (unsigned long)timer_data.timer_id, (char *)&timer_data);
        if(ret == BASE_RBTREE_NO_ERROR)
            break;

        if(ret != BASE_RBTREE_DUPLICATE_ENTRY)
        {
            ret_v = BASE_TIMER_INSERT_TO_TREE_FAILED;
            break;
        }
    }

    if(ret_v == BASE_TIMER_NO_ERROR)
        strcpy(timer_id, timer_data.timer_id);
    
    return ret_v;
}

/*
 *  删除一个Timer:
 *  参数:
 *      timer_id - 定时器id
 */
int DeleteBaseTimer(char *timer_id)
{
    if(!isBaseTimerInitialized)
        return BASE_TIMER_NOT_INITIALIZED;

    if(NULL == timer_id || timer_id[0] == '\0')
        return BASE_TIMER_INVALID_ARGUMENT;

    RemoveDataFromBaseRbTree(tree_index, (unsigned long)timer_id);

    return BASE_TIMER_NO_ERROR;
}

/*
 *  重置Timer:
 *  参数:
 *      timer_id - 定时器id
 *      timeout_secs - 定时器超时时间(s)
 */
int ResetBaseTimer(char *timer_id, int timeout_secs)
{
    int ret, ret_v = BASE_TIMER_NO_ERROR;
    struct timeval c_time;
    unsigned long c_time_ms;
    
    if(!isBaseTimerInitialized)
        return BASE_TIMER_NOT_INITIALIZED;

    if(NULL == timer_id || timeout_secs <= 0)
        return BASE_TIMER_INVALID_ARGUMENT;

    gettimeofday(&c_time, NULL);
    c_time_ms = (c_time.tv_sec + timeout_secs) * 1000;
    ret = UpdateDataOfBaseRbTree(tree_index, (unsigned long)timer_id,
                                 UPDATE_TIMER_AGING_TIME, c_time_ms);
    if(ret == BASE_RBTREE_NO_DATA_MATCHED)
        ret_v = BASE_TIMER_NO_SUCH_TIMER;
    else if(ret != BASE_RBTREE_NO_ERROR)
        ret_v = BASE_TIMER_RESET_FAILED;
    
    return ret_v;
}

