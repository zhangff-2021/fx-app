#!/bin/bash
/usr/local/freeswitch/bin/freeswitch -conf /usr/local/freeswitch/conf -log /usr/local/freeswitch/log -run /usr/local/freeswitch/run -db /usr/local/freeswitch/db -mod /usr/local/freeswitch/mod -htdocs /usr/local/freeswitch/htdocs -scripts /usr/local/freeswitch/scripts -grammar /usr/local/freeswitch/grammar -certs /usr/local/freeswitch/certs -recordings /usr/local/freeswitch/recordings -sounds /usr/local/freeswitch/sounds -storage /usr/local/freeswitch/var -nc &
while true; do sleep 60; done
