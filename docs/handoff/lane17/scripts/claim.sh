#!/bin/bash
# claim.sh [claim args]: claim a batch, make briefs in parallel, list them
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l17k
python3 tools/claim.py --chat 2r-l17k "$@" > /tmp/claim.log 2>&1; python3 tools/claim.py --chat 2r-l17k --mine 2>&1 | grep '2r-l17k ' | tee /tmp/mine.txt
[ -s /tmp/mine.txt ] || tail -5 /tmp/claim.log
awk '{print substr($1,10)}' /tmp/mine.txt | xargs -P4 -I{} sh -c 'python3 tools/brief.py 0x{} >/dev/null 2>&1'
