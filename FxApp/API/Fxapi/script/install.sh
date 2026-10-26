#!/bin/sh


fxDevLog()
{
  echo $1
  #echo $1 >> $LOG_FILENAME
}

db_username=$1
db_host=127.0.0.1
log_db_host=
if [ -z $db_username ]; then
	db_username="root"
	db_password="123456"
elif [ "$db_username" = "-c" ]; then
	config_file=$2
	if [ -z $config_file ]; then
		fxDevLog "plase input config file name"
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
			fxDevLog "Log database is the same with main database."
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
FXDEV_BASE_PATH=/usr/local/FxDev
FXDEV_CURRENT_PATH=`pwd`
PHP5_EXTENSION_DIR=`php-config --extension-dir`

if [ $version = Ubuntu -o $version = CentOS ]; then
	fxDevLog $version
	if [ "$USER" = "root" ]; then
		if [ "$version" = "CentOS" ]; then
			groupadd www-data
			useradd --shell /sbin/nologin -g www-data www-data
		fi

		if [ $version = Ubuntu ]; then
			service FxDev stop
			service apache2 stop
		elif [ $version = CentOS ]; then
			systemctl stop FxDev
			systemctl stop httpd
		else
			fxDevLog "Unrecognized OS"
			exit 1
		fi

		install -c -d $FXDEV_BASE_PATH
		install -c -d $FXDEV_BASE_PATH/bin
		install -c -d $FXDEV_BASE_PATH/lib
		install -c -d $FXDEV_BASE_PATH/config
		install -c -d $FXDEV_BASE_PATH/database
		install -c -d $FXDEV_BASE_PATH/var
		install -c -d $FXDEV_BASE_PATH/var/run
		install -c -d $FXDEV_BASE_PATH/var/log
		install -c -d $FXDEV_BASE_PATH/comm
		install -c -d $FXDEV_BASE_PATH/comm/nlp
		install -c -d $FXDEV_BASE_PATH/comm/api
		install -c -d $FXDEV_BASE_PATH/modules
		install -c -d $FXDEV_BASE_PATH/www

		chmod 1777 $FXDEV_BASE_PATH/comm
		chmod 1777 $FXDEV_BASE_PATH/comm/nlp
		chmod 1777 $FXDEV_BASE_PATH/comm/api
		
		if [ $version = Ubuntu ]; then
			install -c -d /usr/lib/php5
			cp -fr usr/lib/php5/* /usr/lib/php5
		elif [ $version = CentOS ]; then
			install -c -d /usr/lib64/php/modules/
			cp -fr /usr/lib64/php/modules/* /usr/lib64/php/modules/
		else
			fxDevLog "Unrecognize OS"
			exit 1
		fi
		
		install -c -p bin/* $FXDEV_BASE_PATH/bin/
		install -c -p lib/libjson-c.so.2.0.1 $FXDEV_BASE_PATH/lib
		install -c -p lib/libzlog.so.1.1 $FXDEV_BASE_PATH/lib
		cd $FXDEV_BASE_PATH/lib
		ln -sf libjson-c.so.2.0.1 libjson-c.so.2
		ln -sf libjson-c.so.2.0.1 libjson-c.so
		ln -sf libzlog.so.1.1 libzlog.so.1
		ln -sf libzlog.so.1 libzlog.so
		cd $FXDEV_CURRENT_PATH
		if [ $version = Ubuntu ]; then
			install -c -p script/apache_init.sh $FXDEV_BASE_PATH/bin/
		else
			install -c -p config/httpd.conf /etc/httpd/conf/
		fi
		install -c -p script/backup.sh $FXDEV_BASE_PATH/bin/
		install -c -p script/FxDev $FXDEV_BASE_PATH/bin/
		install -c -p script/FxDev.service $FXDEV_BASE_PATH/bin/
		install -c -p script/mysql_init.sh $FXDEV_BASE_PATH/bin/
		install -c -p script/mysql_update.sh $FXDEV_BASE_PATH/bin/
		install -c -p script/rollback.sh $FXDEV_BASE_PATH/bin/
		install -c -p config/apache2.conf $FXDEV_BASE_PATH/config/
		#if [ ! -f $FXDEV_BASE_PATH/config/boot.cfg ]; then
			install -c -p config/boot.cfg $FXDEV_BASE_PATH/config/
		#fi
		install -c -p config/FxDev_log.conf $FXDEV_BASE_PATH/config/
		install -c -p config/ld_FxDev.conf $FXDEV_BASE_PATH/config/
		install -c -p config/ssl.conf $FXDEV_BASE_PATH/config/
		install -c -p FxDev_version $FXDEV_BASE_PATH/var/run
		install -c -p database/*.sql $FXDEV_BASE_PATH/database
		cp -fr modules/* $FXDEV_BASE_PATH/modules
		if [ $version = Ubuntu ]; then
			install -c -p config/apache2.conf /etc/apache2
		fi

		chmod 0777 $FXDEV_BASE_PATH/config/FxDev_log.conf
		if [ ! -f $FXDEV_BASE_PATH/var/log/sys.log ]; then
			echo "" > $FXDEV_BASE_PATH/var/log/sys.log
		fi
		if [ ! -f $FXDEV_BASE_PATH/var/log/sys.debug.log ]; then
			echo "" > $FXDEV_BASE_PATH/var/log/sys.debug.log
		fi

		install -c -p config/sysctl.conf /etc/sysctl.conf
		sysctl -p

		if [ $version = Ubuntu ]; then
			install -c -p script/FxDev /etc/init.d
			update-rc.d FxDev defaults 99 99
		elif [ $version = CentOS ]; then
			# CentOs >= 7.0
			install -c -p script/FxDev.service /etc/systemd/system/
			systemctl daemon-reload
			systemctl enable FxDev
		else
			fxDevLog "Unrecognized OS"
			exit 1
		fi
		
		install -c -p config/ld_FxDev.conf /etc/ld.so.conf.d/
		/sbin/ldconfig
		
		fxDevLog "FxDev install success"
	else
		fxDevLog "FxDev Load should be installed under root"
		exit 1
	fi
else
	fxDevLog "other linux version"
	exit 1
fi

