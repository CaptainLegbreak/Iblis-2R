#!/bin/bash
# mini.sh VA VA ... : with the loop stopped, judge and record just these at once (struct header left for the next full batch)
pgrep -f '^/bin/bash /home/claude/scripts/verify_loop.sh' > /dev/null && { echo 'loop is running'; exit 1; }
cd /home/claude/iblis-2r; rm -rf .git/iblis.lock .git/index.lock; git reset -q --hard HEAD; git clean -fdq queue; rm -f build/.member_probes.json.[pcwxyz]*; git fetch -q origin main; git reset -q --hard origin/main
git ls-tree -r HEAD tools Source/Include Source/Proto build/config.json build/toolchain.sha256 build/library_functions.json | grep -v 'Source/Include/D2R/Structs.h' | diff /home/claude/reviewed_guard.txt - | grep '^>' && { echo 'REVIEW FIRST'; exit 1; }
unset TMPDIR; cd /tmp; ONLY="$*" timeout 110 python3 -I /home/claude/scripts/verify_safe_hold.py /home/claude/iblis-2r --jobs 4 --limit 20 --accept-shared-changes --skip-headers > /home/claude/mini.log 2>&1
grep -vE "^CONFLICT|probe did" /home/claude/mini.log | tail -10 | cut -c1-220
