/*
 *  Database Access Encapsulation Module: Server APIs
 */

#include "BaseCommChannel.h"
#include "DbAccessEncapsulation.h"
#include "DbAccessJsonParse.h"

#define DB_ACCESS_ENCAPSULATION_SERVER  "DbAccessEncapsulationServer"

typedef struct  _db_access_server_function_ {
    int server_fd;
    DB_ACCESS_SERVER_PARAM *serverfunc;
}DB_ACCESS_SERVER_FUNCTION;

static BOOL func_array_init_done = FALSE;
DB_ACCESS_SERVER_FUNCTION FuncArray[DB_ACCESS_THREAD_MAX_NUM];

static int JsonOperationArraySize = 0;
static pthread_mutex_t mutex_dbserver = PTHREAD_MUTEX_INITIALIZER;

#if 0
static int DbServerChannelNoRequestData(char* request_data, char** src_data, int* src_len)
{
    static char tmp[8] = {0};
    if(NULL == src_data || NULL == src_len)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_JSON_PRASE, "DbServerChannelNoRequestData, invalid parameter.");
        return DB_ERROR_CODE_INVALID_ARGUMENT;
    }
    *src_data = FxStrdup(tmp);
    *src_len = 0;
    return 0;
}
#endif

DB_ACCESS_SERVER_JSON_OPERATION JsonOperationArray[] =
{
/*
    { DB_ACCESS_TYPE_CcTalkCcNumber,                &DbServerChannelCcTalkCcNumberParseRequestJson,                 &DbServerChannelCcTalkCcNumberCreateResponseJson },
    { DB_ACCESS_TYPE_IVRNODE,                       &DbServerChannelIvrNodeParseRequestJson,                        &DbServerChannelIvrNodeCreateResponseJson},
    { DB_ACCESS_TYPE_IVRNODEEVENT,                  &DbServerChannelCcTalkIvrNodeEventParseRequestJson,             &DbServerChannelCcTalkIvrNodeEventCreateResponseJson},
    { DB_ACCESS_TYPE_IVRNODEPARAM,                  &DbServerChannelIvrNodeParamParseRequestJson,                   &DbServerChannelIvrNodeParamCreateResponseJson},
    { DB_ACCESS_TYPE_IVRNODEVERSION,                &DbServerChannelIvrNodeVersionParseRequestJson,                 &DbServerChannelIvrNodeVersionCreateResponseJson},
    { DB_ACCESS_TYPE_CcTalkEpUser,                  &DbServerChannelEnterpriseUserParseRequestJson,                 &DbServerChannelEnterpriseUserCreateResponseJson},
    { DB_ACCESS_TYPE_CcTalkEpGroupUser,             &DbServerChannelEnterpriseGroupUserParseRequestJson,            &DbServerChannelEnterpriseGroupUserCreateResponseJson},
    { DB_ACCESS_TYPE_CcTalkEpGroup,                 &DbServerChannelEnterpriseGroupParseRequestJson,                &DbServerChannelEnterpriseGroupCreateResponseJson},
    {DB_ACCESS_TYPE_ENTERPRISEUSERSTATE,            &DbServerChannelEnterpriseUserStateParseRequestJson,            &DbServerChannelEnterpriseUserStateCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkCommonCallMode,           &DbServerChannelCcTalkCommonCallModeParseRequestJson,           &DbServerChannelCcTalkCommonCallModeCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkCommonSceneRule,          &DbServerChannelCcTalkCommonSceneRuleParseRequestJson,          &DbServerChannelCcTalkCommonSceneRuleCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkSpecialSceneRule,         &DbServerChannelCcTalkSpecialSceneRuleParseRequestJson,         &DbServerChannelCcTalkSpecialSceneRuleCreateResponseJson},
    {DB_ACCESS_TYPE_CcTallCallRecordByCcgeid,       &DbServerChannelCcTallCallRecordByCcgeidParseRequestJson,       &DbServerChannelCcTallCallRecordByCcgeidCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkCallDetailByCcNumber,     &DbServerChannelCcTalkCallDetailByCcNumberParseRequestJson,     &DbServerChannelCcTalkCallDetailByCcNumberCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkCallIvrPathByCcNumber,    &DbServerChannelCcTalkCallIvrPathByCcNumberParseRequestJson,    &DbServerChannelCcTalkCallIvrPathByCcNumberCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkEnterpriseUserCStateRecord,  &DbServerChannelCcTalkEnterpriseUserCStateRecordParseRequestJson,  &DbServerChannelCcTalkEnterpriseUserCStateRecordCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkApiPushData,              &DbServerChannelCcTalkApiPushDataParseRequestJson,              &DbServerChannelCcTalkApiPushDataCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkEp,                       &DbServerChannelCcTalkEpParseRequestJson,                       &DbServerChannelCcTalkEpCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkIvrVoice,                 &DbServerChannelCcTalkIvrVoiceParseRequestJson,                 &DbServerChannelCcTalkIvrVoiceCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkPubAccount,               &DbServerChannelCcTalkPubAccountParseRequestJson,               &DbServerChannelCcTalkPubAccountCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkEnterpriseConfig,         &DbServerChannelCcTalkEnterpriseConfigParseRequestJson,         &DbServerChannelCcTalkEnterpriseConfigCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkConfig,                   &DbServerChannelCcTalkConfigParseRequestJson,                   &DbServerChannelCcTalkConfigCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkDayWorkTime,              &DbServerChannelCcTalkDayWorkTimeParseRequestJson,              &DbServerChannelCcTalkDayWorkTimeCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkWeekWorkTime,             &DbServerChannelCcTalkWeekWorkTimeParseRequestJson,             &DbServerChannelCcTalkWeekWorkTimeCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkWhitelistOutcall,         &DbServerChannelCcTalkWhitelistOutcallParseRequestJson,         &DbServerChannelCcTalkWhitelistOutcallCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkBlacklistOutcall,         &DbServerChannelCcTalkBlacklistOutcallParseRequestJson,         &DbServerChannelCcTalkBlacklistOutcallCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkWhitelistIncall,          &DbServerChannelCcTalkWhitelistIncallParseRequestJson,          &DbServerChannelCcTalkWhitelistIncallCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkCalledStatistics,         &DbServerChannelCcTalkCalledStatisticsParseRequestJson,         &DbServerChannelCcTalkCalledStatisticsCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkBlacklistIncall,          &DbServerChannelCcTalkBlacklistIncallParseRequestJson,          &DbServerChannelCcTalkBlacklistIncallCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkBatchCallSeat,            &DbServerChannelCcTalkBatchCallSeatParseRequestJson,            &DbServerChannelCcTalkBatchCallSeatCreateResponseJson},
    {DB_ACCESS_TYPE_BatchCallCustomer,              &DbServerChannelBatchCallCustomerParseRequestJson,              &DbServerChannelBatchCallCustomerCreateResponseJson},
    {DB_ACCESS_TYPE_BatchCallTask,                  &DbServerChannelBatchCallTaskParseRequestJson,                  &DbServerChannelBatchCallTaskCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkConStatis,                &DbServerChannelCcTalkConStatisParseRequestJson,                &DbServerChannelCcTalkConStatisCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkSystemIvrVoice,           &DbServerChannelCcTalkSystemIvrVoiceParseRequestJson,           &DbServerChannelCcTalkSystemIvrVoiceCreateResponseJson},
    {DB_ACCESS_TYPE_BatchCallTaskJob,               &DbServerChannelBatchCallTaskJobParseRequestJson,               &DbServerChannelBatchCallTaskJobCreateResponseJson},
    {DB_ACCESS_TYPE_BatchCallStatJob,               &DbServerChannelBatchCallStatJobParseRequestJson,               &DbServerChannelBatchCallStatJobCreateResponseJson},
    {DB_ACCESS_TYPE_BatchCallStatSeat,              &DbServerChannelBatchCallStatSeatParseRequestJson,              &DbServerChannelBatchCallStatSeatCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkCusSeatRecord,            &DbServerChannelCcTalkCusSeatRecordParseRequestJson,            &DbServerChannelCcTalkCusSeatRecordCreateResponseJson},
    
    {DB_ACCESS_TYPE_UPDATE,                         &DbServerChannelCcTalkUpdateParseRequestJson,                   &DbServerChannelCcTalkUpdateResponseJson},
    {DB_ACCESS_TYPE_CcTalkIvrVariable,              &DbServerChannelCcTalkIvrVariableParseRequestJson,              &DbServerChannelCcTalkIvrVariableCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkIvrSetVariable,           &DbServerChannelCcTalkIvrSetVariableParseRequestJson,           &DbServerChannelCcTalkIvrSetVariableCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkIvrFlow,                  &DbServerChannelCcTalkIvrFlowParseRequestJson,                  &DbServerChannelCcTalkIvrFlowCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkSipNumberStateRecord,     &DbServerChannelCcTalkSipNumberStateRecordParseRequestJson,     &DbServerChannelCcTalkSipNumberStateRecordCreateResponseJson},
    {DB_ACCESS_TYPE_CcTalkGroupSetting,             &DbServerChannelCcTalkGroupSettingParseRequestJson,             &DbServerChannelCcTalkGroupSettingCreateResponseJson},
*/
    /* FX »ù±¾Óï¾ä */
    {DB_ACCESS_TYPE_BaseControl,                    &DbServerChannelBaseControlParseRequestJson,                    &DbServerChannelBaseControlCreateResponseJson},

};

static int FindJsonOperation(int type, DB_ACCESS_SERVER_JSON_OPERATION** dest)
{
    int i;
    if(NULL == dest) return -1;

    if(0 == JsonOperationArraySize)
    {
        JsonOperationArraySize = sizeof(JsonOperationArray)/sizeof(DB_ACCESS_SERVER_JSON_OPERATION);
    }
    
    for(i = 0;i < JsonOperationArraySize; i++)
    {
        if(type == JsonOperationArray[i].type)
        {
            *dest =  &JsonOperationArray[i];
            return 0;
        }
    }
    return -1;
}

static void InitServerFuncArray()
{
    int i;
    for(i = 0; i < DB_ACCESS_THREAD_MAX_NUM;i++)
    {
        memset((void *)&FuncArray[i], 0, sizeof(DB_ACCESS_SERVER_FUNCTION));
    }
}

#if 0
static int FindByServerId(int server_fd, DB_ACCESS_SERVER_PARAM **dest)
{
    int i;

    if(NULL == dest) return -1;

    for(i = 0;i < DB_ACCESS_THREAD_MAX_NUM;i++)
    {
        if(FuncArray[i].server_fd == server_fd)
        {
            *dest = FuncArray[i].serverfunc;
            return i;
        }
    }
    return -1;
}
#endif

static int GetServerParam(int index, DB_ACCESS_SERVER_PARAM **dest)
{
    int i;

    if(index < 0 || index >= DB_ACCESS_THREAD_MAX_NUM)
        return -1;

    *dest = FuncArray[index].serverfunc;
    return index;
}

static int EmicDbAccessReceiveAndResponse(int server_fd, int conn_fd,
                                          char *request, int req_len,
                                          char **response, int *resp_len)
{
    int index;
    int src_len, ret_len = 0, total_len, ret_code = 0, data_len;
    char* json_request = NULL;
    char* json_respond = NULL;
    char* src_data = NULL;
    char* ret_data = NULL;
    static char tmp[8] = {0};

    DB_ACCESS_REQUEST_DATA          *requesdata     = NULL;
    DB_ACCESS_SERVER_PARAM          *serverfunc     = NULL;
    DB_ACCESS_RESPONSE_DATA         *responsedata   = NULL;
    DB_ACCESS_SERVER_JSON_OPERATION *jsonoperation  = NULL;

    if(NULL == request || 0 == req_len ||  NULL == response || NULL == resp_len)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_SERVER,
                    "NULL == request || 0 == req_len ||  NULL == response || NULL == resp_len");
        ret_code = DB_ACCESS_ERROR_CODE_BASE_CHANNEL_ARG_INVALID;
        goto __response_ret__;
    }

     /*1. find handle func by server id;*/
    index = GetServerParam(server_fd, &serverfunc); /*get DB access method;*/
    if(index < 0)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_SERVER, "can't find the function by server_fd! ERROR !");
        ret_code = DB_ACCESS_ERROR_CODE_DB_ACCESS_SERVER_ABNORMAL;
        goto __response_ret__;
    }

    requesdata = (DB_ACCESS_REQUEST_DATA *)request;
    data_len = requesdata->total_len - sizeof(DB_ACCESS_REQUEST_DATA);
    if(data_len > 0)
        json_request = (char *)requesdata->request_data;
    else
        json_request = tmp;
    if(req_len < requesdata->total_len || data_len < 0)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_SERVER,
                    "Request data length invalid --- req_len: %d, total_len: %ld, data_len: %d",
                    req_len, requesdata->total_len, data_len);
        FxDev_sys_log(LOG_LEVEL_DEBUG, DB_ACCESS_ENCAPSULATION_SERVER,
                    "[==>>]requesdata->db_type %d,  json_request: %s",
                    requesdata->db_type, json_request);
        ret_code = DB_ACCESS_ERROR_CODE_REQUEST_DATA_LEN_ABNORMAL;
        goto __response_ret__;
    }

    FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_ENCAPSULATION_SERVER,
                "[==>>]requesdata->db_type: %d,  json_request: %s",
                requesdata->db_type, json_request);

    /*2. get json operation method by DB type;*/
    FindJsonOperation(requesdata->db_type, &jsonoperation); 
    if(NULL == jsonoperation)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_SERVER, "NULL == jsonoperation");
        FxDev_sys_log(LOG_LEVEL_DEBUG, DB_ACCESS_ENCAPSULATION_SERVER,
                    "[==>>]requesdata->db_type %d,  json_request: %s",
                    requesdata->db_type, json_request);
        ret_code = DB_ACCESS_ERROR_COCE_REQUEST_TYPE_ERROR;
        goto __response_ret__;
    }
    
    if(NULL == jsonoperation->ParseCallBack)
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_SERVER,
                    "No Parse function found for db_type: %d", requesdata->db_type);
        ret_code = DB_ACCESS_ERROR_COCE_NO_PARSE_FUNCION_DEFINED;
        goto __response_ret__;
    }

    /*3. parse json formate string;*/
    ret_code = jsonoperation->ParseCallBack(json_request, &src_data, &src_len); 
    if(ret_code != 0)
    {
        FxDev_sys_log(LOG_LEVEL_DEBUG, DB_ACCESS_ENCAPSULATION_SERVER,
                    "[==>>]requesdata->total_len: %ld, db_type: %d,  json_request: %s",
                    requesdata->total_len, requesdata->db_type, json_request);
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_SERVER, "ParseCallBack Error");
        if(ret_code < 0)
            ret_code = DB_ACCESS_ERROR_CODE_REQUEST_JSON_INVALID;
        goto __response_ret__;
    }

    ret_code  = serverfunc->CallBack(index, requesdata->db_type, src_data, src_len, &ret_data, &ret_len);
    if(ret_code == 0)
    {
        if(NULL != jsonoperation->NewJsonCallBack)
        {
            if(NULL != ret_data)
            {
                ret_code = jsonoperation->NewJsonCallBack(ret_data, &json_respond, &ret_len);
                if(ret_code < 0)
                    ret_code = DB_ACCESS_ERROR_CODE_CREATE_RESPONSE_JSON_FAILED;
            }
            else
            {
                FxDev_sys_log(LOG_LEVEL_DEBUG, DB_ACCESS_ENCAPSULATION_SERVER,
                            "[==>>]requesdata->total_len: %ld, db_type: %d,  json_request: %s",
                            requesdata->total_len, requesdata->db_type, json_request);
                FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_SERVER,
                            "NewJsonCallBack defined, but no data is returned, db_type: %d",
                            requesdata->db_type);
                ret_code = DB_ACCESS_ERROR_CODE_RET_DATA_ABNORMAL;
            }
        }
    }
    else
    {
        FxDev_sys_log(LOG_LEVEL_DEBUG, DB_ACCESS_ENCAPSULATION_SERVER,
                    "[==>>]requesdata->total_len: %ld, db_type: %d,  json_request: %s",
                    requesdata->total_len, requesdata->db_type, json_request);
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_SERVER, "[==>>]function return : %d", ret_code);
    }
    
    FREE_IF_NOT_NULL(ret_data);
    
__response_ret__:
    total_len    = sizeof(DB_ACCESS_RESPONSE_DATA)+ret_len;
    responsedata = (void*)FxMalloc(total_len * sizeof(char));
    if(NULL == responsedata)
    {
        FxDev_sys_log(LOG_LEVEL_DEBUG, DB_ACCESS_ENCAPSULATION_SERVER,
                    "[==>>]requesdata->total_len: %ld, db_type: %d,  json_request: %s",
                    requesdata->total_len, requesdata->db_type, json_request);
        FxDev_sys_log(LOG_LEVEL_FATAL, DB_ACCESS_ENCAPSULATION_SERVER, "[==>>]Memory alloc for responsedata failed");
        FREE_IF_NOT_NULL(src_data);
        *response = NULL;
        *resp_len = 0;
        return -1;
    }
    responsedata->total_len = total_len;
    responsedata->ret_code  = ret_code;

    FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_ENCAPSULATION_SERVER,
                "[==>>]json_respond, tot_len: %ld, db_type: %d, ret_code: %d, content: %s ",
                responsedata->total_len, requesdata->db_type,
                responsedata->ret_code, json_respond);
    if(NULL != json_respond)
    {
        memcpy(responsedata->response_data, json_respond, ret_len);
        FREE_IF_NOT_NULL(json_respond);
    }

    *response = (char*)responsedata;
    *resp_len = responsedata->total_len;

    FREE_IF_NOT_NULL(src_data);
    return 0;
}

static inline log_level get_log_level(int log_type)
{
    log_level level = LOG_LEVEL_WARN;
    if(log_type == BASE_COMM_CHANNEL_TRACE_LOG)
        level = LOG_LEVEL_TRACE;
    else if(log_type == BASE_COMM_CHANNEL_DEBUG_LOG)
        level = LOG_LEVEL_DEBUG;
    else if(log_type == BASE_COMM_CHANNEL_INFO_LOG)
        level = LOG_LEVEL_INFO;
    else if(log_type == BASE_COMM_CHANNEL_ERROR_LOG)
        level = LOG_LEVEL_ERROR;
    return level;
}

static int BaseChannelServerLog(int log_type, const char *fmt, va_list ap)
{
    char buf[LOG_MAX_SIZE+1] = {0};
    int length;

    length = vsnprintf(buf, LOG_MAX_SIZE, fmt, ap);
    if(length < 0)
        length = LOG_MAX_SIZE;
    buf[length]='\0';

    FxDev_sys_log(get_log_level(log_type), "### BaseChannelLog ###", "%s", buf);
    return length;
}


int DbAccessServerMutexInit()
{
    pthread_mutex_init(&mutex_dbserver, NULL);
    return 0;
}

/*DB_ACCESS_SERVER_PARAM : the method interface of accessing database;*/
int DbAccessServerBootAndLoop(int index, DB_ACCESS_SERVER_PARAM *param) 
{
    int  server_fd = -1, ret;
    char ServerId[1024];
    BASE_COMM_CHANNEL_PARAM ChannelParam;
    ChannelParam.mode = BASE_COMM_SERVER_SYNC_MODE;
    ChannelParam.channel_index = index;
    ChannelParam.SyncCallBack = &EmicDbAccessReceiveAndResponse; 
    ChannelParam.AsyncCallBack = NULL;

    pthread_mutex_lock(&mutex_dbserver);
    if(!func_array_init_done)
    {
        InitServerFuncArray();
        func_array_init_done = TRUE;
    }
    pthread_mutex_unlock(&mutex_dbserver);

    if(CrCreatServerId(index, ServerId, 1024, FALSE))
    {
        FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_SERVER, "CrCreatServerId ERROR!");
        return -1;
    }

    FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_ENCAPSULATION_SERVER,
                "BaseCommChannelInit, log function: %016lx ......",
                (unsigned long)&BaseChannelServerLog);
    BaseCommChannelInit(&BaseChannelServerLog);
    while(1)
    {
        FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_ENCAPSULATION_SERVER,
                    "Start BaseCommChannelBootup, log function: %016lx ......", (unsigned long)BaseChannelServerLog);
        server_fd = BaseCommChannelBootup(ServerId, BASE_UNIX_SOCKET_CHANNEL_TYPE, BaseChannelServerLog);
        if(server_fd < 0)
        {   
            FxDev_sys_log(LOG_LEVEL_ERROR, DB_ACCESS_ENCAPSULATION_SERVER, "EmicBaseCommChannelBootup error!");
            exit(0);
        }

        FxDev_sys_log(LOG_LEVEL_TRACE, DB_ACCESS_ENCAPSULATION_SERVER,
                    "Entering BaseCommChannelWaitLoop ......");
        
        FuncArray[index].server_fd = server_fd;
        FuncArray[index].serverfunc = param;
        ret = BaseCommChannelWaitLoop(ServerId, ChannelParam);
        FxDev_sys_log(LOG_LEVEL_WARN, DB_ACCESS_ENCAPSULATION_SERVER,
                    "EmicBaseCommChannelWaitLoop exits exceptionally, ret=%d", ret);

        BaseCommChannelStop(ServerId);
    }

    return 0;
}

int DbAccessServerStop(int index)
{
    char ServerId[1024] = {0};
    CrCreatServerId(index, ServerId, 1024, FALSE);
    BaseCommChannelStop(ServerId);
    return 0;
}
