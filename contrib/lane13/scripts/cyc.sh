#!/bin/bash
# cyc.sh file VA... : claim, logged match, submit; what isn't EQUAL is listed
f=$1; shift; /root/s/claim.sh "$@"
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l13k; mine=$(python3 tools/claim.py --mine --chat 2r-l13k)
go=(); for v in "$@"; do if echo "$mine" | grep -q $v; then go+=($v); else echo "NOT MINE $v"; fi; done
printf '%s\n' ${go[@]} | xargs -P4 -I{} /root/s/sub.sh {}=$f
/root/s/submit.sh ${go[@]}
