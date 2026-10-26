#!/bin/bash

if [ -z $1 ];then
   APP_VER=r10000
else
   APP_VER=$1
fi

docker rm -f apache2-0 2>/dev/null

docker run -d --name apache2-0 --hostname apache2-0 \
           --network host \
           --restart always \
           --env TZ=Asia/Shanghai \
           --env-file apache2_docker_config \
		   --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/apache2:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
		       -v /var/run/mysqld:/var/lib/mysql \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-apache2:${APP_VER}
