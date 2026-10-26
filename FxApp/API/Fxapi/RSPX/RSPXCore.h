#ifndef __RSPX_CORE_H__
#define __RSPX_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "RSPXHashTable.h"

typedef struct __RSPX_core_data__
{
    Fxboot                           *bootcfg;

    pthread_t                         distributeSheduleThreadId;
    
    pthread_t                         socketThreadId;    
    pthread_t                         tcpSocketThreadId;
} RSPXCoreData;

RSPXCoreData    * RSPXCoreDataGet();

int RSPXCoreInit(Fxboot *bootcfg, long index);

#endif
