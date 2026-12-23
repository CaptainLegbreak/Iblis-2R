#!/bin/bash
# LOCAL EXPERIMENT ONLY: scratch match with an unreviewed dropped-args table; never for submission
cd /root/t2; export IBLIS_CHAT=2r-l12x TZ=UTC; unset TMPDIR
printf '%s\n' "$@" | xargs -P 4 -I{} sh -c 'timeout 170 python3 tools/match.py 0x{} --scratch > /root/out.{} 2>&1'
for v in "$@"; do echo "== $v"; head -c ${H:-600} /root/out.$v | grep -v "bodies not\|^  data\|^  function\|^(scr"; done
for v in "$@"; do grep -q "^EQUAL" /root/out.$v || python3 /root/od.py $v | cut -c1-150 | head -${N:-0}; done
