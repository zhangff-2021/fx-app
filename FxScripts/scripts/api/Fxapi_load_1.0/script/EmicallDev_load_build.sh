#!/bin/sh
#
# created by YangCheng<yangc0321@emicnet.com>
# modified date: 2015/08/25
#
export EMICALLDEV_LOAD_BUILD_ROOT=$HOME/EmicallDev/load_build/v1
EMICALLDEV_LOAD_BASE_PATH=/opt/EmicallDev_sandbox_Load
EMICALLDEV_SVN_BASE_DIR=http://192.168.1.66/svn/EmicallDev/sandbox
EMICALLDEV_LOAD_DISPLAY_NAME=EmicallDev_sandbox-`uname -i`

EMICALLDEV_SVN_XUNFEI_DIR=http://192.168.1.66/svn/namtso/branch/tools/xunfei


version=`lsb_release -i | awk '{print $3}'`
NOTIFY_MAIL_LIST=`cat ${EMICALLDEV_LOAD_BUILD_ROOT}/notify_mailist`
NOTIFY_MAIL_LIST_ALL="$NOTIFY_MAIL_LIST"

ETH_NAME=$1
if [ -z $ETH_NAME ]; then
	if [ $version = Ubuntu ]; then
		ETH_NAME=eth0
	else
		ETH_NAME=enp0s3
	fi
fi
echo "ETH_NAME :" $ETH_NAME
if [ $version = Ubuntu ]; then
	IP_ADDRESS=`/sbin/ifconfig ${ETH_NAME} | grep "inet addr:" | cut -f 2 -d':' | cut -f 1 -d' '`
elif [ $version = CentOS ]; then
	IP_ADDR_LINE=`/sbin/ifconfig ${ETH_NAME} | grep "inet"`
	IP_ADDRESS=`echo ${IP_ADDR_LINE} | grep "inet" | cut -f 2 -d' '`
else
	echo "Un-supported OS version."
	exit 1
fi
echo "IP_ADDRESS :" $IP_ADDRESS
if [ -z $IP_ADDRESS ]; then
	echo "No IP address can be found from" $ETH_NAME
	exit 1
fi

EMICALLDEV_BUILD_VERSION=`uname -i`-`date +%Y%m%d-%H%M%S`
EMICALLDEV_BUILD_DATE=`date +%Y%m%d`

EMICALLDEV_BUILD_SVN_REVISION=`svn info ${EMICALLDEV_SVN_BASE_DIR}/EmicallDev | grep "Last Changed Rev:" | cut -f 4 -d' '`
EMICALLDEV_SVN_DATE=`svn info ${EMICALLDEV_SVN_BASE_DIR}/EmicallDev | grep "Last Changed Date:" | cut -f 4 -d' '`
REVISION_3RD_PARTY=`svn info ${EMICALLDEV_SVN_BASE_DIR}/3rd-Party | grep "Last Changed Rev:" | cut -f 4 -d' '`
if [ ${REVISION_3RD_PARTY} -gt ${EMICALLDEV_BUILD_SVN_REVISION} ]; then
    EMICALLDEV_BUILD_SVN_REVISION=${REVISION_3RD_PARTY}
    EMICALLDEV_SVN_DATE=`svn info ${EMICALLDEV_SVN_BASE_DIR}/3rd-Party | grep "Last Changed Date:" | cut -f 4 -d' '`
fi
REVISION_COMMON=`svn info ${EMICALLDEV_SVN_BASE_DIR}/common | grep "Last Changed Rev:" | cut -f 4 -d' '`
if [ ${REVISION_COMMON} -gt ${EMICALLDEV_BUILD_SVN_REVISION} ]; then
    EMICALLDEV_BUILD_SVN_REVISION=${REVISION_COMMON}
    EMICALLDEV_SVN_DATE=`svn info ${EMICALLDEV_SVN_BASE_DIR}/common | grep "Last Changed Date:" | cut -f 4 -d' '`
fi
REVISION_WEB=`svn info ${EMICALLDEV_SVN_BASE_DIR}/EmicallWeb | grep "Last Changed Rev:" | cut -f 4 -d' '`
if [ ${REVISION_WEB} -gt ${EMICALLDEV_BUILD_SVN_REVISION} ]; then
    EMICALLDEV_BUILD_SVN_REVISION=${REVISION_WEB}
    EMICALLDEV_SVN_DATE=`svn info ${EMICALLDEV_SVN_BASE_DIR}/EmicallWeb | grep "Last Changed Date:" | cut -f 4 -d' '`
fi

EMICALLDEV_SVN_YEAR=`echo ${EMICALLDEV_SVN_DATE} | cut -f 1 -d'-'`
EMICALLDEV_SVN_MONTH=`echo ${EMICALLDEV_SVN_DATE} | cut -f 2 -d'-'`
EMICALLDEV_SVN_DAY=`echo ${EMICALLDEV_SVN_DATE} | cut -f 3 -d'-'`

if [ -z $EMICALLDEV_RELEASE_DATE ]; then
    export EMICALLDEV_RELEASE_DATE=$EMICALLDEV_SVN_YEAR$EMICALLDEV_SVN_MONTH$EMICALLDEV_SVN_DAY
fi

echo "EMICALLDEV revision: ${EMICALLDEV_BUILD_SVN_REVISION}, EMICALLDEV_RELEASE_DATE: ${EMICALLDEV_RELEASE_DATE}"

EMICALLDEV_LOAD_PATH=$EMICALLDEV_LOAD_BASE_PATH/$EMICALLDEV_BUILD_DATE-r$EMICALLDEV_BUILD_SVN_REVISION/
EMICALLDEV_LOAD_IMAGE=$EMICALLDEV_BUILD_VERSION-r$EMICALLDEV_BUILD_SVN_REVISION-v$EMICALLDEV_RELEASE_DATE.tgz

export EMICALLDEV_BUILD_VERSION EMICALLDEV_BUILD_SVN_REVISION EMICALLDEV_BUILD_DATE
export EMICALLDEV_LOAD_PATH
export EMICALLDEV_LOAD_IMAGE

if [ -f ${EMICALLDEV_LOAD_BUILD_ROOT}/EmicallDev_last_succeed_build ]; then
    LAST_REV=`cat ${EMICALLDEV_LOAD_BUILD_ROOT}/EmicallDev_last_succeed_build`
else
    LAST_REV=1
fi

LAST_ERROR_BUILD=`cat ${EMICALLDEV_LOAD_BUILD_ROOT}/EmicallDev_last_error_build`

echo "LAST_REV:" $LAST_REV "; LAST_ERROR_BUILD:" $LAST_ERROR_BUILD
echo "cat ${EMICALLDEV_LOAD_BUILD_ROOT}/EmicallDev_last_error_build"

if [ "$LAST_REV" = "$EMICALLDEV_BUILD_SVN_REVISION" ]; then
    exit 0;
fi

if [ "$LAST_ERROR_BUILD" = "$EMICALLDEV_BUILD_SVN_REVISION" ]; then
    echo "last building failed, please fix it before building again!"
    exit 0;
fi

BUILD_RESULT=1

echo "###############################################################"
echo "-----Start building $EMICALLDEV_BUILD_VERSION-$EMICALLDEV_BUILD_SVN_REVISION ------"
echo "##############################################################"

EMICALLDEV_BUILD_SRC_ROOT=$EMICALLDEV_LOAD_BUILD_ROOT/s$EMICALLDEV_BUILD_SVN_REVISION
BUILD_LOG_ROOT=$EMICALLDEV_LOAD_BUILD_ROOT/build_data_$EMICALLDEV_BUILD_SVN_REVISION.log
CHANGE_LOG_NAME=ChangeLog-r$LAST_REV-to-r${EMICALLDEV_BUILD_SVN_REVISION}.txt
rm -fr $EMICALLDEV_BUILD_SRC_ROOT



cd $EMICALLDEV_LOAD_BUILD_ROOT

svn co ${EMICALLDEV_SVN_XUNFEI_DIR}  $EMICALLDEV_LOAD_BUILD_ROOT/temp >>co.txt
if [ $? -eq 0 ]; then
    mkdir -p s$EMICALLDEV_BUILD_SVN_REVISION
    mv temp/ s$EMICALLDEV_BUILD_SVN_REVISION/xunfei
fi   

svn info ${EMICALLDEV_SVN_BASE_DIR} > co.txt
svn co -r$EMICALLDEV_BUILD_SVN_REVISION ${EMICALLDEV_SVN_BASE_DIR} s$EMICALLDEV_BUILD_SVN_REVISION >> co.txt

if [ $? -eq 0 ]; then
    cd $EMICALLDEV_BUILD_SRC_ROOT
    echo "Executing build_edev.sh ....."
    ./build_edev.sh > $EMICALLDEV_BUILD_SRC_ROOT/build_data.log 2>&1
    BUILD_RESULT=$?
    echo "BUILD_RESULT :" $BUILD_RESULT
    cd ..
    if [ $BUILD_RESULT -eq 0 ]; then
        LOAD_LOCATION="\\\\\\\\${IP_ADDRESS}\\\\EmicallDev_Load\\\\${EMICALLDEV_BUILD_DATE}-r${EMICALLDEV_BUILD_SVN_REVISION}"
        echo "LOAD_LOCATION:" $LOAD_LOCATION
        echo "${EMICALLDEV_BUILD_SVN_REVISION}" > ${EMICALLDEV_LOAD_BUILD_ROOT}/EmicallDev_last_succeed_build
        echo "${EMICALLDEV_LOAD_DISPLAY_NAME} Load: revision-${EMICALLDEV_BUILD_SVN_REVISION} is ready " > temp.txt
        echo "Location:" $LOAD_LOCATION >> temp.txt
        echo "" >> temp.txt
        echo "" >> temp.txt
        echo "------------ChangeLog--------------------" >> temp.txt

        svn log  -r $LAST_REV:$EMICALLDEV_BUILD_SVN_REVISION ${EMICALLDEV_SVN_BASE_DIR}/common >> temp.txt
        svn log  -r $LAST_REV:$EMICALLDEV_BUILD_SVN_REVISION ${EMICALLDEV_SVN_BASE_DIR}/3rd-Party >> temp.txt
        svn log  -r $LAST_REV:$EMICALLDEV_BUILD_SVN_REVISION ${EMICALLDEV_SVN_BASE_DIR}/EmicallDev >> temp.txt
        sed -e 's/$/\r/' temp.txt > temp2.txt
        #/usr/local/emas/mutt/bin/mutt -s "${EMICALLDEV_LOAD_DISPLAY_NAME} Load: revision-${EMICALLDEV_BUILD_SVN_REVISION} is available" $NOTIFY_MAIL_LIST_ALL  < temp2.txt
        cd ${EMICALLDEV_LOAD_BUILD_ROOT}
        cp $EMICALLDEV_BUILD_SRC_ROOT/build_data.log $BUILD_LOG_ROOT
        rm -rf $EMICALLDEV_BUILD_SRC_ROOT
    else
        echo "" > build_error.log
        echo "------------Build log--------------------" >> build_error.log
        tail -n 200 $EMICALLDEV_BUILD_SRC_ROOT/build_data.log >> build_error.log
        #/usr/local/emas/mutt/bin/mutt -s "Failed to build ${EMICALLDEV_LOAD_DISPLAY_NAME}: Revision-$EMICALLDEV_BUILD_SVN_REVISION" $NOTIFY_MAIL_LIST_ALL  < build_error.log
        echo "${EMICALLDEV_BUILD_SVN_REVISION}" >  ${EMICALLDEV_LOAD_BUILD_ROOT}/EmicallDev_last_error_build
    fi
else
    cd -
    echo "svn co error"
    #/usr/local/emas/mutt/bin/mutt -s "Failed to checkout ${EMICALLDEV_LOAD_DISPLAY_NAME}: Revision-$EMICALLDEV_BUILD_SVN_REVISION" $NOTIFY_MAIL_LIST_ALL  < co.txt
fi

