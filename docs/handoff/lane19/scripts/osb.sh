#!/bin/bash
# osb.sh NAME SECS VA...: os1.py in the background over several functions, 2 at a time with 2 jobs; results /tmp/os1_VA.log
n=$1; s=$2; shift 2; cd /home/claude/s; echo "$@" | tr ' ' '\n' > /tmp/osb_$n
setsid nohup bash -c 'xargs -P2 -I{} sh -c "python3 os1.py {} 2 '$s' > /tmp/os1_{}.log 2>&1" < /tmp/osb_'$n'; echo done > /tmp/osb_done_'$n > /dev/null 2>&1 &
