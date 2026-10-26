#!/bin/bash

if [[ ! -z ${LOG_DEBUG} ]];then
    echo "Setting freeswitch log debug is ${LOG_DEBUG}"
    sed -i 's/<param name=\"debug\" value=\".*\"\/>/<param name=\"debug\" value=\"'${LOG_DEBUG}'\"\/>/g' /usr/local/freeswitch/conf/sip_profiles/external.xml
    sed -i 's/<param name=\"debug\" value=\".*\"\/>/<param name=\"debug\" value=\"'${LOG_DEBUG}'\"\/>/g' /usr/local/freeswitch/conf/sip_profiles/internal.xml
fi

if [[ ! -z ${LOG_SIP_TRACE} ]];then
    echo "Setting freeswitch sip trace is ${LOG_SIP_TRACE}"
    sed -i 's/<param name=\"sip-trace\" value=\".*\"\/>/<param name=\"sip-trace\" value=\"'${LOG_SIP_TRACE}'\"\/>/g' /usr/local/freeswitch/conf/sip_profiles/external.xml
    sed -i 's/<param name=\"sip-trace\" value=\".*\"\/>/<param name=\"sip-trace\" value=\"'${LOG_SIP_TRACE}'\"\/>/g' /usr/local/freeswitch/conf/sip_profiles/internal.xml
fi

if [[ ! -z ${ODBC_DSN} ]];then
    echo "Setting freeswitch odbc dsn is ${ODBC_DSN}"
    ODBC_DSN_NAME=$(echo ${ODBC_DSN} | cut -d: -f1)
    ODBC_USER=$(echo ${ODBC_DSN}    | cut -d: -f2)
    ODBC_PASS=$(echo ${ODBC_DSN}    | cut -d: -f3)
    # FS switch_core_sqldb.c classifies a DSN as ODBC only if it contains ':' OR starts with literal "odbc://".
    # A bare DSN like "freeswitch" is treated as SQLite db_path -> "no such table: fx_mccp_account".
    # Prefix with "odbc://"; FS' parser strips it before SQLConnect so unixODBC still receives the bare DSN.
    ODBC_DSN_OUT="odbc://${ODBC_DSN_NAME}:${ODBC_USER}:${ODBC_PASS}"
    # FS core (switch.conf.xml core-db-dsn) supports dsn:user:pass in one field
    sed -i 's/<param name="core-db-dsn" value=".*"\/>/<param name="core-db-dsn" value="'${ODBC_DSN}'"\/>/g' /usr/local/freeswitch/conf/autoload_configs/switch.conf.xml
    # db.conf.xml / sip_profiles/{internal,external}.xml -> odbc-dsn value MUST contain colon-separated
    # dsn:user:pass (or odbc://<dsn:user:pass>) so that switch_core_sqldb.c classifies it as ODBC.
    # mod_sofia only reads the odbc-dsn param (not standalone odbc-user/odbc-pass) and parses
    # dsn:user:pass from the value string itself.
    for f in /usr/local/freeswitch/conf/autoload_configs/db.conf.xml \
             /usr/local/freeswitch/conf/sip_profiles/internal.xml \
             /usr/local/freeswitch/conf/sip_profiles/external.xml; do
        if grep -q '<param name="odbc-dsn" value=".*"' "$f"; then
            sed -i 's|<param name="odbc-dsn" value="[^"]*"/>|<param name="odbc-dsn" value="'"${ODBC_DSN_OUT}"'"/>|' "$f"
        else
            # fallback for files without an odbc-dsn block yet (should not occur in our images)
            :
        fi
    done
    # Toggle db-handle-cache: enable if FX_DB_HANDLE_CACHE=true, otherwise leave default
    # FreeSWITCH 1.6.19 + libmyodbc5 has a known race in sofia_glue.c cached handle reuse
    # that segfaults on multi-thread access. Default behavior (FX_DB_HANDLE_CACHE unset)
    # is to add db-handle-cache=false to internal/external profiles to work around it.
    if [[ "${FX_DB_HANDLE_CACHE}" == "true" ]]; then
        echo "FX_DB_HANDLE_CACHE=true -> keeping default cached DB handle behavior"
    else
        echo "FX_DB_HANDLE_CACHE unset/false -> disabling db-handle-cache on sip profiles"
        for f in /usr/local/freeswitch/conf/sip_profiles/internal.xml \
                 /usr/local/freeswitch/conf/sip_profiles/external.xml; do
            if ! grep -q '<param name="db-handle-cache"' "$f"; then
                sed -i '/<param name="odbc-dsn"/a\    <param name="db-handle-cache" value="false"/>' "$f"
            fi
        done
    fi
fi

if [[ ! -z ${PUB_IP} ]];then
    echo "Setting freeswitch pub ip is ${PUB_IP}"
    sed -i 's/\"external_rtp_ip=.*\"/\"external_rtp_ip='${PUB_IP}'\"/g' /usr/local/freeswitch/conf/vars.xml 
    sed -i 's/<domain name=\".*\">/<domain name=\"'${PUB_IP}'\">/g' /usr/local/freeswitch/conf/directory/default.xml
    sed -i 's/<param name=\"ext-rtp-ip\" value=\".*\"\/>/<param name=\"ext-rtp-ip\" value=\"'${PUB_IP}'\"\/>/g' /usr/local/freeswitch/conf/sip_profiles/external.xml
    sed -i 's/<param name=\"rtp-ip\" value=\".*\"\/>/<param name=\"rtp-ip\" value=\"'${PUB_IP}'\"\/>/g' /usr/local/freeswitch/conf/sip_profiles/internal.xml
    sed -i 's/\$\${local_ip_v4}/'${PUB_IP}'/g' /usr/local/freeswitch/conf/sip_profiles/internal.xml
    sed -i 's/\$\${local_ip_v4}/'${PUB_IP}'/g' /usr/local/freeswitch/conf/sip_profiles/external.xml
fi

if [[ ! -z ${INTERNAL_SIP_PORT} ]];then
    echo "Setting freeswitch internal sip port is ${INTERNAL_SIP_PORT}"
    sed -i 's/\"internal_sip_port=.*\"/\"internal_sip_port='${INTERNAL_SIP_PORT}'\"/g' /usr/local/freeswitch/conf/vars.xml
fi

if [[ ! -z ${EXTERNAL_SIP_PORT} ]];then
    echo "Setting freeswitch external sip port is ${EXTERNAL_SIP_PORT}"
    sed -i 's/\"external_sip_port=.*\"/\"external_sip_port='${EXTERNAL_SIP_PORT}'\"/g' /usr/local/freeswitch/conf/vars.xml
fi

if [[ ! -z ${RABBIT_MQ_HOST} ]];then
    echo "Setting freeswitch rabbit mq host is ${RABBIT_MQ_HOST}"
    sed -i 's/<param name=\"hostname\" value=\".*\"\/>/<param name=\"hostname\" value=\"'${RABBIT_MQ_HOST}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
fi

if [[ ! -z ${RABBIT_MQ_USER} ]];then
    echo "Setting freeswitch rabbit mq user is ${RABBIT_MQ_USER}"
    sed -i 's/<param name=\"username\" value=\".*\"\/>/<param name=\"username\" value=\"'${RABBIT_MQ_USER}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
fi

if [[ ! -z ${RABBIT_MQ_PASS} ]];then
    echo "Setting freeswitch rabbit mq pass is ${RABBIT_MQ_PASS}"
    sed -i 's/<param name=\"password\" value=\".*\"\/>/<param name=\"password\" value=\"'${RABBIT_MQ_PASS}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
fi

if [[ ! -z ${RABBIT_MQ_PORT} ]];then
    echo "Setting freeswitch rabbit mq port is ${RABBIT_MQ_PORT}"
    sed -i 's/<param name=\"port\" value=\".*\"\/>/<param name=\"port\" value=\"'${RABBIT_MQ_PORT}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
fi

if [[ ! -z ${FX_DOMAIN_ID} ]];then
    echo "Setting freeswitch domain id is ${FX_DOMAIN_ID}"
    sed -i 's/<param name=\"exchange-name\" value=\"G_CAP_.*\"\/>/<param name=\"exchange-name\" value=\"G_CAP_'${FX_DOMAIN_ID}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"exchange-name\" value=\"G_FSC_.*\"\/>/<param name=\"exchange-name\" value=\"G_FSC_'${FX_DOMAIN_ID}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"queue-name\" value=\"G_FSC_.*\"\/>/<param name=\"queue-name\" value=\"G_FSC_'${FX_DOMAIN_ID}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"binding_key\" value=\"G_FSC_.*\"\/>/<param name=\"binding_key\" value=\"G_FSC_'${FX_DOMAIN_ID}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml 
    sed -i 's/<param name=\"exchange-name\" value=\"S_FSC0_.*\"\/>/<param name=\"exchange-name\" value=\"S_FSC0_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"queue-name\" value=\"S_FSC0_.*\"\/>/<param name=\"queue-name\" value=\"S_FSC0_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"binding_key\" value=\"S_FSC0_.*\"\/>/<param name=\"binding_key\" value=\"S_FSC0_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"exchange-name\" value=\"S_FSC1_.*\"\/>/<param name=\"exchange-name\" value=\"S_FSC1_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"queue-name\" value=\"S_FSC1_.*\"\/>/<param name=\"queue-name\" value=\"S_FSC1_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"binding_key\" value=\"S_FSC1_.*\"\/>/<param name=\"binding_key\" value=\"S_FSC1_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"exchange-name\" value=\"S_FSC2_.*\"\/>/<param name=\"exchange-name\" value=\"S_FSC2_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"queue-name\" value=\"S_FSC2_.*\"\/>/<param name=\"queue-name\" value=\"S_FSC2_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"binding_key\" value=\"S_FSC2_.*\"\/>/<param name=\"binding_key\" value=\"S_FSC2_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"exchange-name\" value=\"S_FSC3_.*\"\/>/<param name=\"exchange-name\" value=\"S_FSC3_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"queue-name\" value=\"S_FSC3_.*\"\/>/<param name=\"queue-name\" value=\"S_FSC3_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
    sed -i 's/<param name=\"binding_key\" value=\"S_FSC3_.*\"\/>/<param name=\"binding_key\" value=\"S_FSC3_'${FX_DOMAIN_ID}'_'${HOSTNAME:5}'\"\/>/g' /usr/local/freeswitch/conf/autoload_configs/amqp.conf.xml
fi

# Disable IPv6 SIP profiles in Docker (host network mode) to prevent port conflicts.
# IPv6 profiles bind [::1] first and block IPv4 profiles from binding the same port.
SIP_PROFILES_DIR=/usr/local/freeswitch/conf/sip_profiles
for f in internal-ipv6.xml external-ipv6.xml; do
    if [ -f "$SIP_PROFILES_DIR/$f" ]; then
        mv "$SIP_PROFILES_DIR/$f" "$SIP_PROFILES_DIR/$f.disabled"
        echo "Disabled IPv6 SIP profile: $f"
    fi
done

# Create MySQL socket symlink for ODBC (mysqld.sock -> mysql.sock)
# The host mounts /var/run/mysqld to /var/lib/mysql, but ODBC expects mysql.sock
if [ -S /var/lib/mysql/mysqld.sock ] && [ ! -e /var/lib/mysql/mysql.sock ]; then
    ln -sf mysqld.sock /var/lib/mysql/mysql.sock
    echo "Created MySQL socket symlink: mysql.sock -> mysqld.sock"
fi

FS_BIN=/usr/local/freeswitch/bin/freeswitch
FS_BASE=/usr/local/freeswitch
FS_OPTS="-conf $FS_BASE/conf -log $FS_BASE/log -run $FS_BASE/run -db $FS_BASE/db -mod $FS_BASE/mod -htdocs $FS_BASE/htdocs -scripts $FS_BASE/scripts -grammar $FS_BASE/grammar -certs $FS_BASE/certs -recordings $FS_BASE/recordings -sounds $FS_BASE/sounds -storage $FS_BASE/var"

$FS_BIN $FS_OPTS -nc

while ((1));do
 sleep 1
 pNum=`ps -ef | grep '[f]reeswitch' | wc -l`
 if [ $pNum -eq 0 ];then
    break
 fi
done

exit 143