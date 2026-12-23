#!/bin/bash
# swall.sh : every released function's best source against the tools as they are now; what isn't DIFF goes to /root/s/swall.txt
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l13k; unset TMPDIR
one(){ v=$1; [ -f queue/attempted/$v/best.cpp ] || exit; ls queue/submitted/*$v* queue/matched/*$v* >/dev/null 2>&1 && exit
 mkdir -p work/$v; cp queue/attempted/$v/best.cpp work/$v/sw.cpp; o=$(timeout 60 python3 tools/match.py 0x$v --scratch --src work/$v/sw.cpp 2>&1 | grep -E '^(EQUAL|INCONSISTENT)|NOT REVIEWED' | cut -c1-200 | tr '\n' ' '); [ -n "$o" ] && echo "$v $o" >> /root/s/swall.txt; }
export -f one; : > /root/s/swall.txt
ls queue/attempted | xargs -P 6 -I{} bash -c 'one {}'; echo done >> /root/s/swall.txt
