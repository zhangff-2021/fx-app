#ifndef __ACMS_CORE_H__
#define __ACMS_CORE_H__

#include "LogApi.h"
#include "ConfigApi.h"
#include "BaseDefinition.h"
#include "callcentermq.h"
#include "redis_api.h"
#include "DbAccessBaseAccountEncapsulation.h"
#include "ACMSHashTable.h"

typedef struct __ACMS_mq_recv_data__
{    
    int                         msgFrom;
    int                         usefulFlag;    
    int                         index;
    void                       *pACMSCoreData;
} ACMSMqRecvData;

typedef struct __ACMS_core_data__
{
    Fxboot                           *bootcfg;
    
    channel_func_t                         func_array[4];
    int                                    isMsgFromGlobal[4];

    pthread_t                              distributeSheduleThreadId;
} ACMSCoreData;

ACMSCoreData    * ACMSCoreDataGet();

int ACMSCoreInit(Fxboot *bootcfg, long index);

#endif
