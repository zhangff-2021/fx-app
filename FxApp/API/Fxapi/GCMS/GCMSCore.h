#ifndef __GCMS_CORE_H__
#define __GCMS_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "GCMSHashTable.h"

typedef struct __GCMS_mq_recv_data__
{    
    int                         msgFrom;
    int                         usefulFlag;    
    int                         index;
    void                       *pGCMSCoreData;
} GCMSMqRecvData;

typedef struct __GCMS_core_data__
{
    Fxboot                           *bootcfg;
    
    channel_func_t                         func_array[2];
    int                                    isMsgFromGlobal[2];

    pthread_t                              distributeSheduleThreadId;
} GCMSCoreData;

GCMSCoreData    * GCMSCoreDataGet();

int GCMSCoreInit(Fxboot *bootcfg, long index);

#endif
