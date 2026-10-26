/*
 *  monitor_module.h
**/
#ifndef __INCLUDE_MONITOR_MODULE_H__
#define __INCLUDE_MONITOR_MODULE_H__

#include "FxapiBaseDefinition.h"
#include "ConfigApi.h"

#define EMICALL_MONITOR_NAME        "Monitor"

//action
typedef enum
{
	EN_ACTION_STARTWATCH,      //进程启动监控	
	EN_ACTION_STOPWATCH,       //进程停止监控
	EN_ACTION_STOP,            //停止进程
	EN_ACTION_START,           //启动进程
	EN_ACTION_RESTART,         //重新启动进程

	EN_ACTION_MAX,
}en_action;

/*
 * 模块枚举定义
 * !!!!!!!!新增的模块定义需要放在最后面，已定义的枚举不能移动位置!!!!!!!
 */
typedef enum{
    MODULE_DBACCESS,                //数据库	(CR与CM共用)
    MODULE_SEATCONTROLMANAGE,       //坐席控制管理(CR)
    MODULE_CALLCONTROLMANAGE,       //通话控制模块(CR)
    MODULE_GROUPCONTROLMANAGE,      //技能组管理(CR)
    MODULE_CALLRECORDUPLOAD,        //通话记录上传(CR)
    MODULE_SEATSTATEUPLOAD,         //坐席状态上传(CR)
    MODULE_CALLSTATEPUSH,           //API推送(CR)

    MODULE_RECORDSTATISTICS,        //通话记录统计(CM)
    MODULE_SEATSTATISTIC,           //坐席统计(CM)	

    MODULE_SUBPROCESS,
    
    MODULE_SIP_MANAGER,
    MODULE_CAP_MANAGER,
    MODULE_ACMS_MANAGER,
    MODULE_CCMS_MANAGER,
    MODULE_GCMS_MANAGER,  
    MODULE_VCMS_MANAGER,
    MODULE_GWMS_MANAGER,
    MODULE_ECMS_MANAGER,
    MODULE_PCMS_MANAGER,
    MODULE_CIMS_MANAGER,
    
    MODULE_NLPS_MANAGER,

    MODULE_RAMS_MANAGER,

    MODULE_RSPX_MANAGER,
    MODULE_PXMS_MANAGER,

    MODULE_MAX,
	
}en_module;

typedef enum
{
	EN_PROCESS_START,            //进程启动
	EN_PROCESS_MONITOR,          //进程启动监控	
	EN_PROCESS_NOTMONITOR,       //进程停止监控
	EN_PROCESS_STOP,             //停止进程

    EN_PROCESS_MAX
}en_process_state;

//进程
typedef struct process 
{
	en_process_state  en_state;  //多进程的情况，各个进程状态保持一样
	int               pid;       //进程的id
}st_process;

typedef struct st_cr_process
{
    st_process db_proc;
    st_process smm_proc[CALL_CONTROL_THREAD_MAX_NUM];  
    st_process ccm_proc[CALL_CONTROL_THREAD_MAX_NUM];
    st_process gmm_proc[CALL_CONTROL_THREAD_MAX_NUM];      
    st_process cru_proc;                                     //通话记录上传进程id         
    st_process stu_proc;                                     //坐席状态上传进程id
    st_process csp_proc;                                     //API推送进程id    

    
    st_process sip_proc[CALL_CONTROL_THREAD_MAX_NUM]; 
    st_process cap_proc[CALL_CONTROL_THREAD_MAX_NUM];

    
    st_process acms_proc[CALL_CONTROL_THREAD_MAX_NUM];          
    st_process ccms_proc[CALL_CONTROL_THREAD_MAX_NUM];
    st_process gcms_proc[CALL_CONTROL_THREAD_MAX_NUM];
    st_process vcms_proc[CALL_CONTROL_THREAD_MAX_NUM];
    st_process gwms_proc[CALL_CONTROL_THREAD_MAX_NUM];
    st_process ecms_proc[CALL_CONTROL_THREAD_MAX_NUM];
    st_process pcms_proc[CALL_CONTROL_THREAD_MAX_NUM];
    st_process cims_proc[CALL_CONTROL_THREAD_MAX_NUM];

    st_process rams_proc;
    st_process rspx_proc;    
    st_process pxms_proc;
    st_process nlps_proc;
}st_cr_process;

typedef struct st_cm_process
{
    st_process db_proc;
    st_process restc_proc;                                   //通话记录统计
    st_process seatstc_proc;                                 //坐席统计
}st_cm_process;

typedef struct module_name
{
	en_module   module;
	char        full_name[128];    //全名
	char        abb_name[64];     //简称 abbreviation
}st_module_name;

typedef struct recv_data
{
	en_action action;
	en_module module;
	int       number;
}st_recv_data;

void StopCRModule();
void StopCMModule();
void StartCRModule();
void StartCMModule();
void WatchCRModule();
void WatchCMModule();
void *thr_recv_command(void *arg);

#endif

