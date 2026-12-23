#!/bin/bash
# argsum.sh VA:idx ... : chkarg + unread writes + inner calls (to depth 5) + spill slot + verified definition, one short block per entry
S=/home/claude/scripts; R=/tmp/boardrepo; RG=(rcx,ecx,cx,cl,ch rdx,edx,dx,dl,dh r8,r8d,r8w,r8b r9,r9d,r9w,r9b)
$S/chkarg.sh "$@" > /dev/null 2>&1
one() { v=${1%%:*}; i=${1##*:}; f=/tmp/chkarg/${v}_$i.txt; RG=(rcx,ecx,cx,cl,ch rdx,edx,dx,dl,dh r8,r8d,r8w,r8b r9,r9d,r9w,r9b); g=${RG[$i]}
 { echo "=== $v arg $i"; grep -E "calls [0-9]+ jmps|with pointers|SET|home-saved" $f | cut -c1-170; grep "writes: " $f | grep -c . | sed 's/^/  sites+xmm lines: /'
 grep -E "^0x.*\['(ch|dh|r8|r9)'" $f | cut -c1-260; python3 -I $S/deadwrite.py $R $v $g | grep -A4 "UNREAD\|OFF THE\|no unread" | cut -c1-170 | head -12
 t=$(grep -E "^0x.*\['(ch|dh|r8|r9)'" $f | grep -oE "call 0x[0-9a-f]+" | awk '{print $2}' | sort -u); for d in 1 2 3 4 5; do n=""; for c in $t; do o=$(python3 -I $S/fwdread.py $R ${c#0x} $g | head -1 | cut -c1-230); echo "   depth $d: $o"; n="$n $(echo "$o" | sed 's/.*calls reached first//' | grep -oE 'call 0x[0-9a-f]+' | awk '{print $2}')"; done; t=$(echo $n | tr ' ' '\n' | sort -u); [ -z "$t" ] && break; done
 python3 -I $S/slotflow.py $v $i | cut -c1-200; } > /tmp/chkarg/sum_${v}_$i.txt 2>&1; }
export -f one; export S R; for a in "$@"; do one $a & while [ $(jobs -r | wc -l) -ge 4 ]; do sleep .1; done; done; wait; for a in "$@"; do cat /tmp/chkarg/sum_${a%%:*}_${a##*:}.txt; done
