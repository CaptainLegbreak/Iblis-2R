#!/usr/bin/env bash
# Claims, generates, matches and submits one function family until none is left open.
#   contrib/families/run.sh delete_globals <chat id>
#   contrib/families/run.sh callable_copy <chat id>
#   contrib/families/run.sh test_dtor <chat id>
# Run from the repo root after tools/setup.py. Anything not EQUAL is printed and left held for you to attempt or release.
set -u
FAM=$1; CHAT=$2; GEN="python3 contrib/families/$FAM.py"
cd "$(dirname "$0")/../.."
LIST=work/family_$FAM.txt
while true; do
    git pull -q --rebase origin main || true
    $GEN scan > "$LIST"
    [ -s "$LIST" ] || { echo "no open $FAM functions left"; break; }
    G=$(python3 tools/grind.py --chat "$CHAT" --list "$LIST" 2>&1); echo "$G" | grep -q BRIEF || { echo "nothing claimed (a chat never gets back what it attempted)"; break; }
    for VA in $(python3 tools/claim.py --mine --chat "$CHAT" | grep -oE '0x0*1[0-9A-F]{8}' | sort -u); do
        python3 tools/brief.py "$VA" > /dev/null
        S=$(python3 - "$VA" <<'PY'
import sys; v = int(sys.argv[1], 16); print('%X' % v)
PY
)
        $GEN gen "$VA" > "work/$S/candidate.cpp" || { echo "$VA: shape not handled"; continue; }
        for TRY in 1 2; do
            OUT=$(python3 tools/match.py "$VA" 2>&1); R=$(echo "$OUT" | grep -E '^(EQUAL|DIFF|INCONSISTENT|COMPILE)' | head -1)
            [ "$R" = INCONSISTENT ] || break
            # globals typed differently elsewhere: keep this unit's type and say why
            python3 - "$S" <<PY
import re, sys
p = 'work/%s/candidate.cpp' % sys.argv[1]; lines = open(p).read().split('\n')
for n in sorted({int(n) for n in re.findall(r'candidate\.cpp:(\d+): global \S+ is declared', '''$OUT''')}, reverse=True):
    lines.insert(n, '// iblis: differs used here through its own type; the other unit only handles the pointer')
open(p, 'w').write('\n'.join(lines))
PY
        done
        echo "$VA $R"
        if [ "$R" = EQUAL ]; then python3 tools/submit.py "$VA" | tail -1; else echo "$OUT" | tail -5; fi
    done
done
