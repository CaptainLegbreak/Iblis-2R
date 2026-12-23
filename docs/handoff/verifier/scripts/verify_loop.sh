#!/bin/bash
# Verify submissions in batches until stopped. A guarded change not yet in reviewed_guard.txt stops the loop; once the
# shared files match the state I reviewed, verify.py is told so with --accept-shared-changes.
R=/home/claude/iblis-2r; LOG=/home/claude/verify_loop.log
while true; do
  cp $R/build/.member_probes.json /home/claude/probes_backup.json
  n=$(git -C $R ls-remote origin -h refs/heads/main >/dev/null 2>&1; cd $R && git pull -q --rebase origin main >/dev/null 2>&1; ls $R/queue/submitted | grep -vc gitkeep)
  echo "$(date -u +%H:%M:%S) submitted=$n" >> $LOG
  if ! git -C $R ls-tree -r HEAD tools Source/Include Source/Proto build/config.json build/toolchain.sha256 build/library_functions.json | grep -v 'Source/Include/D2R/Structs.h' | cmp -s - /home/claude/reviewed_guard.txt; then
    echo "STOPPED: shared files differ from the last reviewed state" >> $LOG; git -C $R log --format='%h %ad %s' --date=iso -5 -- tools Source/Include Source/Proto build/config.json build/toolchain.sha256 build/library_functions.json >> $LOG; touch /home/claude/STOPPED; exit 0; fi
  # coordinator, 09:43 UTC Dec 23: pause at once if another chat (2r-c104) starts recording, so that two loops never record together
  if ! python3 -I /home/claude/scripts/foreign.py $R > /home/claude/foreign.txt; then echo "STOPPED: another chat records:" >> $LOG; cat /home/claude/foreign.txt >> $LOG; touch /home/claude/STOPPED; exit 0; fi
  # held submissions (hold_vas.txt): verify only the oldest VAs below the lowest held one
  lim=$(python3 -c "
import os
held=[int(x,16) for x in open('/home/claude/hold_vas.txt').read().split()] if os.path.exists('/home/claude/hold_vas.txt') else []
v=sorted(int(x,16) for x in os.listdir('$R/queue/submitted') if x!='.gitkeep')
cut=min(held) if held and os.path.exists('/home/claude/cut_on') else 1<<64
print(min(200, sum(1 for x in v if x<cut)))")
  echo "$(date -u +%H:%M:%S) limit=$lim (held: $(wc -w < /home/claude/hold_vas.txt 2>/dev/null))" >> $LOG
  if [ "$lim" -gt 0 ]; then
    (cd /tmp && python3 -I /home/claude/scripts/verify_safe_hold.py $R --jobs 4 --limit 200 --accept-shared-changes) > /home/claude/verify_batch.log 2>&1
    rc=$?; grep "^wrapper:" /home/claude/verify_batch.log >> $LOG; tail -1 /home/claude/verify_batch.log >> $LOG
    if grep -q "^nothing to verify" /home/claude/verify_batch.log; then sleep 60; fi
    if grep -q "Shared files changed" /home/claude/verify_batch.log; then
      cat /home/claude/verify_batch.log >> $LOG; echo "STOPPED: shared files changed" >> $LOG; touch /home/claude/STOPPED; exit 0; fi
    if [ $rc -ne 0 ]; then echo "rc=$rc" >> $LOG; tail -20 /home/claude/verify_batch.log >> $LOG; sleep 60; fi
    rm -f $R/build/.member_probes.json.p*
  else
    sleep 60
  fi
done
