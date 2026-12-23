#!/bin/bash
# quiet.sh SECONDS : wait, but come back at once when the loop stops or dies, a guarded file changes, or a table entry is unchecked; then one short summary
t=0; while [ $t -lt $1 ]; do [ -e /home/claude/STOPPED ] && break; pgrep -f verify_loop.sh >/dev/null || break; sleep 10; t=$((t+10)); done
grep -E " matched, " /home/claude/verify_loop.log | tail -4 | tr '\n' ';'; echo; ls /home/claude/STOPPED 2>/dev/null
/home/claude/scripts/look.sh 0 1 | grep -v "held: 0 {}\|0 of .* not in it"
cd /tmp/boardrepo; git log --since='6 minutes ago' --name-only --format= -- queue/attempted | grep -c x >/dev/null
for c in $(git log --since='4 minutes ago' --format=%h --grep='verify:'); do git show --name-only --format= $c -- queue/attempted | cut -d/ -f3 | sort -u; done | tr '\n' ' '
