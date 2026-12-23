#!/bin/bash
# restart.sh : clean the loop clone, bring it to main, stop if a guarded file changed since my last review, else start the loop
pgrep -f "bash /home/claude/scripts/verify_loop.sh" >/dev/null && { echo "A LOOP IS STILL RUNNING: it takes the accepted state by itself at its next batch; nothing done"; exit 1; }
cd /home/claude/iblis-2r; rm -rf .git/iblis.lock .git/index.lock; git rebase --abort 2>/dev/null; git reset -q --hard HEAD; git clean -fdq queue; rm -f build/.member_probes.json.[pcwxyz]*; git fetch -q origin main; git reset -q --hard origin/main
git ls-tree -r HEAD tools Source/Include Source/Proto build/config.json build/toolchain.sha256 build/library_functions.json | grep -v 'Source/Include/D2R/Structs.h' > /tmp/g
diff /home/claude/reviewed_guard.txt /tmp/g | grep '^>' && { echo 'REVIEW FIRST'; exit 1; }
rm -f /home/claude/STOPPED; unset TMPDIR; pgrep wineserver >/dev/null || (WINEPREFIX=/root/.wine-iblis setsid nohup wineserver -p >/dev/null 2>&1 </dev/null &)
nohup setsid /home/claude/scripts/verify_loop.sh > /dev/null 2>&1 < /dev/null &
sleep 3; tail -2 /home/claude/verify_loop.log
