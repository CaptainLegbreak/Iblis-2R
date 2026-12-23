#!/bin/bash
# bg.sh out VA=file ... : perm each in turn, N env
o=$1; shift; cd /home/claude/iblis-2r/work
for p in "$@"; do python3 /root/s/perm/perm.py ${p%=*}:$PWD/${p%=*}/${p#*=}.cpp >> $o 2>&1; done; echo done >> $o
