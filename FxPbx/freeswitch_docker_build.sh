#!/bin/bash
#notes: first make freeswitch project, then build shell for FxPbx docker

set -u

if [ -z "${1-}" ];then
   PBX_SVN_REVISION=`git log -1 --format=%h`
else
   PBX_SVN_REVISION=$1
fi

echo "[step] tag = r${PBX_SVN_REVISION}"

sed -i "s/PBX_VER=r.*/PBX_VER=r${PBX_SVN_REVISION}/g" ./freeswitch_docker_start.sh

#build the Emicall docker image
echo "[step] docker build start at $(date '+%F %T')"
docker build -f freeswitch_dockerfile -t registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-freeswitch:r${PBX_SVN_REVISION} .

result=$?
if [ ! "$result" = "0" ];then
    echo "build image failed"
	exit 1
fi
echo "[step] docker build done at $(date '+%F %T')"

#login: skip login if already logged in, otherwise use </dev/null to avoid hanging on stdin
echo "[step] docker login start at $(date '+%F %T')"
REG=registry.cn-hangzhou.aliyuncs.com
if grep -q "${REG}" ~/.docker/config.json 2>/dev/null; then
    echo "[step] already logged in to ${REG}, skip login"
else
    docker login --username=15850683338 "${REG}" -p 'zff&123456' </dev/null
    if [ "$?" != "0" ]; then
        echo "docker login failed, please check credentials / network"
        exit 2
    fi
fi
echo "[step] docker login done at $(date '+%F %T')"

#push
echo "[step] docker push start at $(date '+%F %T')"
docker push registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-freeswitch:r${PBX_SVN_REVISION}

result=$?
if [ ! "$result" = "0" ];then
    echo "push image failed"
	docker rmi registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-freeswitch:r${PBX_SVN_REVISION} 2>/dev/null
	docker image prune -f
	exit 2
fi
echo "[step] docker push done at $(date '+%F %T')"

docker rmi registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-freeswitch:r${PBX_SVN_REVISION}
docker image prune -f