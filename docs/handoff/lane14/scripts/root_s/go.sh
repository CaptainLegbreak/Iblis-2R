#!/bin/bash
# go.sh VA...: tidy, claim (7 at most), logged match, submit
cd /home/claude/iblis-2r
for v in "$@"; do echo "tidy $v $(tidy $v | tail -1 | cut -c1-140)"; done
git pull -q --rebase --autostash 2>/dev/null
python3 tools/claim.py --chat 2r-l14a --va $(printf '0x%s ' "$@") 2>&1 | grep -i "claimed\|refus\|error\|already\|holds" | cut -c1-200
for v in "$@"; do fin $v | tail -1 | cut -c1-60; done
/root/s/submit.sh "$@" | tail -2
