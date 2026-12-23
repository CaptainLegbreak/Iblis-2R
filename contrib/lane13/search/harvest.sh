#!/bin/bash
# harvest.sh JSONL... : claim + logged match + submit every solved EQUAL function, 7 at a time
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l13k
I=$(python3 /root/s/perm/st.py "$@" | awk '$4=="INCONSISTENT"{print $1}'); touch /root/s/incok.jsonl /root/s/inctried.txt; I=$(for x in $I; do grep -q $x /root/s/inctried.txt || echo $x; done); [ -n "$I" ] && python3 /root/s/incfix.py $I | grep -v '^$' | cut -c1-600 && echo $I >> /root/s/inctried.txt
set -- "$@" /root/s/incok.jsonl
V=($(python3 - "$@" <<'P'
import json,sys,os
s=set()
for f in sys.argv[1:]:
    for l in open(f):
        r=json.loads(l)
        if (r.get('res') or '').startswith('EQUAL') and not any(os.path.isdir('queue/%s/%s'%(q,r['va'])) for q in('submitted','matched')) and not os.path.exists('queue/claimed/%s.json'%r['va']) and r['va'] not in open('/root/s/hold.txt').read(): s.add(r['va'])
print(' '.join(sorted(s)))
P
))
echo "${#V[@]} to harvest"
python3 /root/s/polish.py ${V[@]}
i=0; while [ $i -lt ${#V[@]} ]; do /root/s/cyc.sh ok ${V[@]:$i:7} | grep -v '^  0x\|EQUAL unit\|^claimed'; i=$((i+7)); done
python3 tools/claim.py --mine --chat 2r-l13k | head
