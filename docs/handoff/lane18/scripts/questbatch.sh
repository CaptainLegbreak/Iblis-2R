#!/bin/bash
cd /home/claude/iblis-2r
for VA in "$@"; do
  full=$(printf '%016X' 0x$VA); w=$(echo $full | sed 's/^0*//'); b=work/$w/BRIEF.md
  [ -f $b ] || python3 tools/brief.py 0x$full >/dev/null 2>&1
  b0=$(grep -oP 'movzx eax, byte ptr \[rcx \+ 0x\K[0-9a-f]+' $b | head -1)
  b1=$(grep -oP 'movzx eax, byte ptr \[rcx \+ 0x\K[0-9a-f]+' $b | sed -n 2p)
  id=$(grep -oP 'mov edx, 0x\K[0-9a-f]+' $b | head -1)
  if [ -z "$b0" ] || [ -z "$id" ] || ! grep -q 'test al, 2' $b || ! grep -q 'sub_000000014036BB80' $b; then echo "$full OTHER"; continue; fi
  q=$((0x$b0 / 2)); B=$(printf '%X' 0x$b1)
  /home/claude/scripts/mkquest.sh $full $q $((0x$id)) $B > work/$w/candidate.cpp
  r=$(python3 tools/match.py 0x$full 2>&1 | grep -E "^EQUAL|^DIFF|^INCONSISTENT" | head -1)
  if [ "$r" = "EQUAL" ]; then python3 tools/submit.py 0x$full >/dev/null 2>&1 && echo "$full SUBMITTED q$q id$((0x$id))"; else echo "$full $r"; fi
done
