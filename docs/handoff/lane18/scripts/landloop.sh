#!/bin/bash
while [ ! -f /home/claude/pw/STOPLAND ]; do
  for f in $(ls /home/claude/pw/hits/*.cpp 2>/dev/null); do v=$(basename $f .cpp); grep -q "^$v$" /home/claude/pw/hand.txt 2>/dev/null && continue
    o=$(timeout 500 python3 /home/claude/scripts/land.py $v 2>&1); echo "$o" >> /home/claude/pw/land.log
    echo "$o" | grep -q "submitted" || echo $v >> /home/claude/pw/hand.txt; done; sleep 15; done
