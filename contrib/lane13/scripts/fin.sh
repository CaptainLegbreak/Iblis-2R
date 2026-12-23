#!/bin/bash
# fin.sh VA file : prototypes and names from the tree, to w.cpp, plain match
cd /home/claude/iblis-2r; cp work/$1/$2.cpp work/$1/w.cpp; python3 /root/s/protow.py $1 w >/dev/null 2>&1; python3 /root/s/dfl.py work/$1/w.cpp; python3 tools/match.py 0x$1 --scratch --src work/$1/w.cpp | grep -v "bodies not\|^  data\|^  function\|^(scratch" | head -${N:-7} | cut -c1-420
