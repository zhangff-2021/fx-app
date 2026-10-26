#!/bin/bash
#SVN_DBA_ADDR=svn://127.0.0.1/FxProject/FxDocker/database

#svn export svn://127.0.0.1/FxProject/FxDocker/database --force

#DB_SVN_REVISION=`svn info ${SVN_DBA_ADDR} | grep "Last Changed Rev:" | awk '{print $NF}'`

#sed -i "s/DBA_VER=latest/DBA_VER=r${DB_SVN_REVISION}/g" ./mysql_docker_start.sh

#download init sql file
#svn export svn://127.0.0.1/FxProject/FxDocker/initserver.sql ./database

docker build -t registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-mysql:base -f mysql_dockerfile .

result=$?
if [ ! "$result" = "0" ];then
    echo "build image failed"
	exit 1
fi

docker login --username=15850683338 registry.cn-hangzhou.aliyuncs.com -p 'zff&123456'
docker push registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-mysql:base

result=$?
if [ ! "$result" = "0" ];then
    echo "push image failed"
	docker rmi registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-mysql:base
	docker image prune -f
	exit 2
fi

docker rmi registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-mysql:base
docker image prune -f
