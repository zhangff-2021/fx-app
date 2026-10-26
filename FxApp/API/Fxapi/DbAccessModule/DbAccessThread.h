/*
 *  DbAccessThread.h
 *  Head file of Database Access Thread
 */
#ifndef __INCLUDE_FX_DB_ACCESS_THREAD_H__
#define __INCLUDE_FX_DB_ACCESS_THREAD_H__

#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#include "DbApi.h"
#include "ConfigApi.h"
#include "FxapiBaseDefinition.h"

#define DB_ACCESS_THREAD_NAME  "DbAccessThread"

typedef struct __emic_cc_db_acces_thread_data__
{
    int index;
    Fxboot *bootcfg;
    pthread_t ThreadId;
    MYSQL *readDB;
    MYSQL *writeDB;
    BOOL rDbConnected;
    BOOL wDbConnected;
    time_t write_time;
    time_t read_time;
    BOOL BackDbExisted;
}DB_ACCESS_THREAD_DATA;

void DbAccessThreadDataInit(void);
void DbAccessGetThreadData(int index, DB_ACCESS_THREAD_DATA**dest);
void *StartDatabaseAccessThread(void *para);
void StopDatabaseAccessThread(int index, pthread_t ThreadId);

#endif

