#!/bin/bash
# entries.sh entries.json "<commit subject>" "<body>": pull, insert, check diff is additions only, commit, push
cd /home/claude/iblis-2r; pgrep -af "python3 tools/(submit|match).py" && { echo busy; exit 1; }
git status --short | grep -v '^??' && { echo dirty; exit 1; }
git pull -q --rebase origin main 2>/dev/null; python3 /mnt/project-files/d2r/lane17/scripts/add_dropped.py . "$1" || exit 1
git diff --stat; [ "$(git diff | grep -c '^-[^-]')" = 0 ] || echo "WARNING: lines removed"
git add build/ltcg_dropped_args.json; printf '%s\n\n%s\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>\n' "$2" "$3" | git commit -q -F -
bash /mnt/project-files/d2r/lane17/scripts/push.sh 2>&1 | grep -v remote; git log -30 --format='%h %s' origin/main | grep -m1 -F "$2"
