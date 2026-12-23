#!/bin/bash
# sub.sh VA... : logged match, strict unit-build check, then submit
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l17k
for v in "$@"; do
 env -u TMPDIR python3 tools/match.py 0x$v > /tmp/lm_$v.log 2>&1
 r=$(grep -m1 -oE '^(EQUAL|DIFF|INCONSISTENT|COMPILE|REJECTED)' /tmp/lm_$v.log)
 b=$(python3 -c "import json;d=json.load(open('work/$v/last_compare.json'));print(d.get('build'),d.get('status'))")
 echo "$v $r build=$b"
 if [ "$r" = EQUAL ] && [ "$b" = "unit EQUAL" ] && python3 /mnt/project-files/d2r/lane17/scripts/argcheck.py /tmp/lm_$v.log; then env -u TMPDIR python3 tools/submit.py 0x$v 2>&1 | tail -2; else sed -n 1,12p /tmp/lm_$v.log | cut -c1-500; fi
done
