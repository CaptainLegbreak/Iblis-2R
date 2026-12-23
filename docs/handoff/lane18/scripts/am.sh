#!/bin/bash
# am.sh VA:file ... : automut on own sources, 2 jobs each, SECS (75), MS (sets)
cd /home/claude/iblis-2r
for p in "$@"; do v=${p%%:*}; f=${p##*:}; k=$v-$(basename $f .cpp)
python3 -c "
import json;json.dump({'va':'$v','base':999,'best':900,'how':'','src':open('work/$v/$f').read()},open('/tmp/s_$k.jsonl','w'));open('/tmp/s_$k.txt','w').write('0x0000000$v\n')"
rm -f /tmp/o_$k.jsonl
(FROM=/tmp/s_$k.jsonl LIM=${LIM:-400} MSET=${MS:-123456789ABCDEFGH} SECS=${SECS_:-70} JOBS=2 timeout 100 python3 contrib/automut.py /tmp/s_$k.txt /tmp/o_$k.jsonl > /tmp/o_$k.log 2>&1) & done; wait
for p in "$@"; do v=${p%%:*}; f=${p##*:}; k=$v-$(basename $f .cpp); python3 -c "
import json
for l in open('/tmp/o_$k.jsonl'):
    r=json.loads(l); print('$k',r['base'],r['best'],r['how'],r['n']); r['src'] and open('work/$v/am_$(basename $f)','w').write(r['src'])"; done
