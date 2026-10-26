#!/bin/bash
docker rm -f fx-redis 2>/dev/null
docker run -d --name fx-redis \
           --network host \
           --restart always \
		       --env TZ=Asia/Shanghai \
           registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-redis:4.0.0 

docker exec -i fx-redis sed -i 's/PS1=.*/PS1=\"[\\u@\\H-DOCKER-REDIS \\W ]#\"'/ /etc/bash.bashrc
