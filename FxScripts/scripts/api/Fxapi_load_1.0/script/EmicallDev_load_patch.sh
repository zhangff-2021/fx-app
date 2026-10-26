#!/bin/sh
#
# created by YangCheng<yangc0321@emicnet.com>
# modified date: 2016/01/28
#
EMICALLDEV_RELEASE_DATE=$1

if [ -z $EMICALLDEV_RELEASE_DATE ]; then
    echo "Usage: ./EmicallDev_load_patch.sh <release date>"
    exit 1
fi

export EMICALLDEV_RELEASE_DATE
./EmicallDev_load_build.sh
