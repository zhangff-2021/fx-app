/*
 * ConfigApi.h
 */

#ifndef _CONFIG_BOOT_H_
#define _CONFIG_BOOT_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include "FxapiBaseDefinition.h"
#include "LogApi.h"

#define BOOT_DB_HOST_SIZE 128
#define BOOT_DB_USER_SIZE 64
#define BOOT_DB_PASS_SIZE 64
#define BOOT_RB_MQ_HOST_SIZE    64
#define BOOT_RB_MQ_USER_SIZE    64
#define BOOT_RB_MQ_PASS_SIZE    64


typedef enum
{
    HTTP_SERVER_APACHE = 0,
    HTTP_SERVER_NGINX = 20,
    HTTP_SERVER_NONE = 40
}http_server;

typedef enum 
{
    NGINX_MODE_FRONT = 0,
    NGINX_MODE_END = 20
}nginx_mode;

typedef enum
{
    CC_PLATFORM_CR = 0,
    CC_PLATFORM_CM = 20
}cc_platform;

#define DB_CONFIG_CACHE_THREAD_MAX_NUM  16
#define DB_LOG_ACCESS_THREAD_MAX_NUM    16

typedef struct __fx__server__
{
    int  internalNet; //RCMS 与 PXMS是否在内网网络 0  不在内网网络 1在内网网络
	char pubIP[64];
	char pvtIP[64];
    int  port;
}FxServer;

typedef struct boot
{
    log_level LogLevel;
    http_server HttpServer;
    int AsyncTaskNum;
    int AsyncCallPushNum;
    nginx_mode NginxMode;
    int   DbAccessThread;
    BOOL  DatabaseServer;
    int  Db_port;
    char Db_host[BOOT_DB_HOST_SIZE];
    char Db_user[BOOT_DB_USER_SIZE];
    char Db_pass[BOOT_DB_PASS_SIZE];
    BOOL  BackDbExisted;
    int  Back_Db_port;
    char Back_Db_host[BOOT_DB_HOST_SIZE];
    char Back_Db_user[BOOT_DB_USER_SIZE];
    char Back_Db_pass[BOOT_DB_PASS_SIZE];
    int  Rb_Mq_port;
    char Rb_Mq_host[BOOT_RB_MQ_HOST_SIZE];
    char Rb_Mq_user[BOOT_RB_MQ_USER_SIZE];
    char Rb_Mq_pass[BOOT_RB_MQ_PASS_SIZE];

    int  redis_port;
    char redis_host[BOOT_DB_HOST_SIZE];
    char redis_user[BOOT_DB_USER_SIZE];
    char redis_pass[BOOT_DB_PASS_SIZE];

    int  Log_Db_port;
    char Log_Db_host[BOOT_DB_HOST_SIZE];
    char Log_Db_user[BOOT_DB_USER_SIZE];
    char Log_Db_pass[BOOT_DB_PASS_SIZE];

    char TTS_Server_host[BOOT_DB_HOST_SIZE];
    int  TTS_Server_port;

    int  Db_Config_Cache_Thread_Num;
    int  Db_Log_Access_Thread_num;

	int  CcPlatform;
    /* FX === bootApi.h */

	char	  hostname[BOOT_DB_HOST_SIZE];	 
	int		  groupType;
	int		  pIndex;

	int  CallControlManagerNum;	
    int  SeatControlManagerNum;
    int  GroupControlManagerNum;

    int  SipManagerNum;
    int  SipManagerSidBegin;
    int  SipManagerSidEnd;

    int  areaId; // 相当于 FX_DOMAIN_ID
    int  CAPManagerNum;
    int  CAPManagerSidBegin;

    int  ACMSManagerNum;
    int  ACMSManagerSidBegin;

    int  PCMSManagerNum;
    int  PCMSManagerSidBegin;

    int  CCMSManagerNum;
    int  CCMSManagerSidBegin;

    int  GCMSManagerNum;
    int  GCMSManagerSidBegin;

    int  VCMSManagerNum;
    int  VCMSManagerSidBegin;

    int  GWMSManagerNum;
    int  GWMSManagerSidBegin;

    int  ECMSManagerNum;
    int  ECMSManagerSidBegin;
    
    int  CIMSManagerNum;
    int  CIMSManagerSidBegin;

	char PXMSPubIPAndPort[64];
	char PXMSPubIP[64];
	char PXMSPvtIP[64];
    int  PXMSPort;
    int  PXMSAndMCCPInternalNet; //MCCP 与 PXMS是否在内网网络 0  不在内网网络 1在内网网络
    int  PXMSAndRCMSInternalNet; //RCMS 与 PXMS是否在内网网络 0  不在内网网络 1在内网网络
	char MCCPPubIP[64];
	char MCCPPvtIP[64];
    int  MCCPPort;
	char RCMSPubIP[64];
	char RCMSPvtIP[64];
    int  RCMSPort;
   
	char TRUNKAddrList[256]; // pub_ip1:port1;pub_ip2:port3

    int      mccpServerNum;
	FxServer mccpServer[16];
	int      rcmsServerNum;
	FxServer rcmsServer[16];
}Fxboot;

Fxboot *ReadFxboot(char *path);

#endif
