/*
 *  Common thread pool implementaion: thread_pool.c
 */

#include<pthread.h>
#include<unistd.h>
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<time.h>
#include <sys/time.h>
#include <errno.h>
#include "thread_pool.h"
#include "hash_list.h"
#include "MemoryAllocFunctionDefinition.h"

/* Queue management for thread. */

#define SUB_THREAD_ADD_THRESHOLD    10
#define THREAD_GROUP_ADD_STEP       8
#define THREAD_NUMBER_PER_GROUP     32

typedef enum
{
    FREE_THREADS = 0,
    THREAD_EXIT,
    ADD_NEW_TASK,
} QUEUE_DATA_TYPE;

typedef struct
{
    struct list_head    e;
    QUEUE_DATA_TYPE     type;
    unsigned long       key;
    char                private_data[];
} __attribute__((aligned(8))) QUEUE_ENTRY_DATA;

typedef struct
{
    struct list_head    h;
    int                 num;
    int                 t_num;
    pthread_mutex_t     q_mutex;
    pthread_cond_t      wake_cond;
} __attribute__((aligned(8))) QUEUE_HEADER;


static inline void InitializeTaskQueue(QUEUE_HEADER *task_queue)
{
    memset(task_queue, 0, sizeof(QUEUE_HEADER));
    INIT_LIST_HEAD(&task_queue->h);
    pthread_mutex_init(&task_queue->q_mutex, NULL);
    pthread_cond_init(&task_queue->wake_cond, NULL);
}

static inline int AddNodeToTaskQueue(QUEUE_HEADER *task_queue, QUEUE_ENTRY_DATA *node)
{
    pthread_mutex_lock(&task_queue->q_mutex);
    
    list_add_tail(&node->e, &task_queue->h);
    task_queue->num++;
    if(node->type == ADD_NEW_TASK)
        task_queue->t_num ++;
    pthread_cond_signal(&task_queue->wake_cond);
    
    pthread_mutex_unlock(&task_queue->q_mutex);
    return THREAD_POOL_NO_ERROR;
}

static inline int AddDataToTaskQueue(QUEUE_HEADER *task_queue, unsigned long key,
                                     void *data, int data_len)
{
    QUEUE_ENTRY_DATA *node;
    int size = sizeof(QUEUE_ENTRY_DATA) + data_len + 1;

    if(NULL == task_queue || (data_len > 0 && NULL == data))
        return THREAD_POOL_INVALID_ARGUMENT;
    
    node = (QUEUE_ENTRY_DATA *)FxMalloc(size);
    if(node == NULL)
        return THREAD_POOL_MEMORY_ALLOC_FAILED;

    node->type = ADD_NEW_TASK;
    node->key = key;
    if(data_len > 0)
        memcpy(node->private_data, data, data_len);

    return AddNodeToTaskQueue(task_queue, node);
}

static inline int GetNodeFromTaskQueue( QUEUE_HEADER *task_queue,
                                        QUEUE_ENTRY_DATA **node,
                                        int timeout )
{
    QUEUE_ENTRY_DATA *tNode = NULL;
    struct timeval now;
    struct timespec outtime;
    int ret = 0;
    
    if(NULL == task_queue || NULL == node)
        return THREAD_POOL_INVALID_ARGUMENT;

    pthread_mutex_lock(&task_queue->q_mutex);

    gettimeofday(&now, NULL);
    outtime.tv_sec = now.tv_sec + timeout;
    outtime.tv_nsec = now.tv_usec * 1000;
    
    if(list_empty(&task_queue->h))
    {
        ret = pthread_cond_timedwait(&task_queue->wake_cond, &task_queue->q_mutex, &outtime);
    }
    if(!list_empty(&task_queue->h))
    {
        tNode = list_entry(task_queue->h.next, QUEUE_ENTRY_DATA, e);
        list_del(&tNode->e);
        task_queue->num--;
        if(tNode->type == ADD_NEW_TASK)
            task_queue->t_num --;
    }
    else
    {
        task_queue->num = 0;
        task_queue->t_num = 0;
    }
    
    pthread_mutex_unlock(&task_queue->q_mutex);

    *node = tNode;
    if(*node != NULL)
        return THREAD_POOL_NO_ERROR;

    if(ret == ETIMEDOUT)
        return THREAD_POOL_NO_DATA_IN_QUEUE;

    return THREAD_POOL_QUEUE_WAIT_EXCEPTION;
}

static inline BOOL TaskQueueIsEmpty(QUEUE_HEADER *task_queue)
{
    pthread_mutex_lock(&task_queue->q_mutex);

    if(list_empty(&task_queue->h))
    {
        task_queue->num = 0;
        task_queue->t_num = 0;
        pthread_mutex_unlock(&task_queue->q_mutex);
        return TRUE;
    }
    
    pthread_mutex_unlock(&task_queue->q_mutex);
    return FALSE;
}

static inline int TaskQueueNodeNumber(QUEUE_HEADER *task_queue)
{
    int num = 0;
    pthread_mutex_lock(&task_queue->q_mutex);

    if(list_empty(&task_queue->h))
    {
        task_queue->num = 0;
        task_queue->t_num = 0;
        pthread_mutex_unlock(&task_queue->q_mutex);
        return 0;
    }

    num = task_queue->num;
    
    pthread_mutex_unlock(&task_queue->q_mutex);

    return num;
}

static inline int TaskQueueNodeTaskNumber(QUEUE_HEADER *task_queue)
{
    int num = 0;
    pthread_mutex_lock(&task_queue->q_mutex);

    if(list_empty(&task_queue->h))
    {
        task_queue->num = 0;
        task_queue->t_num = 0;
        pthread_mutex_unlock(&task_queue->q_mutex);
        return 0;
    }

    num = task_queue->t_num;
    
    pthread_mutex_unlock(&task_queue->q_mutex);

    return num;
}

typedef enum
{
    THREAD_NOT_IN_QUEUE = 0,
    THREAD_IN_FREE_EMPTY_QUEUE,
    THREAD_IN_FREE_RUNNING_QUEUE,
    THREAD_IN_LOW_PRIORITY_QUEUE,
    THREAD_IN_HIGH_PRIORITY_QUEUE,
} THREAD_QUEUE_TYPE;

/* Thread pool management. */
typedef struct __thread_data__
{
    struct list_head    e;
    int                 p_index;
    int                 t_index;
    pthread_t           tid;
    ThreadPoolCallBackFunc  *call_back;
    THREAD_TYPE         type;
    BOOL                high_priority;
    BOOL                auto_free;
    BOOL                isBusy;

    struct list_head    s_thread_e;     /* 子线程链表指针 */
    struct list_head    s_thread_h;     /* 子线程链表表头 */
    int                 s_thread_num;   /* 子线程数 */
    int                 max_concurrent_tasks;

    BOOL                is_sub_thread;
    BOOL                task_forward;
    THREAD_QUEUE_TYPE   queue_type;
    int                 is_waiting;
    QUEUE_HEADER        task_queue;
    
    unsigned long       task_count;
    time_t              busy_start_time;

    char                private_data[];
} __attribute__((aligned(8))) POOL_THREAD_DATA;

typedef struct __thread_header__
{
    struct list_head    h;
    int                 num;
} __attribute__((aligned(8))) THREAD_HEADER;

typedef struct __thread_group_data__
{
    int number;
    int s_index;
    POOL_THREAD_DATA     *thread_array;
} THREAD_GROUP_DATA;

typedef struct __common_thread_pool_header
{
    BOOL                    isUsed;
    int                     p_index;
    int                     max_threads;
    int                     min_high_priority_threads;
    int                     min_running_threads;
    THREAD_TYPE             type;
    ThreadPoolCallBackFunc  call_back;
    pthread_mutex_t         t_mutex;

    THREAD_HEADER           free_empty_threads;     /* Free empty thread queue */
    THREAD_HEADER           free_running_threads;   /* Free running thread queeue */
    THREAD_HEADER           low_priority_threads;   /* Low priority busy thread queue */
    THREAD_HEADER           high_priority_threads;  /* Low priority busy thread queue */
    pthread_cond_t          empty_wake_cond;

    // POOL_THREAD_DATA             *thread_array;          /* Array for thead pools */
    THREAD_GROUP_DATA       *thread_groups;
    int                     alloc_group_num;        /* Group numbers actually allocated. */
    int                     alloc_thread_num;       /* Thread areas of thread_array actually allocated. */
    int                     thread_data_len;

    int                     blocked;
} __attribute__((aligned(8))) COMMON_THREAD_POOL_HEADER;

static COMMON_THREAD_POOL_HEADER thread_pools[MAX_THREAD_POOL_NUM];
static pthread_mutex_t thread_pool_global_mutex = PTHREAD_MUTEX_INITIALIZER;
static BOOL isThreadPoolInitialized = FALSE;

static int thread_log(POOL_THREAD_DATA *thread, int log_level, int __line, const char *fmt, ...);

static inline int global_init_thread_pools(void)
{
    if(!isThreadPoolInitialized)
    {
        memset(thread_pools, 0, sizeof(COMMON_THREAD_POOL_HEADER)*MAX_THREAD_POOL_NUM);
        isThreadPoolInitialized = TRUE;
    }
    return THREAD_POOL_NO_ERROR;
}

static inline int InsertThreadIntoThreadQueue(COMMON_THREAD_POOL_HEADER *thread_pool,
                                              THREAD_QUEUE_TYPE new_queue_type,
                                              POOL_THREAD_DATA *thread)
{
    THREAD_HEADER *header = NULL;
    if(thread->queue_type != THREAD_NOT_IN_QUEUE)
    {
        thread_log(thread, THREAD_POOL_ERROR, __LINE__,
                           "Current thread is already in a queue, type: %d",
                           thread->queue_type);
        return THREAD_POOL_INVALID_ARGUMENT;
    }

    if(new_queue_type == THREAD_IN_FREE_EMPTY_QUEUE)
        header = &thread_pool->free_empty_threads;
    else if(new_queue_type == THREAD_IN_FREE_RUNNING_QUEUE)
        header = &thread_pool->free_running_threads;
    else if(new_queue_type == THREAD_IN_LOW_PRIORITY_QUEUE)
        header = &thread_pool->low_priority_threads;
    else if(new_queue_type == THREAD_IN_HIGH_PRIORITY_QUEUE)
        header = &thread_pool->high_priority_threads;

    if(header)
    {
        list_add_tail(&thread->e, &header->h);
        header->num ++;
        thread->queue_type = new_queue_type;
        return THREAD_POOL_NO_ERROR;
    }
    else
    {
        thread_log(thread, THREAD_POOL_ERROR, __LINE__,
                           "New queue type is error: %d",
                           new_queue_type);
        return THREAD_POOL_INVALID_ARGUMENT;
    }
}

static inline BOOL ThreadQueueAbnormal(POOL_THREAD_DATA *thread)
{
    struct list_head *l;
    
    if(thread == NULL)
        return TRUE;

    l = &thread->e;
    if(thread->e.next == LIST_POISON1 || thread->e.next == l)
        return TRUE;
    else
        return FALSE;
}

/*
 *  It must be sure that the thread is REALLY in the queue before calling this function.
 */
static inline int RemoveThreadFromThreadQueue(COMMON_THREAD_POOL_HEADER *thread_pool, POOL_THREAD_DATA *thread)
{
    THREAD_HEADER *header = NULL;
    if(thread->queue_type == THREAD_NOT_IN_QUEUE)
    {
        thread_log(thread, THREAD_POOL_ERROR, __LINE__,
                           "Current thread is not in queue");
        return THREAD_POOL_INVALID_ARGUMENT;
    }
    
    if(thread->queue_type == THREAD_IN_FREE_EMPTY_QUEUE)
        header = &thread_pool->free_empty_threads;
    else if(thread->queue_type == THREAD_IN_FREE_RUNNING_QUEUE)
        header = &thread_pool->free_running_threads;
    else if(thread->queue_type == THREAD_IN_LOW_PRIORITY_QUEUE)
        header = &thread_pool->low_priority_threads;
    else if(thread->queue_type == THREAD_IN_HIGH_PRIORITY_QUEUE)
        header = &thread_pool->high_priority_threads;
    
    if(ThreadQueueAbnormal(thread))
    {
        thread_log(thread, THREAD_POOL_FATAL, __LINE__,
                           "Current thread's queue pointer is abnormal!");
    }
    else if(header)
    {
        thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                           "Free current thread from queue: %d", thread->queue_type);
        list_del(&thread->e);
        thread->queue_type = THREAD_NOT_IN_QUEUE;
        header->num --;
    }
    return THREAD_POOL_NO_ERROR;
}

static void *StartManagementThread(void *para);
static int thread_pool_log(COMMON_THREAD_POOL_HEADER *thread_pool,
                           int log_level, int __line, const char *fmt, ...)
{
    int ret = 0;
    if(thread_pool && thread_pool->call_back.print_func)
    {
        char temp[128];
        va_list ap;

        sprintf(temp, "[ %d ] : pool %d", __line, thread_pool->p_index);
        va_start(ap,fmt);
        ret = thread_pool->call_back.print_func(log_level, temp, fmt, ap);
        va_end(ap);
    }

    return ret;
}

static inline void *ThreadHeaderPtr(COMMON_THREAD_POOL_HEADER *thread_pool, int t_index)
{
    int i;
    THREAD_GROUP_DATA *group;
    for(i=0; i<thread_pool->alloc_group_num; i++)
    {
        group = &thread_pool->thread_groups[i];
        if(group->number == 0)
            break;
        if(t_index >= group->s_index && t_index < group->s_index + group->number)
        {
            int offset = t_index - group->s_index;
            return ((void *)group->thread_array + thread_pool->thread_data_len*offset);
        }
    }

    return NULL;
}

static inline void FreeThreadGroups(COMMON_THREAD_POOL_HEADER *thread_pool)
{
    int i;
    THREAD_GROUP_DATA *group;
    if(thread_pool->thread_groups)
    {
        for(i=0; i<thread_pool->alloc_group_num; i++)
        {
            group = &thread_pool->thread_groups[i];
            FREE_IF_NOT_NULL(group->thread_array);
            group->s_index = 0;
            group->number = 0;
        }
        FREE_IF_NOT_NULL(thread_pool->thread_groups);
    }
}

static inline void InitThreadData(COMMON_THREAD_POOL_HEADER *thread_pool,
                                  POOL_THREAD_DATA *thread, int t_index)
{
    INIT_LIST_HEAD(&thread->e);
    thread->p_index = thread_pool->p_index;
    thread->t_index = t_index;
    thread->tid = 0;
    thread->type = thread_pool->type;
    thread->call_back = &thread_pool->call_back;
    thread->high_priority = FALSE;
    thread->auto_free = FALSE;
    thread->isBusy = FALSE;
    thread->busy_start_time  = 0;
    thread->task_forward = FALSE;
    INIT_LIST_HEAD(&thread->s_thread_h);
    INIT_LIST_HEAD(&thread->s_thread_e);
    thread->s_thread_num = 0;
    thread->max_concurrent_tasks = 1;
    thread->is_sub_thread = FALSE;
    InitializeTaskQueue(&thread->task_queue);
    thread->is_waiting = 0;
    thread->task_count = 0;
    thread->queue_type = THREAD_NOT_IN_QUEUE;
    return;
}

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
                        int min_running_threads, int *pool_index)
{
    int ret, i, ret_v = THREAD_POOL_NO_ERROR;
    int p_index = -1;
    pthread_t m_tid;
    COMMON_THREAD_POOL_HEADER *thread_pool;

    if(NULL == callbackFunc || NULL == pool_index)
        return THREAD_POOL_INVALID_ARGUMENT;

    *pool_index = p_index;

    if(NULL == callbackFunc->loop_task_func)
        return THREAD_POOL_INVALID_ARGUMENT;

    if(type != LOOP_TASK_THREAD && type != SINGLE_TASK_THREAD)
        return THREAD_POOL_INVALID_THREAD_TYPE;

    if( max_threads < MIN_THREADS_PER_POOL ||
        max_threads > MAX_THREADS_PER_POOL ||
        max_threads <= min_num_for_high_priority ||
        max_threads < min_running_threads )
    {
        return THREAD_POOL_INVALID_THREAD_NUMBER;
    }

    pthread_mutex_lock(&thread_pool_global_mutex);

    global_init_thread_pools();

    for(i=0; i<MAX_THREAD_POOL_NUM; i++)
    {
        thread_pool = &thread_pools[i];
        if(!thread_pool->isUsed)
        {
            int j;
            int g_ta_size, t_size;
            int real_group_num;
            int alloc_factor;
            int alloc_group_num;
            THREAD_GROUP_DATA *group;
            POOL_THREAD_DATA *thread;
            
            memset(thread_pool, 0, sizeof(COMMON_THREAD_POOL_HEADER));
            pthread_mutex_init(&thread_pool->t_mutex, NULL);
            pthread_cond_init(&thread_pool->empty_wake_cond, NULL);

            pthread_mutex_lock(&thread_pool->t_mutex);

            thread_pool->p_index = i;
            thread_pool->max_threads = max_threads;
            thread_pool->min_high_priority_threads = min_num_for_high_priority;
            thread_pool->min_running_threads = min_running_threads;
            thread_pool->call_back.loop_task_func = callbackFunc->loop_task_func;
            thread_pool->call_back.timeout_callback_func = callbackFunc->timeout_callback_func;
            thread_pool->call_back.free_callback_func = callbackFunc->free_callback_func;
            thread_pool->call_back.exit_callback_func = callbackFunc->exit_callback_func;
            thread_pool->call_back.print_func = callbackFunc->print_func;
            thread_pool->type = type;
            
            thread_pool->thread_data_len = sizeof(POOL_THREAD_DATA)+private_data_len;

            /* 根据最大线程数计算实际需要的分组(real_group_num)，每分组32个线程 */
            real_group_num = FxGroupNum(max_threads, THREAD_NUMBER_PER_GROUP);

            /*
             *  分配分组数必须是8的倍数，据此算出需分配的分组数(alloc_group_num),
             *  并算出分组数占用空间大小(t_size)
             */
            alloc_factor = FxGroupNum(real_group_num, THREAD_GROUP_ADD_STEP);
            alloc_group_num = alloc_factor * THREAD_GROUP_ADD_STEP;
            t_size = sizeof(THREAD_GROUP_DATA) * alloc_group_num;

            /* 为实际分组分配空间，并清0 */
            thread_pool->thread_groups = FxMalloc(t_size);
            if(NULL == thread_pool->thread_groups)
            {
                pthread_mutex_unlock(&thread_pool->t_mutex);
                thread_pool_log(thread_pool, THREAD_POOL_FATAL, __LINE__,
                                "Failed to allocate memory for thread group!");
                ret_v = THREAD_POOL_MEMORY_ALLOC_FAILED;
                break;
            }
            memset((void *)thread_pool->thread_groups, 0, t_size);
            thread_pool->alloc_group_num = alloc_group_num;
            
            /* 为实际需要的分组分配线程数据空间(thread_array)，大小为g_ta_size */
            g_ta_size = thread_pool->thread_data_len*THREAD_NUMBER_PER_GROUP;
            for(j=0; j<real_group_num; j++)
            {
                group = &thread_pool->thread_groups[j];
                group->thread_array = FxMalloc(g_ta_size);
                if(NULL == group->thread_array)
                {
                    FreeThreadGroups(thread_pool);
                    thread_pool_log(thread_pool, THREAD_POOL_FATAL, __LINE__,
                                    "Failed to allocate memory for thread_array!");
                    ret_v = THREAD_POOL_MEMORY_ALLOC_FAILED;
                    break;
                }
                /* 初始化每个分组的线程数据空间，并初始化分组起始线程index和线程数 */
                memset((void *)group->thread_array, 0, g_ta_size);
                group->s_index = j*THREAD_NUMBER_PER_GROUP;
                group->number = THREAD_NUMBER_PER_GROUP;
            }
            if(ret_v != THREAD_POOL_NO_ERROR)
            {
                pthread_mutex_unlock(&thread_pool->t_mutex);
                break;
            }

            /*
             *  alloc_group_num: 实际分配了内存空间的所有组(包括冗余不用的)
             *  alloc_thread_num: 实际分配了内存空间的所有线程头(>=max_threads)
             */
            thread_pool->alloc_group_num = alloc_group_num;
            thread_pool->alloc_thread_num = real_group_num * THREAD_NUMBER_PER_GROUP;
            
            INIT_LIST_HEAD(&thread_pool->free_empty_threads.h);
            INIT_LIST_HEAD(&thread_pool->free_running_threads.h);
            INIT_LIST_HEAD(&thread_pool->low_priority_threads.h);
            INIT_LIST_HEAD(&thread_pool->high_priority_threads.h);
            for(j=0; j<thread_pool->alloc_thread_num; j++)
            {
                thread = (POOL_THREAD_DATA *)ThreadHeaderPtr(thread_pool, j);
                InitThreadData(thread_pool, thread, j);
                if(j < thread_pool->max_threads)
                {
                    /* 线程空间会有冗余，但只将规定范围内的插入空闲队列 */
                    InsertThreadIntoThreadQueue(thread_pool, THREAD_IN_FREE_EMPTY_QUEUE, thread);
                }
                else
                {
                    thread_log(thread, THREAD_POOL_WARN, __LINE__,
                               "Thread is beyond valid index range, max_threads=%d",
                               thread_pool->max_threads);
                }
            }
            thread_pool->blocked = 0;
            pthread_mutex_unlock(&thread_pool->t_mutex);
            thread_pool_log(thread_pool, THREAD_POOL_INFO, __LINE__,
                            "Thread pool is created, max_threads : %d, "
                            "reserved for high priority : %d, "
                            "free running threads : %d, type : %d, "
                            "alloc_factor:%d, alloc_group_num:%d, "
                            "alloc_thread_num:%d, thread_data_len:%d",
                            max_threads, min_num_for_high_priority,
                            min_running_threads, (int)type,
                            alloc_factor, alloc_group_num,
                            thread_pool->alloc_thread_num, thread_pool->thread_data_len);

            ret = pthread_create(&m_tid, NULL, &StartManagementThread, (void *)thread_pool);
            if(ret != 0)
            {
                thread_pool_log(thread_pool, THREAD_POOL_FATAL, __LINE__,
                                "Failed to start management thread!");
                pthread_mutex_lock(&thread_pool->t_mutex);
                FreeThreadGroups(thread_pool);
                pthread_mutex_unlock(&thread_pool->t_mutex);
                ret_v = THREAD_POOL_START_THREAD_FAILED;
                break;
            }

            thread_pool->isUsed = TRUE;
            p_index = i;
            break;
        }
    }
    
    pthread_mutex_unlock(&thread_pool_global_mutex);

    *pool_index = p_index;
    if(p_index < 0)
    {
        ret_v = THREAD_POOL_NO_ENOUGH_THREAD_POOL;
    }
    return ret_v;
}

static inline BOOL ThreadPoolIsFree(COMMON_THREAD_POOL_HEADER *thread_pool)
{
    pthread_mutex_lock(&thread_pool_global_mutex);

    global_init_thread_pools();
    if(!thread_pool->isUsed)
    {
        pthread_mutex_unlock(&thread_pool_global_mutex);
        return TRUE;
    }
    
    pthread_mutex_unlock(&thread_pool_global_mutex);

    return FALSE;
}

int GetThreadsPoolSize(int pool_index, int *max_threads)
{
    COMMON_THREAD_POOL_HEADER *thread_pool;

    if(pool_index < 0 || pool_index >= MAX_THREAD_POOL_NUM || NULL == max_threads)
        return THREAD_POOL_INVALID_POOL_INDEX;

    thread_pool = &thread_pools[pool_index];

    pthread_mutex_lock(&thread_pool->t_mutex);
    *max_threads = thread_pool->max_threads;
    pthread_mutex_unlock(&thread_pool->t_mutex);

    return 0;
}

static int ForceTaskThreadExit(POOL_THREAD_DATA *thread);
static int ForceTaskThreadFree(POOL_THREAD_DATA *thread);

int ResizeThreadPool(int pool_index, int new_threads)
{
    int ret = THREAD_POOL_NO_ERROR;
    COMMON_THREAD_POOL_HEADER *thread_pool;
    int old_threads;

    if(pool_index < 0 || pool_index >= MAX_THREAD_POOL_NUM)
        return THREAD_POOL_INVALID_POOL_INDEX;

    thread_pool = &thread_pools[pool_index];
    if(ThreadPoolIsFree(thread_pool))
        return THREAD_POOL_THREAD_POOL_IS_FREE;

    pthread_mutex_lock(&thread_pool->t_mutex);

    if( new_threads < MIN_THREADS_PER_POOL ||
        new_threads > MAX_THREADS_PER_POOL ||
        new_threads <= thread_pool->min_high_priority_threads ||
        new_threads < thread_pool->min_running_threads )
    {
        pthread_mutex_unlock(&thread_pool->t_mutex);
        return THREAD_POOL_INVALID_THREAD_NUMBER;
    }
    
    old_threads = thread_pool->max_threads;
    if(new_threads > old_threads)
    {
        int real_group_num, new_group_num, i, s_index;
        THREAD_GROUP_DATA *group;
        POOL_THREAD_DATA *thread;
        
        real_group_num = FxGroupNum(new_threads, THREAD_NUMBER_PER_GROUP);
        if(real_group_num > thread_pool->alloc_group_num)
        {
            /* 可使用组不够用，则重新分配组空间 */
            THREAD_GROUP_DATA *new_thread_groups = NULL;
            int new_group_factor;
            int t_size;

            new_group_factor = FxGroupNum(real_group_num, THREAD_GROUP_ADD_STEP);
            new_group_num = new_group_factor * THREAD_GROUP_ADD_STEP;
            t_size = sizeof(THREAD_GROUP_DATA) * new_group_num;
            new_thread_groups = FxMalloc(t_size);
            if(NULL == new_thread_groups)
            {
                
                pthread_mutex_unlock(&thread_pool->t_mutex);
                thread_pool_log(thread_pool, THREAD_POOL_FATAL, __LINE__,
                                "Failed to allocate memory for thread group!");
                return THREAD_POOL_MEMORY_ALLOC_FAILED;
            }

            /* 初始化新组空间，将旧组空间数据拷贝到新组空间，并替换 */
            memset((void *)new_thread_groups, 0, t_size);
            memcpy((void *)new_thread_groups,
                   (void *)thread_pool->thread_groups,
                   thread_pool->alloc_group_num*sizeof(THREAD_GROUP_DATA));
            FREE_IF_NOT_NULL(thread_pool->thread_groups);
            thread_pool->thread_groups = new_thread_groups;
            thread_pool->alloc_group_num = new_group_num;
        }
        
        /* 检查thread_array是否够用 */
        for(i=0; i<thread_pool->alloc_group_num; i++)
        {
            s_index = i*THREAD_NUMBER_PER_GROUP;
            group = &thread_pool->thread_groups[i];
            if(new_threads < s_index)
            {
                /* 新的线程数不会使用本组及以后空间，所以直接退出 */
                break;
            }
            if(group->number == 0)
            {
                /* 本组thread_array尚未分配空间，则分配 */
                int g_ta_size = thread_pool->thread_data_len*THREAD_NUMBER_PER_GROUP;
                group->thread_array = FxMalloc(g_ta_size);
                if(NULL == group->thread_array)
                {
                    pthread_mutex_unlock(&thread_pool->t_mutex);
                    thread_pool_log(thread_pool, THREAD_POOL_FATAL, __LINE__,
                                    "Failed to allocate memory for thread_array!");
                    return THREAD_POOL_MEMORY_ALLOC_FAILED;
                }
                memset((void *)group->thread_array, 0, g_ta_size);
                group->s_index = s_index;
                group->number = THREAD_NUMBER_PER_GROUP;
                thread_pool->alloc_thread_num = s_index + THREAD_NUMBER_PER_GROUP;
            }
        }

        /* 初始化新增的线程空间 */
        thread_pool->max_threads = new_threads;
        for(i=old_threads; i<thread_pool->alloc_thread_num; i++)
        {
            thread = (POOL_THREAD_DATA *)ThreadHeaderPtr(thread_pool, i);
            /* 部分线程可能仍在队列中，无需初始化 */
            if(thread->queue_type == THREAD_NOT_IN_QUEUE)
            {
                InitThreadData(thread_pool, thread, i);
                if(i < thread_pool->max_threads)
                {
                    /* 线程空间会有冗余，只将规定范围内的插入空闲队列 */
                    InsertThreadIntoThreadQueue(thread_pool, THREAD_IN_FREE_EMPTY_QUEUE, thread);
                }
                else
                {
                    thread_log(thread, THREAD_POOL_WARN, __LINE__,
                               "Thread is beyond valid index range, max_threads=%d",
                               thread_pool->max_threads);
                }
            }
        }
        thread_pool_log(thread_pool, THREAD_POOL_INFO, __LINE__,
                        "Thread number is re-sized to %d!", new_threads);
    }
    else if(new_threads < old_threads)
    {
        int num;
        struct list_head *pos;
        struct list_head *n;
        POOL_THREAD_DATA *thread;
        
        /* 将最大线程数减小，多出的线程在后面慢慢回收 */
        thread_pool->max_threads = new_threads;

        /* 检查free_runnning_queue，将其中大于等于new_threads的线程退出 */
        num = 0;
        list_for_each_safe(pos, n, &thread_pool->free_running_threads.h)
        {
            thread = list_entry(pos, POOL_THREAD_DATA, e);
            if(thread->isBusy)
            {
                // Exception.
                thread_log(thread, THREAD_POOL_WARN, __LINE__,
                           "Thread in free running queue is busy, force it to be free.");
                if(thread->tid > 0)
                {
                    /* 异常忙线程，强制要求其释放 */
                    ForceTaskThreadFree(thread);
                }
                else
                    thread->isBusy = FALSE;
            }

            if(thread->t_index >= new_threads)
            {
                /* 对大于等于new_threads的线程，强制要求退出 */
                RemoveThreadFromThreadQueue(thread_pool, thread);
                if(thread->tid > 0)
                {
                    ForceTaskThreadExit(thread);
                }
                else
                {
                    /* 线程未启动，则直接移出队列 */
                }
                continue;
            }

            num ++;
        }
        thread_pool->free_running_threads.num = num;

        /* 检查free_empty_threads，将其中大于等于new_threads的线程移出队列 */
        num = 0;
        list_for_each_safe(pos, n, &thread_pool->free_empty_threads.h)
        {
            thread = list_entry(pos, POOL_THREAD_DATA, e);
            if(thread->isBusy)
            {
                // Exception.
                thread_log(thread, THREAD_POOL_WARN, __LINE__,
                           "Thread in free empty queue is busy, force it to be free.");
                if(thread->tid > 0)
                {
                    /* 异常忙线程，强制要求其释放 */
                    ForceTaskThreadFree(thread);
                }
                else
                {
                    thread->tid = 0;
                    thread->isBusy = FALSE;
                    thread->high_priority = FALSE;
                    thread->task_forward = FALSE;
                    thread->is_sub_thread = FALSE;
                    thread->is_waiting = 0;
                    thread->task_count = 0;
                }
            }

            if(thread->t_index >= thread_pool->max_threads)
            {
                RemoveThreadFromThreadQueue(thread_pool, thread);
                if(thread->tid > 0)
                {
                    // Exception.
                    thread_log(thread, THREAD_POOL_WARN, __LINE__,
                               "Thread in free empty queue is running, force it to exit.");
                    ForceTaskThreadExit(thread);
                }
                else
                {
                    /* 直接移出队列，不再使用 */
                }
                continue;
            }

            num ++;
        }
        thread_pool->free_empty_threads.num = num;

        thread_pool_log(thread_pool, THREAD_POOL_INFO, __LINE__,
                        "Thread number is re-sized to %d!", new_threads);
    }

    pthread_mutex_unlock(&thread_pool->t_mutex);
    return ret;
}

/* Thread management. */
static int thread_log(POOL_THREAD_DATA *thread, int log_level, int __line, const char *fmt, ...)
{
    int ret = 0;
    if(thread && thread->call_back && thread->call_back->print_func)
    {
        char temp[128];
        va_list ap;

        sprintf(temp, "[ %d ] : 0x%lx : %d : %d", __line, (unsigned long)thread->tid,
                                                  thread->p_index, thread->t_index);
        va_start(ap,fmt);
        ret = thread->call_back->print_func(log_level, temp, fmt, ap);
        va_end(ap);
    }

    return ret;
}

static inline int ResetThreadData(POOL_THREAD_DATA *thread)
{
    thread->tid = 0;
    thread->isBusy = FALSE;
    thread->high_priority = FALSE;
    thread->task_forward = FALSE;
    thread->is_sub_thread = FALSE;
    thread->is_waiting = 0;
    thread->task_count = 0;
    return 0;
}

static int ResetAndRemoveThreadFromRunningQueue(COMMON_THREAD_POOL_HEADER *thread_pool,
                                        POOL_THREAD_DATA *thread)
{
    RemoveThreadFromThreadQueue(thread_pool, thread);
    ResetThreadData(thread);
    if(thread->t_index < thread_pool->max_threads)
    {
        /* t_index小于max_threads时，才进入队列，否则不再使用 */
        InsertThreadIntoThreadQueue(thread_pool, THREAD_IN_FREE_EMPTY_QUEUE, thread);
    }
    return THREAD_POOL_NO_ERROR;
}

static int FreeCurrentThread(POOL_THREAD_DATA *thread)
{
    COMMON_THREAD_POOL_HEADER *thread_pool = NULL;

    thread_pool = &thread_pools[thread->p_index];
    
    pthread_mutex_lock(&thread_pool->t_mutex);

    if(!thread->isBusy)
    {
        pthread_mutex_unlock(&thread_pool->t_mutex);
        return THREAD_POOL_NO_ERROR;
    }
    
    thread->high_priority = FALSE;
    thread->isBusy = FALSE;
    thread->task_forward = FALSE;
    thread->max_concurrent_tasks = 1;
    thread->is_sub_thread = FALSE;
    thread->task_count = 0;
    if(thread->t_index >= thread_pool->max_threads)
    {
        /* 如果线程已不属于可使用范围内的，则强制线程退出 */
        if(thread->queue_type != THREAD_NOT_IN_QUEUE)
        {
            RemoveThreadFromThreadQueue(thread_pool, thread);
        }
        ForceTaskThreadExit(thread);
        thread_log(thread, THREAD_POOL_INFO, __LINE__,
                   "Thread is beyond valid index range, max_threads=%d, "
                   "force it to exit ......",
                   thread_pool->max_threads);
    }
    else if(thread->queue_type == THREAD_IN_FREE_EMPTY_QUEUE)
    {
        /* 如果线程在空闲空队列中，可直接要求其退出，但不移出队列 */
        ForceTaskThreadExit(thread);
    }
    else
    {
        /* 如果线程在其它队列中，则移至空闲运行队列 */
        if(thread->queue_type != THREAD_IN_FREE_RUNNING_QUEUE)
        {
            if(thread->queue_type != THREAD_NOT_IN_QUEUE)
            {
                RemoveThreadFromThreadQueue(thread_pool, thread);
            }
            InsertThreadIntoThreadQueue(thread_pool, THREAD_IN_FREE_RUNNING_QUEUE, thread);
        }
    }
    
    if(thread_pool->blocked > 0)
        pthread_cond_signal(&thread_pool->empty_wake_cond);
    
    if(thread->call_back->free_callback_func)
       thread->call_back->free_callback_func(thread->t_index, thread->private_data); 
    
    pthread_mutex_unlock(&thread_pool->t_mutex);

    return THREAD_POOL_NO_ERROR;
}

static inline BOOL TaskThreadIsBusy(POOL_THREAD_DATA *thread)
{
    COMMON_THREAD_POOL_HEADER *thread_pool = &thread_pools[thread->p_index];
    BOOL threadBusy = FALSE;
    
    pthread_mutex_lock(&thread_pool->t_mutex);

    threadBusy = thread->isBusy;
    
    pthread_mutex_unlock(&thread_pool->t_mutex);

    return threadBusy;
}

static inline BOOL TaskThreadIsInvalid(POOL_THREAD_DATA *thread)
{
    COMMON_THREAD_POOL_HEADER *thread_pool = &thread_pools[thread->p_index];
    BOOL invalid = FALSE;
    
    pthread_mutex_lock(&thread_pool->t_mutex);

    if(thread->t_index >= thread_pool->max_threads)
        invalid = TRUE;
    
    pthread_mutex_unlock(&thread_pool->t_mutex);

    return invalid;
}

static inline int GetThreadsFromPool(COMMON_THREAD_POOL_HEADER *thread_pool,
                                     BOOL is_sub_thread, int max_concurrent_tasks,
                                     BOOL high_priority, BOOL auto_free,
                                     BOOL block_with_no_thread, int *thread_index);

static inline int FreeSubThread(POOL_THREAD_DATA *thread, POOL_THREAD_DATA *s_thread)
{
    list_del(&s_thread->s_thread_e);
    thread->s_thread_num --;
    s_thread->max_concurrent_tasks = 1;
    s_thread->is_sub_thread = FALSE;
    FreeTaskThread(thread->p_index, s_thread->t_index);
    return 0;
}

static inline int FreeAllSubThreads(POOL_THREAD_DATA *thread)
{
    struct list_head *h = &thread->s_thread_h;

    while(!list_empty(h))
    {
        POOL_THREAD_DATA *s_thread = NULL;

        s_thread = (POOL_THREAD_DATA *)list_entry(h->next, POOL_THREAD_DATA, s_thread_e);
        thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                   "Trying to free sub task thread - "
                   "p_index : %d, t_index : %d",
                   thread->p_index, s_thread->t_index);
        FreeSubThread(thread, s_thread);
    }
    
    return 0;
}

static inline int TryFreeEmptyThread(POOL_THREAD_DATA *thread)
{
    if(thread->type == SINGLE_TASK_THREAD)
    {
        thread_log( thread, THREAD_POOL_TRACE, __LINE__,
                    "Trying to free single task thread" );
        FreeTaskThread(thread->p_index, thread->t_index);
    }
    else
    {
        if(thread->task_forward)
        {
            struct list_head *h = &thread->s_thread_h;
            if(!list_empty(h))
            {
                POOL_THREAD_DATA *s_thread = NULL;
                struct list_head *n = h->next;

                while(n != h)
                {
                    s_thread = (POOL_THREAD_DATA *)list_entry(n, POOL_THREAD_DATA, s_thread_e);
                    n = n->next;
                    if(TaskQueueNodeNumber(&s_thread->task_queue) == 0 && s_thread->is_waiting)
                    {
                        thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                                   "Trying to free sub task thread - "
                                   "p_index : %d, t_index : %d",
                                   thread->p_index, s_thread->t_index);
                        FreeSubThread(thread, s_thread);
                    }
                }
            }

            if( list_empty(h) &&
                (thread->auto_free || TaskThreadIsInvalid(thread)) )
            {
                thread_log( thread, THREAD_POOL_TRACE, __LINE__,
                            "Auto free forward task thread" );
                FreeTaskThread(thread->p_index, thread->t_index);
            }
        }
        else if( !thread->is_sub_thread &&
                 (thread->auto_free || TaskThreadIsInvalid(thread)) )
        {
            thread_log( thread, THREAD_POOL_TRACE, __LINE__,
                        "Auto free normal task thread" );
            FreeTaskThread(thread->p_index, thread->t_index);
        }
    }
    return 0;
}

static void *start_task_thread(void *para)
{
    POOL_THREAD_DATA *thread = (POOL_THREAD_DATA *)para;
    QUEUE_ENTRY_DATA *node = NULL;
    int ret;
    BOOL ThreadShouldExit = FALSE;

    pthread_detach(pthread_self());

    thread_log(thread, THREAD_POOL_DEBUG, __LINE__, "Task thread started, "
                "p_index : %d, t_index : %d, high_priority : %d, auto_free : %d, "
                "task_forward : %d, max_concurrent_tasks : %d",
                thread->p_index, thread->t_index, (int)thread->high_priority,
                (int)thread->auto_free, (int)thread->task_forward,
                thread->max_concurrent_tasks);

    while(TRUE)
    {
        thread->is_waiting ++;
        ret = GetNodeFromTaskQueue(&thread->task_queue, &node, 1);
        if(ret == THREAD_POOL_NO_ERROR)
        {
            if(node)
            {
                thread->is_waiting = 0;
                if(node->type == FREE_THREADS)
                {
                    thread_log(thread, THREAD_POOL_TRACE, __LINE__, "Free task thread, "
                               "high_priority : %d, auto_free : %d, "
                               "task_forward : %d, max_concurrent_tasks : %d",
                               (int)thread->high_priority, (int)thread->auto_free,
                               (int)thread->task_forward, thread->max_concurrent_tasks);
                    if(thread->task_forward && !list_empty(&thread->s_thread_h))
                    {
                        FreeAllSubThreads(thread);
                    }
                    // Free current thread right now.
                    FreeCurrentThread(thread);
                }
                else if(node->type == THREAD_EXIT)
                {
                    thread_log(thread, THREAD_POOL_DEBUG, __LINE__,
                               "Receive THREAD_EXIT request");
                    ThreadShouldExit = TRUE;
                }
                else
                {
                    thread->task_count ++;
                    if(node->type == ADD_NEW_TASK)
                    {
                        if(!thread->task_forward)
                        {
                            thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                                       "Trying to run task %ld in %s thread",
                                       node->key, thread->is_sub_thread?"sub":"normal");
                            thread->call_back->loop_task_func(thread->t_index, thread->private_data, node->key, node->private_data);
                        }
                        else
                        {
                            int t_index;
                            POOL_THREAD_DATA *s_thread = NULL;
                            COMMON_THREAD_POOL_HEADER *thread_pool = &thread_pools[thread->p_index];
                            
                            if(list_empty(&thread->s_thread_h))
                            {
                                /* If no sub-thread, then running task immediately. */
                                thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                                           "Trying to run task %ld in forward thread",
                                           node->key);
                                thread->call_back->loop_task_func(thread->t_index, thread->private_data, node->key, node->private_data);

                                /* If too many tasks in queue, then try to get a sub-thread to do it. */
                                if(TaskQueueNodeNumber(&thread->task_queue) > SUB_THREAD_ADD_THRESHOLD)
                                {
                                    thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                                               "Trying to get a new sub-thread.");
                                    ret = GetThreadsFromPool(thread_pool, TRUE,
                                                             thread->max_concurrent_tasks,
                                                             thread->high_priority,
                                                             FALSE, FALSE, &t_index);
                                    if(ret == THREAD_POOL_NO_ERROR)
                                    {
                                        s_thread = (POOL_THREAD_DATA *)ThreadHeaderPtr(thread_pool, t_index);
                                        list_add_tail(&s_thread->s_thread_e, &thread->s_thread_h);
                                        thread->s_thread_num ++;
                                        thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                                                   "Get a new sub-thread, index: %d.",
                                                   s_thread->t_index);
                                    }
                                    else
                                    {
                                        thread_log(thread, THREAD_POOL_DEBUG, __LINE__,
                                                   "Failed to get a new sub-thread, ret=%d", ret);
                                    }
                                }
                            }
                            else
                            {
                                int i = 0;
                                int n, num = 0;
                                POOL_THREAD_DATA *d_thread = NULL;
                                BOOL s_run = TRUE;
                                
                                /* Try to choose a sub-thread to run the task. */
                                list_for_each_entry(s_thread, &thread->s_thread_h, s_thread_e)
                                {
                                    n = TaskQueueNodeNumber(&s_thread->task_queue);
                                    if(i == 0 || num > n)
                                    {
                                        d_thread = s_thread;
                                        num = n;
                                    }
                                    i++;
                                }

                                if(d_thread == NULL)
                                {
                                    thread_log(thread, THREAD_POOL_FATAL, __LINE__,
                                               "No sub-thread is found.");
                                    s_run = FALSE;
                                }
                                else if(num == 0)
                                {
                                    thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                                               "Choose a sub-thread index %d to run task %ld",
                                               d_thread->t_index, node->key);
                                    s_run = TRUE;
                                }
                                else if(thread->s_thread_num < thread->max_concurrent_tasks - 1)
                                {
                                    /* If all sub-threads are busy, then add a new one. */
                                    thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                                               "Trying to get a new sub-thread.");
                                    ret = GetThreadsFromPool(thread_pool, TRUE,
                                                             thread->max_concurrent_tasks,
                                                             thread->high_priority,
                                                             FALSE, FALSE, &t_index);
                                    if(ret == THREAD_POOL_NO_ERROR)
                                    {
                                        d_thread = (POOL_THREAD_DATA *)ThreadHeaderPtr(thread_pool, t_index);
                                        list_add_tail(&d_thread->s_thread_e, &thread->s_thread_h);
                                        thread->s_thread_num ++;
                                        s_run = TRUE;
                                        thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                                                   "Get a new sub-thread, index: %d.",
                                                   d_thread->t_index);
                                    }
                                    else
                                    {
                                        thread_log(thread, THREAD_POOL_DEBUG, __LINE__,
                                                   "Failed to get a new sub-thread, ret=%d", ret);
                                        s_run = FALSE;
                                    }
                                }
                                else
                                    s_run = FALSE;

                                if(s_run)
                                {
                                    thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                                               "Forward task(%ld) to sub-thread index : %d",
                                               node->key, d_thread->t_index);
                                    AddNodeToTaskQueue(&d_thread->task_queue, node);
                                    node = NULL;
                                }
                                else
                                {
                                    thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                                               "Trying to run task %ld in forward thread",
                                               node->key);
                                    thread->call_back->loop_task_func(thread->t_index, thread->private_data, node->key, node->private_data);
                                }
                            }
                        }
                    }

                    if(thread->isBusy && TaskQueueIsEmpty(&thread->task_queue))
                    {
                        TryFreeEmptyThread(thread);
                    }
                }
                FREE_IF_NOT_NULL(node);
            }
        }
        else if(ret == THREAD_POOL_NO_DATA_IN_QUEUE)
        {
            if( thread->isBusy &&
                ( thread->task_count > 0 ||
                  time(NULL) - thread->busy_start_time > 1 ) &&
                TaskQueueIsEmpty(&thread->task_queue) )
            {
                if(thread->call_back->timeout_callback_func)
                   thread->call_back->timeout_callback_func(thread->t_index, thread->private_data); 
                TryFreeEmptyThread(thread);
            }
        }
        else
        {
            /* Exception happened, wait a while. */
            Fx_mssleep(1);
        }

        if(ThreadShouldExit)
        {
            /* 线程退出前，检查是否已空闲或有无任务可执行。 */
            if(TaskQueueIsEmpty(&thread->task_queue))
            {
                if(TaskThreadIsBusy(thread))
                {
                    /* 尚未空闲，则首先置为空闲 */
                    thread_log(thread, THREAD_POOL_WARN, __LINE__, "Trying to free thread before exiting.");
                    FreeTaskThread(thread->p_index, thread->t_index);
                }
                else
                {
                    /* 正式退出 */
                    COMMON_THREAD_POOL_HEADER *thread_pool = &thread_pools[thread->p_index];
                    thread_log(thread, THREAD_POOL_DEBUG, __LINE__, "Thread exiting ...");
                    pthread_mutex_lock(&thread_pool->t_mutex);
                    ResetThreadData(thread);
                    if(thread->call_back->exit_callback_func)
                       thread->call_back->exit_callback_func(thread->t_index, thread->private_data); 
                    pthread_mutex_unlock(&thread_pool->t_mutex);
                    break;
                }
            }
        }
    }

    return NULL;
}

static inline int DequeueThreadFromFreeQueue(COMMON_THREAD_POOL_HEADER *thread_pool,
                                             BOOL high_priority,
                                             BOOL block_with_no_thread,
                                             POOL_THREAD_DATA **r_thread)
{
    int free_threads_left;
    int running_threads = 0;
    POOL_THREAD_DATA *thread;

    *r_thread = NULL;
    
    pthread_mutex_lock(&thread_pool->t_mutex);

    /* Check how many free threads there are(free empty threads + free running threads). */
    free_threads_left = thread_pool->free_empty_threads.num + thread_pool->free_running_threads.num;
    if(!high_priority)
    {
        /* We should reserve some threads for high priority tasks. */
        int reserved_for_high_priority = thread_pool->min_high_priority_threads - thread_pool->high_priority_threads.num;
        if(reserved_for_high_priority < 0)
            reserved_for_high_priority = 0;
        free_threads_left -= reserved_for_high_priority;
    }

    if(free_threads_left < 1)
    {
        /* If the number of free threads is less than the wanted, just retun. */
        if(block_with_no_thread)
        {
            thread_pool->blocked ++;
            pthread_cond_wait(&thread_pool->empty_wake_cond, &thread_pool->t_mutex);
            thread_pool->blocked --;
        }

        pthread_mutex_unlock(&thread_pool->t_mutex);
        thread_pool_log(thread_pool, THREAD_POOL_WARN, __LINE__,
                        "No enough free threads : %d", free_threads_left);
        return THREAD_POOL_NO_ENOUGH_THREAD;
    }

    running_threads = thread_pool->free_running_threads.num;
    if(running_threads > 0)
    {
        /* Preference for running threads  */
        thread = list_entry(thread_pool->free_running_threads.h.next, POOL_THREAD_DATA, e);
    }
    else
    {
        /* If no running thread left, using empty threads.  */
        thread = list_entry(thread_pool->free_empty_threads.h.next, POOL_THREAD_DATA, e);
    }

    *r_thread = thread;
    RemoveThreadFromThreadQueue(thread_pool, thread);
    if(running_threads > 0)
    {
        thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                   "New thread is got from running queue, number left : %d",
                   thread_pool->free_running_threads.num);
    }
    else
    {
        thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                   "New thread is got from empty queue, number left : %d, and try to start it.",
                   thread_pool->free_empty_threads.num);
    }

    pthread_mutex_unlock(&thread_pool->t_mutex);

    return THREAD_POOL_NO_ERROR;
}

static inline int EnqueueThreadIntoBusyQueue(COMMON_THREAD_POOL_HEADER *thread_pool,
                                             POOL_THREAD_DATA *thread,
                                             BOOL is_sub_thread,
                                             int max_concurrent_tasks,
                                             BOOL high_priority,
                                             BOOL auto_free)
{
    int ret;
    pthread_mutex_lock(&thread_pool->t_mutex);
    
    thread->auto_free = auto_free;
    thread->busy_start_time = time(NULL);
    thread->isBusy = TRUE;

    /*
     *  The first thread is used as forward thread
     *  if more than one thread should be used. And
     *  only its index value is returned to invoker.
     */
    if(is_sub_thread)
    {
        thread_log(thread, THREAD_POOL_TRACE, __LINE__, "Get a sub thread");
        thread->is_sub_thread = TRUE;
        thread->task_forward = FALSE;
    }
    else if(max_concurrent_tasks > 1)
    {
        thread_log(thread, THREAD_POOL_TRACE, __LINE__, "Get a task forward thread");
        thread->is_sub_thread = FALSE;
        thread->task_forward = TRUE;
    }
    else
    {
        thread_log(thread, THREAD_POOL_TRACE, __LINE__, "Get a normal thread");
        thread->is_sub_thread = FALSE;
        thread->task_forward = FALSE;
    }

    INIT_LIST_HEAD(&thread->s_thread_e);
    INIT_LIST_HEAD(&thread->s_thread_h);
    thread->s_thread_num = 0;
    thread->max_concurrent_tasks = max_concurrent_tasks;
    
    if(high_priority)
    {
        InsertThreadIntoThreadQueue(thread_pool, THREAD_IN_HIGH_PRIORITY_QUEUE, thread);
        thread->high_priority = TRUE;
        thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                   "New thread is inserted into high priority queue, number : %d",
                   thread_pool->high_priority_threads.num);
    }
    else
    {
        InsertThreadIntoThreadQueue(thread_pool, THREAD_IN_LOW_PRIORITY_QUEUE, thread);
        thread->high_priority = FALSE;
        thread_log(thread, THREAD_POOL_TRACE, __LINE__,
                   "New thread is inserted into low priority queue, number : %d",
                   thread_pool->low_priority_threads.num);
    }

    if(thread->tid == 0)
    {
        /* startup thread. */
        ret = pthread_create(&thread->tid, NULL, &start_task_thread, (void *)thread);
        if(ret != 0)
        {
            thread_log(thread, THREAD_POOL_ERROR, __LINE__,
                       "Failed to start the new thread, errno:%d, %s",
                       thread_pool->free_empty_threads.num, errno, strerror(errno));
            thread->tid = 0;
        }
    }
    
    pthread_mutex_unlock(&thread_pool->t_mutex);

    return THREAD_POOL_NO_ERROR;
}

static inline int GetThreadsFromPool(COMMON_THREAD_POOL_HEADER *thread_pool,
                                     BOOL is_sub_thread, int max_concurrent_tasks,
                                     BOOL high_priority, BOOL auto_free,
                                     BOOL block_with_no_thread, int *thread_index)
{
    int ret = THREAD_POOL_NO_ERROR;
    POOL_THREAD_DATA *thread;

    while(1)
    {
        ret = DequeueThreadFromFreeQueue(thread_pool,
                                         high_priority,
                                         block_with_no_thread,
                                         &thread);
        if(ret != THREAD_POOL_NO_ERROR)
            return ret;

        if(thread->t_index >= thread_pool->max_threads)
        {
            thread_log(thread, THREAD_POOL_WARN, __LINE__,
                       "Get a thread beyond the valid index range, max_threads=%d",
                       thread_pool->max_threads);
            /* 不在有效范围内，则不再使用该线程，返回重新选1个线程 */
            if(thread->tid > 0)
            {
                /* 线程正在运行，则强制要求线程退出 */
                pthread_mutex_lock(&thread_pool->t_mutex);
                ForceTaskThreadExit(thread);
                pthread_mutex_unlock(&thread_pool->t_mutex);

                thread_log(thread, THREAD_POOL_INFO, __LINE__,
                           "Force thread exit ......",
                           thread_pool->max_threads);
                
                // Wait a while, so let it go into free-empty-threads.
                Fx_mssleep(1);
            }
            /* 线程未运行，则不再进入队列 */
            continue;
        }

        /* 在有效范围内，则退出循环并使用该线程 */
        break;
    }
     
    *thread_index = thread->t_index;
    return EnqueueThreadIntoBusyQueue(thread_pool, thread,
                                      is_sub_thread, max_concurrent_tasks,
                                      high_priority, auto_free);
}

/*
 *  Get free threads for tasks
 *  Input:
 *      pool_index : index of thread pool.
 *      max_concurrent_tasks : Maximum concurrent tasks can be run, default 1.
 *                             For single task thread, this can only be 1.
 *      high_priority : 0 - low priority; 1 - high priority.
 *      auto_free : 
 *                  0 - The thread should be free according to indication;
 *                  1 - The thread should automatically be free if no task found in queue.
 *  Output:
 *      thread_index - index of thread(s).
 *      Return value - error number : 
 *          0 - No error, and thread index is returned by thread_index.
 *      
 */
int GetThreadsForNewTasks_b(int pool_index, int max_concurrent_tasks,
                            BOOL high_priority, BOOL auto_free,
                            BOOL block_with_no_thread, int *thread_index)
{
    COMMON_THREAD_POOL_HEADER *thread_pool = NULL;

    if(NULL == thread_index)
        return THREAD_POOL_INVALID_ARGUMENT;

    *thread_index = -1;
    if(pool_index < 0 || pool_index >= MAX_THREAD_POOL_NUM)
        return THREAD_POOL_INVALID_POOL_INDEX;

    thread_pool = &thread_pools[pool_index];
    if(ThreadPoolIsFree(thread_pool))
        return THREAD_POOL_THREAD_POOL_IS_FREE;

    thread_pool_log(thread_pool, THREAD_POOL_TRACE, __LINE__, "Try to get new threads - "
                                 "max_concurrent_tasks : %d, high_priority : %d, "
                                 "auto_free : %d", max_concurrent_tasks,
                                 (int)high_priority, (int)auto_free);

    if(thread_pool->type == SINGLE_TASK_THREAD && max_concurrent_tasks != 1)
    {
        /* Only one thread may be used for single task thread. */
        thread_pool_log(thread_pool, THREAD_POOL_ERROR, __LINE__,
                        "Invalid max_concurrent_tasks(%d) for single task thread.",
                        max_concurrent_tasks);
        return THREAD_POOL_INVALID_TASK_NUMBER;
    }
    
    if(max_concurrent_tasks > 0 && max_concurrent_tasks <= thread_pool->max_threads)
    {
        int ret = THREAD_POOL_NO_ERROR;

        do
        {
            ret = GetThreadsFromPool(thread_pool, FALSE, max_concurrent_tasks,
                                     high_priority, auto_free,
                                     block_with_no_thread, thread_index);
        } while(block_with_no_thread && ret == THREAD_POOL_NO_ENOUGH_THREAD);

        if(ret == THREAD_POOL_NO_ENOUGH_THREAD)
        {
            thread_pool_log(thread_pool, THREAD_POOL_ERROR, __LINE__,
                            "No enough free threads, max: %d", thread_pool->max_threads);
        }
        return ret;
    }

    thread_pool_log(thread_pool, THREAD_POOL_ERROR, __LINE__,
                    "Invalid max_concurrent_tasks(%d)", max_concurrent_tasks);
    return THREAD_POOL_INVALID_TASK_NUMBER;
}

int GetThreadsForNewTasks(int pool_index, int max_concurrent_tasks,
                          BOOL high_priority, BOOL auto_free, int *thread_index)
{
    return GetThreadsForNewTasks_b( pool_index, max_concurrent_tasks,
                                    high_priority, auto_free, FALSE,
                                    thread_index );
}

int CheckTaskThreadIsExist( int pool_index, int thread_index )
{
    COMMON_THREAD_POOL_HEADER *thread_pool = NULL;
    POOL_THREAD_DATA *thread;
    
    if(pool_index < 0 || pool_index >= MAX_THREAD_POOL_NUM)
        return THREAD_POOL_INVALID_POOL_INDEX;

    thread_pool = &thread_pools[pool_index];
    if(ThreadPoolIsFree(thread_pool))
        return THREAD_POOL_THREAD_POOL_IS_FREE;

    if(thread_index < 0 || thread_index >= thread_pool->alloc_thread_num)
        return THREAD_POOL_INVALID_THREAD_INDEX;

    pthread_mutex_lock(&thread_pool->t_mutex);

    thread = (POOL_THREAD_DATA *)ThreadHeaderPtr(thread_pool, thread_index);
    if(NULL == thread)
    {
        pthread_mutex_unlock(&thread_pool->t_mutex);
        thread_log(thread, THREAD_POOL_WARN, __LINE__, "invalid thread index!!");
        return THREAD_POOL_INVALID_THREAD_INDEX;
    }
    
    pthread_mutex_unlock(&thread_pool->t_mutex);
    
    return THREAD_POOL_NO_ERROR;
}

int GetTaskThreadQueueTaskNumber( int pool_index, int thread_index, int *num )
{
    COMMON_THREAD_POOL_HEADER *thread_pool = NULL;
    POOL_THREAD_DATA *thread;
    
    if(pool_index < 0 || pool_index >= MAX_THREAD_POOL_NUM || num == NULL)
        return THREAD_POOL_INVALID_POOL_INDEX;

    thread_pool = &thread_pools[pool_index];
    if(ThreadPoolIsFree(thread_pool))
        return THREAD_POOL_THREAD_POOL_IS_FREE;

    if(thread_index < 0 || thread_index >= thread_pool->alloc_thread_num)
        return THREAD_POOL_INVALID_THREAD_INDEX;

    *num = 0;
    pthread_mutex_lock(&thread_pool->t_mutex);

    thread = (POOL_THREAD_DATA *)ThreadHeaderPtr(thread_pool, thread_index);
    if(NULL == thread)
    {
        pthread_mutex_unlock(&thread_pool->t_mutex);
        thread_log(thread, THREAD_POOL_WARN, __LINE__, "invalid thread index!!");
        return THREAD_POOL_INVALID_THREAD_INDEX;
    }

    *num = TaskQueueNodeTaskNumber(&thread->task_queue);
    
    pthread_mutex_unlock(&thread_pool->t_mutex);
    
    return THREAD_POOL_NO_ERROR;
}

int AddNewTaskToTaskThread( int pool_index, int thread_index,
                            unsigned long key, void *data, int data_len )
{
    COMMON_THREAD_POOL_HEADER *thread_pool = NULL;
    POOL_THREAD_DATA *thread;
    
    if(pool_index < 0 || pool_index >= MAX_THREAD_POOL_NUM)
        return THREAD_POOL_INVALID_POOL_INDEX;

    thread_pool = &thread_pools[pool_index];
    if(ThreadPoolIsFree(thread_pool))
        return THREAD_POOL_THREAD_POOL_IS_FREE;

    if(thread_index < 0 || thread_index >= thread_pool->alloc_thread_num)
        return THREAD_POOL_INVALID_THREAD_INDEX;

    pthread_mutex_lock(&thread_pool->t_mutex);

    thread = (POOL_THREAD_DATA *)ThreadHeaderPtr(thread_pool, thread_index);
    if(NULL == thread)
    {
        pthread_mutex_unlock(&thread_pool->t_mutex);
        thread_log(thread, THREAD_POOL_WARN, __LINE__, "invalid thread index!!");
        return THREAD_POOL_INVALID_THREAD_INDEX;
    }
    
    if(!thread->isBusy)
    {
        pthread_mutex_unlock(&thread_pool->t_mutex);
        thread_log(thread, THREAD_POOL_WARN, __LINE__, "thread has been freed!!");
        return THREAD_POOL_THREAD_IS_FREE;
    }
    
    if(thread->tid == 0)
    {
        thread_log(thread, THREAD_POOL_TRACE, __LINE__, "Try to start thread ...");
        int ret = pthread_create(&thread->tid, NULL, &start_task_thread, (void *)thread);
        if(ret != 0)
        {
            thread->tid = 0;
            pthread_mutex_unlock(&thread_pool->t_mutex);
            thread_log(thread, THREAD_POOL_FATAL, __LINE__, "Failed to start thread ...");
            return THREAD_POOL_THREAD_NOT_RUNNING;
        }
    }
    
    pthread_mutex_unlock(&thread_pool->t_mutex);

    return AddDataToTaskQueue(&thread->task_queue, key, data, data_len);
}

int FreeTaskThread(int pool_index, int thread_index)
{
    COMMON_THREAD_POOL_HEADER *thread_pool = NULL;
    POOL_THREAD_DATA *thread;
    QUEUE_ENTRY_DATA *node;
    int size;
    int ret;
    
    if(pool_index < 0 || pool_index >= MAX_THREAD_POOL_NUM)
        return THREAD_POOL_INVALID_POOL_INDEX;

    thread_pool = &thread_pools[pool_index];
    if(ThreadPoolIsFree(thread_pool))
        return THREAD_POOL_THREAD_POOL_IS_FREE;

    if(thread_index < 0 || thread_index >= thread_pool->alloc_thread_num)
        return THREAD_POOL_INVALID_THREAD_INDEX;

    pthread_mutex_lock(&thread_pool->t_mutex);

    thread = (POOL_THREAD_DATA *)ThreadHeaderPtr(thread_pool, thread_index);
    if(NULL == thread)
    {
        pthread_mutex_unlock(&thread_pool->t_mutex);
        return THREAD_POOL_INVALID_THREAD_INDEX;
    }
    
    if(!thread->isBusy)
    {
        pthread_mutex_unlock(&thread_pool->t_mutex);
        return THREAD_POOL_NO_ERROR;
    }

    if(thread->tid == 0)
    {
        thread_log(thread, THREAD_POOL_DEBUG, __LINE__, "Try to start thread ...");
        ret = pthread_create(&thread->tid, NULL, &start_task_thread, (void *)thread);
        if(ret != 0)
        {
            thread->tid = 0;
            pthread_mutex_unlock(&thread_pool->t_mutex);
            thread_log(thread, THREAD_POOL_FATAL, __LINE__, "Failed to start thread ...");
            return THREAD_POOL_THREAD_NOT_RUNNING;
        }
    }
    
    size = sizeof(QUEUE_ENTRY_DATA);
    node = (QUEUE_ENTRY_DATA *)FxMalloc(size);
    if(node == NULL)
    {
        thread_log(thread, THREAD_POOL_FATAL, __LINE__, "Failed to allocate memory for FREE task.");
        pthread_mutex_unlock(&thread_pool->t_mutex);
        return THREAD_POOL_MEMORY_ALLOC_FAILED;
    }
    node->type = FREE_THREADS;
    node->key = 0;

    pthread_mutex_unlock(&thread_pool->t_mutex);

    AddNodeToTaskQueue(&thread->task_queue, node);

    return THREAD_POOL_NO_ERROR;
}

int GetFreeThreadNum(int pool_index, int *free_num)
{
    COMMON_THREAD_POOL_HEADER *thread_pool = NULL;

    *free_num = 0;
    if(pool_index < 0 || pool_index >= MAX_THREAD_POOL_NUM)
        return THREAD_POOL_INVALID_POOL_INDEX;

    thread_pool = &thread_pools[pool_index];
    if(ThreadPoolIsFree(thread_pool))
        return THREAD_POOL_THREAD_POOL_IS_FREE;

    pthread_mutex_lock(&thread_pool->t_mutex);
    *free_num = thread_pool->free_empty_threads.num + thread_pool->free_running_threads.num;
    pthread_mutex_unlock(&thread_pool->t_mutex);
    return THREAD_POOL_NO_ERROR;
}

int GetBusyThreadIdByRand(int pool_index, int *thread_index)
{
    COMMON_THREAD_POOL_HEADER *thread_pool = NULL;
    int    index = 0, sum = 0, num = 0;
    struct list_head *pos;
    struct list_head *n;
    POOL_THREAD_DATA *thread;

    
    if(pool_index < 0 || pool_index >= MAX_THREAD_POOL_NUM)
        return THREAD_POOL_INVALID_POOL_INDEX;

    thread_pool = &thread_pools[pool_index];
    if(ThreadPoolIsFree(thread_pool))
        return THREAD_POOL_THREAD_POOL_IS_FREE;

    pthread_mutex_lock(&thread_pool->t_mutex);
    sum = thread_pool->low_priority_threads.num + thread_pool->high_priority_threads.num;
    index = rand() % sum;

    list_for_each_safe(pos, n, &thread_pool->low_priority_threads.h)
    {
        thread = list_entry(pos, POOL_THREAD_DATA, e);
        if(num == index)
        {
           *thread_index = thread->t_index;
            pthread_mutex_unlock(&thread_pool->t_mutex);
            return THREAD_POOL_NO_ERROR;            
        }
        num++;
    }

    list_for_each_safe(pos, n, &thread_pool->high_priority_threads.h)
    {
        thread = list_entry(pos, POOL_THREAD_DATA, e);
        if(num == index)
        {
           *thread_index = thread->t_index;
            pthread_mutex_unlock(&thread_pool->t_mutex);
            return THREAD_POOL_NO_ERROR;            
        }
        num++;
    }
    
    pthread_mutex_unlock(&thread_pool->t_mutex);
    return THREAD_POOL_NO_DATA_IN_QUEUE;
}

static int ForceTaskThreadExit(POOL_THREAD_DATA *thread)
{
    QUEUE_ENTRY_DATA *node;
    
    if(thread->tid == 0)
        return THREAD_POOL_THREAD_NOT_RUNNING;
    
    node = (QUEUE_ENTRY_DATA *)FxMalloc(sizeof(QUEUE_ENTRY_DATA));
    if(node == NULL)
    {
        thread_log(thread, THREAD_POOL_FATAL, __LINE__, "Failed to allocate memory for EXIT task.");
        return THREAD_POOL_MEMORY_ALLOC_FAILED;
    }
    node->type = THREAD_EXIT;
    node->key = 0;
    AddNodeToTaskQueue(&thread->task_queue, node);

    return THREAD_POOL_NO_ERROR;
}

static int ForceTaskThreadFree(POOL_THREAD_DATA *thread)
{
    QUEUE_ENTRY_DATA *node;
    
    node = (QUEUE_ENTRY_DATA *)FxMalloc(sizeof(QUEUE_ENTRY_DATA));
    if(node == NULL)
    {
        thread_log(thread, THREAD_POOL_FATAL, __LINE__, "Failed to allocate memory for FREE task.");
        return THREAD_POOL_MEMORY_ALLOC_FAILED;
    }
    node->type = FREE_THREADS;
    node->key = 0;
    AddNodeToTaskQueue(&thread->task_queue, node);

    return THREAD_POOL_NO_ERROR;
}

static void *StartManagementThread(void *para)
{
    COMMON_THREAD_POOL_HEADER *thread_pool = (COMMON_THREAD_POOL_HEADER *)para;
    int num;
    struct list_head *pos;
    struct list_head *n;
    POOL_THREAD_DATA *thread;
    
    while(TRUE)
    {
        pthread_mutex_lock(&thread_pool->t_mutex);

        num = 0;
        list_for_each_safe(pos, n, &thread_pool->high_priority_threads.h)
        {
            thread = list_entry(pos, POOL_THREAD_DATA, e);
            if(!thread->isBusy)
            {
                /* 线程异常处于被释放状态 */
                thread_log(thread, THREAD_POOL_WARN, __LINE__, "Thread in high priority queue is not busy.");
                if(thread->tid > 0)
                {
                    thread_log(thread, THREAD_POOL_DEBUG, __LINE__, "Move thread to free running queue.");
                    RemoveThreadFromThreadQueue(thread_pool, thread);
                    if(thread->t_index < thread_pool->max_threads)
                    {
                        /* 线程实际还在运行，且在可用范围内，则移入FREE_RUNNING队列 */
                        InsertThreadIntoThreadQueue(thread_pool, THREAD_IN_FREE_RUNNING_QUEUE, thread);
                    }
                    else
                    {
                        /* 如果线程不属于可使用范围内的，则强制退出 */
                        ForceTaskThreadExit(thread);
                    }
                }
                else
                {
                    /* 线程实际未运行，则移入FREE_EMPTY队列，或移出 */
                    thread_log(thread, THREAD_POOL_DEBUG, __LINE__, "Move thread to free empty queue.");
                    ResetAndRemoveThreadFromRunningQueue(thread_pool, thread);
                }

                continue;
            }

            num ++;
        }

        thread_pool->high_priority_threads.num = num;
        
        num = 0;
        list_for_each_safe(pos, n, &thread_pool->low_priority_threads.h)
        {
            thread = list_entry(pos, POOL_THREAD_DATA, e);
            if(!thread->isBusy)
            {
                /* 线程异常处于被释放状态 */
                thread_log(thread, THREAD_POOL_WARN, __LINE__, "Thread in low priority queue is not busy.");
                if(thread->tid > 0)
                {
                    thread_log(thread, THREAD_POOL_DEBUG, __LINE__, "Move thread to free running queue.");
                    RemoveThreadFromThreadQueue(thread_pool, thread);
                    if(thread->t_index < thread_pool->max_threads)
                    {
                        /* 线程实际还在运行，且在可用范围内，则移入FREE_RUNNING队列 */
                        InsertThreadIntoThreadQueue(thread_pool, THREAD_IN_FREE_RUNNING_QUEUE, thread);
                    }
                    else
                    {
                        /* 如果线程不属于可使用范围内的，则强制退出 */
                        ForceTaskThreadExit(thread);
                    }
                }
                else
                {
                    /* 线程实际未运行，则移入FREE_EMPTY队列，或移出 */
                    thread_log(thread, THREAD_POOL_DEBUG, __LINE__, "Move thread to free empty queue.");
                    ResetAndRemoveThreadFromRunningQueue(thread_pool, thread);
                }

                continue;
            }

            num ++;
        }

        thread_pool->low_priority_threads.num = num;
        
        num = 0;
        list_for_each_safe(pos, n, &thread_pool->free_running_threads.h)
        {
            thread = list_entry(pos, POOL_THREAD_DATA, e);
            if(thread->isBusy)
            {
                /* 线程异常处于非释放状态 */
                thread_log(thread, THREAD_POOL_WARN, __LINE__,
                           "Thread in free running queue is busy, force it to be free.");
                if(thread->tid > 0)
                {
                    /* 线程已启动，则强制释放，但不改变队列 */
                    ForceTaskThreadFree(thread);
                }
                else
                {
                    thread->isBusy = FALSE;
                    /* 线程并未启动，则从free_running队列中移出 */
                    ResetAndRemoveThreadFromRunningQueue(thread_pool, thread);
                    continue;
                }
            }
            else
            {
                if(thread->tid > 0)
                {
                    if(thread->t_index >= thread_pool->max_threads)
                    {
                        /* 如果线程不属于可使用范围内的，则强制退出 */
                        RemoveThreadFromThreadQueue(thread_pool, thread);
                        ForceTaskThreadExit(thread);
                        continue;
                    }
                }
                else
                {
                    /*
                     *  线程并未启动，则从free_running队列中移出:
                     *  如果不在可使用范围内，则直接移出队列，不再使用。
                     */
                    ResetAndRemoveThreadFromRunningQueue(thread_pool, thread);
                    continue;
                }
            }

            num ++;
        }

        thread_pool->free_running_threads.num = num;

        num = 0;
        list_for_each_safe(pos, n, &thread_pool->free_empty_threads.h)
        {
            thread = list_entry(pos, POOL_THREAD_DATA, e);
            if(thread->isBusy)
            {
                /* 线程异常处于非释放状态 */
                thread_log(thread, THREAD_POOL_WARN, __LINE__,
                           "Thread in free empty queue is busy, force it to be free.");
                if(thread->tid > 0)
                {
                    ForceTaskThreadFree(thread);
                }
                else
                {
                    thread->tid = 0;
                    thread->isBusy = FALSE;
                    thread->high_priority = FALSE;
                    thread->task_forward = FALSE;
                    thread->is_sub_thread = FALSE;
                    thread->is_waiting = 0;
                    if(thread->t_index >= thread_pool->max_threads)
                    {
                        /* 如果线程不属于可使用范围内的，则直接移出队列，不再使用 */
                        RemoveThreadFromThreadQueue(thread_pool, thread);
                        continue;
                    }
                }
            }
            else
            {
                if(thread->tid > 0)
                {
                    /* 线程异常处于运行状态 */
                    thread_log(thread, THREAD_POOL_WARN, __LINE__,
                               "Thread in free empty queue is running, force it to exit.");
                    ForceTaskThreadExit(thread);
                    continue;
                }
                else if(thread->t_index >= thread_pool->max_threads)
                {
                    /* 如果线程不属于可使用范围内的，则直接移出队列，不再使用 */
                    RemoveThreadFromThreadQueue(thread_pool, thread);
                    continue;
                }
            }

            num ++;
        }

        thread_pool->free_empty_threads.num = num;

        /* 检查free_running队列的数量，如果过多，则释放部分，如果过少，则增加 */
        num = thread_pool->free_running_threads.num;
        if(num < thread_pool->min_running_threads)
        {
            int left = thread_pool->min_running_threads - num;
            list_for_each_safe(pos, n, &thread_pool->free_empty_threads.h)
            {
                if(left <= 0)
                    break;

                thread = list_entry(pos, POOL_THREAD_DATA, e);
                if(thread->t_index < thread_pool->max_threads)
                {
                    int ret;

                    /* thread->tid > 0，可能在退出过程中，不能直接使用 */
                    if(thread->tid > 0)
                        continue;
                    
                    ret = pthread_create(&thread->tid, NULL, &start_task_thread, (void *)thread);
                    if(ret != 0)
                    {
                        /* 线程启动异常，则跳出循环 */
                        thread_log(thread, THREAD_POOL_FATAL, __LINE__, "Failed to start thread ...");
                        thread->tid = 0;
                        break;
                    }
                    else
                    {
                        /* 从空闲未启动线程队列中取出，插入空闲运行队列 */
                        RemoveThreadFromThreadQueue(thread_pool, thread);
                        InsertThreadIntoThreadQueue(thread_pool, THREAD_IN_FREE_RUNNING_QUEUE, thread);
                        thread_log(thread, THREAD_POOL_TRACE, __LINE__, "Thread is started and moved to free running queue.");
                        left--;
                    }
                }
            }
        }
        else if(num > thread_pool->min_running_threads)
        {
            int left = num - thread_pool->min_running_threads;
            list_for_each_safe(pos, n, &thread_pool->free_running_threads.h)
            {
                if(left <= 0)
                    break;
                
                thread = list_entry(pos, POOL_THREAD_DATA, e);
                thread_log(thread, THREAD_POOL_DEBUG, __LINE__, "Try to force thread to stop running.");
                /* 首先从队列中移除，并插入空闲空队列 */
                RemoveThreadFromThreadQueue(thread_pool, thread);
                if(thread->t_index < thread_pool->max_threads)
                {
                    /* t_index小于max_threads时，才进入队列，否则不再使用 */
                    InsertThreadIntoThreadQueue(thread_pool, THREAD_IN_FREE_EMPTY_QUEUE, thread);
                }
                if(thread->tid > 0)
                {
                    ForceTaskThreadExit(thread);
                }
                else
                {
                    ResetThreadData(thread);
                }
                left--;
            }
        }
        
        pthread_mutex_unlock(&thread_pool->t_mutex);

        Fx_mssleep(60*1000);
    }

    return NULL;
}





