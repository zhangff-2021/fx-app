#include <string.h>
#include <stdlib.h>
#include "thread_pool.h"
#include "LogApi.h"
#include "VCMSThreadPool.h"

static int thread_pool_index = 0;

int VCMS_thread_pool_init(void *fun_ptr, void *free_callback)
{
    ThreadPoolCallBackFunc callbackFunc;
    int ret = 0;

    memset(&callbackFunc, 0, sizeof(ThreadPoolCallBackFunc));
    callbackFunc.loop_task_func = fun_ptr;
    callbackFunc.free_callback_func = free_callback;

    ret = CreateNewThreadPool(&callbackFunc, SINGLE_TASK_THREAD, 256,
                              sizeof(VCMSThreadPoolPara), 0, 0,
                              &thread_pool_index);
    return ret;
}

int VCMS_get_new_thread(int *t_index)
{
    return GetThreadsForNewTasks(thread_pool_index, 1, FALSE, TRUE, t_index);
}

int VCMS_get_thread_by_rand(int *t_index)
{
    return GetBusyThreadIdByRand(thread_pool_index, t_index);
}

/* 增加新的上传任务 */
int VCMS_add_new_task(int t_index, int taskType, char *msgKey, int event, fx_msg_t *msg)
{
    fx_task_data_t    taskData;
    taskData.taskType = taskType;
    FX_strncpy(taskData.msgKey,msgKey,sizeof(taskData.msgKey));
    taskData.event    = event;
    taskData.msg      = msg;
 
    return AddNewTaskToTaskThread(thread_pool_index, t_index, 0, (void *)&taskData, sizeof(fx_task_data_t));
}

int VCMS_thread_pool_destroy()
{
    return 0;
}
