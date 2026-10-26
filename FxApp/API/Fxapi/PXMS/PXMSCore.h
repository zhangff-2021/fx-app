#ifndef __PXMS_CORE_H__
#define __PXMS_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "PXMSHashTable.h"

typedef struct __PXMS_core_data__
{
    Fxboot                           *bootcfg;

    pthread_t                         distributeSheduleThreadId;
    
    pthread_t                         socketThreadId;    
    pthread_t                         tcpSocketThreadId;
} PXMSCoreData;

PXMSCoreData    * PXMSCoreDataGet();

int PXMSCoreInit(Fxboot *bootcfg, long index);

#endif
