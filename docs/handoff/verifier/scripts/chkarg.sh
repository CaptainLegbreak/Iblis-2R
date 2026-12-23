#!/bin/bash
# chkarg.sh VA:idx ... : every register-argument check for each entry, in parallel, into /tmp/chkarg/<VA>_<idx>.txt
S=/home/claude/scripts; R=/tmp/boardrepo; mkdir -p /tmp/chkarg
RG=(rcx,ecx,cx,cl,ch rdx,edx,dx,dl,dh r8,r8d,r8w,r8b r9,r9d,r9w,r9b); 
one() { v=${1%%:*}; i=${1##*:}; o=/tmp/chkarg/${v}_$i.txt
 { echo "=== $v idx $i"; python3 -I $S/refscan.py $v; python3 -I $S/absref.py $R $v; python3 -I $S/jmpsites.py $v; python3 -I $S/sites2.py $R $v:$i; python3 -I $S/homeread.py $R $v:$i
   python3 -I $S/fwdread.py $R $v ${RG[$i]}; python3 -I $S/fwdread.py $R $v xmm$i; echo '-- writes of the register before each site'; python3 -I $S/backwrite.py $R $v ${RG[$i]}; echo "-- xmm$i"; python3 -I $S/backwrite.py $R $v xmm$i | grep -v 'writes: -' ; } > $o 2>&1; }
export -f one; for a in "$@"; do one $a & while [ $(jobs -r | wc -l) -ge 4 ]; do sleep .2; done; done; wait
for a in "$@"; do cut -c1-260 /tmp/chkarg/${a%%:*}_${a##*:}.txt; done
