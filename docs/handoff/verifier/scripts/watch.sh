#!/bin/bash
# watch.sh [SECONDS] : return as soon as something needs me: loop stopped or dead, a new hold, a guarded file on main I haven't reviewed, a table entry
# without my check; else after SECONDS. Prints the new log lines and the state.
W=${1:-240}; L=/home/claude/verify_loop.log; n=$(wc -l < $L); h0=$(cat /home/claude/held_now.json /home/claude/held_all.json | grep -v _table | md5sum); t=0
SECONDS=0; while [ $SECONDS -lt $W ]; do
  [ -e /home/claude/STOPPED ] && { echo "EVENT stopped"; break; }
  pgrep -f verify_loop.sh >/dev/null || { echo "EVENT loop dead"; break; }
  h=$(cat /home/claude/held_now.json /home/claude/held_all.json | grep -v _table | md5sum); [ "$h" != "$h0" ] && grep -q '": \("\|\[\)' /home/claude/held_now.json && { echo EVENT held; cat /home/claude/held_now.json; break; }
  if [ $((t % 30)) -eq 0 ]; then cd /tmp/boardrepo; git fetch -q
    git ls-tree -r origin/main tools Source/Include Source/Proto build/config.json build/toolchain.sha256 build/library_functions.json | grep -v 'Source/Include/D2R/Structs.h' | cmp -s - /home/claude/reviewed_guard.txt || { echo "EVENT guard changed"; git log --format='%h %an %ad %s' --date=iso fc4f7777f2..origin/main -- tools Source/Include Source/Proto build/config.json build/toolchain.sha256 build/library_functions.json ':!Source/Include/D2R/Structs.h'; break; }; fi
  sleep 5; t=$((t+5)); done
date -u +%T; tail -n +$((n+1)) $L | grep -v "wrapper: sources unch\|limit=" | tail -25; bash /home/claude/scripts/look.sh 0 1 | tail -n +2
