#!/bin/bash
sed -i 's/-ncwait//g' /usr/local/freeswitch/bin/start.sh
/usr/local/freeswitch/bin/start.sh &
while true; do sleep 60; done
