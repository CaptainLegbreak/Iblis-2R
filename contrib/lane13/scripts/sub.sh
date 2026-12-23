#!/bin/bash
# sub.sh VA=file ... : copy, logged match, check build unit; prints; S=1 also submits
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l13k; unset TMPDIR
for p in "$@"; do v=${p%%=*}; f=${p#*=}
 [ "$f" != candidate ] && cp work/$v/$f.cpp work/$v/candidate.cpp
 out=$(python3 tools/match.py 0x$v 2>&1); st=$(echo "$out" | head -1)
 b=$(python3 -c "import json;r=json.load(open('work/$v/last_compare.json'));print(r.get('status'),r.get('build'),'LTCG',r.get('ltcg'),'PGO',[str(x)[:80] for x in r.get('pgo') or []],'HOME',r.get('homeslot'))" 2>&1)
 echo "$v | $st | $b"
 if ! echo "$st" | grep -q '^EQUAL'; then echo "$out" | head -3 | cut -c1-250; fi
done
