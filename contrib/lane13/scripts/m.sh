#!/bin/bash
# m.sh VA file... : scratch match, 3 lines of problem; D=1: pgodis differing lines with context
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l13k; unset TMPDIR
v=$1; shift
for f in "$@"; do
 out=$(python3 $( [ -n "$T" ] && echo /root/s/mt.py || echo tools/match.py ) 0x$v --scratch --src work/$v/$f.cpp 2>&1)
 echo "$v $f: $(echo "$out" | grep -v 'bodies not\|scratch\|^  data\|^  function' | head -${L:-6} | cut -c1-600)"
 if [ -n "$D" ] && ! echo "$out" | grep -q "^EQUAL"; then python3 /root/s/sd.py $v $f ${C:-1} | head -${N:-80}; fi
done
