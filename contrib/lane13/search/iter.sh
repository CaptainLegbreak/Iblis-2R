#!/bin/bash
# iter.sh VA BASE ROUNDS : perm.py again and again from its best (N per round), log in /root/s/iter_VA.out
cd /home/claude/iblis-2r/work/$1; cp $2.cpp it.cpp; : > /root/s/iter_$1.out
for r in $(seq $3); do cp it.cpp pm.cpp; o=$(N=${N:-600} timeout 240 python3 /root/s/perm/perm.py $1:$PWD/pm.cpp 2>/dev/null | tail -1); echo "$r $o" >> /root/s/iter_$1.out; echo "$o" | grep -q "EQUAL\|INCONS" && break; cp permbest.cpp it.cpp; done; echo done >> /root/s/iter_$1.out
