#!/bin/bash

# 判定第一个参数是否为空，为空则默认 SVN_VER=r1，否则赋值为传入参数
if [ -z "$1" ];then  # 优化：变量引用加双引号，避免空格等特殊字符导致异常
   SVN_VER="r1"      # 优化：变量赋值加双引号，提高稳定性
else
   SVN_VER="$1"
fi

# 强制删除已存在的 fx-app-code 容器，错误输出重定向到 null，避免无该容器时报错
docker rm -f fx-app-code 2>/dev/null

# 启动 docker 容器，注意：最后一行末尾需有完整换行，参数完整闭合
docker run -d --name fx-app-code --hostname fx-app-code \
           --network host \
           --restart always \
           --env TZ=Asia/Shanghai \
           -v /home:/home \
           registry.cn-hangzhou.aliyuncs.com/fx_code/fx-app-code:${SVN_VER} \
           sleep 31536000  # 注意：这行是 docker 容器的后台运行命令，末尾需保留完整换行
