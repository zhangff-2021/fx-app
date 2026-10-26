#!/bin/bash

docker build -t registry.cn-hangzhou.aliyuncs.com/fx_code/fx-apache2-code:base -f apache2_code_dockerfile .

result=$?
if [ ! "$result" = "0" ];then
    echo "build image failed"
	exit 1
fi

docker login --username=15850683338 registry.cn-hangzhou.aliyuncs.com -p 'zff&123456'
docker push registry.cn-hangzhou.aliyuncs.com/fx_code/fx-apache2-code:base

result=$?
if [ ! "$result" = "0" ];then
    echo "push image failed"
	docker rmi registry.cn-hangzhou.aliyuncs.com/fx_code/fx-apache2-code:base
	docker image prune -f
	exit 2
fi

docker rmi registry.cn-hangzhou.aliyuncs.com/fx_code/fx-apache2-code:base
docker image prune -f
