#ifndef __CIMS_CORE_H__
#define __CIMS_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "CIMSHashTable.h"

typedef struct __CIMS_mq_recv_data__
{    
    int                         msgFrom;
    int                         usefulFlag;    
    int                         index;
    void                       *pCIMSCoreData;
} CIMSMqRecvData;

typedef struct __CIMS_core_data__
{
    Fxboot                           *bootcfg;
    
    channel_func_t                         func_array[2];
    int                                    isMsgFromGlobal[2];

    pthread_t                              distributeSheduleThreadId;
} CIMSCoreData;

CIMSCoreData    * CIMSCoreDataGet();

int CIMSCoreInit(Fxboot *bootcfg, long index);

#endif
