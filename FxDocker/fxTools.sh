#!/bin/bash

usage()
{
	# ���뾵��汾
  echo "$0 -a build -m app/api/pbx  "

	# ��װ/�����汾
  echo "$0 -a install -m app/api/pbx -f [tgz]"
  
  # �������� -sm ��������ȫ��ģ�� APP��ccms��acms
  echo "$0 -a start -m app/api/pbx -sm ccms"
  
  # ֹͣ���� -sm ����ֹͣȫ��ģ��
  echo "$0 -a stop -m app/api/pbx -sm ccms" 

  exit
}

set_env()
{
  g_now_date=`date +"%Y-%m-%d %H:%M:%S"`
  export MYSQL_PWD="fxPbx_2019"

  M_ACTION_Build="build"
  M_ACTION_Install="install"
  M_ACTION_Start="start"
  M_ACTION_Stop="stop"
  
  # ��֧��
  M_ACTION_Upgrade="upgrade"
  # ��֧��
  M_ACTION_Rollback="rollback"
 
  g_action=""
  
  M_MODULE_APP="app"
  M_MODULE_API="api"
  M_MODULE_PBX="pbx"
  
  g_module=""
  
  M_CODE_PATH="/root/FxCode"
  M_CODE_PATH_APP="/root/FxCode/APP"
  M_CODE_PATH_API="/root/FxCode/API"
  M_CODE_PATH_PBX="/root/FxCode/PBX"
  
	M_GIT_APP_CODE=""
  M_GIT_API_CODE=""
  M_GIT_PBX_CODE=""
  
  M_INSTALL_PATH="/usr/local/FxDev"
  M_INSTALL_PATH_LOG="/usr/local/FxDev/log"
  M_INSTALL_PATH_COMM="/usr/local/FxDev/comm"
  M_INSTALL_PATH_COMM_API="/usr/local/FxDev/comm/api"
  M_INSTALL_PATH_COMM_NLP="/usr/local/FxDev/comm/nlp"
  M_INSTALL_PATH_RUNSCRIPT="/usr/local/FxDev/runScript"
  
  
}



parse_arg()
{
  while getopts :a:c:df:i:m:v:u:h OPTION;do
    case $OPTION in
    f)
      g_tgz_file=${OPTARG}
      if [ ! -f ${g_tgz_file} ];then
        echo "ERROR:can not found the tgz file: ${g_tgz_file}"
        exit 1
      fi
      if [ "${g_tgz_file##*.}"x != "tgz"x ];then
        echo "ERROR:file ${g_tgz_file} is not tgz file, ${g_tgz_file##*.}"
        exit 1
      fi
    ;;
    a)
      g_action=${OPTARG}
      case ${g_action} in
        ${M_ACTION_Build});&
        ${M_ACTION_Install});&
        ${M_ACTION_Upgrade});&
        ${M_ACTION_Rollback});&
        ${M_ACTION_Start});&
        ${M_ACTION_Stop})

          echo "process action : ${g_action}";;
        ?)
          echo "ERROR: action: ${g_action} is not supported "
          usage
          exit 1;;
      esac
      ;;
    c)
      g_envfile=${OPTARG}
    ;;
    d)
      g_cp_debug_mode=1
    ;;
    i)
      g_cp_index_number=${OPTARG}
    ;;
    m)
      g_module=${OPTARG}
      echo "process module: ${g_module}"
    ;;
    v)
      g_version=${OPTARG}
    ;;
    u)
      g_url_image=${OPTARG}
    ;;
    h)
      g_mysql_root_host=1
    ;;
    ?)
      echo "ERROR:incorrect args: $OPTION"
      usage
      exit 1
    ;;
    esac
  done
  
}

action_build_app()
{
	echo "build app start..."
	
	if [ ! -d $M_CODE_PATH ];then
    echo "mkdir $M_CODE_PATH"
    mkdir $M_CODE_PATH
  fi
  
	if [ ! -d $M_CODE_PATH_APP ];then
    echo "mkdir $M_CODE_PATH_APP"
    mkdir $M_CODE_PATH_APP
    cd $M_CODE_PATH
    git clone $M_GIT_APP_CODE $M_CODE_PATH_APP
  else
    cd $M_CODE_PATH_APP
    git pull
  fi  
  
  cd FxApp/API
  make -f Makefile.Fxapi clean
  rm Fxapi/Fxapi_load_1.0/ -Rf
  chmod 777 BuildFxapi.sh
  ./BuildFxapi.sh Fxapi
  if [ $? -ne 0 ];then
      echo "./BuildFxapi.sh Fxapi failed"
      exit;
  fi
  cd ..
  
  chmod 777 app_docker_build.sh
  ./app_docker_build.sh
  if [ $? -ne 0 ];then
      echo "./app_docker_build.sh failed"
      exit;
  fi
  
  # ���docker config��start��stop  FXCall-APP-Docker-Load-Version-1.1.1-R644-20221216170312.tgz 
  # FXCall-API-Docker-Load-Version-1.1.1-R644-20221216170312.tgz
  # FXCall-PBX-Docker-Load-Version-1.1.1-R644-20221216170312.tgz
  rm app_load -Rf
  mkdir app_load
  cp app_docker_start.sh app_docker_stop.sh app_docker_config app_load
  
  ## ѹ����
  APP_VERSION="1.1.1"
  APP_SVN_REVISION=`git -C $M_CODE_PATH_APP log -1 --format=%h`
  APP_DATE=`date +"%Y%m%d%H%M%S"`
  tar -zcvf FXCall-PBX-Docker-Load-Version-${APP_VERSION}-R${APP_SVN_REVISION}-${APP_DATE}.tgz app_load
  rm app_load -Rf
}

action_build_api()
{
	echo "build api start..."
	
	if [ ! -d $M_CODE_PATH ];then
    echo "mkdir $M_CODE_PATH"
    mkdir $M_CODE_PATH
  fi
  
	if [ ! -d $M_CODE_PATH_API ];then
    echo "mkdir $M_CODE_PATH_API"
    mkdir $M_CODE_PATH_API
    cd $M_CODE_PATH
    git clone $M_GIT_API_CODE $M_CODE_PATH_API
    cd $M_CODE_PATH_API/FxApp/API
    cp 3rd-Party/MakefileAPI.Fxapi 3rd-Party/Makefile.Fxapi -f
    cp common/MakefileAPI.Fxapi common/Makefile.Fxapi -f
    cp Fxapi/MakefileAPI.Fxapi Fxapi/Makefile.Fxapi -f
    cp Fxapi/lib/MakefileAPI.Fxapi Fxapi/lib/Makefile.Fxapi -f
  else
    cd $M_CODE_PATH_API
    git pull
    cd FxApp/API
  fi  
  
  make -f Makefile.Fxapi clean
  rm Fxapi/Fxapi_load_1.0/ -Rf
  chmod 777 BuildFxapi.sh
  ./BuildFxapi.sh Fxapi
  if [ $? -ne 0 ];then
      echo "./BuildFxapi.sh Fxapi failed"
      exit;
  fi
  cd ..	
		
}

action_build_pbx()
{
	echo "build pbx start..."
			
}

action_build()
{
  echo "action build"
  
  case ${g_module} in
      ${M_MODULE_APP})
          action_build_app 
      ;;
      ${M_MODULE_API})
          action_build_api 
      ;;
      ${M_MODULE_PBX})
          action_build_pbx 
      ;;
  esac  
}

action_install_app()
{
	echo "install app start..."
	if [ ! -d $M_INSTALL_PATH ];then
    echo "mkdir $M_INSTALL_PATH"
    mkdir $M_INSTALL_PATH
    mkdir $M_INSTALL_PATH_LOG
    mkdir $M_INSTALL_PATH_COMM
    mkdir $M_INSTALL_PATH_COMM_API
    mkdir $M_INSTALL_PATH_COMM_NLP
    mkdir $M_INSTALL_PATH_RUNSCRIPT
  fi

	rm app_load -Rf
	tar xvf $g_tgz_file

  cp app_load $M_INSTALL_PATH_RUNSCRIPT
	rm app_load -Rf
  rm $g_tgz_file	
  
  echo "install app success." 		
}

action_install_api()
{
	echo "install api start..."
			
}

action_install_pbx()
{
	echo "install pbx start..."
			
}

action_install()
{
  echo "action install"
  
  case ${g_module} in
      ${M_MODULE_APP})
          action_install_app 
      ;;
      ${M_MODULE_API})
          action_install_api 
      ;;
      ${M_MODULE_PBX})
          action_install_pbx 
      ;;
  esac  
}

main()
{
  if [ $# -eq 0 ];then
      usage $0
      exit
  fi
  
  set_env
  
  parse_arg "$@"

  case ${g_action} in
      ${M_ACTION_Build})
          action_build 
      ;;
  case ${g_action} in
      ${M_ACTION_Install})
          action_install 
      ;;
  esac
  exit 0
	
}

main "$@"
