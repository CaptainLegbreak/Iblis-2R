#!/bin/bash
# bat.sh NAME LIM f:VA...: runs each definition in turn in the background; output /tmp/b_VA, summary with bres.sh
n=$1; L=$2; shift 2; cd /home/claude/s; echo "$@" > /tmp/bat_$n
for p in "$@"; do rm -f /tmp/b_${p##*:}; done
setsid nohup bash -c 'L='$L'; for p in '"$*"'; do v=${p##*:}; LIM=$L FR=$FR timeout ${TMO:-200} python3 f/${p%%:*}.py $v > /tmp/b_$v.tmp 2>&1; mv /tmp/b_$v.tmp /tmp/b_$v; done; echo done > /tmp/bat_done_'$n > /dev/null 2>&1 &
