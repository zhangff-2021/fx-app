#!/bin/bash

if [ -z $1 ];then
   APP_VER=r1
else
   APP_VER=$1
fi

docker rm -f dbms-0 2>/dev/null
docker run -d --name dbms-0 --hostname dbms-0 \
           --network host \
           --restart always \
           --env-file app_docker_config \
           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/dbms:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
			   -v /var/lib/mysql:/var/lib/mysql \
		       -v /var/run/mysqld:/var/run/mysqld \
			   -v /var/run/mysqld/mysqld.sock:/var/lib/mysql/mysql.sock \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}

docker rm -f pxms-0 2>/dev/null
docker run -d --name pxms-0 --hostname pxms-0 \
           --network host \
           --restart always \
           --env-file app_docker_config \
           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/pxms:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}
           
docker rm -f rams-0 2>/dev/null
docker run -d --name rams-0 --hostname rams-0 \
           --network host \
           --restart always \
           --env-file app_docker_config \
           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/rams:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}
           
docker rm -f acms-0 2>/dev/null
docker run -d --name acms-0 --hostname acms-0 \
           --network host \
           --restart always \
           --env-file app_docker_config \
           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/acms:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}
           
docker rm -f ccms-0 2>/dev/null
docker run -d --name ccms-0 --hostname ccms-0 \
           --network host \
           --restart always \
           --env-file app_docker_config \
           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/ccms:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}
           
docker rm -f ecms-0 2>/dev/null
docker run -d --name ecms-0 --hostname ecms-0 \
           --network host \
           --restart always \
           --env-file app_docker_config \
           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/ecms:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}
           
docker rm -f gcms-0 2>/dev/null
docker run -d --name gcms-0 --hostname gcms-0 \
           --network host \
           --restart always \
           --env-file app_docker_config \
           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/gcms:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}
     
docker rm -f pcms-0 2>/dev/null
docker run -d --name pcms-0 --hostname pcms-0 \
           --network host \
           --restart always \
           --env-file app_docker_config \
           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/pcms:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}
           
docker rm -f cims-0 2>/dev/null
docker run -d --name cims-0 --hostname cims-0 \
           --network host \
           --restart always \
           --env-file app_docker_config \
           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/cims:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}
           
docker rm -f vcms-0 2>/dev/null
docker run -d --name vcms-0 --hostname vcms-0 \
           --network host \
           --restart always \
           --env-file app_docker_config \
           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
		   --privileged=true \
		       -v /usr/local/FxDev/var/log/vcms:/usr/local/FxDev/var/log \
		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}
    
#docker rm -f nlps-0 2>/dev/null
#docker run -d --name nlps-0 --hostname nlps-0 \
#           --network host \
#           --restart always \
#           --env-file app_docker_config \
#           --cap-add=SYS_PTRACE --security-opt seccomp=unconfined  \
#		       -v /usr/local/FxDev/var/log/nlps:/usr/local/FxDev/var/log \
#		       -v /usr/local/FxDev/comm:/usr/local/FxDev/comm \
#           registry.cn-hangzhou.aliyuncs.com/fx_app/fx-app:${APP_VER}    
