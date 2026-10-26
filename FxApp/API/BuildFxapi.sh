#!/bin/sh
# notes: build shell for FX Project
#./build.sh Fxapi

#
#  1 ��汾
#  0 �Ӱ汾
#  0 ���
#
FX_API_VERSION=1.0
FX_VERSION=1
FX_SUBVER=0

FX_MINORVER=1
SLOW_DB_VERSION_VALUE=28
FINAL_DB_VERSION_VALUE=1
POST_DB_VERSION_VALUE=4

if [ -z $FX_RELEASE_DATE ]; then
    export FX_RELEASE_DATE=1.0
fi

echo "Version:" $FX_VERSION.$FX_SUBVER.$FX_MINORVER
echo "FX_RELEASE_DATE: " $FX_RELEASE_DATE

FX_BASE_NAME=`basename $PWD`
FX_DIR_NAME=`dirname $PWD`
FX_BASE_DIR_NAME=$1

if [ "$FX_BASE_NAME" = "$FX_BASE_DIR_NAME" ]; then
	cd ..
fi

FX_SOURCE_ROOT=$PWD
echo "FX_SOURCE_ROOT :" $FX_SOURCE_ROOT

export FX_SOURCE_ROOT
export DEFAULT_DATABSE="\"\\\"FXdatabase\\\"\""
export MYSQL_LIB="`mysql_config --libs_r`"
export MYSQL_CFLAGS="`mysql_config --cflags` -DDEFAULT_DATABSE_NAME=$DEFAULT_DATABSE"
#export FX_CFLAGS="-O3 -Werror"
export FX_CFLAGS="-O -g -Werror -Wno-deprecated-declarations"

rm -fr ${FX_SOURCE_ROOT}/${FX_API_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h

if [ -z $FX_BUILD_SVN_REVISION ]; then
    FX_BUILD_SVN_REVISION=`git log -1 --format=%h`
    HAS_MODULES=0
    if [ -d "${FX_BASE_DIR_NAME}/modules" ]; then
        HAS_MODULES=1
    fi
    echo "Generating new ${FX_BASE_DIR_NAME}_version.h ......"
    echo "#ifndef _INCLUDE_FX_VERSION_H__" > ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#define _INCLUDE_FX_VERSION_H__" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#define FX_MAJOR_VERSION  ${FX_VERSION}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#define FX_SUB_VERSION    ${FX_SUBVER}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#define FX_MINOR_VERSION  ${FX_MINORVER}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    if [ ${HAS_MODULES} -eq 0 ]; then
        echo "#define FX_SVN_REVISION   0${FX_BUILD_SVN_REVISION}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    else
        echo "#define FX_SVN_REVISION   ${FX_BUILD_SVN_REVISION}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    fi
    echo "#define FX_RELEASE_DATE   ${FX_RELEASE_DATE}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#endif" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
else
    echo "Generating new ${FX_BASE_DIR_NAME}_version.h ......"
    echo "#ifndef _INCLUDE_FX_VERSION_H__" > ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#define _INCLUDE_FX_VERSION_H__" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#define FX_MAJOR_VERSION  ${FX_VERSION}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#define FX_SUB_VERSION    ${FX_SUBVER}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#define FX_MINOR_VERSION  ${FX_MINORVER}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#define FX_SVN_REVISION   ${FX_BUILD_SVN_REVISION}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#define FX_RELEASE_DATE   ${FX_RELEASE_DATE}" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
    echo "#endif" >> ${FX_BASE_DIR_NAME}/include/${FX_BASE_DIR_NAME}_version.h
fi

FX_INSTALL_NAME=${FX_BASE_DIR_NAME}_load_${FX_VERSION}.${FX_SUBVER}
FX_INSTALL_PATH=$FX_SOURCE_ROOT/$FX_BASE_DIR_NAME/$FX_INSTALL_NAME/
echo "FX_INSTALL_PATH :" $FX_INSTALL_PATH
export FX_INSTALL_PATH
export INSTALL_ROOT=$FX_INSTALL_PATH
rm -fr $FX_INSTALL_PATH
install -c -d $FX_INSTALL_PATH

#check if uuid-dev is installed
OS_RELEASE=`lsb_release -i | awk '{print $3}'`
echo "OS_RELEASE :" $OS_RELEASE
if [ "$OS_RELEASE" == "CentOS" ]; then
	rpm -qa | grep uuid-dev
else
	dpkg -s uuid-dev
fi
if [ $? -ne 0 ]; then
	echo "uuid-dev is not installed yet"
	exit 1
else
	echo "uuid-dev has been installed"
fi
echo "FX_BUILD_SVN_REVISION=$FX_BUILD_SVN_REVISION"
#echo "$FX_VERSION.$FX_SUBVER.$FX_MINORVER.$FX_BUILD_SVN_REVISION" > $FX_INSTALL_PATH$FX_BASE_DIR_NAME_version

make -f Makefile.${FX_BASE_DIR_NAME}
retv=$?
if [ $retv -ne 0 ]; then
	echo "${FX_BASE_DIR_NAME} Project building failed"
	cd $FX_DIR_NAME/$FX_BASE_NAME
	exit $retv
fi

make -f Makefile.${FX_BASE_DIR_NAME} install
retv=$?
if [ $retv -ne 0 ]; then
	echo "${FX_BASE_DIR_NAME}  Project installing failed"
	cd ${FX_BASE_DIR_NAME} /$FX_BASE_NAME
	exit $retv
fi

#cp -fr EmicallWeb $EMICALLDEV_INSTALL_PATH

cd $FX_SOURCE_ROOT/$FX_BASE_DIR_NAME
install -c -d $FX_INSTALL_PATH/script
install -c -p script/* $FX_INSTALL_PATH/script
cp -fr config $FX_INSTALL_PATH
install -c -p script/install.sh $FX_INSTALL_PATH
install -c -p script/rollback.sh $FX_INSTALL_PATH
install -c -p script/mysql_update.sh $FX_INSTALL_PATH
chmod 0775    $FX_INSTALL_PATH/rollback.sh

install -c -d $FX_INSTALL_PATH/database


