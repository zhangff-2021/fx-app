#!/bin/bash
docker build -t registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-redis:4.0.0 -f redis_dockerfile .

result=$?
if [ ! "$result" = "0" ];then
    echo "build image failed"
	exit 1
fi

docker login --username=15850683338 registry.cn-hangzhou.aliyuncs.com -p 'zff&123456'
docker push registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-redis:4.0.0

result=$?
if [ ! "$result" = "0" ];then
    echo "push image failed"
	docker rmi registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-redis:4.0.0
	docker image prune -f
	exit 2
fi

docker rmi registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-redis:4.0.0
docker image prune -f
