#!/bin/bash
# many.sh LIST OUT : perm.py on each function's best source, 4 at once
export F O=$2 N=${N:-160}; : > $O
one(){ cd /home/claude/iblis-2r/work; mkdir -p $1; if [ -n "$F" ]; then cp $1/$F.cpp $1/pm.cpp; else cp ../queue/attempted/$1/best.cpp $1/pm.cpp 2>/dev/null || exit; fi; timeout 240 python3 /root/s/perm/perm.py $1:$PWD/$1/pm.cpp 2>/dev/null | tail -1 >> $O; }
export -f one; xargs -P ${P:-4} -I{} bash -c "one {}" < $1; echo done >> $O
