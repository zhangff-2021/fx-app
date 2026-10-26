#!/bin/bash

# 判定传入参数是否为空，为空则默认版本 r1，否则使用传入参数作为版本号
if [ -z "$1" ];then  # 优化：变量 $1 加双引号，避免特殊字符解析异常
   SVN_VER="r1"      # 优化：变量赋值加双引号，提升稳定性
else
   SVN_VER="$1"
fi

# 强制删除已存在的 fx-pbx-code 容器，错误输出重定向到 /dev/null 避免无容器时报错
docker rm -f fx-pbx-code 2>/dev/null

# 修复后的 docker run 命令（每行末尾 \ 后无任何字符，对齐格式）
docker run -d --name fx-pbx-code --hostname fx-pbx-code \
			  --network host \
			  --restart always \
			  --env TZ=Asia/Shanghai \
			  -v /home:/home \
			  registry.cn-hangzhou.aliyuncs.com/fx_code/fx-pbx-code:"${SVN_VER}" \
			  sleep 31536000