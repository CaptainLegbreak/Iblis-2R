cd /home/claude/iblis-2r
for v in "$@"; do f=$PWD/queue/attempted/$v/best.cpp; [ -f $f ] || f=$PWD/work/$v/n1.cpp; echo "=== $v $(basename $f)"; python3 /home/claude/scripts/mt.py diff $v $f 2>&1 | tail -n +3 | head -${N:-34}; done
