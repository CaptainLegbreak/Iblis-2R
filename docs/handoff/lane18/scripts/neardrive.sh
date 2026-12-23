#!/bin/bash
# neardrive.sh FILE: port each "VA TWIN ratio" line; submit EQUAL ones, keep drafts of the rest in exp/near_VA.cpp
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l18v
while read v t r; do
  python3 tools/claim.py --chat 2r-l18v --mine 2>&1 | grep -q '^0 claim' || { echo STOP holding; break; }
  o=$(bash /home/claude/scripts/famport.sh $v $t </dev/null 2>&1)
  case "$o" in *refused*|*"no twin"*) echo "$v skip: ${o:0:60}"; continue;; esac
  res=$(python3 -I /home/claude/scripts/autofix.py $v </dev/null 2>&1 | tail -1)
  echo "$v <- $t $r: ${res:0:220}"
  case "$res" in *" EQUAL |"*) echo "$v $(bash /home/claude/scripts/safesub.sh 0x$v </dev/null | tail -1)";;
    *) cp work/$v/candidate.cpp /home/claude/exp/near_$v.cpp; python3 tools/release.py 0x$v "ported from look-alike $t; differs (draft kept)" </dev/null >/dev/null 2>&1;; esac
  python3 tools/claim.py --chat 2r-l18v --mine 2>&1 | grep -q "0x0000000$v" && python3 tools/release.py 0x$v --untried "held" </dev/null >/dev/null 2>&1
done < $1
echo NEAR DONE
