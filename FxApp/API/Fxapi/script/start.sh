#!/bin/bash
term_handler() {
  kill -SIGTERM $child
  wait "$child"
  exit 143;
}

export APP_HOSTNAME==`hostname`
moduleProcess="${APP_HOSTNAME:1:4}Manager"

/usr/local/FxDev/bin/$moduleProcess &
child="$!"

trap "term_handler" SIGTERM
wait ${child}
