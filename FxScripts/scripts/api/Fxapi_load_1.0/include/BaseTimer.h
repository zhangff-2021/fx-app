/*
 *  BaseTimer.h
 */
#ifndef __BASE_TIMER_H__
#define __BASE_TIMER_H__

#ifndef BOOL
#define BOOL int
#endif

#ifndef TRUE
#define TRUE    1
#endif

#ifndef FALSE
#define FALSE   0
#endif

enum
{
    BASE_TIMER_NO_ERROR = 0,
    BASE_TIMER_INVALID_ARGUMENT,
    BASE_TIMER_CREATE_TREE_FAILED,
    BASE_TIMER_START_THREAD_FAILED,
    BASE_TIMER_NOT_INITIALIZED,
    BASE_TIMER_INSERT_TO_TREE_FAILED,
    BASE_TIMER_NO_SUCH_TIMER,
    BASE_TIMER_RESET_FAILED,
};

/*
 *  初始化Timer:
 *  参数:
 *      loop_interval_ms - 定时检测间隔毫秒数
 */
int BaseTimerinit(int loop_interval_ms);

/*
 *  添加一个新的Timer:
 *  参数:
 *      para1 - 用户自定义参数1,用作回调函数参数
 *      para2 - 用户自定义参数2,用作回调函数参数
 *      timeout_callback - 到期回调函数
 *      timer_id - 返回定时器id
 *      timeout_secs - 定时器超时时间(s)
 */
int AddNewBaseTimer(unsigned long para1, unsigned long para2,
                    int (*timeout_callback)(unsigned long, unsigned long),
                    char *timer_id, int timeout_secs);

/*
 *  删除一个Timer:
 *  参数:
 *      timer_id - 定时器id
 */
int DeleteBaseTimer(char *timer_id);

/*
 *  重置Timer:
 *  参数:
 *      timer_id - 定时器id
 *      timeout_secs - 定时器超时时间(s)
 */
int ResetBaseTimer(char *timer_id, int timeout_secs);

#endif
