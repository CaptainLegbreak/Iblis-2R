#!/bin/bash
# push HEAD to main, rebasing until it lands
cd /home/claude/iblis-2r
for i in $(seq 1 15); do git pull -q --rebase origin main && git push -q origin HEAD:main && { git log -1 --format='pushed; HEAD %h %s'; exit 0; }; sleep $((RANDOM%5+1)); done; echo FAILED; exit 1
