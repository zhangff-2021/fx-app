#!/bin/sh
#
# backup scrips for diferent reversion
#

CURRENT_INSTALLING_RELEASE=$1
EMICALLDEV_BASE_PATH=/usr/local/EmicallDev
EMICALLDEV_BACKUP_MODULES=`ls -l $EMICALLDEV_BASE_PATH/modules/ | tac | awk '/^d/ {print $NF}'`
EMICALLDEV_BACKUP_VERSION_DIR=`echo $EMICALLDEV_BACKUP_MODULES | cut -f 2 -d ' '`
if [ "$EMICALLDEV_BACKUP_VERSION_DIR"x = "CallPush"x  ]; then
	EMICALLDEV_BACKUP_VERSION_DIR=`echo $EMICALLDEV_BACKUP_MODULES | cut -f 3 -d ' '`
fi

if [ -z $EMICALLDEV_BACKUP_VERSION_DIR ]; then
	echo "There is no version to backup"
elif [ ! -z $CURRENT_INSTALLING_RELEASE -a "$CURRENT_INSTALLING_RELEASE" = "$EMICALLDEV_BACKUP_VERSION_DIR" ]; then
	echo "Current installed version is the same with that will be installed."
else
	echo "Start to backup the version: $EMICALLDEV_BACKUP_VERSION_DIR"
	BACKUP_PATH=$EMICALLDEV_BASE_PATH/backup/$EMICALLDEV_BACKUP_VERSION_DIR
	install -c -d $BACKUP_PATH
	install -c -d $BACKUP_PATH/var
	install -c -d $BACKUP_PATH/var/run

	cd $EMICALLDEV_BASE_PATH
	if [ -d EmicallWeb ]; then
		tar zcf ${EMICALLDEV_BACKUP_VERSION_DIR}.tar.gz lib/ bin/ config/ database/ modules/ EmicallWeb/
	else
		tar zcf ${EMICALLDEV_BACKUP_VERSION_DIR}.tar.gz lib/ bin/ config/ database/ modules/
	fi
	mv ${EMICALLDEV_BACKUP_VERSION_DIR}.tar.gz $BACKUP_PATH
	cd -
    
	install -c -p $EMICALLDEV_BASE_PATH/var/run/* $BACKUP_PATH/var/run
fi

