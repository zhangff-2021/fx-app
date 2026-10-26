#!/bin/bash

if [ $# -ne 0 ];then
  FX_BASEDIR=$1
else
  FX_BASEDIR="/usr/local/FxDev"
fi

export FX_BASEDIR=${FX_BASEDIR}

echo "installing script into ${FX_BASEDIR}/scripts/"
mkdir ${FX_BASEDIR}/scripts -p
if [ $? -ne 0 ];then
  echo "FAIL: mkdir ${FX_BASEDIR}/scripts"
  exit
fi

cp scripts/* ${FX_BASEDIR}/scripts -rf
if [ $? -ne 0 ];then
  echo "FAIL: cp * ${FX_BASEDIR}/scripts"
  exit
fi

cp scripts_version.txt ${FX_BASEDIR}/scripts -rf

chmod 777 ${FX_BASEDIR}/scripts/ -R
if [ $? -ne 0 ];then
  echo "FAIL: chmod 777 ${FX_BASEDIR}/scripts/"
  exit
fi

mkdir ${FX_BASEDIR}/log -p
if [ $? -ne 0 ];then
  echo "FAIL: mkdir ${FX_BASEDIR}/log"
  exit
fi
chmod 777 ${FX_BASEDIR}/log/ -R

mkdir ${FX_BASEDIR}/comm -p
if [ $? -ne 0 ];then
  echo "FAIL: mkdir ${FX_BASEDIR}/comm"
  exit
fi
chmod 777 ${FX_BASEDIR}/comm/ -R

mkdir ${FX_BASEDIR}/comm/api -p
if [ $? -ne 0 ];then
  echo "FAIL: mkdir ${FX_BASEDIR}/comm/api"
  exit
fi
chmod 777 ${FX_BASEDIR}/comm/api/ -R

mkdir ${FX_BASEDIR}/comm/nlp -p
if [ $? -ne 0 ];then
  echo "FAIL: mkdir ${FX_BASEDIR}/comm/nlp"
  exit
fi
chmod 777 ${FX_BASEDIR}/comm/nlp/ -R

echo "install complete"
