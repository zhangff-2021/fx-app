#!/bin/bash

if [ -z $1 ];then
   SVN_REVISION=`git log -1 --format=%h`
else
   SVN_REVISION=$1
fi

sed -i "s/SVN_VER=r.*/SVN_VER=r${SVN_REVISION}/g" ./apache2_code_docker_start.sh

docker build -t registry.cn-hangzhou.aliyuncs.com/fx_code/fx-apache2-code:r${SVN_REVISION} -f apache2_code_dockerfile .

result=$?
if [ ! "$result" = "0" ];then
    echo "build image failed"
	exit 1
fi

docker login --username=15850683338 registry.cn-hangzhou.aliyuncs.com -p 'zff&123456'
docker push registry.cn-hangzhou.aliyuncs.com/fx_code/fx-apache2-code:r${SVN_REVISION}

result=$?
if [ ! "$result" = "0" ];then
    echo "push image failed"
	docker rmi registry.cn-hangzhou.aliyuncs.com/fx_code/fx-apache2-code:r${SVN_REVISION}
	docker image prune -f
	exit 2
fi

docker rmi registry.cn-hangzhou.aliyuncs.com/fx_code/fx-apache2-code:r${SVN_REVISION}
docker image prune -f
