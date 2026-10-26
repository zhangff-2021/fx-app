#!/bin/bash

if [ -z $1 ];then
   DB_SVN_REVISION=`git log -1 --format=%h`
else
   DB_SVN_REVISION=$1
fi

sed -i "s/DBA_VER=latest/DBA_VER=r${DB_SVN_REVISION}/g" ./mysql_docker_start.sh

#download init sql file
#svn export svn://127.0.0.1/FxProject/FxDocker/initserver.sql ./database

docker build -t registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-mysql:r${DB_SVN_REVISION} -f mysql_dockerfile ..

result=$?
if [ ! "$result" = "0" ];then
    echo "build image failed"
	exit 1
fi

docker login --username=15850683338 registry.cn-hangzhou.aliyuncs.com -p 'zff&123456'
docker push registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-mysql:r${DB_SVN_REVISION}

result=$?
if [ ! "$result" = "0" ];then
    echo "push image failed"
	docker rmi registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-mysql:r${DB_SVN_REVISION}
	docker image prune -f
	exit 2
fi

docker rmi registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-mysql:r${DB_SVN_REVISION}
docker image prune -f
