#!/bin/bash
# vj.sh VA template [max] [ctx]: like v.sh, but short and long jumps differ too
f=$(realpath $2); cd /home/claude/iblis-2r; PYTHONPATH=tools env -u TMPDIR python3 /home/user/s/varyj.py $1 $f ${3:-400} && env -u TMPDIR python3 /home/user/s/dd.py $1 /tmp/iblis_vary/$1.best.cpp ${4:-1}
