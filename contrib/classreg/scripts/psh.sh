#!/bin/bash
# push what is committed; on a conflict in the generated board files take the upstream copy
cd /home/claude/iblis-2r
for i in 1 2 3 4 5 6; do
  if ! git pull -q --rebase >/tmp/psh.log 2>&1; then
    c=$(git diff --name-only --diff-filter=U); o=$(echo "$c" | grep -vE '^(README.md|docs/grid.svg|docs/index.html)$')
    [ -n "$o" ] && { echo "CONFLICT $o"; git rebase --abort; exit 1; }
    git checkout --ours $c && git add $c && GIT_EDITOR=true git rebase --continue >/dev/null 2>&1
  fi
  git push -q 2>/tmp/psh.log && { echo pushed; exit 0; }
done
echo "not pushed"; git status -sb | head -3
