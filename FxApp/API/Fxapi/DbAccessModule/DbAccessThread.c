#include "DbAccessThread.h"
#include "DbAccessEncapsulation.h"





static DB_ACCESS_THREAD_DATA threadData[DB_ACCESS_THREAD_MAX_NUM];

static int FindIndexByConn(MYSQL *conn, int *type)
{
    int ret, i;
    ret = -1;
    
    for(i=0; i<DB_ACCESS_THREAD_MAX_NUM; i++)
    {
        if (threadData[i].writeDB == conn)
        {
            *type = 'w';
            ret = i;
            break;
        }
        else if(threadData[i].BackDbExisted)
        {
            if(threadData[i].readDB == conn)
            {
                *type = 'r';
                ret = i;
                break;
            }
        }
    }

    return ret;
}

static void DbAccessDatabaseException(unsigned long data)
{
    int type = 0;   
    int index = FindIndexByConn((MYSQL *)data, &type);
    
    FxDev_sys_log(LOG_LEVEL_FATAL, DB_ACCESS_THREAD_NAME,
                "Mysql connection fatal error: %s, try to Re-Open it, type %c",
                 mysql_error((MYSQL *)data), (char)type);
    
    DbMysqlClose((MYSQL *)data);
    
    if(index < 0)
        return;
    
    if('w' == type)
    {
        threadData[index].wDbConnected = FALSE;
        if(!threadData[index].BackDbExisted)
            threadData[index].rDbConnected = FALSE;
    }
    else if('r' ==  type)
    {
        threadData[index].rDbConnected = FALSE;
    }
}


static int CheckMysqlConnect(DB_ACCESS_THREAD_DATA* data, DB_ACCESS_REQUEST_TYPE db_type, MYSQL **rDb)
{
    int ret = 0;
    int try_times = 0;
    time_t  last_time;
    MYSQL   **ppDb    = NULL;
    char    *Db_host = NULL;
    char    *Db_user = NULL;
    char    *Db_pass = NULL;
    char    type[32] = {0};
    unsigned short Db_port = 0;
    BOOL    *Db_connect = NULL;

    if(NULL == data || NULL == data->bootcfg)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "thread data is Null or bootcfg is error");
        return DB_ERROR_CODE_PARAMETER_ERROR;
    }

    if(db_type >= DB_ACCESS_WRITE_TYPE_BASE || !data->BackDbExisted)
    {
        ppDb  = &(data->writeDB);
        Db_host  = data->bootcfg->Db_host;
        Db_user  = data->bootcfg->Db_user;
        Db_pass  = data->bootcfg->Db_pass;
        Db_port  = data->bootcfg->Db_port;
        Db_connect = &(data->wDbConnected);
        last_time = data->write_time;
        data->write_time = time(NULL);
        snprintf(type, 32, "write");
    }
    else
    {
        ppDb  = &(data->readDB);
        Db_host  = data->bootcfg->Back_Db_host;
        Db_user  = data->bootcfg->Back_Db_user;
        Db_pass  = data->bootcfg->Back_Db_pass;
        Db_port  = data->bootcfg->Back_Db_port;
        Db_connect = &(data->rDbConnected);
        last_time = data->read_time;
        data->read_time = time(NULL);
        snprintf(type, 32, "read");
    }

    do
    {
        FxDevCheckDbConnection(*ppDb, *Db_connect, last_time, DB_ACCESS_THREAD_NAME);
        if(!(*Db_connect))
        {
            ret = DbMysqlOpen(ppDb, Db_host, Db_user, Db_pass, NULL, Db_port, &DbAccessDatabaseException);
            if(ret == DB_RET_NO_ERROR)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, DB_ACCESS_THREAD_NAME, "thread index %d  Open %s database successfully.", data->index, type);
                *Db_connect = TRUE;
                ret = 0;
            }
            else
            {
                FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME,"thread index %d  Open %s database failed, ret=%d", data->index, type, ret);
                ret = DB_ERROR_CODE_CONNECT_DATABASE_FAILED;
            }
        }
        else
        {
            ret = 0;
        }

        if(db_type < DB_ACCESS_WRITE_TYPE_BASE)
        {
            if(ret == 0)
            {
                if(!data->BackDbExisted && data->wDbConnected)
                {
                    data->readDB = data->writeDB;
                    data->rDbConnected = data->wDbConnected;
                }
            }
            else
            {
                if(data->BackDbExisted)
                {
                    if(data->wDbConnected)
                    {
                        data->readDB = data->writeDB;
                        data->rDbConnected = data->wDbConnected;
                        ppDb  = &(data->writeDB);
                    }
                }
            }
        }
            
        if(ret)
        {
            FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "thread index %d Open database failed, ret=%d, try=%d", data->index, ret, try_times);
            usleep(500000);
        }
        try_times++; 
    } while(!(*Db_connect) && (try_times <= 10));

    if(NULL != rDb)
    {
        *rDb = *ppDb;
        if(*rDb == NULL)
            FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "thread index %d  Open database failed", data->index);
    }
    return ret;
}

/* concrete DBAccessOperation;*/
static int DatabaseAccessRequestAndResponse(int index,
                                            DB_ACCESS_REQUEST_TYPE db_type,
                                            char *src_data, int src_len,
                                            char **ret_data, int *ret_len) 
{
    int ret = -1;
    MYSQL *pDb = NULL;

    if(NULL == src_data)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "NULL == src_data\n");
        return DB_ERROR_CODE_PARAMETER_ERROR;
    }
    
    if(NULL == ret_data || NULL == ret_len)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "NULL == ret_data\n");
        return DB_ERROR_CODE_PARAMETER_ERROR;
    }

    *ret_data = NULL;
    *ret_len = 0;

    DB_ACCESS_THREAD_DATA *threaddata = &threadData[index];
    ret = CheckMysqlConnect(threaddata, db_type, &pDb);  /*get DB connection;*/

    if(ret)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "Unable to connect database ret = %d", ret);
        return ret;
    }

    /* FX »ù±¾²Ù×÷ */
    if( DB_ACCESS_TYPE_BaseControl == db_type )
    {
        ret = DbServerChannelBaseControl(pDb, src_data, ret_data, ret_len);
    }
    else
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "DbAccess type error: %d", db_type);
        ret = DB_ACCESS_ERROR_COCE_REQUEST_TYPE_ERROR;
    }
    return ret;

#if 0
    switch(db_type)
    {
        case DB_ACCESS_TYPE_CcTalkCcNumber:
            ret = DbServerChannelCcTalkCcNumber(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkCommonCallMode:
            ret = DbServerChannelCcTalkCommonCallMode(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkCommonSceneRule:
            ret = DbServerChannelCcTalkCommonSceneRule(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkSpecialSceneRule:
            ret = DbServerChannelCcTalkSpecialSceneRule(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTallCallRecordByCcgeid:
            ret = DbServerChannelCcTallCallRecordByCcgeid(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkCallDetailByCcNumber:
            ret = DbServerChannelCcTalkCallDetailByCcNumber(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkCallIvrPathByCcNumber:
            ret = DbServerChannelCcTalkCallIvrPathByCcNumber(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkEnterpriseUserCStateRecord:
            ret = DbServerChannelCcTalkEnterpriseUserCStateRecord(pDb, src_data, ret_data, ret_len);
            break;

       case DB_ACCESS_TYPE_IVRNODEEVENT:
           ret = DbServerChannelCcTalkIvrNodeEvent(pDb, src_data, ret_data, ret_len);
           break;

       case DB_ACCESS_TYPE_IVRNODEPARAM:
           ret = DbServerChannelIvrNodeParam(pDb,src_data, ret_data, ret_len);
           break;

       case DB_ACCESS_TYPE_IVRNODE:
           ret = DbServerChannelIvrNode(pDb, src_data, ret_data, ret_len);
           break;
        
       case DB_ACCESS_TYPE_IVRNODEVERSION:
           ret = DbServerChannelIvrNodeVersion(pDb, src_data, ret_data, ret_len);
           break;
      
       case DB_ACCESS_TYPE_CcTalkEpUser:
           ret = DbServerChannelEnterpriseUser(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkEpGroup:
            ret = DbServerChannelEnterpriseGroup(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_CcTalkEpGroupUser:
            ret = DbServerChannelEnterpriseGroupUser(pDb, src_data, ret_data, ret_len);
            break;

       case DB_ACCESS_TYPE_CcTalkApiPushData:
           ret = DbServerChannelCcTalkApiPushData(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkEp:
           ret = DbServerChannelCcTalkEp(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkPubAccount:
           ret = DbServerChannelCcTalkPubAccount(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkEnterpriseConfig:
           ret = DbServerChannelCcTalkEnterpriseConfig(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkConfig:
           ret = DbServerChannelCcTalkConfig(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkIvrVoice:
           ret = DbServerChannelCcTalkIvrVoice(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkSystemIvrVoice:
           ret = DbServerChannelCcTalkSystemIvrVoice(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkDayWorkTime:
           ret = DbServerChannelCcTalkDayWorkTime(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkWeekWorkTime:
           ret = DbServerChannelCcTalkWeekWorkTime(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkWhitelistOutcall:
            DbServerChannelCcTalkWhitelistOutcall(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_CcTalkBlacklistOutcall:
            DbServerChannelCcTalkBlacklistOutcall(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_CcTalkWhitelistIncall:
            DbServerChannelCcTalkWhitelistIncall(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_CcTalkCalledStatistics:
           ret = DbServerChannelCcTalkCalledStatistics(pDb, src_data, ret_data, ret_len);
           break;
       case DB_ACCESS_TYPE_CcTalkBlacklistIncall:
            DbServerChannelCcTalkBlacklistIncall(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_CcTalkBatchCallSeat:
            ret = DbServerChannelCcTalkBatchCallSeat(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_BatchCallCustomer:
            ret = DbServerChannelBatchCallCustomer(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_BatchCallTask:
            ret = DbServerChannelBatchCallTask(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_CcTalkConStatis:
            DbServerChannelCcTallCallConStatis(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_BatchCallTaskJob:
            ret = DbServerChannelBatchCallTaskJob(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_BatchCallStatJob:
            ret = DbServerChannelBatchCallStatJob(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_BatchCallStatSeat:
            ret = DbServerChannelBatchCallStatSeat(pDb, src_data, ret_data, ret_len);
            break;
       case DB_ACCESS_TYPE_CcTalkCusSeatRecord:
            ret = DbServerChannelCcTalkCusSeatRecord(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_UPDATE:
            ret = DbServerChannelCcTalkUpdate(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkIvrVariable:
            ret = DbServerChannelCcTalkIvrVariable(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkIvrSetVariable:
            ret = DbServerChannelCcTalkIvrSetVariable(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkIvrFlow:
            ret = DbServerChannelCcTalkIvrFlow(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkSipNumberStateRecord:
            ret = DbServerChannelCcTalkSipNumberStateRecord(pDb, src_data, ret_data, ret_len);
            break;
        case DB_ACCESS_TYPE_CcTalkGroupSetting:
            ret = DbServerChannelCcTalkGroupSetting(pDb, src_data, ret_data, ret_len);
            break;
        default:
            FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "DbAccess type error: %d", db_type);
            ret = DB_ACCESS_ERROR_COCE_REQUEST_TYPE_ERROR;
            break;
    }
    
    if(ret)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "DbAccess db_type:%d, ret=%d", db_type, ret);
    }
    
    return ret;
#endif
}


void DbAccessThreadDataInit(void)
{
    int i;
    for(i=0; i<DB_ACCESS_THREAD_MAX_NUM; i++)
    {
        memset((void *)&threadData[i], 0, sizeof(DB_ACCESS_THREAD_DATA));
    }
}

void DbAccessGetThreadData(int index, DB_ACCESS_THREAD_DATA**dest)
{
    *dest = &threadData[index];
}

/*there is a thread which is charged of accessing database;*/
void *StartDatabaseAccessThread(void *para) /*start thread which used for database operation;*/
{
    int ret = -1;
    DB_ACCESS_SERVER_PARAM server_param;

    server_param.CallBack = &DatabaseAccessRequestAndResponse; /*concrete DBAccessOperation*/
    DB_ACCESS_THREAD_DATA *t_data = (DB_ACCESS_THREAD_DATA*)para;

    if(NULL == t_data || NULL == t_data->bootcfg)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "thread data is Null or bootcfg is error");
        return NULL;
    }

    ret = pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);
    if(ret != 0)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "pthread_setcancelstate failed, ret=%d", ret);
    }

    ret = pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);
    if(ret != 0)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "pthread_setcanceltype failed, ret=%d", ret);
    }


    if(FALSE == t_data->bootcfg->BackDbExisted)
    {
        strcpy(t_data->bootcfg->Back_Db_host, t_data->bootcfg->Db_host);
        strcpy(t_data->bootcfg->Back_Db_user, t_data->bootcfg->Db_user);
        strcpy(t_data->bootcfg->Back_Db_pass, t_data->bootcfg->Db_pass);
        t_data->bootcfg->Back_Db_port = t_data->bootcfg->Db_port;
        t_data->BackDbExisted = FALSE;
    }
    else
        t_data->BackDbExisted = TRUE;
    
    t_data->write_time = t_data->read_time = time(NULL);

    if(CheckMysqlConnect(t_data, DB_ACCESS_WRITE_TYPE_BASE, NULL))
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "Unable to connect database, DB_ACCESS_ACTION_WRITE_TYPE_BASE");
        exit(0);
    }

    if(CheckMysqlConnect(t_data, DB_ACCESS_READ_TYPE_BASE, NULL))
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_THREAD_NAME, "Unable to connect database, DB_ACCESS_ACTION_READ_TYPE_BASE");
        exit(0);
    }
     
    DbAccessServerBootAndLoop(t_data->index, &server_param);
    pthread_exit(NULL);
}


void StopDatabaseAccessThread(int index, pthread_t ThreadId)
{
    DbMysqlClose(threadData[index].readDB);
    DbMysqlClose(threadData[index].writeDB); 
    DbAccessServerStop(index);
}

