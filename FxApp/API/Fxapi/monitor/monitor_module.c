/* cli通道支持功能
 * 1. 进程启动监控
 * 2. 进程停止监控
 * 3. 停止进程(模块)
 * 4. 启动进程(模块)
 * 5. 重启进程(先全部停止，再按照数量启动)
 */
#include <signal.h>
#include <sys/epoll.h> 
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "monitor_module.h"
#include "json-c/json.h"

#define VALGRIND_DEBUG  0

#define JSONINT 1
#define JSONSTR 2
#define JSONINT64 3
#define JSONOBJECT 4

#define  MONITOR_JSON_ACTION                    "action"
#define  MONITOR_JSON_MODULE                    "module"
#define  MONITOR_JSON_NUMBER                    "number"

#define  MONITOR_STOPWATCH_ACTION_STR           "stopwatch"
#define  MONITOR_STARTWATCH_ACTION_STR          "startwatch"
#define  MONITOR_START_ACTION_STR               "start"
#define  MONITOR_STOP_ACTION_STR                "stop"
#define  MONITOR_RESTART_ACTION_STR             "restart"

#define  MONITOR_SER_PORT                       2021
#define  MONITOR_PROCESS_NUM_MAX                8

#define MONITOR_UDP_DATA_PARSER                 "MONITOR_UDP_DATA_PARSER"

st_cr_process g_cr_process_pid;
st_cm_process g_cm_process_pid;

extern Fxboot     *g_bootcfg;

st_module_name g_st_module_name[] =
{
	{MODULE_DBACCESS,           "DbAccessModule",               "dba"},
	
	{MODULE_SEATCONTROLMANAGE,  "SeatControlManager",     "scm"},
	{MODULE_CALLCONTROLMANAGE,  "CallControlManager",     "ccm"},
	{MODULE_GROUPCONTROLMANAGE, "GroupControlManager",    "gcm"},
	{MODULE_CALLRECORDUPLOAD,   "RecordUpLoad",           "cru"},
	{MODULE_SEATSTATEUPLOAD,    "SeatStateUploadManager", "ssu"},
	{MODULE_CALLSTATEPUSH,      "CCallStatePush",         "csp"},
	{MODULE_RECORDSTATISTICS,   "RecordStatistics",       "rss"},
	{MODULE_SEATSTATISTIC,      "SeatStatistic",          "sss"},
	{MODULE_SUBPROCESS,         "subprocess",             "subprocess"},   
	
	{MODULE_SIP_MANAGER,        "SipManager",                    "sip"},
    {MODULE_CAP_MANAGER,        "CAPManager",                    "cap"}, 
    
    {MODULE_ACMS_MANAGER,       "ACMSManager",                   "acms"},        
    {MODULE_CCMS_MANAGER,       "CCMSManager",                   "ccms"},    
    {MODULE_GCMS_MANAGER,       "GCMSManager",                   "gcms"},
    {MODULE_VCMS_MANAGER,       "VCMSManager",                   "vcms"},
    {MODULE_GWMS_MANAGER,       "GWMSManager",                   "gwms"},
    {MODULE_ECMS_MANAGER,       "ECMSManager",                   "ecms"},
    {MODULE_PCMS_MANAGER,       "PCMSManager",                   "pcms"},
    {MODULE_CIMS_MANAGER,       "CIMSManager",                   "cims"},
    
    {MODULE_NLPS_MANAGER,       "NLPSManager",                   "nlps"},
    {MODULE_RAMS_MANAGER,       "RAMSManager",                   "rams"},  
    {MODULE_RSPX_MANAGER,       "RSPXManager",                   "rspx"},    
    {MODULE_PXMS_MANAGER,       "PXMSManager",                   "pxms"},
};

pid_t StartModule(en_module module, int process_index)
{
    pid_t           pid;
    char            exec_name[128]       =  {0};
    char            exec_dir_name[128]   =  {0};
    unsigned char   para[32]              =  {0};  
    char            logFile[128]          =  {0};

    
    if(MODULE_MAX == module)
	{
		return -1;
	}
    
    pid = fork();
    if(pid == 0)
    {

		snprintf(exec_name, sizeof(exec_name), "%s", g_st_module_name[module].full_name);		
		snprintf(exec_dir_name, sizeof(exec_dir_name), "/usr/local/FxDev/bin/%s", g_st_module_name[module].full_name);
		FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "Starting %s ......", exec_name);
		switch(module)
		{
			case MODULE_SEATCONTROLMANAGE:
			case MODULE_GROUPCONTROLMANAGE:
			case MODULE_CALLCONTROLMANAGE:
            case MODULE_CAP_MANAGER:                
            case MODULE_ACMS_MANAGER:
            case MODULE_CCMS_MANAGER:
            case MODULE_GCMS_MANAGER:
            case MODULE_VCMS_MANAGER:
            case MODULE_GWMS_MANAGER:
            case MODULE_ECMS_MANAGER:
            case MODULE_PCMS_MANAGER:
            case MODULE_CIMS_MANAGER:
		        sprintf(para, "%d", process_index);
				
    			#if VALGRIND_DEBUG
    				char logFile[128] = {0};
    			    sprintf(logFile, "--log-file=/corefile/valgrind_%s_Debug_Info_%%p_%d.log", exec_name, (int)time(NULL));
    				execl("/usr/local/bin/valgrind", "valgrind", "--tool=memcheck", "-v", "--trace-children=yes", "--vgdb=full",
                    	"--leak-check=full", logFile, exec_dir_name, para, NULL);
    			#else
    		        execl(exec_dir_name, exec_name, para, NULL);
    			#endif
				break;
		
			case MODULE_RECORDSTATISTICS:
			case MODULE_CALLRECORDUPLOAD:
			case MODULE_SEATSTATEUPLOAD:
			case MODULE_DBACCESS:
			case MODULE_SEATSTATISTIC:
			case MODULE_CALLSTATEPUSH:
			case MODULE_RAMS_MANAGER:
			case MODULE_RSPX_MANAGER:			
			case MODULE_PXMS_MANAGER:
			case MODULE_NLPS_MANAGER:
    			#if VALGRIND_DEBUG
    			    sprintf(logFile, "--log-file=/corefile/valgrind_%s_Debug_Info_%%p_%d.log", exec_name, (int)time(NULL));
    				execl("/usr/local/bin/valgrind", "valgrind", "--tool=memcheck", "-v", "--trace-children=yes", "--vgdb=full",
                    	"--leak-check=full", logFile, exec_dir_name, NULL);
    			#else				
        			execl(exec_dir_name, exec_name, NULL);
    			#endif
				break;
            case MODULE_SIP_MANAGER:
                sprintf(para, "%d", process_index);
                
                #if VALGRIND_DEBUG
                        char logFile[128] = {0};
                        sprintf(logFile, "--log-file=/corefile/valgrind_%s_Debug_Info_%%p_%d.log", exec_name, (int)time(NULL));
                        execl("/usr/local/bin/valgrind", "valgrind", "--tool=memcheck", "-v", "--trace-children=yes", "--vgdb=full",
                            "--leak-check=full", logFile, exec_dir_name, "--config-file","/usr/local/FxDev/config/b2bua.cfg", "--pid-index", para, "--set-qos", NULL);
                #else
                    execl(exec_dir_name, exec_name, "--config-file","/usr/local/FxDev/config/b2bua.cfg", "--pid-index", para, "--set-qos", NULL);
                #endif
                break;

                
		}
        exit(-1);
    }
    
    return pid;
}

void StopModule(en_module module, pid_t pid)
{
    int status;
    
    if(pid > 0)
    {
    	char exec_name[1024]={0};
		snprintf(exec_name, sizeof(exec_name), "%s", g_st_module_name[module].full_name);		
        kill(pid, SIGTERM);
        pid = waitpid(pid, &status, 0);
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "Stop %s", exec_name);
    }

    return;
}

void SetCRProcesState(en_module module, int state)
{   
    switch(module)
    {
        case MODULE_DBACCESS:
            g_cr_process_pid.db_proc.en_state = state;
            break;
        case MODULE_SEATCONTROLMANAGE:
            g_cr_process_pid.smm_proc[0].en_state = state;
            break;
        case MODULE_CALLCONTROLMANAGE:
            g_cr_process_pid.ccm_proc[0].en_state = state;
            break;
        case MODULE_GROUPCONTROLMANAGE:
            g_cr_process_pid.gmm_proc[0].en_state = state;
            break;
        case MODULE_CALLRECORDUPLOAD:
            g_cr_process_pid.cru_proc.en_state = state;
            break;
        case MODULE_SEATSTATEUPLOAD:            
            g_cr_process_pid.stu_proc.en_state = state;
            break;
        case MODULE_CALLSTATEPUSH:
            g_cr_process_pid.csp_proc.en_state = state;
            break;
        case MODULE_SIP_MANAGER:
            g_cr_process_pid.sip_proc[0].en_state = state;
            break;
        case MODULE_CAP_MANAGER:
            g_cr_process_pid.cap_proc[0].en_state = state;
            break; 
            
        case MODULE_ACMS_MANAGER:
            g_cr_process_pid.acms_proc[0].en_state = state;
            break;
        case MODULE_CCMS_MANAGER:
            g_cr_process_pid.ccms_proc[0].en_state = state;
            break;
        case MODULE_GCMS_MANAGER:
            g_cr_process_pid.gcms_proc[0].en_state = state;
            break;
        case MODULE_VCMS_MANAGER:
        {
            if(g_bootcfg->VCMSManagerNum>0)
            {
                g_cr_process_pid.vcms_proc[0].en_state = state;
            }
            break;
        }
        case MODULE_GWMS_MANAGER:
        {
            if(g_bootcfg->GWMSManagerNum>0)
            {
                g_cr_process_pid.gwms_proc[0].en_state = state;
            }
            break;
        }
        case MODULE_ECMS_MANAGER:
        {
            if(g_bootcfg->ECMSManagerNum>0)
            {
                g_cr_process_pid.ecms_proc[0].en_state = state;
            }
            break;
        }
        case MODULE_PCMS_MANAGER:
        {
            if(g_bootcfg->PCMSManagerNum>0)
            {
                g_cr_process_pid.pcms_proc[0].en_state = state;
            }
            break;
        }
        case MODULE_CIMS_MANAGER:
        {
            if(g_bootcfg->CIMSManagerNum>0)
            {
                g_cr_process_pid.cims_proc[0].en_state = state;
            }
            break;
        }
        case MODULE_NLPS_MANAGER:
        {
            if(g_bootcfg->VCMSManagerNum>0)
            {
                g_cr_process_pid.nlps_proc.en_state = state;
            }
            break;
        }    
        case MODULE_RAMS_MANAGER:
            g_cr_process_pid.rams_proc.en_state = state;
            break;
        case MODULE_RSPX_MANAGER:
            g_cr_process_pid.rspx_proc.en_state = state;
            break;
        case MODULE_PXMS_MANAGER:
            g_cr_process_pid.pxms_proc.en_state = state;
            break;
        default:
            break;
    }

    return;
}

en_process_state GetCRProcesState(en_module module)
{   
    switch(module)
    {
        case MODULE_DBACCESS:
            return g_cr_process_pid.db_proc.en_state;
        case MODULE_SEATCONTROLMANAGE:
            return g_cr_process_pid.smm_proc[0].en_state;
        case MODULE_CALLCONTROLMANAGE:
            return g_cr_process_pid.ccm_proc[0].en_state;
        case MODULE_GROUPCONTROLMANAGE:
            return g_cr_process_pid.gmm_proc[0].en_state;
        case MODULE_CALLRECORDUPLOAD:
            return g_cr_process_pid.cru_proc.en_state;
        case MODULE_SEATSTATEUPLOAD:            
            return g_cr_process_pid.stu_proc.en_state;
        case MODULE_CALLSTATEPUSH:
            return g_cr_process_pid.csp_proc.en_state;

        case MODULE_SIP_MANAGER:
            return g_cr_process_pid.sip_proc[0].en_state;
        case MODULE_CAP_MANAGER:
            return g_cr_process_pid.cap_proc[0].en_state;
        case MODULE_ACMS_MANAGER:
            return g_cr_process_pid.acms_proc[0].en_state;
        case MODULE_CCMS_MANAGER:
            return g_cr_process_pid.ccms_proc[0].en_state;

            
        default:
            break;
    }

    return EN_PROCESS_MAX;
}

void SetAllCRProcesMonitorState()
{
    int i = 0;
    
    for(i = MODULE_DBACCESS; i < MODULE_MAX; i++)
    {
        SetCRProcesState(i, EN_PROCESS_MONITOR);
    }

    return;
}

void SetCMProcesState(en_module module, int state)
{
    switch(module)
    {
        case MODULE_DBACCESS:
            g_cm_process_pid.db_proc.en_state = state;
            break;
        case MODULE_RECORDSTATISTICS:            
            g_cm_process_pid.restc_proc.en_state = state;
            break;
        case MODULE_SEATSTATISTIC:
            g_cm_process_pid.seatstc_proc.en_state = state;
            break;
        default:
            break;
    }

    return;
}

en_process_state GetCMProcesState(en_module module)
{
    switch(module)
    {
        case MODULE_DBACCESS:
            return g_cm_process_pid.db_proc.en_state;
        case MODULE_RECORDSTATISTICS:            
            return g_cm_process_pid.restc_proc.en_state;
        case MODULE_SEATSTATISTIC:
            return g_cm_process_pid.seatstc_proc.en_state;
        default:
            break;
    }

    return  EN_PROCESS_MAX;
}

void SetAllCMProcesMonitorState()
{
    int i = 0;
    
    for(i = MODULE_RECORDSTATISTICS; i <= MODULE_SEATSTATISTIC; i++)
    {
        SetCMProcesState(i, EN_PROCESS_MONITOR);
    }

    return;
}

void StopCR_DbModule()
{
    StopModule(MODULE_DBACCESS, g_cr_process_pid.db_proc.pid);
    
    SetCRProcesState(MODULE_DBACCESS, EN_ACTION_STOP);

    return;
}

void StopCR_SmmModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->SeatControlManagerNum; i++)
    {
        StopModule(MODULE_SEATCONTROLMANAGE, g_cr_process_pid.smm_proc[i].pid);
    }

    SetCRProcesState(MODULE_SEATCONTROLMANAGE, EN_ACTION_STOP);

    return;
}

void StopCR_CcmModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->CallControlManagerNum; i++)
    {
        StopModule(MODULE_CALLCONTROLMANAGE, g_cr_process_pid.ccm_proc[i].pid);
    }

    SetCRProcesState(MODULE_CALLCONTROLMANAGE, EN_ACTION_STOP);

    return;
}

void StopCR_GmmModule()
{  
    int i = 0;

    for (i = 0; i < g_bootcfg->GroupControlManagerNum; i++)
    {
        StopModule(MODULE_GROUPCONTROLMANAGE, g_cr_process_pid.gmm_proc[i].pid);
    }

    SetCRProcesState(MODULE_GROUPCONTROLMANAGE, EN_ACTION_STOP);

    return;
}

void StopCR_CruModule()
{
    StopModule(MODULE_CALLRECORDUPLOAD, g_cr_process_pid.cru_proc.pid);

    SetCRProcesState(MODULE_CALLRECORDUPLOAD, EN_ACTION_STOP);

    return;
}

void StopCR_StuModule()
{
    StopModule(MODULE_SEATSTATEUPLOAD, g_cr_process_pid.stu_proc.pid);

    SetCRProcesState(MODULE_SEATSTATEUPLOAD, EN_ACTION_STOP);

    return;
}

void StopCR_CspModule()
{
    StopModule(MODULE_CALLSTATEPUSH, g_cr_process_pid.csp_proc.pid);

    SetCRProcesState(MODULE_CALLSTATEPUSH, EN_ACTION_STOP);

    return;
}

void StopCR_SipModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->SipManagerNum; i++)
    {
        StopModule(MODULE_SIP_MANAGER, g_cr_process_pid.sip_proc[i].pid);
    }

    SetCRProcesState(MODULE_SIP_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_CapModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->SipManagerNum; i++)
    {
        StopModule(MODULE_CAP_MANAGER, g_cr_process_pid.cap_proc[i].pid);
    }

    SetCRProcesState(MODULE_CAP_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_ACMSModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->ACMSManagerNum; i++)
    {
        StopModule(MODULE_ACMS_MANAGER, g_cr_process_pid.acms_proc[i].pid);
    }

    SetCRProcesState(MODULE_ACMS_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_CCMSModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->CCMSManagerNum; i++)
    {
        StopModule(MODULE_CCMS_MANAGER, g_cr_process_pid.ccms_proc[i].pid);
    }

    SetCRProcesState(MODULE_CCMS_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_GCMSModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->GCMSManagerNum; i++)
    {
        StopModule(MODULE_GCMS_MANAGER, g_cr_process_pid.gcms_proc[i].pid);
    }

    SetCRProcesState(MODULE_GCMS_MANAGER, EN_ACTION_STOP);

    return;
}


void StopCR_VCMSModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->VCMSManagerNum; i++)
    {
        StopModule(MODULE_VCMS_MANAGER, g_cr_process_pid.vcms_proc[i].pid);
    }

    SetCRProcesState(MODULE_VCMS_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_GWMSModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->GWMSManagerNum; i++)
    {
        StopModule(MODULE_GWMS_MANAGER, g_cr_process_pid.gwms_proc[i].pid);
    }

    SetCRProcesState(MODULE_GWMS_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_ECMSModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->ECMSManagerNum; i++)
    {
        StopModule(MODULE_ECMS_MANAGER, g_cr_process_pid.ecms_proc[i].pid);
    }

    SetCRProcesState(MODULE_ECMS_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_PCMSModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->PCMSManagerNum; i++)
    {
        StopModule(MODULE_PCMS_MANAGER, g_cr_process_pid.pcms_proc[i].pid);
    }

    SetCRProcesState(MODULE_PCMS_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_CIMSModule()
{
    int i = 0;

    for (i = 0; i < g_bootcfg->CIMSManagerNum; i++)
    {
        StopModule(MODULE_CIMS_MANAGER, g_cr_process_pid.cims_proc[i].pid);
    }

    SetCRProcesState(MODULE_CIMS_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_NLPSModule()
{
    if(g_bootcfg->VCMSManagerNum > 0)
    {
        StopModule(MODULE_NLPS_MANAGER, g_cr_process_pid.nlps_proc.pid);
        
        SetCRProcesState(MODULE_NLPS_MANAGER, EN_ACTION_STOP);
    }
    return;
}

void StopCR_RAMSModule()
{
    StopModule(MODULE_RAMS_MANAGER, g_cr_process_pid.rams_proc.pid);
    
    SetCRProcesState(MODULE_RAMS_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_RSPXModule()
{
    StopModule(MODULE_RSPX_MANAGER, g_cr_process_pid.rspx_proc.pid);
    
    SetCRProcesState(MODULE_RSPX_MANAGER, EN_ACTION_STOP);

    return;
}

void StopCR_PXMSModule()
{
    StopModule(MODULE_PXMS_MANAGER, g_cr_process_pid.pxms_proc.pid);
    
    SetCRProcesState(MODULE_PXMS_MANAGER, EN_ACTION_STOP);

    return;
}


void StopCRModule()
{
    StopCR_DbModule();

    //StopCR_SmmModule();

    //StopCR_CcmModule();

    //StopCR_GmmModule();

    //StopCR_CruModule();

    //StopCR_StuModule();
    
    //StopCR_CspModule();

    //StopCR_SipModule();
    
    //StopCR_CapModule();

	StopCR_ACMSModule();

	StopCR_CCMSModule();

	StopCR_GCMSModule();

	StopCR_VCMSModule();

	StopCR_GWMSModule();

	StopCR_ECMSModule();

	StopCR_PCMSModule();

	StopCR_CIMSModule();

#if 1
	StopCR_NLPSModule();
#endif

	StopCR_RAMSModule();

	//StopCR_RSPXModule();

	StopCR_PXMSModule();

    return;
}

void StopCM_DbModule()
{
    StopModule(MODULE_DBACCESS, g_cm_process_pid.db_proc.pid);

    SetCMProcesState(MODULE_DBACCESS, EN_ACTION_STOP);

    return;
}

void StopCM_RestcModule()
{
    StopModule(MODULE_RECORDSTATISTICS, g_cm_process_pid.restc_proc.pid);

    SetCMProcesState(MODULE_RECORDSTATISTICS, EN_ACTION_STOP);

    return;
}

void StopCM_SeatStcModule()
{
    StopModule(MODULE_SEATSTATISTIC, g_cm_process_pid.restc_proc.pid);

    SetCMProcesState(MODULE_SEATSTATISTIC, EN_ACTION_STOP);

    return;
}

void StopCMModule()
{
    StopCM_DbModule();

    StopCM_RestcModule();
    
    StopCM_SeatStcModule();

    return;
}


void StartCR_DbModule()
{
    g_cr_process_pid.db_proc.pid = StartModule(MODULE_DBACCESS, 0);
    SetCRProcesState(MODULE_DBACCESS, EN_ACTION_START);

    return;
}

void StartCR_SmmModule(int process_num)
{
    int i = 0;
    
    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.smm_proc[i].pid = StartModule(MODULE_SEATCONTROLMANAGE, i);
    }

    SetCRProcesState(MODULE_SEATCONTROLMANAGE, EN_ACTION_START);

    return;
}

void StartCR_CcmModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.ccm_proc[i].pid = StartModule(MODULE_CALLCONTROLMANAGE, i);
    }  
    
    SetCRProcesState(MODULE_SEATCONTROLMANAGE, EN_ACTION_START);
    
    return;
}

void StartCR_GmmModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.gmm_proc[i].pid = StartModule(MODULE_GROUPCONTROLMANAGE, i);
    }

    SetCRProcesState(MODULE_GROUPCONTROLMANAGE, EN_ACTION_START);

    return;
}

void StartCR_SipModule(int process_num)
{
    int i = 0;
    
    for (; i < process_num; ++i)
    {
        g_cr_process_pid.sip_proc[i].pid = StartModule(MODULE_SIP_MANAGER, i+g_bootcfg->SipManagerSidBegin);
    }

    SetCRProcesState(MODULE_SIP_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_CapModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.cap_proc[i].pid = StartModule(MODULE_CAP_MANAGER, i+g_bootcfg->CAPManagerSidBegin);
    }

    SetCRProcesState(MODULE_CAP_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_ACMSModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.acms_proc[i].pid = StartModule(MODULE_ACMS_MANAGER, i+g_bootcfg->ACMSManagerSidBegin);
    }

    SetCRProcesState(MODULE_ACMS_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_CCMSModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.ccms_proc[i].pid = StartModule(MODULE_CCMS_MANAGER, i+g_bootcfg->CCMSManagerSidBegin);
    }

    SetCRProcesState(MODULE_CCMS_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_GCMSModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.gcms_proc[i].pid = StartModule(MODULE_GCMS_MANAGER, i+g_bootcfg->GCMSManagerSidBegin);
    }

    SetCRProcesState(MODULE_GCMS_MANAGER, EN_ACTION_START);

    return;
}


void StartCR_VCMSModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.vcms_proc[i].pid = StartModule(MODULE_VCMS_MANAGER, i+g_bootcfg->VCMSManagerSidBegin);
    }

    SetCRProcesState(MODULE_VCMS_MANAGER, EN_ACTION_START);

    return;
}


void StartCR_GWMSModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.gwms_proc[i].pid = StartModule(MODULE_GWMS_MANAGER, i+g_bootcfg->GWMSManagerSidBegin);
    }

    SetCRProcesState(MODULE_GWMS_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_ECMSModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.ecms_proc[i].pid = StartModule(MODULE_ECMS_MANAGER, i+g_bootcfg->ECMSManagerSidBegin);
    }

    SetCRProcesState(MODULE_ECMS_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_PCMSModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.pcms_proc[i].pid = StartModule(MODULE_PCMS_MANAGER, i+g_bootcfg->PCMSManagerSidBegin);
    }

    SetCRProcesState(MODULE_PCMS_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_CIMSModule(int process_num)
{
    int i = 0;

    for (i = 0; i < process_num; ++i)
    {
        g_cr_process_pid.cims_proc[i].pid = StartModule(MODULE_CIMS_MANAGER, i+g_bootcfg->CIMSManagerSidBegin);
    }

    SetCRProcesState(MODULE_CIMS_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_NLPSModule()
{
    if(g_bootcfg->VCMSManagerNum>0)
    {
        g_cr_process_pid.nlps_proc.pid = StartModule(MODULE_NLPS_MANAGER, 0);
        SetCRProcesState(MODULE_NLPS_MANAGER, EN_ACTION_START);
    }
    return;
}


void StartCR_RAMSModule()
{
    g_cr_process_pid.rams_proc.pid = StartModule(MODULE_RAMS_MANAGER, 0);
    SetCRProcesState(MODULE_RAMS_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_RSPXModule()
{
    g_cr_process_pid.rspx_proc.pid = StartModule(MODULE_RSPX_MANAGER, 0);
    SetCRProcesState(MODULE_RSPX_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_PXMSModule()
{
    g_cr_process_pid.pxms_proc.pid = StartModule(MODULE_PXMS_MANAGER, 0);
    SetCRProcesState(MODULE_PXMS_MANAGER, EN_ACTION_START);

    return;
}

void StartCR_CruModule()
{
    g_cr_process_pid.cru_proc.pid = StartModule(MODULE_CALLRECORDUPLOAD, 0);

    SetCRProcesState(MODULE_CALLRECORDUPLOAD, EN_ACTION_START);

    return;
}

void StartCR_StuModule()
{
    g_cr_process_pid.stu_proc.pid = StartModule(MODULE_SEATSTATEUPLOAD, 0);

    SetCRProcesState(MODULE_SEATSTATEUPLOAD, EN_ACTION_START);

    return;
}

void StartCR_CspModule()
{
    g_cr_process_pid.csp_proc.pid = StartModule(MODULE_CALLSTATEPUSH, 0);

    SetCRProcesState(MODULE_CALLSTATEPUSH, EN_ACTION_START);

    return;
}

void StartCRModule()
{    
    StartCR_DbModule();
    
    //StartCR_SmmModule(g_bootcfg->SeatControlManagerNum);

    //StartCR_CcmModule(g_bootcfg->CallControlManagerNum);

    //StartCR_GmmModule(g_bootcfg->GroupControlManagerNum);
    
    //StartCR_CruModule();

    //StartCR_StuModule();

    //StartCR_CspModule();

    //StartCR_SipModule(g_bootcfg->SipManagerNum);

    //StartCR_CapModule(g_bootcfg->CAPManagerNum);

    StartCR_ACMSModule(g_bootcfg->ACMSManagerNum);

    StartCR_CCMSModule(g_bootcfg->CCMSManagerNum);

    StartCR_GCMSModule(g_bootcfg->GCMSManagerNum);

    StartCR_VCMSModule(g_bootcfg->VCMSManagerNum);

    StartCR_GWMSModule(g_bootcfg->GWMSManagerNum);
    
    StartCR_ECMSModule(g_bootcfg->ECMSManagerNum);

    StartCR_PCMSModule(g_bootcfg->PCMSManagerNum);
    
    StartCR_CIMSModule(g_bootcfg->CIMSManagerNum);

    StartCR_RAMSModule();

    //StartCR_RSPXModule();
    
    StartCR_PXMSModule();
    
#if 1
    StartCR_NLPSModule();
#endif



    /* 第一次启动进程时，各进程都设置为监控状态 */
    SetAllCRProcesMonitorState();

    return;
}

void StartCRByModuleName(en_module module)
{
    switch(module)
    {
        case MODULE_DBACCESS:
            StartCR_DbModule();
            break;
        case MODULE_SEATCONTROLMANAGE:
            StartCR_SmmModule(g_bootcfg->SeatControlManagerNum);
            break;
        case MODULE_CALLCONTROLMANAGE:
            StartCR_CcmModule(g_bootcfg->CallControlManagerNum);
            break;
        case MODULE_GROUPCONTROLMANAGE:
            StartCR_GmmModule(g_bootcfg->GroupControlManagerNum);
            break;
        case MODULE_CALLRECORDUPLOAD:
            StartCR_CruModule();
            break;
        case MODULE_SEATSTATEUPLOAD: 
            StartCR_StuModule();
            break;
        case MODULE_CALLSTATEPUSH:
            StartCR_CspModule();
            break;
        case MODULE_SIP_MANAGER:
            StartCR_SipModule(g_bootcfg->SipManagerNum);
            break;
        case MODULE_CAP_MANAGER:
            StartCR_CapModule(g_bootcfg->CAPManagerNum);
            break;   
        default:
            break;
    }

    return;
}

void StopCRByModuleName(en_module module)
{
    switch(module)
    {
        case MODULE_DBACCESS:
            StopCR_DbModule();
            break;
        case MODULE_SEATCONTROLMANAGE:
            StopCR_SmmModule();
            break;
        case MODULE_CALLCONTROLMANAGE:
            StopCR_CcmModule();
            break;
        case MODULE_GROUPCONTROLMANAGE:
            StopCR_GmmModule();
            break;
        case MODULE_CALLRECORDUPLOAD:
            StopCR_CruModule();
            break;
        case MODULE_SEATSTATEUPLOAD: 
            StopCR_StuModule();
            break;
        case MODULE_CALLSTATEPUSH:
            StopCR_CspModule();
            break;
        case MODULE_SIP_MANAGER:
            StopCR_SipModule();
            break;
        case MODULE_CAP_MANAGER:
            StopCR_CapModule();
            break;
        default:
            break;
    }

    return;
}

void RestartCRByModuleName(en_module module, int process_num)
{
    switch(module)
    {
        case MODULE_DBACCESS:
            StopCR_DbModule();
            StartCR_DbModule();
            break;
        case MODULE_SEATCONTROLMANAGE:
            StopCR_SmmModule();
            StartCR_SmmModule(process_num);
            break;
        case MODULE_CALLCONTROLMANAGE:
            StopCR_CcmModule();
            StartCR_CcmModule(process_num);
            break;
        case MODULE_GROUPCONTROLMANAGE:
            StopCR_GmmModule();
            StartCR_GmmModule(process_num);
            break;
        case MODULE_CALLRECORDUPLOAD:
            StopCR_CruModule();
            StartCR_CruModule();
            break;
        case MODULE_SEATSTATEUPLOAD: 
            StopCR_StuModule();
            StartCR_StuModule();
            break;
        case MODULE_CALLSTATEPUSH:
            StopCR_CspModule();
            StartCR_CspModule();
            break;
        case MODULE_SIP_MANAGER:
            StopCR_SipModule();
            StartCR_SipModule(process_num);
            break;
        case MODULE_CAP_MANAGER:
            StopCR_CapModule();
            StartCR_CapModule(process_num);
            break;
        default:
            break;
    }

    return;
}

void StartCM_DbModule()
{
    g_cm_process_pid.db_proc.pid = StartModule(MODULE_DBACCESS, 0);

    SetCMProcesState(MODULE_DBACCESS, EN_ACTION_START);

    return;
}

void StartCM_RestcModule()
{  
    g_cm_process_pid.restc_proc.pid = StartModule(MODULE_RECORDSTATISTICS, 0);

    SetCMProcesState(MODULE_RECORDSTATISTICS, EN_ACTION_START);

    return;
}

void StartCM_SeatstcModule()
{
    g_cm_process_pid.seatstc_proc.pid = StartModule(MODULE_SEATSTATISTIC, 0);

    SetCMProcesState(MODULE_SEATSTATISTIC, EN_ACTION_START);

    return;
}

void StartCMByModuleName(en_module module)
{
    switch(module)
    {
        case MODULE_DBACCESS:
            StartCM_DbModule();
            break;
        case MODULE_RECORDSTATISTICS:
            StartCM_RestcModule();
            break;
        case MODULE_SEATSTATISTIC:
            StartCM_SeatstcModule();
            break;
        default:
            break;
    }

    return;
}

void StopCMByModuleName(en_module module)
{
    switch(module)
    {
        case MODULE_DBACCESS:
            StopCM_DbModule();
            break;
        case MODULE_RECORDSTATISTICS:            
            StopCM_RestcModule();
            break;
        case MODULE_SEATSTATISTIC:
            StopCM_SeatStcModule();
            break;
        default:
            break;
    }

    return;
}

void RestartCMByModuleName(en_module module)
{
    switch(module)
    {
        case MODULE_DBACCESS:
            StopCM_DbModule();
            StartCM_DbModule();
            break;
        case MODULE_RECORDSTATISTICS:
            StopCM_RestcModule();
            StartCM_RestcModule();
            break;
        case MODULE_SEATSTATISTIC:
            StopCM_SeatStcModule();
            StartCM_SeatstcModule();
            break;
        default:
            break;
    }

    return;
}

void StartCMModule()
{
    StartCM_DbModule();

    StartCM_RestcModule();

    StartCM_SeatstcModule();
    
    /* 第一次启动进程时，各进程都设置为监控状态 */
    SetAllCMProcesMonitorState();
    
    return;
}

void WatchDbModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    pid = waitpid(g_cr_process_pid.db_proc.pid, &status, WNOHANG);
    if(pid == g_cr_process_pid.db_proc.pid)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting EmicDbAccessModule ......");
        g_cr_process_pid.db_proc.pid = StartModule(MODULE_DBACCESS, 0);
    }

    return;
}

void WatchCRSmmModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for (i = 0; i < g_bootcfg->SeatControlManagerNum; ++i)
    {
        if(g_cr_process_pid.smm_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.smm_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.smm_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting EmicSeatControlManager ......");
                g_cr_process_pid.smm_proc[i].pid = StartModule(MODULE_SEATCONTROLMANAGE, i);
            }
        }
    }
}

void WatchCRCcmModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->CallControlManagerNum; i++)
    {
        if(g_cr_process_pid.ccm_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.ccm_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.ccm_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting EmicGroupControlManager ......");
                g_cr_process_pid.ccm_proc[i].pid = StartModule(MODULE_CALLCONTROLMANAGE, i);
            }
        }
    }

    return;
}

void WatchCRGmmModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->GroupControlManagerNum; i++)
    {
        if(g_cr_process_pid.gmm_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.gmm_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.gmm_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting EmicGroupControlManager ......");
                g_cr_process_pid.gmm_proc[i].pid = StartModule(MODULE_GROUPCONTROLMANAGE, i);
            }
        }
    }

    return;
}

void WatchCRCruModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    pid = waitpid(g_cr_process_pid.cru_proc.pid, &status, WNOHANG);
    if(pid == g_cr_process_pid.cru_proc.pid)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting EmicallRecordUpLoad ......");
        g_cr_process_pid.cru_proc.pid = StartModule(MODULE_CALLRECORDUPLOAD, 0);
    }


    return;
}

void WatchCRStuModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    pid = waitpid(g_cr_process_pid.stu_proc.pid, &status, WNOHANG);
    if(pid == g_cr_process_pid.stu_proc.pid)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting EmicallSeatStateUploadManager ......");
        g_cr_process_pid.stu_proc.pid = StartModule(MODULE_SEATSTATEUPLOAD, 0);
    }

    return;
}

void WatchCRCspModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    pid = waitpid(g_cr_process_pid.csp_proc.pid, &status, WNOHANG);
    if(pid == g_cr_process_pid.csp_proc.pid)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting EmicallCallStatePush ......");
        g_cr_process_pid.csp_proc.pid = StartModule(MODULE_CALLSTATEPUSH, 0);
    }

    return;
}

void WatchCRSipModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->SipManagerNum; i++)
    {
        if(g_cr_process_pid.sip_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.sip_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.sip_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting SIPManager ......");
                g_cr_process_pid.sip_proc[i].pid = StartModule(MODULE_SIP_MANAGER, i+g_bootcfg->SipManagerSidBegin);
            }
        }
    }
    return ;
}

void WatchCRCapModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->CAPManagerNum; i++)
    {
        if(g_cr_process_pid.cap_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.cap_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.cap_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting CAPManager ......");
                g_cr_process_pid.cap_proc[i].pid = StartModule(MODULE_CAP_MANAGER, i+g_bootcfg->CAPManagerSidBegin);
            }
        }
    }

    return;
}

void WatchCRACMSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->ACMSManagerNum; i++)
    {
        if(g_cr_process_pid.acms_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.acms_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.acms_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting ACMSManager ......");
                g_cr_process_pid.acms_proc[i].pid = StartModule(MODULE_ACMS_MANAGER, i+g_bootcfg->ACMSManagerSidBegin);
            }
        }
    }

    return;
}

void WatchCRCCMSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->CCMSManagerNum; i++)
    {
        if(g_cr_process_pid.ccms_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.ccms_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.ccms_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting CCMSManager ......");
                g_cr_process_pid.ccms_proc[i].pid = StartModule(MODULE_CCMS_MANAGER, i+g_bootcfg->CCMSManagerSidBegin);
            }
        }
    }

    return;
}

void WatchCRGCMSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->GCMSManagerNum; i++)
    {
        if(g_cr_process_pid.gcms_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.gcms_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.gcms_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting GCMSManager ......");
                g_cr_process_pid.gcms_proc[i].pid = StartModule(MODULE_GCMS_MANAGER, i+g_bootcfg->GCMSManagerSidBegin);
            }
        }
    }

    return;
}


void WatchCRVCMSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->VCMSManagerNum; i++)
    {
        if(g_cr_process_pid.vcms_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.vcms_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.vcms_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting VCMSManager ......");
                g_cr_process_pid.vcms_proc[i].pid = StartModule(MODULE_VCMS_MANAGER, i+g_bootcfg->VCMSManagerSidBegin);
            }
        }
    }

    return;
}

void WatchCRGWMSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->GWMSManagerNum; i++)
    {
        if(g_cr_process_pid.gwms_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.gwms_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.gwms_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting GWMSManager ......");
                g_cr_process_pid.gwms_proc[i].pid = StartModule(MODULE_GWMS_MANAGER, i+g_bootcfg->GWMSManagerSidBegin);
            }
        }
    }

    return;
}

void WatchCRECMSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->ECMSManagerNum; i++)
    {
        if(g_cr_process_pid.ecms_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.ecms_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.ecms_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting ECMSManager ......");
                g_cr_process_pid.ecms_proc[i].pid = StartModule(MODULE_ECMS_MANAGER, i+g_bootcfg->ECMSManagerSidBegin);
            }
        }
    }

    return;
}

void WatchCRPCMSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->PCMSManagerNum; i++)
    {
        if(g_cr_process_pid.pcms_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.pcms_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.pcms_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting PCMSManager ......");
                g_cr_process_pid.pcms_proc[i].pid = StartModule(MODULE_PCMS_MANAGER, i+g_bootcfg->PCMSManagerSidBegin);
            }
        }
    }

    return;
}

void WatchCRCIMSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    for(i = 0; i < g_bootcfg->CIMSManagerNum; i++)
    {
        if(g_cr_process_pid.cims_proc[i].pid > 0)
        {
            pid = waitpid(g_cr_process_pid.cims_proc[i].pid, &status, WNOHANG);
            if(pid == g_cr_process_pid.cims_proc[i].pid)
            {
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting CIMSManager ......");
                g_cr_process_pid.cims_proc[i].pid = StartModule(MODULE_CIMS_MANAGER, i+g_bootcfg->CIMSManagerSidBegin);
            }
        }
    }

    return;
}

void WatchCRNLPSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    pid = waitpid(g_cr_process_pid.nlps_proc.pid, &status, WNOHANG);
    if(pid == g_cr_process_pid.nlps_proc.pid)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting NLPSManager......");
        g_cr_process_pid.nlps_proc.pid = StartModule(MODULE_NLPS_MANAGER, 0);
    }

    return;
}


void WatchCRRAMSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    pid = waitpid(g_cr_process_pid.rams_proc.pid, &status, WNOHANG);
    if(pid == g_cr_process_pid.rams_proc.pid)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting RAMSManager......");
        g_cr_process_pid.rams_proc.pid = StartModule(MODULE_RAMS_MANAGER, 0);
    }

    return;
}

void WatchCRRSPXModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    pid = waitpid(g_cr_process_pid.rspx_proc.pid, &status, WNOHANG);
    if(pid == g_cr_process_pid.rspx_proc.pid)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting RSPXManager......");
        g_cr_process_pid.rspx_proc.pid = StartModule(MODULE_RSPX_MANAGER, 0);
    }

    return;
}

void WatchCRPXMSModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    pid = waitpid(g_cr_process_pid.pxms_proc.pid, &status, WNOHANG);
    if(pid == g_cr_process_pid.pxms_proc.pid)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting PXMSManager......");
        g_cr_process_pid.pxms_proc.pid = StartModule(MODULE_PXMS_MANAGER, 0);
    }

    return;
}



void WatchCRModule()
{
    if(EN_PROCESS_MONITOR == g_cr_process_pid.db_proc.en_state)
    {
        WatchDbModule();
    }
    
    if(EN_PROCESS_MONITOR == g_cr_process_pid.smm_proc[0].en_state)
    {
        //WatchCRSmmModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.ccm_proc[0].en_state)
    {
        //WatchCRCcmModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.gmm_proc[0].en_state)
    {
        //WatchCRGmmModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.cru_proc.en_state)
    {
        //WatchCRCruModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.stu_proc.en_state)
    {
        //WatchCRStuModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.csp_proc.en_state)
    {
        //WatchCRCspModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.sip_proc[0].en_state)
    {
        WatchCRSipModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.cap_proc[0].en_state)
    {
        WatchCRCapModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.acms_proc[0].en_state)
    {
        WatchCRACMSModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.ccms_proc[0].en_state)
    {
        WatchCRCCMSModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.gcms_proc[0].en_state)
    {
        WatchCRGCMSModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.vcms_proc[0].en_state)
    {
        WatchCRVCMSModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.gwms_proc[0].en_state)
    {
        WatchCRGWMSModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.ecms_proc[0].en_state)
    {
        WatchCRECMSModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.pcms_proc[0].en_state)
    {
        WatchCRPCMSModule();
    }

    if(EN_PROCESS_MONITOR == g_cr_process_pid.cims_proc[0].en_state)
    {
        WatchCRCIMSModule();
    }

#if 1
    if(EN_PROCESS_MONITOR == g_cr_process_pid.nlps_proc.en_state)
    {
        WatchCRNLPSModule();
    }
#endif

    if(EN_PROCESS_MONITOR == g_cr_process_pid.rams_proc.en_state)
    {
        WatchCRRAMSModule();
    }

#if 0
    if(EN_PROCESS_MONITOR == g_cr_process_pid.rspx_proc.en_state)
    {
        WatchCRRSPXModule();
    }
#endif

    if(EN_PROCESS_MONITOR == g_cr_process_pid.pxms_proc.en_state)
    {
        WatchCRPXMSModule();
    }
    return;
}

void WatchCMRestcModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    pid = waitpid(g_cm_process_pid.restc_proc.pid, &status, WNOHANG);
    if(pid == g_cm_process_pid.restc_proc.pid)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting RecordStatisticsModule ......");
        g_cm_process_pid.restc_proc.pid = StartModule(MODULE_RECORDSTATISTICS, 0);
    }

    return;
}

void WatchCMSeatstcModule()
{
    int         i           =  0;
    int         status      =  0;
    int         pid         =  0;

    pid = waitpid(g_cm_process_pid.seatstc_proc.pid, &status, WNOHANG);
    if(pid == g_cm_process_pid.seatstc_proc.pid)
    {
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "restarting SeatStatisticsModule ......");
        g_cm_process_pid.seatstc_proc.pid = StartModule(MODULE_RECORDSTATISTICS, 0);
    }

    return;
}

void WatchCMModule()
{   
    if(EN_PROCESS_MONITOR == g_cm_process_pid.db_proc.en_state)
    {
        WatchDbModule();
    }
    
    if(EN_PROCESS_MONITOR == g_cm_process_pid.restc_proc.en_state)
    {
        WatchCMRestcModule();
    }

    if(EN_PROCESS_MONITOR == g_cm_process_pid.seatstc_proc.en_state)
    {
        WatchCMSeatstcModule();
    }

    return;
}

en_action convert_action(char* buf_action)
{
	if(NULL == buf_action)
	{
		return EN_ACTION_MAX;
	}
    
	if(0 == strcmp(buf_action, MONITOR_STOPWATCH_ACTION_STR))
	{
		return EN_ACTION_STOPWATCH;
	}
	else if(0 == strcmp(buf_action, MONITOR_STARTWATCH_ACTION_STR))
	{
		return EN_ACTION_STARTWATCH;
	}
	else if(0 == strcmp(buf_action, MONITOR_START_ACTION_STR))
	{
		return EN_ACTION_START;
	}
	else if(0 == strcmp(buf_action, MONITOR_STOP_ACTION_STR))
	{
		return EN_ACTION_STOP;
	}
	else if(0 == strcmp(buf_action, MONITOR_RESTART_ACTION_STR))
	{
		return EN_ACTION_RESTART;
	}
    
	return EN_ACTION_MAX;
}

en_module convert_module(char* buf_module)
{
	int i = 0;

	if(NULL == buf_module)
	{
		return MODULE_MAX;
	}
    
	for(i = 0;i < MODULE_MAX; i++)
	{
		if(0 == strcmp(buf_module, g_st_module_name[i].abb_name))
		{
			return g_st_module_name[i].module;
		}
	}
	
	return MODULE_MAX;
}

int JsonObjectGetValue(struct json_object *obj, char *key, int type, void *data, int data_len)
{
    struct json_object *objvalue = NULL;
    int intvalue = 0;
    long int64value = 0;
    const char *strvalue = NULL;
    int ret = 0;

    if (NULL == obj || NULL == key || NULL == data)
    {
        return -1;
    }
  
    objvalue = json_object_object_get(obj, key);
    if (NULL == objvalue)
    {
        return -1;
    }

    switch (type)
    {
        case JSONINT:
            intvalue = json_object_get_int(objvalue);
            *(int *)data = intvalue;
            break;
        case JSONSTR:
            strvalue = json_object_get_string(objvalue);
            if (strvalue != NULL)
            {
                Fx_strncpy(data, strvalue, data_len);
            }
            break;
        case JSONINT64:
            intvalue = json_object_get_int64(objvalue);
            *(long *)data = intvalue;
            break;
        default:
            ret = -1;
            break;
    }

    return ret;
}

int parse_udp_data(char* buf, int buf_len, st_recv_data *pRecv_data)
{
    json_object  *pRecv_data_obj  = NULL;
    char          temp_buf[128]   = {0};
	int           process_number  = 0;

	if(NULL == buf || buf_len <= 0 || NULL == pRecv_data)
	{
		return -1;
	}
	
	pRecv_data_obj = (struct json_object *)json_tokener_parse(buf);

    //解析action
    if (0 != JsonObjectGetValue(pRecv_data_obj, MONITOR_JSON_ACTION, JSONSTR, temp_buf, sizeof(temp_buf)))
    {
        FxDev_sys_log(LOG_LEVEL_INFO, MONITOR_UDP_DATA_PARSER, "err[%s].", MONITOR_JSON_ACTION);
        return -1;
    }
	pRecv_data->action = convert_action(temp_buf);

    //解析module
	memset(temp_buf, 0, sizeof(temp_buf));
	if (0 != JsonObjectGetValue(pRecv_data_obj, MONITOR_JSON_MODULE, JSONSTR, temp_buf, sizeof(temp_buf)))
    {
        FxDev_sys_log(LOG_LEVEL_INFO, MONITOR_UDP_DATA_PARSER, "err[%s].", MONITOR_JSON_MODULE);
        return -1;
    }
	pRecv_data->module = convert_module(temp_buf);

    //解析number
	if( EN_ACTION_RESTART == pRecv_data->action )
	{
		if (0 != JsonObjectGetValue(pRecv_data_obj, MONITOR_JSON_NUMBER, JSONINT, &process_number, sizeof(process_number)))
	    {	        
            FxDev_sys_log(LOG_LEVEL_INFO, MONITOR_UDP_DATA_PARSER, "err[%s].", MONITOR_JSON_NUMBER);
            return -1;
    	}
	}
    if(process_number > MONITOR_PROCESS_NUM_MAX)
    {
        pRecv_data->number = MONITOR_PROCESS_NUM_MAX;
    }
    else
    {
        pRecv_data->number = process_number;
    }

    return 0;
}

/*
 * 1. 停止监控: 状态已是停止监控或停止状态不允许停止监控
 * 2. 启动监控: 状态已是启动监控或停止状态不允许启动监控
 * 3. 启动进程: 状态已是启动或启动监控不允许启动进程
 * 4. 停止进程: 状态已是停止状态不运行停止进程
 * 5. 重启进程: 任何状态都可以执行
 */
BOOL CheckActionIsValid(st_recv_data *pRecv_data)
{
    int state = EN_PROCESS_MAX;

    if(NULL == pRecv_data)
    {
        return FALSE;
    }

    if(CC_PLATFORM_CR == g_bootcfg->CcPlatform)
    {
        state = GetCRProcesState(pRecv_data->module);
    }
    else if(CC_PLATFORM_CM == g_bootcfg->CcPlatform)
    {
        state = GetCMProcesState(pRecv_data->module);
    }
    
    if(EN_ACTION_STOPWATCH == pRecv_data->action)
    {
        if(EN_PROCESS_NOTMONITOR == state || EN_PROCESS_STOP == state)
        {           
            return FALSE;
        }
    }
    else if(EN_ACTION_STARTWATCH == pRecv_data->action)
    {
        if(EN_PROCESS_MONITOR == state || EN_PROCESS_STOP == state)
        {           
            return FALSE;
        }
    }    
    else if(EN_ACTION_START == pRecv_data->action)
    {
        if(EN_PROCESS_START == state || EN_PROCESS_MONITOR == state)
        {           
            return FALSE;
        }
    }    
    else if(EN_PROCESS_STOP == pRecv_data->action)
    {        
        if(EN_PROCESS_STOP == state)
        {
            return FALSE;
        }
    }

    return TRUE;
}


void cr_process_action(st_recv_data *pRecv_data)
{
    if(NULL == pRecv_data)
    {
        return;
    }

    if(!CheckActionIsValid(pRecv_data))
    {
        return;
    }

    if(EN_ACTION_STOPWATCH == pRecv_data->action)
    {
        SetCRProcesState(pRecv_data->module, EN_PROCESS_NOTMONITOR);  
    }
    else if(EN_ACTION_STARTWATCH == pRecv_data->action)
    {
        SetCRProcesState(pRecv_data->module, EN_PROCESS_MONITOR);
    }
    else if(EN_ACTION_START == pRecv_data->action)
    {        
        StartCRByModuleName(pRecv_data->module);
    }
    else if(EN_ACTION_STOP == pRecv_data->action)
    {
        StopCRByModuleName(pRecv_data->module);
    }
    else if(EN_ACTION_RESTART == pRecv_data->action)
    {
        RestartCRByModuleName(pRecv_data->module, pRecv_data->number);
    }

    return;
}

void cm_process_action(st_recv_data *pRecv_data)
{
    if(NULL == pRecv_data)
    {
        return;
    }

    if(!CheckActionIsValid(pRecv_data))
    {
        return;
    }

    if(EN_ACTION_STOPWATCH == pRecv_data->action)
    {
        SetCMProcesState(pRecv_data->module, EN_PROCESS_NOTMONITOR);  
    }
    else if(EN_ACTION_STARTWATCH == pRecv_data->action)
    {
        SetCMProcesState(pRecv_data->module, EN_PROCESS_MONITOR);
    }
    else if(EN_ACTION_START == pRecv_data->action)
    {        
        StartCMByModuleName(pRecv_data->module);
    }
    else if(EN_ACTION_STOP == pRecv_data->action)
    {
        StopCMByModuleName(pRecv_data->module);
    }
    else if(EN_ACTION_RESTART == pRecv_data->action)
    {
        RestartCMByModuleName(pRecv_data->module);
    }

    return;
}


void *thr_recv_command(void *arg)  
{
    struct         sockaddr_in     addr;
	struct         epoll_event     ev;
    struct         epoll_event     events;
    struct         sockaddr_in     cli;
    socklen_t      len;
	char           buf[128]                    = {0};
    int            nfds                        = 0;
    st_recv_data   recv_data                   = {0};    
    int            ret                         = 0;
    int            sockfd                      = 0;    
    int            epfd                        = -1;

	 //创建socket对象
    sockfd = socket(AF_INET,SOCK_DGRAM,0);

    //创建网络通信对象
    addr.sin_family = AF_INET;
    addr.sin_port = htons(MONITOR_SER_PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    //绑定socket对象与通信链接
    ret = bind(sockfd,(struct sockaddr*)&addr,sizeof(addr));
    if(0 > ret)
    {        
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "bind erro");
        return;
    }
    
	epfd = epoll_create(1); /* size of fd is 1 */
	if( -1 == ret )
	{
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "create epoll erro");
        close(sockfd);
		return;
	}
    
	ev.data.fd = sockfd;
	ev.events = EPOLLIN;
	ret = epoll_ctl(epfd, EPOLL_CTL_ADD, sockfd, &ev);
	if( -1 == ret )
	{
        FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "listen epoll erro");
	}

    FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "epoll init success");
    
    len = sizeof(cli);
    while(1)
    {
    	nfds = epoll_wait(epfd, &events, 1, -1);
		if(1 == nfds)
		{
			if(events.events & EPOLLIN)
            {         
        	    recvfrom(sockfd, &buf, sizeof(buf), 0, (struct sockaddr*)&cli, &len);
                FxDev_sys_log(LOG_LEVEL_INFO, EMICALL_MONITOR_NAME, "recv data: %s\n",buf);

                parse_udp_data(buf, sizeof(buf), &recv_data);

                if (CC_PLATFORM_CR == g_bootcfg->CcPlatform)
                {
                    cr_process_action(&recv_data);
                }
                else if(CC_PLATFORM_CM == g_bootcfg->CcPlatform)
                {
                    cm_process_action(&recv_data);
                }
            }
		}
    }
    
    close(sockfd);
	close(epfd);
}


