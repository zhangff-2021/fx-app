USE `fx_dev_db`;

insert into fx_super_enterprise(id,name,status) values(1,'测试超级企业',1);
insert into fx_enterprise(id,seid,name,app_name,app_id,app_token,status) values(1,1,'测试企业','testappname','testappid60f8d0dd9f5417cb9116efe','pwdapptoken20210701',1);

insert into fx_external_number(id,seid,eid,pub_name,pub_number,from_user,from_domain,proxy,restrict_number,restrict_time) values(1,1,1,'G243N1065','02566687671','G243N1065','cc-jskf02-cr-test-sp.emic.com.cn:9500','47.100.96.231:9996',3,3);

insert into fx_account(id,seid,eid,name,number,password,work_number) values(1,1,1,'testacc1000','1000','123456','1000');
insert into fx_account(id,seid,eid,name,number,password,work_number) values(2,1,1,'testacc1001','1001','123456','1001');
insert into fx_account(id,seid,eid,name,number,password,work_number) values(3,1,1,'testacc1002','1002','123456','1002');

insert into fx_account(id,seid,eid,name,number,password,work_number) values(4,1,1,'testacc66600005','66600005','123456','66600005');

insert into fx_account_realtime_state(id,seid,eid,uid) values(1,1,1,1);
insert into fx_account_realtime_state(id,seid,eid,uid) values(2,1,1,2);
insert into fx_account_realtime_state(id,seid,eid,uid) values(3,1,1,3);

insert into fx_sip_phone(id,seid,eid,number,password) values(1,1,1,'66600001','123456');
insert into fx_sip_phone(id,seid,eid,number,password) values(2,1,1,'66600002','123456');
insert into fx_sip_phone(id,seid,eid,number,password) values(3,1,1,'66600003','123456');

insert into fx_group(id,seid,eid,name) values(1,1,1,'testgroup1');

insert into fx_group_account(seid,eid,gid,uid) values(1,1,1,1);
insert into fx_group_account(seid,eid,gid,uid) values(1,1,1,2);
insert into fx_group_account(seid,eid,gid,uid) values(1,1,1,3);

create database if not exists `freeswitch`;
USE `freeswitch`;

DROP TABLE IF EXISTS `fx_mccp_account`;
CREATE TABLE `fx_mccp_account` (
  `id`             bigint(20) unsigned NOT NULL AUTO_INCREMENT COMMENT '自增长 id',
  `seid`           bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '超级企业ID',
  `eid`            bigint(20) unsigned NOT NULL DEFAULT '0' COMMENT '企业ID',  
  `number`         varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '号码',
  `password`       varchar(63) COLLATE utf8mb4_unicode_ci DEFAULT NULL COMMENT '密码',
  `type`           tinyint(4) unsigned NOT NULL DEFAULT '0' COMMENT '类型： 0. 普通账号; 1. 网关; 2. SIP话机', 
  `created_at`     bigint(20) unsigned NOT NULL DEFAULT '0',
  `updated_at`     bigint(20) unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`id`,`seid`),
  UNIQUE KEY `e_seid_number` (`seid`,`number`),
  KEY `e_number` (`number`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='MCCP账号表';

insert into fx_mccp_account(seid,eid,number,password,type) values(1,1,'1000','123456', 0);
insert into fx_mccp_account(seid,eid,number,password,type) values(1,1,'1001','123456', 0);
insert into fx_mccp_account(seid,eid,number,password,type) values(1,1,'1002','123456', 0);

insert into fx_mccp_account(seid,eid,number,password,type) values(1,1,'66600005','123456', 0);


insert into fx_mccp_account(seid,eid,number,password,type) values(1,1,'66600001','123456', 2);
insert into fx_mccp_account(seid,eid,number,password,type) values(1,1,'66600002','123456', 2);
insert into fx_mccp_account(seid,eid,number,password,type) values(1,1,'66600003','123456', 2);