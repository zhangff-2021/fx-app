#ifndef __RAMS_CORE_H__
#define __RAMS_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"

typedef struct __RAMS_thread_para__
{
    int ThreadExit;
    int index;
    pthread_t tid;
} RAMSThreadPara;

typedef struct __RAMS_core_data__
{
    Fxboot                           *bootcfg;
    channel_func_t                    func_array[8]; // 默认监听通道，9999 后续可以配置增加
    RAMSThreadPara                    ThreadPara[64];
} RAMSCoreData;

RAMSCoreData    * RAMSCoreDataGet();

int RAMSCoreInit(Fxboot *bootcfg, long index);

#endif
