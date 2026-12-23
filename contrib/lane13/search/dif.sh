#!/bin/bash
# show the diffs of unharvested hits
cd /home/claude/iblis-2r; for v in $(python3 /root/s/perm/st.py "$@" | grep -oE '^ +14[0-9A-F]{7}'); do python3 /root/s/polish.py $v; b=queue/attempted/$v/best.cpp; [ -f $b ] || b=work/$v/n0.cpp; echo "=== $v $(grep -h "\"$v\"" "$@" | grep -o '"res.*' | cut -c1-90)"; diff <(tr -d '\r' < $b) work/$v/ok.cpp; done
