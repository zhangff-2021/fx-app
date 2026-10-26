#!/bin/bash
# notes: first make APP project, then build shell for FxApp docker

if [ -z $1 ];then
   APP_SVN_REVISION=`git log -1 --format=%h`
else
   APP_SVN_REVISION=$1
fi

sed -i "s/APP_VER=r.*/APP_VER=r${APP_SVN_REVISION}/g" ./app_docker_start.sh

#build the Emictc docker image and upload it to aliyun
docker build -f app_dockerfile -t registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:r${APP_SVN_REVISION}  .

result=$?
if [ ! "$result" = "0" ];then
    echo "build image failed"
	exit 1
fi

docker login --username=15850683338 registry.cn-hangzhou.aliyuncs.com -p 'zff&123456'
docker push registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:r${APP_SVN_REVISION}

result=$?
if [ ! "$result" = "0" ];then
    echo "push image failed"
	docker rmi registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:r${APP_SVN_REVISION}
	docker image prune -f
	exit 2
fi

docker rmi registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:r${APP_SVN_REVISION}
docker image prune -f
