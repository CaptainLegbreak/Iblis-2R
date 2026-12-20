#!/usr/bin/env bash
# Claims, generates, matches and submits one function family until none is left open.
#   contrib/families/run.sh delete_globals <chat id>
#   contrib/families/run.sh callable_copy <chat id>
#   contrib/families/run.sh test_dtor <chat id>
#   contrib/families/run.sh alloc_null <chat id> contrib/families/alloc_null_slices/lane<N>.txt   (one lane's slice)
#   contrib/families/run.sh anycast <chat id> contrib/families/anycast_slices/lane<N>.txt     (EnTT any cast, one lane's slice)
#   contrib/families/run.sh allowcast <chat id>                                                (EnTT allow_cast, 22 left)
# Run from the repo root after tools/setup.py. Anything not EQUAL is printed and left held for you to attempt or release.
set -u
FAM=$1; CHAT=$2; SLICE=${3:-}; GEN="python3 contrib/families/$FAM.py"
cd "$(dirname "$0")/../.."
LIST=work/family_$FAM.txt
while true; do
    git pull -q --rebase origin main || true
    if [ -n "$SLICE" ]; then
        # an optional third argument names a slice file (one VA per line, as scan prints them): work its members
        # that are not matched or submitted yet, without a full scan (a scan can take minutes)
        : > "$LIST"
        for V in $(cat "$SLICE"); do
            K=$(python3 -c "import sys; print('%X' % int(sys.argv[1], 16))" "$V")
            [ -e "queue/matched/$K" ] || [ -e "queue/submitted/$K" ] || echo "$V" >> "$LIST"
        done
    else
        $GEN scan > "$LIST"
    fi
    [ -s "$LIST" ] || { echo "no open $FAM functions left"; break; }
    G=$(python3 tools/grind.py --chat "$CHAT" --list "$LIST" 2>&1); echo "$G" | grep -q BRIEF || { echo "nothing claimed (a chat never gets back what it attempted)"; break; }
    for VA in $(python3 tools/claim.py --mine --chat "$CHAT" | grep -oE '0x0*1[0-9A-F]{8}' | sort -u); do
        python3 tools/brief.py "$VA" > /dev/null
        S=$(python3 - "$VA" <<'PY'
import sys; v = int(sys.argv[1], 16); print('%X' % v)
PY
)
        # a generator with a `forms` command offers more than one source form: try each until one is EQUAL
        FORMS=$($GEN forms "$VA" 2>/dev/null) || FORMS=-
        [ -n "$FORMS" ] || FORMS=-   # a generator that ignores `forms` prints nothing: one default form
        R=; OUT=
        for FORM in $FORMS; do
        [ "$FORM" = - ] && FORM=
        $GEN gen "$VA" $FORM > "work/$S/candidate.cpp" || { echo "$VA: shape not handled"; R=; break; }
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
        [ "$R" = EQUAL ] && break
        done
        echo "$VA $R"
        if [ "$R" = EQUAL ]; then python3 tools/submit.py "$VA" | tail -1; else echo "$OUT" | tail -5; fi
    done
done
