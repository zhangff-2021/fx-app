#!/bin/sh

db_username=$1
if [ -z $db_username ]; then
	db_username="root"
	db_password="123456"
	db_host=127.0.0.1
else
	db_password=$2
	db_host=$3
	if [ -z $db_password ]; then
		db_password="123456"
	fi
	if [ -z $db_host ]; then
		db_host=127.0.0.1
	fi
fi

echo
echo "mysql_init ......"
echo

slow_db_version_value=20
echo "db_host:" $db_host, "db_username:" $db_username, "db_password:" $db_password

version=`lsb_release -i | awk '{print $3}'`

if [ $version = Ubuntu -o $version = CentOS ]; then
	echo "$version"

	mysql --version
	if [ $? -ne 0 ]; then
		echo "mysql not exist, please install mysql-client first"
		exit 1
	else
		echo "mysql exist"
	fi

	#service mysql restart
	EMICALLDEV_SYSTEM_DATABASE=`mysqlshow -u${db_username} -p${db_password} -h${db_host}`
	ret_v=$?
	if [ $ret_v -ne 0 ]; then
		if [ "$db_host" = "127.0.0.1" ]; then
			service mysql restart
			if [ $? -ne 0 ]; then
				echo "Failed to start mysql server, please check whether mysql-server is installed or not"
				exit 1
			else
				echo "Start mysql server successfully !!!"
				sleep 1
			fi
		else
			echo "Remote mysql server is not running"
		fi
	else
		echo "Mysql server is running !!!!!"
		sleep 1
	fi

	EMICALLDEV_SYSTEM_DATABASE=`mysqlshow -u${db_username} -p${db_password} -h${db_host}`
	ret_v=$?
	if [ $ret_v -ne 0 ]; then
		echo "mysql access failed, return value: " $ret_v
		exit 1
	fi
	EMICALLDEV_SYSTEM_DATABASE=`mysqlshow -u${db_username} -p${db_password} -h${db_host} | grep EmicallDev_system | cut -f 2 -d ' '`
	if [ -z "${EMICALLDEV_SYSTEM_DATABASE}" ]; then
		EMICALLDEV_SYSTEM_DATABASE=`mysqlshow -u${db_username} -p${db_password} -h${db_host} | grep emicalldev_system | cut -f 2 -d ' '`
	fi
	echo "EMICALLDEV_SYSTEM_DATABASE:" $EMICALLDEV_SYSTEM_DATABASE
	if [ -z "${EMICALLDEV_SYSTEM_DATABASE}" ]; then
		echo "EmicallDev system database does not exist"
		mysql -u${db_username} -p${db_password} -h${db_host} < database/EmicallDev_system.sql
		if [ $? -eq 0 ]; then
			echo "Create EmicallDev system database successfully"
			cat database/init_value.sql > $HOME/.mysql_init_value
			cat database/set_db_version.sql >> $HOME/.mysql_init_value
			echo "insert into config (configName, configValue) values ('slow_db_version', '${slow_db_version_value}') on duplicate key update configValue=values(configValue);" >> $HOME/.mysql_init_value
			mysql -u${db_username} -p${db_password} -h${db_host} < $HOME/.mysql_init_value
		else
			echo "Failed to create EmicallDev system database !!!!!!!!"
			echo "########### Please drop database ${EMICALLDEV_SYSTEM_DATABASE} if it is partly created.###########"
			exit 1
		fi
	else
		echo "EmicallDev system database exists"
	fi

	mysql -u${db_username} -p${db_password} -h${db_host} < database/EmicallDev_trigger.sql

	DB_VERSION_RESULT=`mysql -u${db_username} -p${db_password} -h${db_host} < database/get_db_version.sql`
	if [ -z "${DB_VERSION_RESULT}" ]; then
		echo "No DB_VERSION_RESULT found from config-db_version, so get it from config-version."
		DB_VERSION_RESULT=`mysql -u${db_username} -p${db_password} -h${db_host} < database/get_version.sql`
	fi
	if [ -z "${DB_VERSION_RESULT}" ]; then
		CURRENT_DB_VERSION=0.0.0
	else
		echo "DB_VERSION_RESULT:" $DB_VERSION_RESULT
		CURRENT_DB_VERSION=`echo ${DB_VERSION_RESULT} | cut -f 2 -d ' '`
	fi

	SLOW_DB_VERSION_RESULT=`mysql -u${db_username} -p${db_password} -h${db_host} < database/get_slow_db_version.sql`
	if [ -z "${SLOW_DB_VERSION_RESULT}" ]; then
		CURRENT_SLOW_DB_VERSION=0
	else
		CURRENT_SLOW_DB_VERSION=`echo ${SLOW_DB_VERSION_RESULT} | cut -f 2 -d ' '`
	fi

	echo "CURRENT_SLOW_DB_VERSION: " $CURRENT_SLOW_DB_VERSION

	C_MAIN_VERSION=`echo ${CURRENT_DB_VERSION} | cut -f 1 -d '.'`
	C_SUB_VERSION=`echo ${CURRENT_DB_VERSION} | cut -f 2 -d '.'`
	C_MINOR_VERSION=`echo ${CURRENT_DB_VERSION} | cut -f 3 -d '.'`
	if [ "$C_MAIN_VERSION" -ge 0 ] 2>/dev/null ; then
		echo "C_MAIN_VERSION:" $C_MAIN_VERSION
	else
		C_MAIN_VERSION=0
	fi
	if [ "$C_SUB_VERSION" -ge 0 ] 2>/dev/null ; then
		echo "C_SUB_VERSION:" $C_SUB_VERSION
	else
		C_SUB_VERSION=0
	fi
	if [ "$C_MINOR_VERSION" -ge 0 ] 2>/dev/null ; then
		echo "C_MINOR_VERSION:" $C_MINOR_VERSION
	else
		C_MINOR_VERSION=0
	fi
	CURRENT_DB_VERSION=$C_MAIN_VERSION.$C_SUB_VERSION.$C_MINOR_VERSION
	SHOULD_UPGRADE=0
	offset=1
	echo "USE EmicallDev_system;" > $HOME/.EmicallDevDbUpgrade
	while read line
	do
		a=`echo ${line} | cut -f 1 -d '['`
		if [ -z "$a" ]; then
			if [ $SHOULD_UPGRADE -ne 0 ]; then
				if [ ! -z "${UPGRADE_VERSION}"  ]; then
					offset=$(($offset+1))
					echo "("$offset")" ": " "insert into config (configName, configValue) values ('db_version', '$UPGRADE_VERSION') on duplicate key update configValue=values(configValue);"
					echo "insert into config (configName, configValue) values ('db_version', '$UPGRADE_VERSION') on duplicate key update configValue=values(configValue);" >> $HOME/.EmicallDevDbUpgrade
				fi
			fi
			echo $line
			VERSION_STR=`echo ${line} | cut -f 2 -d '['`
			UPGRADE_VERSION=`echo ${VERSION_STR} | cut -f 1 -d ']'`
			if [ ! -z "${UPGRADE_VERSION}" ]; then
				if [ $SHOULD_UPGRADE -eq 0 ]; then
					MAIN_VERSION=`echo ${UPGRADE_VERSION} | cut -f 1 -d '.'`
					SUB_VERSION=`echo ${UPGRADE_VERSION} | cut -f 2 -d '.'`
					MINOR_VERSION=`echo ${UPGRADE_VERSION} | cut -f 3 -d '.'`
					if [ $MAIN_VERSION -lt $C_MAIN_VERSION ]; then
						continue
					elif [ $MAIN_VERSION -eq $C_MAIN_VERSION ]; then
						if [ $SUB_VERSION -lt $C_SUB_VERSION ]; then
							continue
						elif [ $SUB_VERSION -eq $C_SUB_VERSION ]; then
							if [ $MINOR_VERSION -le $C_MINOR_VERSION ]; then
								continue
							fi
						fi
					fi
					echo "First upgrade database version: " $UPGRADE_VERSION
					if [ $SHOULD_UPGRADE -eq 0 ]; then
						SHOULD_UPGRADE=1
						echo "("$offset")" ":  USE EmicallDev_system;"
					fi
				else
					echo "Database version should be upgraded: " $UPGRADE_VERSION
				fi
			fi
		else
			if [ $SHOULD_UPGRADE -ne 0 ]; then
				echo $line >> $HOME/.EmicallDevDbUpgrade
				offset=$(($offset+1))
				echo "("$offset")" ": " $line
			fi
		fi
	done < database/EmicallDev_upgrade.sql

	#cat database/init_value.sql
	#cat database/init_value.sql >> $HOME/.EmicallDevDbUpgrade
	if [ $SHOULD_UPGRADE -ne 0 ]; then
		cat database/set_db_version.sql
		cat database/set_db_version.sql >> $HOME/.EmicallDevDbUpgrade
	fi

	SLOW_SHOULD_UPGRADE=0
	SLOW_UPGRADE_VERSION=
	while read line
	do
		a=`echo ${line} | cut -f 1 -d '['`
		if [ -z "$a" ]; then
			if [ $SLOW_SHOULD_UPGRADE -ne 0 ]; then
				if [ ! -z "${SLOW_UPGRADE_VERSION}"  ]; then
					offset=$(($offset+1))
					echo "("$offset")" ": " "insert into config (configName, configValue) values ('slow_db_version', '$SLOW_UPGRADE_VERSION') on duplicate key update configValue=values(configValue);"
					echo "insert into config (configName, configValue) values ('slow_db_version', '$SLOW_UPGRADE_VERSION') on duplicate key update configValue=values(configValue);" >> $HOME/.EmicallDevDbUpgrade
				fi
			fi
			echo $line
			SLOW_VERSION_STR=`echo ${line} | cut -f 2 -d '['`
			SLOW_UPGRADE_VERSION=`echo ${SLOW_VERSION_STR} | cut -f 1 -d ']'`
			if [ ! -z "${SLOW_UPGRADE_VERSION}" ]; then
				if [ $SLOW_SHOULD_UPGRADE -eq 0 ]; then
					if [ $SLOW_UPGRADE_VERSION -le $CURRENT_SLOW_DB_VERSION ]; then
						continue;
					fi
					echo "First slow upgrade version: " $SLOW_UPGRADE_VERSION
					if [ $SLOW_SHOULD_UPGRADE -eq 0 ]; then
						SLOW_SHOULD_UPGRADE=1
						if [ $SHOULD_UPGRADE -eq 0 ]; then
							echo "("$offset")" ":  USE EmicallDev_system;"
						fi
					fi
				fi
			fi
		else
			if [ $SLOW_SHOULD_UPGRADE -ne 0 ]; then
				echo $line >> $HOME/.EmicallDevDbUpgrade
				offset=$(($offset+1))
				echo "("$offset")" ": " $line
			fi
		fi
	done < database/EmicallDev_slow_upgrade.sql

	if [ $SLOW_SHOULD_UPGRADE -ne 0 ]; then
		if [ ! -z "${SLOW_UPGRADE_VERSION}"  ]; then
			offset=$(($offset+1))
			echo "("$offset")" ": " "insert into config (configName, configValue) values ('slow_db_version', '$SLOW_UPGRADE_VERSION') on duplicate key update configValue=values(configValue);"
			echo "insert into config (configName, configValue) values ('slow_db_version', '$SLOW_UPGRADE_VERSION') on duplicate key update configValue=values(configValue);" >> $HOME/.EmicallDevDbUpgrade
		fi
	fi

	mysql -u${db_username} -p${db_password} -h${db_host} < $HOME/.EmicallDevDbUpgrade
	ret_v=$?
	if [ $ret_v -ne 0 ]; then
		echo "mysql upgrade failed, return value: " $ret_v
		exit 1
	fi

	echo ""
else
	echo "other linux version"
	exit 1
fi

exit 0
