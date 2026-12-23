#!/bin/bash
# lane 7's own loop for the typedesc family: claim from the slice, generate, match, submit
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l18v
SLICE=contrib/families/typedesc_slices/lane7.txt
for round in 1 2 3 4; do
  git pull -q
  for VA in $(timeout 60 python3 tools/claim.py --mine --chat 2r-l18v | grep -oE '0x0*1[0-9A-F]{8}' | sort -u); do
    S=$(printf '%X' $VA)
    timeout 100 python3 tools/brief.py $VA >/dev/null 2>&1
    python3 contrib/families/typedesc.py gen $VA > work/$S/candidate.cpp || { echo "$VA gen failed"; continue; }
    git pull -q
    R=$(timeout 120 python3 tools/match.py $VA 2>&1 | grep -E '^(EQUAL|DIFF|INCONSISTENT|COMPILE)' | head -1)
    echo "$VA $R"
    [ "$R" = EQUAL ] && timeout 250 python3 tools/submit.py $VA | tail -1
  done
  python3 contrib/families/typedesc.py scan 2>/dev/null | grep -Fxf $SLICE > /tmp/td_open.txt
  [ -s /tmp/td_open.txt ] || { echo "slice done"; break; }
  timeout 200 python3 tools/claim.py --chat 2r-l18v --list /tmp/td_open.txt 2>&1 | grep claimed
done
