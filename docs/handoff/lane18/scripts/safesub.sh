#!/bin/bash
# safesub.sh VA...: submit only if EQUAL in the plain unit build (not the link-time fallback), with and without build/ltcg_proved_args.json and no tlssched reorder
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l18v; git pull -q
for v in "$@"; do
  mv build/ltcg_proved_args.json /tmp/proved.json
  a=$(timeout 250 python3 tools/match.py $v --scratch 2>&1)
  mv /tmp/proved.json build/ltcg_proved_args.json
  ra=$(echo "$a"|sed -n 2p); tls=$(echo "$a"|grep -c "TLS read put in the image's order")
  out=$(timeout 250 python3 tools/match.py $v 2>&1); r=$(echo "$out"|sed -n 1p)
  if echo "$a$out" | grep -q "compiled as retail was\|\"build\": \"ltcg\"\|temporaries' flag"; then echo "$v HOLD link-time fallback or pgoflag"; continue; fi
  if [ "$r" = EQUAL ] && [ "$ra" = EQUAL ]; then echo "$v $(timeout 250 python3 tools/submit.py $v 2>&1|tail -1)"; else echo "$v HOLD logged=$r noproved=$ra tls=$tls"; fi
done
