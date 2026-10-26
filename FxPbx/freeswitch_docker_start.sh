#!/bin/bash

if [ -z $1 ];then
   PBX_VER=rd86b6c9
else
   PBX_VER=$1
fi

docker rm -f mccp-0 2>/dev/null
docker run -d --name mccp-0 --hostname mccp-0\
           --network host \
           --restart always \
           --env-file freeswitch_docker_config \
		       -v /usr/local/FxDev/var/log/mccp/0:/usr/local/freeswitch/log \
		       -v /var/run/mysqld:/var/lib/mysql \
           registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-freeswitch:${PBX_VER}
