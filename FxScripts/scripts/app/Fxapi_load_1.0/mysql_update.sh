#!/bin/sh

db_username=$1
db_host=127.0.0.1
log_db_host=

echo
echo "mysql_update ......"
echo

if [ -z $db_username ]; then
	db_username="root"
	db_password="123456"
elif [ "$db_username" = "-c" ]; then
	config_file=$2
	if [ -z $config_file ]; then
		echo "plase input config file name"
		exit 1
	fi
	. $config_file
	if [ $? -ne 0 ]; then
		echo "No such config file: " $config_file
	fi
	echo "DB_HOST: " $DB_HOST " DB_USER: " $DB_USER
	db_username=$DB_USER
	db_password=$DB_PASS
	db_host=$DB_HOST
	if [ ! -z $LOG_DB_HOST ]; then
		echo "LOG_DB_HOST: " $LOG_DB_HOST " LOG_DB_USER: " $LOG_DB_USER
		if [ $LOG_DB_HOST = $db_host ]; then
			echo "Log database is the same with main database."
		else
			log_db_host=$LOG_DB_HOST
			log_db_username=$LOG_DB_USER
			log_db_password=$LOG_DB_PASS
		fi
		echo "log_db_host:" $log_db_host, "log_db_username:" $log_db_username, "log_db_password:" $log_db_password
	fi
else
	db_password=$2
	if [ -z $db_password ]; then
		db_password="123456"
	fi
fi

echo "db_host:" $db_host, "db_username:" $db_username, "db_password:" $db_password

version=`lsb_release -i | awk '{print $3}'`
if [ $version = Ubuntu -o $version = CentOS ]; then
	echo $version
	if [ "$USER" = "root" ]; then
		EMICALLDEV_SYSTEM_DATABASE=`mysqlshow -u${db_username} -p${db_password} -h${db_host}`
		ret_v=$?
		if [ $ret_v -ne 0 ]; then
			echo "mysql main database access failed, return value: " $ret_v
			exit 1
		fi

		if [ -f mysql_init.sh ]; then
			chmod +x mysql_init.sh
			echo "Find mysql_init.sh in current path."
			./mysql_init.sh $db_username $db_password $db_host
			if [ $? -ne 0 ]; then
				echo "mysql main database init failed"
				exit 1
			fi
			if [ ! -z $log_db_host ]; then
				EMICALLDEV_LOG_DATABASE=`mysqlshow -u${db_username} -p${db_password} -h${db_host}`
				ret_v=$?
				if [ $ret_v -ne 0 ]; then
					echo "mysql log database access failed, return value: " $ret_v
					exit 1
				fi
				./mysql_init.sh $log_db_username $log_db_password $log_db_host
				if [ $? -ne 0 ]; then
					echo "mysql log database init failed"
					exit 1
				fi
			fi
		elif [ -f script/mysql_init.sh ]; then
			chmod +x script/mysql_init.sh
			echo "Find mysql_init.sh in script path."
			script/mysql_init.sh $db_username $db_password $db_host
			if [ $? -ne 0 ]; then
				echo "mysql main database init failed"
				exit 1
			fi
			if [ ! -z $log_db_host ]; then
				EMICALLDEV_LOG_DATABASE=`mysqlshow -u${db_username} -p${db_password} -h${db_host}`
				ret_v=$?
				if [ $ret_v -ne 0 ]; then
					echo "mysql log database access failed, return value: " $ret_v
					exit 1
				fi
				script/mysql_init.sh $log_db_username $log_db_password $log_db_host
				if [ $? -ne 0 ]; then
					echo "mysql log database init failed"
					exit 1
				fi
			fi
		else
			echo "Cannot find mysql_init.sh !"
			exit 1
		fi
	else
		echo "EmicallDev Load should be installed under root"
		exit 1
	fi
else
	echo "other linux version"
	exit 1
fi

