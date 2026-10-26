#ifndef __GWMS_CORE_H__
#define __GWMS_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "GWMSHashTable.h"

typedef struct __GWMS_mq_recv_data__
{    
    int                         msgFrom;
    int                         usefulFlag;    
    int                         index;
    void                       *pGWMSCoreData;
} GWMSMqRecvData;

typedef struct __GWMS_core_data__
{
    Fxboot                           *bootcfg;
    
    channel_func_t                         func_array[2];
    int                                    isMsgFromGlobal[2];

    pthread_t                              distributeSheduleThreadId;
} GWMSCoreData;

GWMSCoreData    * GWMSCoreDataGet();

int GWMSCoreInit(Fxboot *bootcfg, long index);

#endif
