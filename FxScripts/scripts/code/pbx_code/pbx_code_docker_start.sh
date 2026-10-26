#!/bin/bash

if [ -z $1 ];then
   SVN_VER=base
else
   SVN_VER=$1
fi

docker rm -f fx-pbx-code 2>/dev/null

docker run -d --name fx-pbx-code --hostname fx-pbx-code \
           --network host \
           --restart always \
		   --privileged=true \
           --env TZ=Asia/Shanghai \
		       -v /home:/home \
           registry.cn-hangzhou.aliyuncs.com/fx_code/fx-pbx-code:${SVN_VER} sleep 31536000
