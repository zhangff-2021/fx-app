#!/bin/bash
docker rm -f fx-rabbitmq 2>/dev/null
docker run -d --name fx-rabbitmq \
           --network host \
           --restart always \
		       --env TZ=Asia/Shanghai \
		       -e RABBITMQ_DEFAULT_USER=test \
		       -e RABBITMQ_DEFAULT_PASS=jackFx_2019 \
		       -v /var/log/rabbitmq:/var/log/rabbitmq \
           registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-rabbitmq:3.8.9 

docker exec -i fx-rabbitmq sed -i 's/PS1=.*/PS1=\"[\\u@\\H-DOCKER-RABBITMQ \\W ]#\"'/ /etc/bash.bashrc
