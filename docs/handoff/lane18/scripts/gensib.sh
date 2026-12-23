#!/bin/bash
# usage: gensib.sh VA DTOR MERGE VTABLE  (hex without 0x; template work/140086470)
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l18v
v=$1 dt=$2 mf=$3 vt=$4
python3 tools/claim.py --chat 2r-l18v --mine 2>&1 | grep -q "0x0000000$v" || python3 tools/claim.py --chat 2r-l18v --va 0x$v 2>&1 | head -1 | grep -q "^  0x0000000$v" || { echo "$v claim refused"; exit; }
python3 tools/brief.py 0x$v >/dev/null 2>&1; f=work/$v/candidate.cpp
python3 - ${TEMPLATE:-work/140086470/candidate.cpp} $f $v $dt $mf $vt <<'PY'
import sys
s,d,v,dt,mf,vt=sys.argv[1:]
t=open(s).read()
t=t.replace('140086470',v).replace('1407232F0',dt).replace('0000000140724270','0000000'+mf).replace('14174AF18',vt)
t=t.replace('game quest update messages','protobuf messages')
open(d,'w').write(t)
PY
r=$(python3 tools/match.py --scratch 0x$v 2>&1 | sed -n 2,3p | tr '\n' ' '); echo "$v: $r" | cut -c1-200
case "$r" in EQUAL*) bash /home/claude/scripts/safesub.sh 0x$v 2>&1 | tail -1;; esac
