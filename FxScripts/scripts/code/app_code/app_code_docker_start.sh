#!/bin/bash

if [ -z $1 ];then
   SVN_VER=base
else
   SVN_VER=$1
fi

docker rm -f fx-app-code 2>/dev/null

docker run -d --name fx-app-code --hostname fx-app-code \
           --network host \
           --restart always \
           --env TZ=Asia/Shanghai \
           --privileged=true \
           -v /home:/home \
           registry.cn-hangzhou.aliyuncs.com/fx_code/fx-app-code:${SVN_VER} sleep 31536000
