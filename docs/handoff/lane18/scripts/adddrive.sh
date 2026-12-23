#!/bin/bash
# adddrive.sh MINRATIO: port open AddDesc functions from their closest verified twins (exp/addpick.txt)
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l18v; min=$1
while read v n rest; do
  [ -z "$rest" ] && continue
  python3 tools/claim.py --chat 2r-l18v --mine 2>&1 | grep -q '^0 claim' || { echo "STOP: still holding a claim"; break; }
  done=0
  for p in $rest; do
    t=${p%%:*}; r=${p##*:}
    awk -v r=$r -v m=$min 'BEGIN{exit !(r>=m)}' || continue
    [ "$t" = "$v" ] && continue
    o=$(bash /home/claude/scripts/famport.sh $v $t </dev/null 2>&1)
    case "$o" in *"claim refused"*) echo "$v claim refused"; done=2; break;; esac
    python3 -I /home/claude/scripts/addfix.py $v </dev/null >/dev/null 2>&1
    res=$(python3 -I /home/claude/scripts/autofix.py $v </dev/null 2>&1 | tail -1)
    echo "$v <- $t $r: ${res:0:200}"
    case "$res" in *" EQUAL |"*) echo "$v $(bash /home/claude/scripts/safesub.sh 0x$v </dev/null | tail -1)"; done=1; break;; esac
    cp work/$v/candidate.cpp /home/claude/exp/add_${v}_$t.cpp
  done
  if [ $done = 0 ] && python3 tools/claim.py --chat 2r-l18v --mine 2>&1 | grep -q "0x0000000$v"; then python3 tools/release.py 0x$v "AddDesc ported from closest verified twins; still differs" </dev/null >/dev/null 2>&1; fi
  python3 tools/claim.py --chat 2r-l18v --mine 2>&1 | grep -q "0x0000000$v" && python3 tools/release.py 0x$v --untried "held" </dev/null >/dev/null 2>&1
done < /home/claude/exp/addpick.txt
echo DRIVE DONE
