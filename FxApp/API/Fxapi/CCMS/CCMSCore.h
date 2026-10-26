#ifndef __CCMS_CORE_H__
#define __CCMS_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "CCMSHashTable.h"

typedef struct __CCMS_mq_recv_data__
{    
    int                         msgFrom;
    int                         usefulFlag;    
    int                         index;
    void                       *pCCMSCoreData;
} CCMSMqRecvData;

typedef struct __CCMS_core_data__
{
    Fxboot                           *bootcfg;
    
    channel_func_t                         func_array[4];
    int                                    isMsgFromGlobal[4];

    pthread_t                              distributeSheduleThreadId;
} CCMSCoreData;

CCMSCoreData    * CCMSCoreDataGet();

int CCMSCoreInit(Fxboot *bootcfg, long index);

#endif
