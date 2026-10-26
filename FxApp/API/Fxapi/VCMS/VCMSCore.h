#ifndef __VCMS_CORE_H__
#define __VCMS_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "VCMSHashTable.h"

typedef struct __VCMS_mq_recv_data__
{    
    int                         msgFrom;
    int                         usefulFlag;    
    int                         index;
    void                       *pVCMSCoreData;
} VCMSMqRecvData;

typedef struct __VCMS_core_data__
{
    Fxboot                           *bootcfg;
    
    channel_func_t                         func_array[2];
    int                                    isMsgFromGlobal[2];

    pthread_t                              distributeSheduleThreadId;
} VCMSCoreData;

VCMSCoreData    * VCMSCoreDataGet();

int VCMSCoreInit(Fxboot *bootcfg, long index);

#endif
