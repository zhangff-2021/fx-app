
#ifndef __DB_ACCESS_BASE_ACCOUNT_ENCAPSULATION_H__
#define __DB_ACCESS_BASE_ACCOUNT_ENCAPSULATION_H__

#include "DbApi.h"

/*
CREATE TABLE `fx_super_enterprise` (
  `id`      bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '超级企业ID seid',
  `name`  varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '超级企业名称',
  `status` tinyint(4) NOT NULL DEFAULT '1' COMMENT '企业状态 0-停用 1-启用',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='超级企业表';
*/
enum
{
    DB_FX_SUPER_ENTERPRISE_ID = 0,
    DB_FX_SUPER_ENTERPRISE_NAME,
    DB_FX_SUPER_ENTERPRISE_STATUS,
    DB_FX_SUPER_ENTERPRISE_CREATE_TIME,
    DB_FX_SUPER_ENTERPRISE_UPDATE_TIME,
    DB_FX_SUPER_ENTERPRISE_COLUMN_NUM,
};

typedef struct __db_fx_super_enterprise__
{
    unsigned long id;
    char          name[128];
    int           status;
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_SUPER_ENTERPRISE;

/*
CREATE TABLE `fx_super_enterprise_config` (
  `id`  bigint(20) unsigned NOT NULL AUTO_INCREMENT,
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID seid',
  `key` varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '配置名称',
  `value` varchar(2047) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '配置值',
  `description` varchar(511) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '配置描述',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_seid_key` (`seid`,`key`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci ROW_FORMAT=DYNAMIC COMMENT='超级企业配置表';
*/
enum
{
    DB_FX_SUPER_ENTERPRISE_CONFIG_ID = 0,
    DB_FX_SUPER_ENTERPRISE_CONFIG_SEID,
    DB_FX_SUPER_ENTERPRISE_CONFIG_KEY,
    DB_FX_SUPER_ENTERPRISE_CONFIG_VALUE,
    DB_FX_SUPER_ENTERPRISE_CONFIG_CREATE_TIME,
    DB_FX_SUPER_ENTERPRISE_CONFIG_UPDATE_TIME,
    DB_FX_SUPER_ENTERPRISE_CONFIG_COLUMN_NUM,
};

typedef struct __db_fx_super_enterprise_config__
{
    unsigned long id;
    unsigned long seid;
    char          key[128];    
    char          value[4096];
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_SUPER_ENTERPRISE_CONFIG;

/*
CREATE TABLE `fx_enterprise` (
  `id`     bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '企业ID eid',
  `seid`   bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID seid',
  `name`   varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '企业名称',
  `app_id`       varchar(63) NOT NULL COMMENT '应用ID，用于应用识别',
  `app_token`    varchar(63) NOT NULL COMMENT '应用Token',
  `app_name`     varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '应用名称',
  `app_type`     smallint(5) DEFAULT NULL COMMENT '应用类型',
  `app_industry` tinyint(4) DEFAULT NULL COMMENT '应用行业',
  `app_callback_url` varchar(255) DEFAULT NULL COMMENT '应用回调URL',
  `app_callback_Id`  varchar(63) DEFAULT NULL COMMENT '应用回调认证ID',
  `app_callback_key` varchar(63) DEFAULT NULL COMMENT '应用回调认证码',
  `app_callBack_proto` int(10) NOT NULL DEFAULT '0' COMMENT '回调协议',
  `status` tinyint(4) NOT NULL DEFAULT '1' COMMENT '企业状态 0-停用 1-启用',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `e_app_id` (`app_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='企业表';
*/
enum
{
    DB_FX_ENTERPRISE_ID = 0,
    DB_FX_ENTERPRISE_SEID,
    DB_FX_ENTERPRISE_NAME,    
    DB_FX_ENTERPRISE_APP_ID,    
    DB_FX_ENTERPRISE_APP_TOKEN,
    DB_FX_ENTERPRISE_APP_NAME,
    DB_FX_ENTERPRISE_APP_TYPE,
    DB_FX_ENTERPRISE_APP_INDUSTRY,
    DB_FX_ENTERPRISE_APP_CALLBACK_URL,
    DB_FX_ENTERPRISE_APP_CALLBACK_ID,
    DB_FX_ENTERPRISE_APP_CALLBACK_KEY,
    DB_FX_ENTERPRISE_APP_CALLBACK_PROTO,
    DB_FX_ENTERPRISE_STATUS,
    DB_FX_ENTERPRISE_CREATE_TIME,
    DB_FX_ENTERPRISE_UPDATE_TIME,
    DB_FX_ENTERPRISE_COLUMN_NUM,
};

typedef struct __db_fx_enterprise__
{
    unsigned long id;
    unsigned long seid;
    char          name[128];    
    char          app_id[128];    
    char          app_token[128];    
    char          app_name[128];
    int           app_type;
    int           app_industry;
    char          app_callback_url[256];    
    char          app_callback_Id[128];
    char          app_callback_key[128];
    int           app_callBack_proto;
    int           status;
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_ENTERPRISE;

/*
CREATE TABLE `fx_enterprise_config` (
  `id`  bigint(20) unsigned NOT NULL AUTO_INCREMENT,
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID seid',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `key` varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '配置名称',
  `value` varchar(2047) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '配置值',
  `description` varchar(511) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '配置描述',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_seid_eid_key` (`seid`,`eid`,`key`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci ROW_FORMAT=DYNAMIC COMMENT='企业配置表';
*/
enum
{
    DB_FX_ENTERPRISE_CONFIG_ID = 0,
    DB_FX_ENTERPRISE_CONFIG_SEID,    
    DB_FX_ENTERPRISE_CONFIG_EID,
    DB_FX_ENTERPRISE_CONFIG_KEY,
    DB_FX_ENTERPRISE_CONFIG_VALUE,
    DB_FX_ENTERPRISE_CONFIG_CREATE_TIME,
    DB_FX_ENTERPRISE_CONFIG_UPDATE_TIME,
    DB_FX_ENTERPRISE_CONFIG_COLUMN_NUM,
};

typedef struct __db_fx_enterprise_config__
{
    unsigned long id;
    unsigned long seid;    
    unsigned long eid;
    char          key[128];    
    char          value[4096];
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_ENTERPRISE_CONFIG;

/*
CREATE TABLE `fx_gateway` (
  `id`         bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid`       bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID', 
  `name`       varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '网关名称',
  `number`     varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '网关号码,完整号码（区号+裸号）/ 手机号等',
  `area_code`  varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '区号',
  `city`       varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '归属地',     
  `type`               tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '外线类型：0-总机-switchnumber 1-直线-directnumber 2-会议-mettingnumber',
  `call_permission`    tinyint(4) unsigned NOT NULL DEFAULT '2' COMMENT '呼叫权限：0-内线 1-市话 2-国内长途 3-国际长途，默认为2',
  `attribute`          tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '外线号码属性：0-公共 1-技能组专属 2-坐席专属',
  `is_allow_outcall`   tinyint(2) unsigned NOT NULL DEFAULT '1' COMMENT '是否允许外呼：0-否 1-是',
  `status`             tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '号码状态：0-开通 1-欠费停机  2-欠费半停机-只允许呼入 3-用户申请停机',
  `disabled`           tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '外线号码是否禁用：0-否 1-是',
  `ivr_flow_id`            bigint(20) unsigned NOT NULL DEFAULT '0'   COMMENT '绑定IVR流程ID',
  `callout_max_number`     int(10)    unsigned NOT NULL DEFAULT '1'   COMMENT '最大外呼并发数, 默认1',
  `restrict_type`          tinyint(4) unsigned NOT NULL DEFAULT '0'   COMMENT '外呼限制类型: 0-遵循企业限制 1-号码特殊限制 2-无限制 默认为0',
  `restrict_number`        int(10)    unsigned NOT NULL DEFAULT '100' COMMENT '外呼号码特殊限制次数,默认100',
  `restrict_timestamp`     bigint(20) unsigned NOT NULL DEFAULT '0'   COMMENT '外呼限制当天时间戳',
  `restrict_count`         int(10)    unsigned NOT NULL DEFAULT '0'   COMMENT '外呼限制当天次数',
  `gw_type`                tinyint(4) unsigned NOT NULL DEFAULT '0'   COMMENT '网关注册类型：0-regs mode 1-sip trunk 2-recvRegs',
  `gw_state`               tinyint(4) unsigned NOT NULL DEFAULT '0'   COMMENT '网关注册状态：0-失败 1-成功',
  `gw_state_timestamp`     bigint(20) unsigned NOT NULL DEFAULT '0'   COMMENT '网关注册状态时间戳',
  `gw_state_refresh_time`  int(10)    unsigned NOT NULL DEFAULT '600' COMMENT '网关注册状态刷新时间 单位秒',
  `created_at`             bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`             bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_pub_number` (`seid`, `pub_number`),
  KEY        `idx_pub_name` (`seid`, `pub_name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='网关表';
*/
enum
{
    DB_FX_GATEWAY_ID = 0,
    DB_FX_GATEWAY_SEID,  
    DB_FX_GATEWAY_EID,
    DB_FX_GATEWAY_NAME,
    DB_FX_GATEWAY_NUMBER,
    DB_FX_GATEWAY_AREA_CODE,
    DB_FX_GATEWAY_CITY,
    DB_FX_GATEWAY_TYPE,
    DB_FX_GATEWAY_CALL_PERMISSION,
    DB_FX_GATEWAY_ATTRIBUTE,
    DB_FX_GATEWAY_IS_ALLOW_OUTCALL,
    DB_FX_GATEWAY_STATUS,
    DB_FX_GATEWAY_DISABLED,
    DB_FX_GATEWAY_IVR_FLOW_ID,
    DB_FX_GATEWAY_CALLOUT_MAX_NUMBER,
    DB_FX_GATEWAY_RESTRICT_TYPE,
    DB_FX_GATEWAY_RESTRICT_NUMBER,
    DB_FX_GATEWAY_RESTRICT_TIMESTAMP,
    DB_FX_GATEWAY_RESTRICT_COUNT,
    DB_FX_GATEWAY_GW_TYPE,
    DB_FX_GATEWAY_GW_STATE,
    DB_FX_GATEWAY_GW_STATE_TIMESTAMP,
    DB_FX_GATEWAY_GW_STATE_REFRESH_TIME,
    DB_FX_GATEWAY_CREATE_TIME,
    DB_FX_GATEWAY_UPDATE_TIME,
    DB_FX_GATEWAY_COLUMN_NUM,
};

typedef struct __db_fx_gateway__
{
    unsigned long id;
    unsigned long seid;    
    unsigned long eid;
    char          name[128];    
    char          number[128];    
    char          area_code[128];    
    char          city[128];
    int           type;
    int           call_permission;
    int           attribute;
    int           is_allow_outcall;
    int           status;
    int           disabled;
    unsigned long ivr_flow_id;
    int           callout_max_number;
    int           restrict_type;
    int           restrict_number;
    unsigned long restrict_timestamp;
    int           restrict_count;
    int           gw_type;
    int           gw_state;
    unsigned long gw_state_timestamp;
    int           gw_state_refresh_time;
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_GATEWAY;

typedef struct __db_fx_gateway2__
{
    unsigned long id;
    char          name[128];    
    char          number[128];
    int           gw_type;
} DB_FX_GATEWAY2;

/*
CREATE TABLE `fx_gateway_config` (
  `id`  bigint(20) unsigned NOT NULL AUTO_INCREMENT,
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID seid',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `gwid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '网关ID',
  `key`   varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '配置名称',
  `value` varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '配置值',
  `description` varchar(511) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '配置描述',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_seid_eid_gwid_key` (`seid`,`eid`,`gwid`,`key`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci ROW_FORMAT=DYNAMIC COMMENT='网关配置表';
*/
enum
{
    DB_FX_GATEWAY_CONFIG_ID = 0,
    DB_FX_GATEWAY_CONFIG_SEID,    
    DB_FX_GATEWAY_CONFIG_EID,
    DB_FX_GATEWAY_CONFIG_GWID,
    DB_FX_GATEWAY_CONFIG_KEY,
    DB_FX_GATEWAY_CONFIG_VALUE,
    DB_FX_GATEWAY_CONFIG_CREATE_TIME,
    DB_FX_GATEWAY_CONFIG_UPDATE_TIME,
    DB_FX_GATEWAY_CONFIG_COLUMN_NUM,
};

typedef struct __db_fx_gateway_config__
{
    unsigned long id;
    unsigned long seid;    
    unsigned long eid;    
    unsigned long gwid;
    char          key[128];    
    char          value[1024];
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_GATEWAY_CONFIG;

/*
CREATE TABLE `fx_gateway_concurrency` (
  `id`  bigint(20) unsigned NOT NULL AUTO_INCREMENT,
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID seid',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `gwid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '网关ID',
  `session_id`     varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '呼叫ID',
  `call_index`     int(10) unsigned NOT NULL DEFAULT '0' COMMENT '进入通话的顺序id',
  `call_timeout_timestamp` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '通话超时时间戳',  
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_seid_eid_gwid_key` (`seid`,`eid`,`gwid`,`session_id`,`call_index`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci ROW_FORMAT=DYNAMIC COMMENT='网关并发数表';
*/
enum
{
    DB_FX_GATEWAY_CONCURRENCY_ID = 0,
    DB_FX_GATEWAY_CONCURRENCY_SEID,    
    DB_FX_GATEWAY_CONCURRENCY_EID,
    DB_FX_GATEWAY_CONCURRENCY_GWID,
    DB_FX_GATEWAY_CONCURRENCY_CALL_INDEX,
    DB_FX_GATEWAY_CONCURRENCY_CALL_TIMEOUT_TIMESTAMP,
    DB_FX_GATEWAY_CONCURRENCY_CREATE_TIME,
    DB_FX_GATEWAY_CONCURRENCY_UPDATE_TIME,
    DB_FX_GATEWAY_CONCURRENCY_COLUMN_NUM,
};

typedef struct __db_fx_gateway_concurrency__
{
    unsigned long id;
    unsigned long seid;    
    unsigned long eid;    
    unsigned long gwid;
    char          session_id[128]; 
    int           call_index;
    int           call_timeout_timestamp;
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_GATEWAY_CONCURRENCY;

/*
CREATE TABLE `fx_account` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',  
  `name`           varchar(127) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '坐席名称',
  `number`         varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '分机号码',
  `password`       varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '密码',
  `work_number`    varchar(63)  COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '工号',  
  `duty`           varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '职务',
  `address`        varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '地址',
  `email`          varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '邮箱',
  `mobile`         varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '手机号码',  
  `m_operator`     varchar(15)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '手机归属运营商简称：联通（CNC），电信（CTC） ，移动（CMCC）',
  `m_area_code`    varchar(15)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '手机归属区号',
  `attribute`      tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '坐席模式：0-普通坐席; 1-机器人坐席; 2-内线坐席',
  `mode`           tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '坐席模式：0-SIP坐席; 1-API坐席; 2-移动坐席',
  `device_type`    tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT 'API坐席接听方式： 0. voip话机; 1. SIP话机; 2. pstn话机',
  `device_number`  varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '设备号码',   
  `pid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '直线号码的ID',
  `direct_number`  varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '绑定直线号码',
  `disabled`       tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '是否禁用 0-否 1-是',
  `created_at`     bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`     bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `e_eid_number` (`seid`,`eid`,`number`),
  UNIQUE KEY `e_eid_work_number` (`seid`,`eid`,`work_number`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='账号表';
*/
enum
{
    DB_FX_ACCOUNT_ID = 0,
    DB_FX_ACCOUNT_SEID,
    DB_FX_ACCOUNT_EID,
    DB_FX_ACCOUNT_NAME,
    DB_FX_ACCOUNT_NUMBER,
    DB_FX_ACCOUNT_PASSWORD = 5,
    DB_FX_ACCOUNT_WORK_NUMBER,   
    DB_FX_ACCOUNT_MOBILE,
    DB_FX_ACCOUNT_ATTRIBUTE,
    DB_FX_ACCOUNT_MODE,    
    DB_FX_ACCOUNT_DEVICE_TYPE = 10,    
    DB_FX_ACCOUNT_DEVICE_NUMBER,    
    DB_FX_ACCOUNT_PID,
    DB_FX_ACCOUNT_DIRECT_NUMBER,
    DB_FX_ACCOUNT_DISABLED,
    DB_FX_ACCOUNT_CREATE_TIME = 15,
    DB_FX_ACCOUNT_UPDATE_TIME,
    DB_FX_ACCOUNT_COLUMN_NUM,
};

typedef struct __db_fx_account__
{
    unsigned long id;
    unsigned long seid;
    unsigned long eid;
    char          name[128];
    char          number[64];
    char          password[64];
    char          work_number[64];
    char          mobile[64];
    int           attribute;
    int           mode;
    int           device_type;
    char          device_number[64];
    unsigned long pid;
    char          direct_number[64];
    int           disabled;
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_ACCOUNT;

/*
CREATE TABLE `fx_account_realtime_state` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `uid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '用户id',
  `state`         tinyint(4) NOT NULL DEFAULT '0' COMMENT '坐席状态',
  `busy_state_id` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '忙碌子状态ID',
  `state_time`       bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '坐席状态变化时间', 
  `regs_state`       tinyint(4) NOT NULL DEFAULT '0' COMMENT '坐席注册状态：0-离线；1-上线',
  `regs_state_time`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '注册状态变化时间',
  `regs_expire_time`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '注册超时exprise时间',
  `regs_contact`     varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '注册contact',
  `regs_addr`        varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '注册代理地址', 
  `created_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `seid` (`seid`,`eid`,`uid`),
  KEY `account_state` (`state`,`busy_state_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='坐席实时状态表';
*/
enum
{
    DB_FX_ACCOUNT_REALTIME_STATE_ID = 0,
    DB_FX_ACCOUNT_REALTIME_STATE_SEID,
    DB_FX_ACCOUNT_REALTIME_STATE_EID,
    DB_FX_ACCOUNT_REALTIME_STATE_UID,
    DB_FX_ACCOUNT_REALTIME_STATE_STATE,
    DB_FX_ACCOUNT_REALTIME_STATE_BUSY_STATE_ID,
    DB_FX_ACCOUNT_REALTIME_STATE_STATE_TIME,
    DB_FX_ACCOUNT_REALTIME_STATE_CREATE_TIME,
    DB_FX_ACCOUNT_REALTIME_STATE_UPDATE_TIME,
    DB_FX_ACCOUNT_REALTIME_STATE_COLUMN_NUM,
};

typedef struct __db_fx_account_realtime_state__
{
    unsigned long id;
    unsigned long seid;
    unsigned long eid;    
    unsigned long uid;
    int           state;
    unsigned long busy_state_id;
    unsigned long state_time;
    
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_ACCOUNT_REALTIME_STATE;

/*
/*Table structure for table `fx_group` 群组 
DROP TABLE IF EXISTS `fx_group`;
CREATE TABLE `fx_group` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长用户 gid',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `name`           varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '技能组名称',
  `parent_id`      bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '技能组父级ID',
  `level`          tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '技能组级别',
  `group_type`     tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '技能组类型：0-普通技能组',
  `seat_policy`    tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '座席选择策略：0-最大空闲优先；1-
随机选择；2-轮流选择',
  `flow_number`    tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '流转次数：0-不流转',
  `flow_timeout`   tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '流转超时时间：10-40',
  `vip_priority`   tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT 'VIP客户优先：0-VIP不优先；1-
VIP绝对优先；2-10，优先权重',
  `create_time` timestamp NULL DEFAULT NULL COMMENT '创建时间',
  `update_time` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`id`,`seid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='群组表';

/*Table structure for table `fx_group_account` 群组账号 
DROP TABLE IF EXISTS `fx_group_account`;
CREATE TABLE `fx_group_account` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长用户 gid',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `gid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '技能组ID',
  `uid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '坐席ID',
  `role`           tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '坐席角色：0-普通 1-群主 2-副管理员',
  `create_time` timestamp NULL DEFAULT NULL COMMENT '创建时间',
  `update_time` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`id`,`seid`),
  KEY `idx_seid_gid` (`seid`,`gid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='群组账号表';

/*Table structure for table `fx_group_setting` 组配置表 
DROP TABLE IF EXISTS `fx_group_setting`;
CREATE TABLE `fx_group_setting` (
  `id`   bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `gid`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '组ID',
  `key`  varchar(127) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '键',
  `value` mediumtext COLLATE utf8mb4_unicode_ci COMMENT '值',
  `description` varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '描述',
  `created_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_eid_gid_key` (`seid`,`eid`,`gid`,`key`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='组配置表';
*/
typedef struct __db_fx_group__
{
    unsigned long id;
    unsigned long seid;
    unsigned long eid;
    char          name[256];
    unsigned long parent_id;
    int           level;
    int           group_type;
    int           seat_policy;
    int           flow_number;
    int           flow_timeout;
    int           vip_priority;
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_GROUP;

typedef struct __db_fx_group_account__
{
    unsigned long id;
    unsigned long seid;
    unsigned long eid;
    unsigned long gid;
    unsigned long uid;
    int           role;
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_GROUP_ACCOUNT;

typedef struct __db_fx_group_setting__
{
    unsigned long id;
    unsigned long seid;
    unsigned long eid;
    unsigned long gid;
    char          key[128];
    char          value[1024];
    unsigned long createTime;
    unsigned long updateTime;
} DB_FX_GROUP_SETTING;


/*
CREATE TABLE `fx_session_record` (
  `id`              bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长用户 id',
  `seid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`             bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `session_id`      varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '呼叫ID',
  `session_type`    tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '0-异常呼叫 1-呼入；2-呼出；3-
内部呼叫；4-预测式外呼；5-预览式外呼；6-会议',
  `customer_id`               bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '客户ID-cid',
  `customer_name`             varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户姓名',
  `customer_number`           varchar(33)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户号码',
  `customer_hide_number`      varchar(33)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户隐藏号码',
  `customer_encrypte_number`  varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户加密号码',  
  `customer_gw_number`        varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '
落地号码，完整号码（区号+裸号或者手机号）',
  `customer_initiate_time`    bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '
呼叫客户时间或者呼入客户时间',
  `customer_ring_time`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '客户振铃时间（呼出）',
  `customer_answer_time`      bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '客户接通时间（呼出）',
  `customer_disconnect_time`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '客户挂断时间', 
  `account_uid`             bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '账号的uid',
  `account_number`          varchar(33)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '账号分机号 4-32位',
  `account_name`            varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '坐席名称',
  `account_work_number`     varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '工号',   
  `account_gw_number`       varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '
呼叫账号所使用的落地号码',   
  `account_initiate_time`   bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '呼叫账号时间或者账号时间',
  `account_ring_time`       bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '账号振铃时间',
  `account_answer_time`     bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '账号接通时间',
  `account_disconnect_time` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '账号挂断时间', 
  `account_hold_duration`   int(10) unsigned NOT NULL DEFAULT '0' COMMENT '坐席通话保持时长',
  `account_call_duration`   int(10) unsigned NOT NULL DEFAULT '0' COMMENT '坐席通话时长',  
  `group_id`                bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '组的gid',
  `group_name`              varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '组的名称',
  `enqueue_time`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '通话最后一次进入排队时间',
  `enqueue_times`           int(10) unsigned NOT NULL DEFAULT '0' COMMENT '通话排队次数',
  `total_enqueue_time`      int(10) unsigned NOT NULL DEFAULT '0' COMMENT '通话排队总时长',    
  `total_call_duration`     int(10) unsigned NOT NULL DEFAULT '0' COMMENT '通话总时长',
  `call_reason`             int(10) unsigned NOT NULL DEFAULT '0' COMMENT '通话结束原因',  
  `call_detail_reason`      int(10) unsigned NOT NULL DEFAULT '0' COMMENT '通话结束具体原因',    
  `record_status`           tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '录音状态',
  `record_filename`         varchar(511) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '录音文件名',
  `record_res_token`        varchar(127) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '录音下载token', 
  `evaluate_key`            varchar(15) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '满意度调查按键值',
  `evaluate_value`          smallint(5) unsigned NOT NULL DEFAULT '0' COMMENT '满意度调查得分',
  `callafter_result_id`     bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '话后处理结果id',
  `callafter_result`        varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '话后处理结果',
  `callafter_result_detail` text COLLATE utf8mb4_unicode_ci COMMENT '话后处理通话描述',
  `stat_status`             tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '统计状态：0-未统计；1-
统计中；2-已统计',
  `create_time` timestamp NULL DEFAULT NULL COMMENT '创建时间',
  `update_time` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`id`,`eid`),
  KEY `idx_eid_session` (`eid`,`session_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='通话记录表';

CREATE TABLE `fx_session_detail_record` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长用户 gid',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `session_id`     varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '呼叫ID',
  `session_type`   tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '0-异常呼叫 1-呼入；2-呼出；3-
内部呼叫；4-预测式外呼；5-预览式外呼；6-会议 100-转接技能组 101-转接账号 102-转接外线',
  `call_index`     int(10) unsigned NOT NULL DEFAULT '0' COMMENT '进入通话的顺序id',  
  `customer_id`               bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '客户ID-cid',
  `customer_name`             varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户姓名',
  `customer_number`           varchar(33)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户号码',
  `customer_hide_number`      varchar(33)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户隐藏号码',
  `customer_encrypte_number`  varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户加密号码',  
  `account_uid`             bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '账号的uid',
  `account_number`          varchar(33)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '账号分机号 4-32位',
  `account_name`            varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '坐席名称',
  `account_work_number`     varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '工号',   
  `account_gw_number`       varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '
呼叫账号所使用的落地号码',   
  `account_initiate_time`   bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '呼叫账号时间或者账号时间',
  `account_ring_time`       bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '账号振铃时间',
  `account_answer_time`     bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '账号接通时间',
  `account_disconnect_time` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '账号挂断时间', 
  `account_hold_duration`   int(10) unsigned NOT NULL DEFAULT '0' COMMENT '坐席通话保持时长',
  `account_call_duration`   int(10) unsigned NOT NULL DEFAULT '0' COMMENT '坐席通话时长',  
  `group_id`                bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '组的gid',
  `group_name`              varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '组的名称',
  `enqueue_time`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '通话排队时间',
  `enqueue_time_duration`   int(10) unsigned NOT NULL DEFAULT '0' COMMENT '通话排队时长',    
  `call_reason`             int(10) unsigned NOT NULL DEFAULT '0' COMMENT '通话结束原因',  
  `call_detail_reason`      int(10) unsigned NOT NULL DEFAULT '0' COMMENT '通话结束具体原因',   
  `create_time` timestamp NULL DEFAULT NULL COMMENT '创建时间',
  `update_time` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`id`,`eid`),
  KEY `idx_eid_session` (`eid`,`session_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='通话记录详情表';
*/
typedef struct __db_session_record__
{
    unsigned long id;
    unsigned long seid;
    unsigned long eid;
    char          session_id[64];
    int           session_type;
    
    unsigned long customer_id; 
    char          customer_name[64];
    char          customer_number[32];
    char          customer_hide_number[32];
    char          customer_encrypte_number[64];
    char          customer_gw_number[64];
    unsigned long customer_initiate_time;
    unsigned long customer_ring_time;
    unsigned long customer_answer_time;
    unsigned long customer_disconnect_time;
    
    unsigned long account_uid;
    char          account_number[32];
    char          account_name[64];
    char          account_work_number[64];
    char          account_gw_number[64];
    unsigned long account_initiate_time;
    unsigned long account_ring_time;
    unsigned long account_answer_time;
    unsigned long account_disconnect_time;
    int           account_hold_duration;
    int           account_call_duration;

    unsigned long group_id;
    char          group_name[64];
    unsigned long enqueue_time;
    int           enqueue_times;
    int           total_enqueue_time;

    int           total_call_duration;
    int           call_reason;
    int           call_detail_reason;
    unsigned long createTime;
    unsigned long updateTime;
} DB_SESSION_RECORD;

typedef struct __db_session_detail_record__
{
    unsigned long id;
    unsigned long seid;
    unsigned long eid;
    char          session_id[64];
    int           session_type;

    int           call_index;

    unsigned long customer_id; 
    char          customer_name[64];
    char          customer_number[32];
    char          customer_hide_number[32];
    char          customer_encrypte_number[64];

    unsigned long account_uid;
    char          account_number[32];
    char          account_name[64];
    char          account_work_number[64];
    char          account_gw_number[64];
    unsigned long account_initiate_time;
    unsigned long account_ring_time;
    unsigned long account_answer_time;
    unsigned long account_disconnect_time;
    int           account_hold_duration;
    int           account_call_duration;

    unsigned long group_id;
    char          group_name[64];
    unsigned long enqueue_time;
    int           enqueue_time_duration;
    
    int           call_reason;
    int           call_detail_reason;
    unsigned long createTime;
    unsigned long updateTime;
} DB_SESSION_DETAIL_RECORD;

/*
CREATE TABLE `fx_external_number` (
  `id`         bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid`       bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID', 
  `service_id` varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '服务-id s0000002',
  `pub_name`   varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '外线名称',
  `pub_number` varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '外线号码,完整号码（区号+裸号）/ 手机号等',
  `area_code`  varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '区号',
  `city`       varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '归属地', 
  `username`   varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '认证用户名',
  `password`   varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '密码',
	`realm`      varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL DEFAULT '*' COMMENT '认证realm',   
	`from_user`  varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL DEFAULT '' COMMENT 'username to use in from: *optional* same as  username, if blank',
	`from_domain` varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL DEFAULT '' COMMENT 'domain to use in from: *optional* same as  realm, if blank ',
	`extension`  varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT 'extension for inbound calls: *optional* same as username, if blank',
	`proxy`      varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT 'proxy host: *optional* same as realm, if blank',
	`register_proxy`     varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT 'device_domain:port',
	`expire_seconds`     bigint(20) unsigned NOT NULL DEFAULT '900' COMMENT 'expire时间以秒为单位',
	`register`           tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '是否需要注册：0-否 1-是',	
  `register_transport` varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '认证所需',
  `retry_seconds`      bigint(20) unsigned NOT NULL DEFAULT '60' COMMENT '注册时间以秒为单位',
  `caller_id_in_from`  tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT 'Use the callerid of an inbound call in the from field on outbound calls via this gateway',	
  `contact_params`     varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT 'extra sip params to send in the contact',
  `extension_in_contact`  tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT 'Use the callerid of an inbound call in the from field on outbound calls via this gateway',	
  `ping`               bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT 'send an options ping every x seconds, failure will unregister and/or mark it down', 
  `max_incall`         bigint(20) unsigned NOT NULL DEFAULT '99' COMMENT '最大呼入并发数',
  `max_outcall`        bigint(20) unsigned NOT NULL DEFAULT '99' COMMENT '最大呼出并发数',
  `max_call`           bigint(20) unsigned NOT NULL DEFAULT '99' COMMENT '最大呼叫并发数',     
  `mode_type`          tinyint(4) unsigned NOT NULL DEFAULT '1' COMMENT '模式类型：1-regs mode 2-sip trunk 3-recvRegs',
  `dtmf_type`          tinyint(4) unsigned NOT NULL DEFAULT '1' COMMENT '收号方式：0:rfc2833 1:inbind',
  `type`               tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '外线类型：0-总机-switchnumber 1-直线-directnumber 2-会议-mettingnumber',
  `call_permission`    tinyint(4) unsigned NOT NULL DEFAULT '2' COMMENT '呼叫权限：0-内线 1-市话 2-国内长途 3-国际长途，默认为2',
  `change_flag`        tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '是否为呼叫中继（是否可以改号）：0:否 1:是',
  `attribute`          tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '外线号码属性：0-公共 1-技能组专属 2-坐席专属',
  `is_allow_outcall`   tinyint(2) unsigned NOT NULL DEFAULT '1' COMMENT '是否允许外呼：0-否 1-是',
  `status`             tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '号码状态：0-开通 1-欠费停机  2-欠费半停机-只允许呼入 3-用户申请停机',
  `disabled`           tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '外线号码是否禁用：0-否 1-是',
  `ivr_flow_id`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '绑定IVR流程ID',
  `restrict_number`        int(10)    unsigned NOT NULL DEFAULT '0' COMMENT '外呼每天限制次数,单位次',
  `restrict_time`          int(10)    unsigned NOT NULL DEFAULT '0' COMMENT '外呼每天限制时间,单位分',  
  `restrict_realtimestamp` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '外呼当天时间戳',
  `restrict_realnumber`    int(10)    unsigned NOT NULL DEFAULT '0' COMMENT '外呼当天限制次数,单位次',
  `restrict_realtime`      int(10)    unsigned NOT NULL DEFAULT '0' COMMENT '外呼当天限制时间,单位分', 
  `create_time` timestamp NULL DEFAULT NULL COMMENT '创建时间',
  `update_time` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_pub_number` (`seid`, `pub_number`),
  KEY        `idx_pub_name` (`seid`, `pub_name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='外线表';
*/
typedef struct __db_external_number__
{
    unsigned long id;
    unsigned long seid;
    unsigned long eid;
    char          pub_name[64];
    char          pub_number[64];
    char          area_code[16];
    char          city[64];
    char          username[64];
    char          password[64];
    char          realm[64];
    char          from_user[64];
    char          from_domain[64];
    char          extension[64];
    char          proxy[64];
    char          register_proxy[64];
    int           expire_seconds;
    int           is_register; 
    char          register_transport[64];  
    int           retry_seconds;
    int           caller_id_in_from;
    char          contact_params[64];
    int           extension_in_contact;
    int           ping;
    int           max_incall;
    int           max_outcall;
    int           max_call;
    int           mode_type;
    int           dtmf_type;
    int           type;
    int           call_permission;
    int           change_flag;
    int           attribute;
    int           is_allow_outcall;
    int           status;
    int           disabled;
    
    unsigned long ivr_flow_id;

    int   restrict_number;
    int   restrict_time;
    unsigned long restrict_realtimestamp;
    int   restrict_realnumber;
    int   restrict_realtime;

    unsigned long createTime;
    unsigned long updateTime;
} DB_EXTERNAL_NUMBER;



int DbAccessAccountReadByNumber(DB_FX_ACCOUNT *pDbAccount);


int DbAccessGroupAccountGetByGid(unsigned long seid, unsigned long gid, DB_FX_ACCOUNT **pDbAccount, int *count);

typedef struct __db_common_config__
{
    char          key[128];    
    char          value[4096];
} DB_COMMON_CONFIG;

#endif

