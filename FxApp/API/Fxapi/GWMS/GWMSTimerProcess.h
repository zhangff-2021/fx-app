
#ifndef __GWMS_TIMER_PROCESS_H__
#define __GWMS_TIMER_PROCESS_H__

typedef enum
{
    GWMS_TIMER_TYPE_ADD_GATEWAY_WAIT_RESPONSE,                //增加网关，等待响应定时器
    GWMS_TIMER_TYPE_GATEWAY_KA,                               //发送ka网关定时器
    GWMS_TIMER_TYPE_TRY_ADD_GATEWAY,                          //尝试增加网关定时器
} GWMSTimerType;

#endif
