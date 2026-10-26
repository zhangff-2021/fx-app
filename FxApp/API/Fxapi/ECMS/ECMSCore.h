#ifndef __ECMS_CORE_H__
#define __ECMS_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "ECMSHashTable.h"

typedef struct __ECMS_mq_recv_data__
{    
    int                         msgFrom;
    int                         usefulFlag;    
    int                         index;
    void                       *pECMSCoreData;
} ECMSMqRecvData;

typedef struct __ECMS_core_data__
{
    Fxboot                           *bootcfg;
    
    channel_func_t                         func_array[2];
    int                                    isMsgFromGlobal[2];

    pthread_t                              distributeSheduleThreadId;
    
    pthread_t                              superEnterpriseCheckThreadId;
} ECMSCoreData;

ECMSCoreData    * ECMSCoreDataGet();

int ECMSCoreInit(Fxboot *bootcfg, long index);

#endif
