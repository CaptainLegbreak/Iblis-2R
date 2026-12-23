#!/bin/bash
# push a lessons change: when another chat added a section at the same place, keep both
cd /home/claude/iblis-2r
for i in 1 2 3 4 5; do
  if ! git pull -q --rebase >/dev/null 2>&1; then
    [ "$(git diff --name-only --diff-filter=U)" = docs/MATCHING_LESSONS.md ] || { git rebase --abort; echo other conflict; exit 1; }
    python3 - <<'P'
import re
p='docs/MATCHING_LESSONS.md'; s=open(p).read()
s=re.sub(r'<<<<<<< [^\n]*\n(.*?)=======\n(.*?)>>>>>>> [^\n]*\n',lambda m:m[1].rstrip('\n')+'\n\n'+m[2].lstrip('\n'),s,flags=re.S)
open(p,'w').write(s)
P
    git add docs/MATCHING_LESSONS.md; GIT_EDITOR=true git rebase --continue >/dev/null 2>&1
  fi
  git push -q 2>/dev/null && { echo pushed; exit 0; }
done
echo not pushed
