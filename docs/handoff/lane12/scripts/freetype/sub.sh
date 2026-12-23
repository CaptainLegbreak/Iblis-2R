#!/bin/bash
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l12x TZ=UTC; unset TMPDIR
ok=""; for v in "$@"; do python3 -c "
import json,sys; r=json.load(open('work/$v/last_compare.json')); sys.exit(0 if r.get('status')=='EQUAL' and r.get('build')=='unit' and not r.get('pgoflag') and not r.get('partial') else 1)" && ok="$ok 0x$v" || echo "NOT SUBMITTED $v"; done
[ -n "$ok" ] && python3 tools/submit.py $ok 2>&1 | tail -9; echo "$ok" | tr ' ' '\n' | grep . >> /root/submitted.txt
