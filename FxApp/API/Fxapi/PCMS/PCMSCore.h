#ifndef __PCMS_CORE_H__
#define __PCMS_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "PCMSHashTable.h"

typedef struct __PCMS_mq_recv_data__
{    
    int                         msgFrom;
    int                         usefulFlag;    
    int                         index;
    void                       *pPCMSCoreData;
} PCMSMqRecvData;

typedef struct __PCMS_core_data__
{
    Fxboot                           *bootcfg;
    
    channel_func_t                         func_array[2];
    int                                    isMsgFromGlobal[2];

    pthread_t                              distributeSheduleThreadId;
} PCMSCoreData;

PCMSCoreData    * PCMSCoreDataGet();

int PCMSCoreInit(Fxboot *bootcfg, long index);

#endif
