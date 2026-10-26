#!/bin/bash
if [ -z $1 ];then
   DBA_VER=current
else
   DBA_VER=$1
fi

mkdir -p /var/lib/mysql
mkdir -p /var/log/mysql
mkdir -p /var/run/mysqld
chown 999:999 -R /var/lib/mysql
chown 999:999 -R /var/log/mysql
chown 999:999 -R /var/run/mysqld
chmod 700 /var/lib/mysql
chmod 777 /var/log/mysql
chmod 777 /var/run/mysqld

if [ -d /usr/lib/tmpfiles.d ];then
  echo "d /var/run/mysqld 0755 999 999  -" > /usr/lib/tmpfiles.d/mysql.conf
elif [ -d /etc/tmpfiles.d ];then
  echo "d /var/run/mysqld 0755 999 999  -" > /etc/tmpfiles.d/mysql.conf
fi

docker rm -f fx-mysql 2>/dev/null
docker run -d --name fx-mysql \
           --network host \
           --privileged   \
           --restart always \
           --env TZ=Asia/Shanghai \
           -v /var/lib/mysql:/var/lib/mysql \
           -v /var/log/mysql:/var/log/mysql \
           -v /var/run/mysqld:/var/run/mysqld \
           registry.cn-hangzhou.aliyuncs.com/fx_pbx/fx-mysql:${DBA_VER} --innodb_thread_concurrency=32 --show_compatibility_56=on
docker exec -i fx-mysql sed -i 's/PS1=.*/PS1=\"[\\u@\\H-DOCKER-MYSQL \\W ]#\"'/ /etc/bash.bashrc
