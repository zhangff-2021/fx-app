/*
SQLyog Community Edition- MySQL GUI v6.5 Beta1
MySQL - 5.7.20-log : Database - fx_dev_db
*********************************************************************
*/

/*!40101 SET NAMES utf8 */;

/*!40101 SET SQL_MODE=''*/;

/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;

create database if not exists `fx_dev_db`;

USE `fx_dev_db`;

/*Table structure for table `fx_service` 服务 */
DROP TABLE IF EXISTS `fx_service`;
CREATE TABLE `fx_service` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长用户',
  `service_id`     bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '服务-id',
  `service_name`   varchar(127) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '服务名称',
  `service_type`   tinyint(4) unsigned NOT NULL DEFAULT '1' COMMENT '服务类型：12-注册服务 10-通话服务 ',
  `pvt_ip`         varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '服务-pvt ip',
  `pub_ip`         varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '服务-pub ip',
  `port`           varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '服务-port',
  `ip_addr`        varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '服务-地址',
  `media_ip`       varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '服务-媒体地址',
  `max_acc`        bigint(20) unsigned NOT NULL DEFAULT '1024' COMMENT '服务支持最大acc',
  `max_call`       bigint(20) unsigned NOT NULL DEFAULT '1024' COMMENT '服务支持最大call',
  `update_contact`    tinyint(2) unsigned NOT NULL DEFAULT '1' COMMENT '是否需要更新contact 0-否 1-是',
  `rtp_udp_maxport`   bigint(20) unsigned NOT NULL DEFAULT '65535' COMMENT '服务媒体最大端口',
  `support_timer`     tinyint(2) unsigned NOT NULL DEFAULT '1' COMMENT '是否支持 0-否 1-是',
  `use_timer`         tinyint(2) unsigned NOT NULL DEFAULT '1' COMMENT '是否支持 0-否 1-是',
  `media_ptime`       bigint(20) unsigned NOT NULL DEFAULT '40' COMMENT '',
  `register_expires`  bigint(20) unsigned NOT NULL DEFAULT '3600' COMMENT '服务注册超时时间',
  `log_level`         tinyint(4) unsigned NOT NULL DEFAULT '4' NULL COMMENT '服务日志级别',
  `disabled`       tinyint(2) unsigned NOT NULL DEFAULT '1' COMMENT '是否禁用 0-否 1-是',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`),
  UNIQUE KEY `idx_service_id` (`service_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='服务表';

/*Table structure for table `fx_super_enterprise` 超级企业 */
DROP TABLE IF EXISTS `fx_super_enterprise`;
CREATE TABLE `fx_super_enterprise` (
  `id`      bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '超级企业ID seid',
  `name`  varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '超级企业名称',
  `status` tinyint(4) NOT NULL DEFAULT '1' COMMENT '企业状态 0-停用 1-启用',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='超级企业表';

/*Table structure for table `fx_super_enterprise_config` 超级企业配置 */
DROP TABLE IF EXISTS `fx_super_enterprise_config`;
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

/*Table structure for table `fx_enterprise` 企业 */
DROP TABLE IF EXISTS `fx_enterprise`;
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
  `app_callback_proto` int(10) NOT NULL DEFAULT '0' COMMENT '回调协议',
  `status` tinyint(4) NOT NULL DEFAULT '1' COMMENT '企业状态 0-停用 1-启用',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `e_app_id` (`app_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='企业表';

/*Table structure for table `fx_enterprise_config` 企业配置 */
DROP TABLE IF EXISTS `fx_enterprise_config`;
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

/*Table structure for table `fx_gateway` 网关表 */
DROP TABLE IF EXISTS `fx_gateway`;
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
  `max_concurrency`        int(10)    unsigned NOT NULL DEFAULT '1'   COMMENT '最大外呼并发数, 默认1',
  `restrict_type`          tinyint(4) unsigned NOT NULL DEFAULT '0'   COMMENT '外呼限制类型: 0-遵循企业限制 1-号码特殊限制 2-无限制 默认为0',
  `restrict_number`        int(10)    unsigned NOT NULL DEFAULT '100' COMMENT '外呼号码特殊限制次数,默认100',
  `restrict_timestamp`     bigint(20) unsigned NOT NULL DEFAULT '0'   COMMENT '外呼限制当天时间戳',
  `restrict_count`         int(10)    unsigned NOT NULL DEFAULT '0'   COMMENT '外呼限制当天次数',
  `gw_type`                tinyint(4) unsigned NOT NULL DEFAULT '0'   COMMENT '网关注册类型：0-regs mode 1-sip trunk 2-recvRegs',
  `gw_state`               tinyint(4) unsigned NOT NULL DEFAULT '0'   COMMENT '网关注册状态：0-失败 1-成功',
  `gw_state_timestamp`     bigint(20) unsigned NOT NULL DEFAULT '0'   COMMENT '网关注册状态时间戳+刷新时间点 = 网关失效时间戳',
  `gw_state_refresh_time`  int(10)    unsigned NOT NULL DEFAULT '600' COMMENT '网关注册状态刷新时间 单位秒',
  `created_at`             bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`             bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_number` (`seid`, `number`),
  KEY        `idx_name` (`seid`, `name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='网关表';

/*Table structure for table `fx_gateway_config` 网关配置表 */
DROP TABLE IF EXISTS `fx_gateway_config`;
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

/*Table structure for table `fx_gateway_concurrency` 网关并发数表 */
DROP TABLE IF EXISTS `fx_gateway_concurrency`;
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

/*Table structure for table `fx_external_number` 外线表 暂时不用 */
DROP TABLE IF EXISTS `fx_external_number`;
CREATE TABLE `fx_external_number` (
  `id`         bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid`       bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID', 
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
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_pub_number` (`seid`, `pub_number`),
  KEY        `idx_pub_name` (`seid`, `pub_name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='外线表';

/*Table structure for table `fx_account` 账号 */
DROP TABLE IF EXISTS `fx_account`;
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

/*Table structure for table `fx_account_realtime_state` 坐席实时状态表 */
DROP TABLE IF EXISTS `fx_account_realtime_state`;
CREATE TABLE `fx_account_realtime_state` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `uid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '用户id',
  `state`         tinyint(4) NOT NULL DEFAULT '0' COMMENT '坐席状态',
  `busy_state_id` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '忙碌子状态ID',
  `state_time`    bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '坐席状态变化时间', 
  `regs_state`       tinyint(4) NOT NULL DEFAULT '0' COMMENT '坐席注册状态：0-离线；1-上线',
  `regs_state_time`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '注册状态变化时间',
  `regs_expire_time` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '注册超时exprise时间',
  `regs_contact`     varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '注册contact',
  `regs_addr`        varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '注册代理地址', 
  `created_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `seid` (`seid`,`eid`,`uid`),
  KEY `account_state` (`state`,`busy_state_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='坐席实时状态表';

/*Table structure for table `fx_account_state_record` 坐席状态记录表 */
DROP TABLE IF EXISTS `fx_account_state_record`;
CREATE TABLE `fx_account_state_record` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `uid` bigint(20) unsigned NOT NULL COMMENT '用户id',
  `state` tinyint(4) NOT NULL DEFAULT '0' COMMENT '状态：0-离线；1-空闲；2-就绪；3-忙碌；4-锁定；5-消息振铃；6-设备接续；7-设备振铃；8-通话中；9-话后处理；',
  `busy_state_id` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '忙碌子状态ID',
  `state_time` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '坐席状态变化时间',
  `status` tinyint(4) NOT NULL DEFAULT '0' COMMENT '统计状态：0-未统计 1-统计中 2-已统计',
  `created_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  KEY `seid_uid_stime` (`seid`,`uid`,`state_time`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='坐席状态记录表';

/*Table structure for table `fx_account_state_config` 坐席状态配置表 */
DROP TABLE IF EXISTS `fx_account_state_config`;
CREATE TABLE `fx_account_state_config` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长ID',
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `name` varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '状态名称',
  `description` varchar(511) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '备注',
  `parent_id` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '父状态ID',
  `order` tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '排序序号',
  `visible` tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '是否显示 0-否 1-是',
  `created_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_eid_state` (`seid`,`eid`,`name`),
  KEY `parent_id` (`parent_id`),
  KEY `visible` (`visible`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='坐席状态配置表';

/*Table structure for table `fx_group` 群组 */
DROP TABLE IF EXISTS `fx_group`;
CREATE TABLE `fx_group` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长用户 gid',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `name`           varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '技能组名称',
  `parent_id`      bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '技能组父级ID',
  `level`          tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '技能组级别',
  `group_type`     tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '技能组类型：0-普通技能组',
  `seat_policy`    tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '座席选择策略：0-最大空闲优先；1-随机选择；2-轮流选择',
  `flow_number`    tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '流转次数：0-不流转',
  `flow_timeout`   tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '流转超时时间：10-40',
  `vip_priority`   tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT 'VIP客户优先：0-VIP不优先；1-VIP绝对优先；2-10，优先权重',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='群组表';

/*Table structure for table `fx_group_account` 群组账号 */
DROP TABLE IF EXISTS `fx_group_account`;
CREATE TABLE `fx_group_account` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长用户 gid',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `gid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '技能组ID',
  `uid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '坐席ID',
  `role`           tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '坐席角色：0-普通 1-群主 2-副管理员',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  KEY `idx_seid_gid` (`seid`,`gid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='群组账号表';

/*Table structure for table `fx_group_config` 组配置表 */
DROP TABLE IF EXISTS `fx_group_config`;
CREATE TABLE `fx_group_config` (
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

/*Table structure for table `fx_pstn_phone` pstn话机表 */
DROP TABLE IF EXISTS `fx_pstn_phone`;
CREATE TABLE `fx_pstn_phone` (
  `id`               bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid`             bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`              bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',  
  `number`           varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT 'pstn话机号码',
  `bind_uid`         bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT 'sip话机绑定的坐席uid',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `e_eid_number` (`seid`,`eid`,`number`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='pstn话机表';

/*Table structure for table `fx_sip_phone` sip话机表 */
DROP TABLE IF EXISTS `fx_sip_phone`;
CREATE TABLE `fx_sip_phone` (
  `id`               bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid`             bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`              bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',  
  `number`           varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT 'sip话机号码',
  `password`         varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '密码',
  `regs_state`       tinyint(4) NOT NULL DEFAULT '0' COMMENT '注册状态：0-离线；1-上线',
  `regs_state_time`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '注册状态变化时间',
  `regs_expire_time` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '注册超时exprise时间',
  `regs_contact`     varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '注册contact',
  `regs_addr`        varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '注册代理地址',
  `bind_uid`         bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT 'sip话机绑定的坐席uid',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `e_eid_number` (`seid`,`eid`,`number`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='sip话机表';

/*Table structure for table `fx_sip_phone_state_record` sip话机状态记录表 */
DROP TABLE IF EXISTS `fx_sip_phone_state_record`;
CREATE TABLE `fx_sip_phone_state_record` (
  `id`         bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid`       bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `number`     varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT 'sip话机号码',
  `state`      tinyint(4) NOT NULL DEFAULT '0' COMMENT '状态：0-离线；1-上线',
  `state_time` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '状态变化时间',
  `bind_uid`   bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT 'sip话机绑定的坐席uid',
  `status`     tinyint(4) NOT NULL DEFAULT '0' COMMENT '统计状态：0-未统计 1-统计中 2-已统计',
  `created_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  KEY `seid_number_stime` (`seid`,`number`,`state_time`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='sip话机状态记录表';

/*Table structure for table `fx_day_work_time` 企业/组工作时间表 */
DROP TABLE IF EXISTS `fx_day_work_time`;
CREATE TABLE `fx_day_work_time` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长ID',
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `gid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '技能组ID',
  `day` varchar(15) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '日期：YYYY-MM-DD',
  `work_status` tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '本日工作状态：0-不工作；1-工作',
  `work_time_range` varchar(127) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '08:00-18:00' COMMENT '工作时间段，可以允许多段工作时间',
  `type` tinyint(4) NOT NULL DEFAULT '0' COMMENT '工作时间类型：0-企业工作时间 1-技能组工作时间',
  `created_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_gid_day` (`seid`,`eid`,`gid`,`day`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='企业组工作时间表';

/*Table structure for table `fx_anti_harass` 防骚扰表 */
DROP TABLE IF EXISTS `fx_anti_harass`;
CREATE TABLE `fx_anti_harass` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid` bigint(20) unsigned NOT NULL COMMENT '超级企业id',
  `eid` bigint(20) unsigned NOT NULL COMMENT '企业id',
  `callee` varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '被叫号码',
  `sDate` bigint(20) NOT NULL COMMENT '周期开始日期 （2019.1.1 / 2019.1.1(周一或者周日开始) / 2019.1）',
  `sType` tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '0-日；1-周；2-月',
  `callNum` bigint(20) NOT NULL COMMENT '呼叫次数',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_callee` (`seid`,`eid`,`callee`,`sType`,`sDate`),
  KEY `idx_sDate` (`seid`,`sDate`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='防骚扰表';

/*Table structure for table `fx_blacklist_of_incall` 呼入黑名单表 */
DROP TABLE IF EXISTS `fx_blacklist_of_incall`;
CREATE TABLE `fx_blacklist_of_incall` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT,
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `number` varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '0' COMMENT '号码',
  `type` tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '号码类型：0-完整号码 1-号码前缀',
  `created_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `idx_number` (`seid`,`eid`,`number`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='呼入黑名单表';

/*Table structure for table `fx_blacklist_of_outcall` 呼出黑名单表 */
DROP TABLE IF EXISTS `fx_blacklist_of_outcall`;
CREATE TABLE `fx_blacklist_of_outcall` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT,
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `number` varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '0' COMMENT '号码',
  `type` tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '号码类型：0-完整号码 1-号码前缀',
  `created_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at` bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`,`eid`),
  UNIQUE KEY `number` (`seid`,`eid`,`number`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='呼出黑名单表';

/*Table structure for table `fx_session_record` 通话记录表 */
DROP TABLE IF EXISTS `fx_session_record`;
CREATE TABLE `fx_session_record` (
  `id`              bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长用户 id',
  `seid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`             bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `session_id`      varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '呼叫ID',
  `session_type`    tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '0-异常呼叫 1-呼入；2-呼出；3-内部呼叫；4-预测式外呼；5-预览式外呼；6-会议',
  `customer_id`               bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '客户ID-cid',
  `customer_name`             varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户姓名',
  `customer_number`           varchar(33)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户号码',
  `customer_hide_number`      varchar(33)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户隐藏号码',
  `customer_encrypte_number`  varchar(63)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '客户加密号码',  
  `customer_gw_number`        varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '落地号码，完整号码（区号+裸号或者手机号）',
  `customer_initiate_time`    bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '呼叫客户时间或者呼入客户时间',
  `customer_ring_time`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '客户振铃时间（呼出）',
  `customer_answer_time`      bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '客户接通时间（呼出）',
  `customer_disconnect_time`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '客户挂断时间', 
  `account_uid`             bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '账号的uid',
  `account_number`          varchar(33)  COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '账号分机号 4-32位',
  `account_name`            varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '坐席名称',
  `account_work_number`     varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '工号',   
  `account_gw_number`       varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '呼叫账号所使用的落地号码',   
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
  `stat_status`             tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '统计状态：0-未统计；1-统计中；2-已统计',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`eid`),
  KEY `idx_eid_session` (`eid`,`session_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='通话记录表';

/*Table structure for table `fx_session_detail_record` 通话记录详情表 */
DROP TABLE IF EXISTS `fx_session_detail_record`;
CREATE TABLE `fx_session_detail_record` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长用户 gid',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `session_id`     varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '呼叫ID',
  `session_type`   tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '0-异常呼叫 1-呼入；2-呼出；3-内部呼叫；4-预测式外呼；5-预览式外呼；6-会议 100-转接技能组 101-转接账号 102-转接外线',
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
  `account_gw_number`       varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '呼叫账号所使用的落地号码',   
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
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`eid`),
  KEY `idx_eid_session` (`eid`,`session_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='通话记录详情表';

/*Table structure for table `fx_word_voice` 语音表 */
DROP TABLE IF EXISTS `fx_word_voice`;
CREATE TABLE `fx_word_voice` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长 word-voice-id',
  `area_id`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '服务器区-id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID 如果0标识系统默认存在',
  `path`           varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '存储路径',
  `origin_name`    varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '文件原名',
  `extension`      varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '扩展名',
  `size`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '大小,单位字节',
  `md5hash`        varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT 'md5 hash值',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`area_id`,`seid`),
  KEY `idx_area_id` (`area_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='语音表';

/*Table structure for table `fx_word_flow` 流程表 */
DROP TABLE IF EXISTS `fx_word_flow`;
CREATE TABLE `fx_word_flow` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长 word-stage-id',
  `area_id`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '服务器区-id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID （必须有）',
  `type`           int(10)    unsigned NOT NULL DEFAULT '0' COMMENT '话流程类型: 0: 智能机器人流程  1：普通菜单流程  2 评价流程  3子流程等',
  `name`           varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '话流程名称',
  `comment`        varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '话流程备注',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`area_id`),
  KEY `idx_area_id` (`area_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='话流程表';

/*Table structure for table `fx_word_stage` 话阶表 */
DROP TABLE IF EXISTS `fx_word_stage`;
CREATE TABLE `fx_word_stage` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长 word-stage-id',
  `area_id`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '服务器区-id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID （必须有）',
  `word_flow_id`   bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业配置话流程',
  `type`           int(10)    unsigned NOT NULL DEFAULT '0' COMMENT '话阶类型: 1 wordSay说话  6 ListenSay  2 GetDigit收号   3 TransGroup转人工组 6 TransOutPhone转外部电话 5 TransAccount转用户  0结束话阶',
  `name`           varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '话阶名称',
  `comment`        varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '话阶备注',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`area_id`),
  KEY `idx_area_id` (`area_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='话阶表';

/*Table structure for table `fx_word_stage_param` 话阶参数表 */
DROP TABLE IF EXISTS `fx_word_stage_param`;
CREATE TABLE `fx_word_stage_param` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长 word-stage-id',
  `area_id`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '服务器区-id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID （必须有）',
  `word_flow_id`   bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT 'word-flow-id话流程id（必须有）',
  `work_stage_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT 'word-stage-id话阶id',
  `type`           int(10)    unsigned NOT NULL DEFAULT '0' COMMENT '话阶参数类型: ',
  `value`          varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '参数值',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`area_id`),
  KEY `idx_area_id` (`area_id`),
  UNIQUE KEY      `work_stage_param` (`seid`,`work_stage_id`,`type`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='话阶表';

/*Table structure for table `fx_word_event` 事件表 */
DROP TABLE IF EXISTS `fx_word_event`;
CREATE TABLE `fx_word_event` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长 word-event-id',
  `area_id`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '服务器区-id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `word_flow_id`   bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT 'word-flow-id话流程id',
  `word_stage_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT 'word-stage-id话阶id',
  `type`           int(20) unsigned NOT NULL DEFAULT '0' COMMENT '事件类型',
  `name`           varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '事件名称',
  `comment`        varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '事件备注',
  `next_word_stage_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '下一个话阶id',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`area_id`),
  KEY `idx_area_id` (`area_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='事件表';

/*Table structure for table `fx_word_class` 话类表 */
DROP TABLE IF EXISTS `fx_word_class`;
CREATE TABLE `fx_word_class` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长 word-class-id',
  `area_id`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '服务器区-id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID 0 - 系统默认，其他则是企业自定义',
  `isSystem`       tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '是否系统自有 0-否 1-是',
  `type`           int(10)    unsigned NOT NULL DEFAULT '0' COMMENT '话类类型：0 未分类 1 请求类 2 回答类 3 疑问类 4 问候类 5 感谢类',
  `subtype`        int(10)    unsigned NOT NULL DEFAULT '0' COMMENT '话类子类型 ',
  `name`           varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '话类名称',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`area_id`),
  KEY `idx_area_id` (`area_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='话类表';

/*Table structure for table `fx_word_class_param` 话类表参数 */
DROP TABLE IF EXISTS `fx_word_class_param`;
CREATE TABLE `fx_word_class_param` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长 word-class-id',
  `area_id`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '服务器区-id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID 0 - 系统默认，其他则是企业自定义',
  `isSystem`       tinyint(2) unsigned NOT NULL DEFAULT '0' COMMENT '是否系统自有 0-否 1-是',
  `word_class_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '话类类型: ',
  `type`           int(10)    unsigned NOT NULL DEFAULT '0' COMMENT '话类参数类型: 关键子，模式匹配',
  `value`          varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '参数值',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`area_id`),
  KEY `idx_area_id` (`area_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='话类表参数';

/*Table structure for table `fx_word_class_event` 话类表事件 */
DROP TABLE IF EXISTS `fx_word_class_event`;
CREATE TABLE `fx_word_class_event` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长 word-class-event-id',
  `area_id`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '服务器区-id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID 0 - 系统默认，其他则是企业自定义',
	`word_class_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '话类id',
  `word_stage_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT 'word-stage-id话阶id',
  `name`           varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '事件名称',
  `comment`        varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '事件备注',
  `next_word_stage_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '下一个话阶id',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`area_id`),
  KEY `idx_area_id` (`area_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='话类表事件';

/*Table structure for table `fx_word_dialog` 会话表 */
DROP TABLE IF EXISTS `fx_word_dialog`;
CREATE TABLE `fx_word_dialog` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长 word-event-id',
  `area_id`        bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '服务器区-id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID （必须有）',
	`word_class_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '话类id',
  `word_stage_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT 'word-stage-id话阶id ',
  `word_voice_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '对话语音 id', 
  `next_voice_id`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '+提示语音id后段补充又进入listenAsr',
  `name`           varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '会话名称',
  `comment`        varchar(255) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '会话备注',
  `created_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`       bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`area_id`),
  KEY `idx_area_id` (`area_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='会话表';

/*Table structure for table `statistics_for_enterprise_call` 企业通话统计表 */
DROP TABLE IF EXISTS `statistics_for_enterprise_call`;
CREATE TABLE `statistics_for_enterprise_call` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`  bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `enterprise_name` varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '企业名称',
  `stat_type` tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '时间类型0:半小时,1:天,2:月',
  `stat_timestamp` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '时间戳',
  `stat_timekey`   varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '201308/20130828/201308281030',
  `total_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总数',
  `internal_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '内部通话总数',
  `internal_call_answer_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '内部通话接听数',
  `internal_call_time_s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '内部通话总时长-秒',
  `internal_call_time_m` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '内部通话总时长-分',
  `internal_call_time_6s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '内部通话总时长-6秒',
  `in_total_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入通话数',
  `in_intercept_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入拦截数',
  `in_ivr_abort` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '菜单放弃数',
  `in_group_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '到达技能组数',
  `in_line_up_group` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '技能组排队数',
  `in_line_up_group_abort` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '排队放弃数',
  `in_seat_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '到达坐席数',
  `in_seat_ring_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '坐席振铃数',
  `in_seat_incall_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入接听数',
  `in_seat_incall_rate` float NOT NULL DEFAULT '0' COMMENT '呼入接听率',
  `in_seat_miss_incall` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入未接数',
  `in_ring_abort` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '振铃放弃数,客户主动放弃的通话数量',
  `call_average_time_s` float NOT NULL DEFAULT '0' COMMENT '平均通话时长-秒',
  `call_average_time_m` float NOT NULL DEFAULT '0' COMMENT '平均通话时长-分',
  `call_average_time_6s` float NOT NULL DEFAULT '0' COMMENT '平均通话时长-6秒',
  `in_call_average_time` float NOT NULL DEFAULT '0' COMMENT '呼入平均通话时长',
  `in_line_up_total_time` int(11) unsigned NOT NULL DEFAULT '0' COMMENT ' 排队总时长',
  `call_total_time_s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总时长-秒',
  `call_total_time_m` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总时长-分',
  `call_total_time_6s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总时长-6秒',
  `in_call_total_time_s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入通话总时长-秒',
  `in_call_total_time_m` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入通话总时长-分',
  `in_call_total_time_6s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入通话总时长-6秒',
  `in_direct_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入直线数',
  `out_total_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话数',
  `out_intercept_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出拦截数',
  `out_total_success` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出接听数',
  `out_call_rate` float NOT NULL DEFAULT '0' COMMENT '呼出接听率',
  `out_miscall_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出未接数',
  `out_average_time` float NOT NULL DEFAULT '0' COMMENT '呼出平均通话时长',
  `out_call_total_time_s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话总时长-秒',
  `out_call_total_time_m` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话总时长-分',
  `out_call_total_time_6s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话总时长-6秒',
  `success_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '成功通话总数',
  `evaluate_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话评价数',
  `evaluate_count_rate` float NOT NULL DEFAULT '0' COMMENT '通话评价率',
  `evaluate_count_9` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '非常满意数',
  `evaluate_count_7` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '满意数',
  `evaluate_count_5` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '一般数',
  `evaluate_count_3` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '不满意数',
  `evaluate_count_1` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '非常不满意数',
  `good_evaluate` float NOT NULL DEFAULT '0' COMMENT '好评率',
  `bad_evaluate` float NOT NULL DEFAULT '0' COMMENT '差评率',
  PRIMARY KEY (`id`,`seid`,`eid`),
  UNIQUE KEY `eid_timestamp` (`seid`,`eid`,`stat_type`,`stat_timestamp`),
  KEY `stat_timestamp` (`stat_timestamp`)
) ENGINE=InnoDB AUTO_INCREMENT=7130 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='企业通话统计表';

/*Table structure for table `statistics_for_group_call` 组通话统计表 */
DROP TABLE IF EXISTS `statistics_for_group_call`;
CREATE TABLE `statistics_for_group_call` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `gid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '组ID',
  `group_name` varchar(50) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT '组名称',
  `stat_type` tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '时间类型0:半小时,1:天,2:月',
  `stat_timestamp` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '时间戳',
  `stat_timekey`   varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '201308/20130828/201308281030',
  `total_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总数',
  `in_group_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '到达技能组数',
  `in_customer_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入客户数',
  `in_line_up_group` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '技能组排队数',
  `in_line_up_group_abort` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '排队放弃数',
  `in_seat_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '到达坐席数',
  `in_seat_ring_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '坐席振铃数',
  `in_seat_incall_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入接听数',
  `in_seat_incall_rate` float NOT NULL DEFAULT '0' COMMENT '呼入接听率',
  `in_seat_miss_incall` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入未接数',
  `in_ring_abort` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '振铃放弃数',
  `in_transfer_num` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '转接通话数',
  `in_ring_total_time` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '振铃总时长',
  `call_total_time_s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总时长-秒',
  `call_total_time_m` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总时长-分',
  `call_total_time_6s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总时长-6秒',
  `in_ring_average_time` float NOT NULL DEFAULT '0' COMMENT '平均振铃时长',
  `call_average_time_s` float NOT NULL DEFAULT '0' COMMENT '平均通话时长-秒',
  `call_average_time_m` float NOT NULL DEFAULT '0' COMMENT '平均通话时长-分',
  `call_average_time_6s` float NOT NULL DEFAULT '0' COMMENT '平均通话时长-6秒',
  `in_call_average_time` float NOT NULL DEFAULT '0' COMMENT '呼入平均通话时长',
  `in_line_up_total_time` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '排队总时长',
  `in_call_total_time_s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入通话总时长-秒',
  `in_call_total_time_m` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入通话总时长-分',
  `in_call_total_time_6s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入通话总时长-6秒',
  `out_total_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话数',
  `out_customer_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出客户数',
  `out_intercept_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出拦截数',
  `out_total_success` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出接听数',
  `out_call_rate` float NOT NULL DEFAULT '0' COMMENT '呼出接听率',
  `out_miscall_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出未接数',
  `out_average_time` float NOT NULL DEFAULT '0' COMMENT '呼出平均通话时长',
  `out_total_time_s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话总时长-秒',
  `out_call_total_time_m` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话总时长-分',
  `out_call_total_time_6s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话总时长-6秒',
  `success_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '成功通话总数',
  `evaluate_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话评价数',
  `evaluate_count_rate` float NOT NULL DEFAULT '0' COMMENT '通话评价率',
  `evaluate_count_9` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '非常满意数',
  `evaluate_count_7` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '满意数',
  `evaluate_count_5` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '一般数',
  `evaluate_count_3` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '不满意数',
  `evaluate_count_1` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '非常不满意数',
  `good_evaluate` float NOT NULL DEFAULT '0' COMMENT '好评率',
  `bad_evaluate` float NOT NULL DEFAULT '0' COMMENT '差评率',
  PRIMARY KEY (`id`,`seid`,`eid`),
  UNIQUE KEY `eid_gid_timestamp` (`seid`,`eid`,`gid`,`stat_type`,`stat_timestamp`),
  KEY `gid` (`gid`),
  KEY `stat_timestamp` (`stat_timestamp`)
) ENGINE=InnoDB AUTO_INCREMENT=13368 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='组通话统计表';

/*Table structure for table `statistics_for_seat_call` 坐席通话统计表 */
DROP TABLE IF EXISTS `statistics_for_seat_call`;
CREATE TABLE `statistics_for_seat_call` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长id',
  `seid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',
  `uid` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '坐席UID',
  `seat_name` varchar(127) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '坐席名称',
  `seat_number` varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '坐席分机号',
  `seat_work_number` varchar(63) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '' COMMENT '坐席工号',
  `stat_type` tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '时间类型0:半小时,1:天,2:月',
  `stat_timestamp` bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '时间戳',
  `stat_timekey`   varchar(255) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '201308/20130828/201308281030',
  `total_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总数',
  `in_seat_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '到达坐席数',
  `in_seat_ring_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '坐席振铃数',
  `in_customer_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入客户数',
  `in_seat_incall_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入接听数',
  `in_seat_incall_rate` float NOT NULL DEFAULT '0' COMMENT '呼入接听率',
  `in_seat_miss_incall` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入未接数',
  `in_ring_abort` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '振铃放弃数',
  `in_tranfer_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '转接通话数',
  `in_direct_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入直线数',
  `in_line_up_seat` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '坐席排队数',
  `in_line_up_seat_abort` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '排队放弃数',
  `in_ring_total_time` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '振铃总时长',
  `call_total_time_s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总时长-秒',
  `call_total_time_m` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总时长-分',
  `call_total_time_6s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话总时长-6秒',
  `in_ring_average_time` float NOT NULL DEFAULT '0' COMMENT '平均振铃时长',
  `call_average_time_s` float NOT NULL DEFAULT '0' COMMENT '平均通话时长-秒',
  `call_average_time_m` float NOT NULL DEFAULT '0' COMMENT '平均通话时长-分',
  `call_average_time_6s` float NOT NULL DEFAULT '0' COMMENT '平均通话时长-6秒',
  `in_call_average_time` float NOT NULL DEFAULT '0' COMMENT '呼入平均通话时长',
  `in_call_total_time_s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入通话总时长-秒',
  `in_call_total_time_m` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入通话总时长-分',
  `in_call_total_time_6s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼入通话总时长-6秒',
  `out_total_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话数',
  `out_intercept_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出拦截数',
  `out_customer_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出客户数',
  `out_total_success` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出接听数',
  `out_call_rate` float NOT NULL DEFAULT '0' COMMENT '呼出接听率',
  `out_miscall_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出未接数',
  `out_average_time` float NOT NULL DEFAULT '0' COMMENT '呼出平均通话时长',
  `out_total_time_s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话总时长-秒',
  `out_call_total_time_m` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话总时长-分',
  `out_call_total_time_6s` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '呼出通话总时长-6秒',
  `success_call_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '成功通话总数',
  `evaluate_count` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '通话评价数',
  `evaluate_count_rate` float NOT NULL DEFAULT '0' COMMENT '通话评价率',
  `evaluate_count_9` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '非常满意数',
  `evaluate_count_7` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '满意数',
  `evaluate_count_5` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '一般数',
  `evaluate_count_3` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '不满意数',
  `evaluate_count_1` int(11) unsigned NOT NULL DEFAULT '0' COMMENT '非常不满意数',
  `good_evaluate` float NOT NULL DEFAULT '0' COMMENT '好评率',
  `bad_evaluate` float NOT NULL DEFAULT '0' COMMENT '差评率',
  PRIMARY KEY (`id`,`seid`,`eid`),
  UNIQUE KEY `eid_uid_timestamp` (`seid`,`eid`,`uid`,`stat_type`,`stat_timestamp`),
  KEY `uid` (`uid`),
  KEY `stat_timestamp` (`stat_timestamp`)
) ENGINE=InnoDB AUTO_INCREMENT=28315 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='坐席通话统计表';