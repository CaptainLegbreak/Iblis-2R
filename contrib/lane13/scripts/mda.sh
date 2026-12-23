#!/bin/bash
# mda.sh ENTRIES VA... : tries the released sources with extra entries
cd /home/claude/iblis-2r; unset TMPDIR; export IBLIS_CHAT=2r-l13k E=$1; shift
one(){ mkdir -p work/$1; [ -f work/$1/${F:-sw}.cpp ] || cp queue/attempted/$1/best.cpp work/$1/sw.cpp; o=$(python3 /root/s/mda.py $E 0x$1 --scratch --src work/$1/${F:-sw}.cpp 2>&1); echo "$1 | $(echo "$o"|sed -n 2p) | $(echo "$o" | grep -E 'differ, first|ours is|marked' | tail -1 | cut -c1-200)"; }
export -f one; printf '%s\n' "$@" | xargs -P4 -I{} bash -c "one {}"
