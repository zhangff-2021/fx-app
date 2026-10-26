/*
 *  Common Thread Pool header files: thread_pool.h
 */
#ifndef __COMMON_THRED_POOL_H__
#define __COMMON_THRED_POOL_H__

#include <pthread.h>
#include <stdio.h>
#include <stdarg.h>

#ifndef BOOL
#define BOOL int
#endif

#ifndef TRUE
#define TRUE    1
#endif

#ifndef FALSE
#define FALSE   0
#endif

/* 每个进程最大可以建立4个线程池 */
#define MAX_THREAD_POOL_NUM     4
#define MIN_THREADS_PER_POOL    2
#define MAX_THREADS_PER_POOL    512

enum
{
    THREAD_POOL_NO_ERROR = 0,
    THREAD_POOL_INVALID_ARGUMENT,
    THREAD_POOL_INVALID_THREAD_TYPE,
    THREAD_POOL_INVALID_THREAD_NUMBER,
    THREAD_POOL_MEMORY_ALLOC_FAILED,
    THREAD_POOL_START_THREAD_FAILED,
    THREAD_POOL_INVALID_POOL_INDEX,
    THREAD_POOL_THREAD_POOL_IS_FREE,
    THREAD_POOL_INVALID_TASK_NUMBER,
    THREAD_POOL_NO_ENOUGH_THREAD,
    THREAD_POOL_NO_DATA_IN_QUEUE,
    THREAD_POOL_QUEUE_WAIT_EXCEPTION,
    THREAD_POOL_INVALID_THREAD_INDEX,
    THREAD_POOL_THREAD_IS_FREE,
    THREAD_POOL_THREAD_NOT_RUNNING,
    THREAD_POOL_NO_ENOUGH_THREAD_POOL,
};

typedef enum
{
    LOOP_TASK_THREAD = 0,
    SINGLE_TASK_THREAD,
} THREAD_TYPE;

enum
{
    THREAD_POOL_TRACE = 0,
    THREAD_POOL_DEBUG,
    THREAD_POOL_INFO,
    THREAD_POOL_WARN,
    THREAD_POOL_ERROR,
    THREAD_POOL_FATAL,
};

typedef struct
{
    /*
     *  Arguments:
     *      1 - thread_index;
     *      2 - thread_data(length from CreateNewThreadPool private_data_len);
     *      3 - key(from AddNewTaskToTaskThread);
     *      4 - data(from AddNewTaskToTaskThread)
     */
    int (*loop_task_func)(int, char *, unsigned long, char *);  /* Call back function for loop task thread */
    int (*timeout_callback_func)(int, char *);                  /* Call back function for timeout. */
    int (*free_callback_func)(int, char *);                     /* Call back function for thread-free. */
    int (*exit_callback_func)(int, char *);                     /* Call back function for thread-exit. */

    /* First argument: log level */
    int (*print_func)(int, char *, const char *, va_list);
} __attribute__((aligned(8))) ThreadPoolCallBackFunc;

/*
 *  Create new thread pool:
 *  Input:
 *      callbackFunc - Point of callback Function
 *      type - Thread type
 *      max_threads - maximum number of threads
 *      private_data_len - The length of private data for thread.
 *      min_num_for_high_priority - minimum number reserved for high priority threads. 
 *      min_running_threads - minimum number of running threads. 
 *  Output
 *      pool_index - index of created thread pool.
 *      Return value - error number : 
 *          0 - No error, and thread pool index is returned by pool_index.
 */
int CreateNewThreadPool(ThreadPoolCallBackFunc *callbackFunc, THREAD_TYPE type,
                        int max_threads, int private_data_len,
                        int min_num_for_high_priority,
                        int min_running_threads, int *pool_index);
int GetThreadsPoolSize(int pool_index, int *max_threads);
int ResizeThreadPool(int pool_index, int new_threads);
int GetThreadsForNewTasks(int pool_index, int max_concurrent_tasks,
                          BOOL high_priority, BOOL auto_free, int *thread_index);
int GetThreadsForNewTasks_b(int pool_index, int max_concurrent_tasks,
                            BOOL high_priority, BOOL auto_free,
                            BOOL block_with_no_thread, int *thread_index);
int GetTaskThreadQueueTaskNumber( int pool_index, int thread_index, int *num );
int AddNewTaskToTaskThread( int pool_index, int thread_index,
                            unsigned long key, void *data, int data_len );
int FreeTaskThread(int pool_index, int thread_index);
int GetFreeThreadNum(int pool_index, int *free_num);
int CheckTaskThreadIsExist( int pool_index, int thread_index );
int GetBusyThreadIdByRand(int pool_index, int *thread_index);

#endif

