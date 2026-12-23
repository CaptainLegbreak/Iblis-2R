#!/bin/bash
# au.sh VA src secs workers : fill, search, and when equal write /root/au/VA.ok.cpp
cd /home/claude/l15; mkdir -p /root/au; python3 fillc.py $2 /root/au/$1.t.cpp > /tmp/au_$1.log 2>&1
T=$3 P=${P:-0.012} python3 sp.py $1 /root/au/$1.t.cpp '' $4 >> /tmp/au_$1.log 2>&1
if grep -q "^1.0000" /tmp/au_$1.log; then python3 fin.py $1 /root/au/$1.t.cpp "$(python3 -c "print(eval(open('/tmp/spb_$1').read())[1])")" /root/au/$1.ok.cpp >> /tmp/au_$1.log 2>&1; fi
echo "$1 $(head -1 /tmp/au_$1.log) | $(grep -E '^[01]\.' /tmp/au_$1.log | head -1 | cut -c1-20) -> $(grep -E '^[01]\.' /tmp/au_$1.log | tail -1 | cut -c1-120)" >> /root/au/res.txt
