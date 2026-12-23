#!/bin/bash
# put the handoff and the lessons section on the newest main and push, until it lands
cd /home/claude/iblis-2r; H=/tmp/hand; 
for i in $(seq 1 20); do
  git fetch -q origin main && git reset -q --hard origin/main || { sleep 1; continue; }
  mkdir -p docs/handoff/lane17; cp -r $H/lane17/. docs/handoff/lane17/; cp $H/lane17.md docs/handoff/
  grep -q "monster AI starter (2r-l17k" docs/MATCHING_LESSONS.md || cat $H/less.md >> docs/MATCHING_LESSONS.md
  git add docs/handoff/lane17 docs/handoff/lane17.md docs/MATCHING_LESSONS.md
  printf 'Handoff from lane 17 (2r-l17k): lessons, near misses, scripts, the unused-arguments routine\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>\n' | git commit -q -F -
  git push -q origin HEAD:main 2>/dev/null && { git log -1 --format='pushed %h %s'; exit 0; }
  sleep 0.$((RANDOM%9))
done; echo FAILED; exit 1
