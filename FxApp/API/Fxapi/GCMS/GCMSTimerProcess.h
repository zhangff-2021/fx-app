
#ifndef __GCMS_TIMER_PROCESS_H__
#define __GCMS_TIMER_PROCESS_H__

typedef enum
{
    GCMS_TIMER_TYPE_TRY_START_WORK_AGAIN,                //尝试1s定时器
    GCMS_TIMER_TYPE_QUEUE_TIMEOUT,                       //排队超时定时器
    GCMS_TIMER_TYPE_LOCK_TIMEOUT,                        //锁定超时定时器
    GCMS_TIMER_TYPE_TRANS_TIMEOUT,                       //转接超时定时器

    GCMS_TIMER_TYPE_SEAT_STATE_INIT,                     //初始化状态超时定时器   
    GCMS_TIMER_TYPE_SEAT_STATE_LOCK,                     //锁定状态超时定时器
} GCMSTimerType;

#endif
