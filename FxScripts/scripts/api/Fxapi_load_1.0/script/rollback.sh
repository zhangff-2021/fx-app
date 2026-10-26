#!/bin/sh
#
# rollback the version
#

db_username=$1
db_host=127.0.0.1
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
	echo $DB_HOST $DB_USER $DB_PASS
	db_username=$DB_USER
	db_password=$DB_PASS
	db_host=$DB_HOST
else
	db_password=$2
	if [ -z $db_password ]; then
		db_password="123456"
	fi
fi

echo "db_host:" $db_host, "db_username:" $db_username, "db_password:" $db_password
version=`lsb_release -i | awk '{print $3}'`

EMICALLDEV_DEV_BASE_PATH=/usr/local/EmicallDev
EMICALLDEV_DEV_CURRENT_PATH=$(pwd)
if [ ! -d $EMICALLDEV_DEV_BASE_PATH/backup/ ]; then
	echo "There is no version backup..."
	exit 1
fi

EMICALLDEV_DEV_ROLLBACK_VERSION=$(ls -l $EMICALLDEV_DEV_BASE_PATH/backup/ | tac | sed -n '1p' | awk '{print $NF}')
echo "EMICALLDEV_DEV_ROLLBACK_VERSION:" $EMICALLDEV_DEV_ROLLBACK_VERSION
if [ -z $EMICALLDEV_DEV_ROLLBACK_VERSION -o "$EMICALLDEV_DEV_ROLLBACK_VERSION" = "0" ]; then
	echo "No version backup, so cannot rollback!"
	exit 1
fi

echo "=====================START rollback==============================="


if [ $version = Ubuntu ]; then
	service EmicDev stop
	service apache2 stop
elif [ $version = CentOS ]; then
	systemctl stop EmicDev
	systemctl stop httpd
else
	echo "Unrecognized OS"
	exit 1
fi

BACKUP_PATH=$EMICALLDEV_DEV_BASE_PATH/backup/$EMICALLDEV_DEV_ROLLBACK_VERSION/
cd $EMICALLDEV_DEV_BASE_PATH

EMICALLDEV_VERSION=`cat $BACKUP_PATH/var/run/EmicallDev_version`
MAINVERSION=`echo $EMICALLDEV_VERSION | cut -f 1 -d'.'`
SUBVERSION=`echo $EMICALLDEV_VERSION | cut -f 2 -d'.'`
MINIVERSION=`echo $EMICALLDEV_VERSION | cut -f 3 -d'.'`
CONFIG_VERSION=$MAINVERSION.$SUBVERSION.$MINIVERSION
echo "CONFIG_VERSION:" $CONFIG_VERSION
echo "USE EmicallDev_system;" > $HOME/.backup_version
echo "update config set configValue='${CONFIG_VERSION}' where configName='version';" >> $HOME/.backup_version
cat $HOME/.backup_version
mysql -u${db_username} -p${db_password} -h${db_host} < $HOME/.backup_version
ret_v=$?
if [ $ret_v -ne 0 ]; then
	echo "Mysql username or password error."
	exit 1
fi

mv -f config/boot.cfg $HOME/boot.cfg.bak
rm -rf bin/ lib/ config/ database/ modules/ EmicallWeb/
install -c -p $BACKUP_PATH/${EMICALLDEV_DEV_ROLLBACK_VERSION}.tar.gz ./
tar zxf ${EMICALLDEV_DEV_ROLLBACK_VERSION}.tar.gz
install -c -p $BACKUP_PATH/var/run/* ./var/run/
mv -f $HOME/boot.cfg.bak config/boot.cfg
rm -f ${EMICALLDEV_DEV_ROLLBACK_VERSION}.tar.gz
if [ $version = Ubuntu ]; then
	install -c -p config/apache2.conf /etc/apache2
	install -c -p bin/EmicDev /etc/init.d
	update-rc.d EmicDev defaults 99 99
elif [ $version = CentOS ]; then
	install -c -p script/EmicDev.service /etc/systemd/system/
	systemctl daemon-reload
	systemctl enable EmicDev
else
	echo "Unrecognized OS"
	exit 1
fi

install -c -p config/ld_EmicallDev.conf /etc/ld.so.conf.d/

cd -
rm -fr $BACKUP_PATH

/sbin/ldconfig

echo "=====================rollback succeed...========================"
echo "=====================END rollback==============================="
