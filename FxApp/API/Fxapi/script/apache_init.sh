#!/bin/sh

version=`lsb_release -i`
value=`echo ${version} | awk '{print $3}'`

if [ $value = Ubuntu ]; then
	echo "ubuntu"
	#check the files if exist
	if [ -f '/etc/php5/apache2/php.ini' ] && [ -f '/etc/apache2/sites-enabled/000-default.conf' ] && \
	   [ -d '/etc/apache2/mods-enabled/' ] && [ -d '/etc/apache2/mods-enabled/' ] && \
	   [ -f '/etc/apache2/sites-available/default-ssl.conf' ] && [ -d '/etc/apache2/sites-enabled/' ] && \
	   [ -f '/usr/sbin/apache2ctl' ] && [ -f '/etc/init.d/apache2' ] && [ -d '/var/www/' ]; then
		echo "apache2 files exist"
	else
		echo "apache2 files not exist, please install apache2 using: sudo apt-get install apache2"
		exit 1
	fi
			
	for flaga in `echo /etc/apache2/mods-available/rewrite*`; do
		if [ -f $flag ]; then
			echo "apache2 files exist"
		else
			echo "apache2 files no exist"
			exit 1
		fi
	done
	for flagb in `echo /etc/apache2/mods-available/ssl*`; do
		if [ -f $j ]; then
			echo "apache2 files exist"
		else
			echo "apache2 files no exist"
			exit 1
		fi
	done			
		
	sed -i 's/;cgi.fix_pathinfo=1/cgi.fix_pathinfo=1/' /etc/php5/apache2/php.ini
	sed -i '/post_max_size =/s/=.*$/= 100M/' /etc/php5/apache2/php.ini
	sed -i '/upload_max_filesize =/s/=.*$/= 50M/' /etc/php5/apache2/php.ini
	CURRENT_PWD=`pwd`
	cd /etc/apache2/mods-enabled/
	ln -sf ../mods-available/rewrite.load rewrite.load
	#cp /etc/apache2/mods-available/rewrite* /etc/apache2/mods-enabled/
	#sed -i 's/AllowOverride None/AllowOverride All/' /etc/apache2/sites-enabled/000-default
	#sed -i 's/Options Indexes FollowSymLinks MultiViews/Options -Indexes FollowSymLinks/' /etc/apache2/sites-enabled/000-default
	#if [ ! -f /etc/apache2/sites-enabled/8080-default ]; then
	#	cp /etc/apache2/sites-enabled/000-default /etc/apache2/sites-enabled/8080-default
	#fi
	#install -c -d /var/8080-www
	#sed -i 's/<VirtualHost \*:80>/<VirtualHost \*:8080>/' /etc/apache2/sites-enabled/8080-default
	#sed -i 's/AllowOverride None/AllowOverride All/' /etc/apache2/sites-enabled/8080-default
	#sed -i 's/Options Indexes FollowSymLinks MultiViews/Options -Indexes FollowSymLinks/' /etc/apache2/sites-enabled/8080-default
	#sed -i 's/var\/www/var\/8080-www/' /etc/apache2/sites-enabled/8080-default
	#if [ -f /usr/local/emas/config/apache2_default_ports.conf ]; then
	#	cp /usr/local/emas/config/apache2_default_ports.conf /etc/apache2/ports.conf
	#	web_port=$1
	#	if [ ! -z $web_port ]; then
	#		echo "NameVirtualHost *:"$web_port >>/etc/apache2/ports.conf
	#		echo "Listen" $web_port >>/etc/apache2/ports.conf
	#	fi
	#else
	#	if grep -q -i 'Listen 8080' /etc/apache2/ports.conf; then
	#		echo "Port 8080 has already been listened to"
	#	else
	#		sed -i 's/NameVirtualHost \*:80/NameVirtualHost \*:8080/' /etc/apache2/ports.conf
	#		sed -i 's/Listen 80/Listen 8080/' /etc/apache2/ports.conf
	#	fi
	#fi					

	
	#for https
	cp -f /usr/local/EmicallDev/config/ssl.conf ../mods-available/ssl.conf
	ln -sf ../mods-available/ssl.load ssl.load
	ln -sf ../mods-available/ssl.conf ssl.conf
	#cp /etc/apache2/mods-available/ssl* /etc/apache2/mods-enabled/
	cd /etc/apache2/sites-enabled/
	ln -sf ../sites-available/default-ssl.conf default-ssl.conf
	#sed -i 's/AllowOverride None/AllowOverride All/' /etc/apache2/sites-enabled/default-ssl
	#sed -i 's/Options Indexes FollowSymLinks MultiViews/Options -Indexes FollowSymLinks/' /etc/apache2/sites-enabled/default-ssl
	#sed -i 's/var\/www/var\/8080-www/' /etc/apache2/sites-enabled/default-ssl

	sudo_www=`cat /etc/sudoers | grep www-data`
	if [ "$sudo_www" = "" ]; then
		chmod u+w /etc/sudoers
		echo "www-data  ALL=NOPASSWD:ALL" >>/etc/sudoers
		chmod u-w /etc/sudoers
	fi

	cd $CURRENT_PWD
	
	#service apache2 restart
	#if [ "$?" -ne "0" ]; then
	#	echo "Failed to restart apache2"
	#	exit 1
	#else
	#	echo "Restart apache2 successfully"
	#fi

else
	echo "other linux version"
	exit 1
fi

exit 0
