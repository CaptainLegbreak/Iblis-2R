#!/bin/bash
# fixnames.sh VA16: rerun match.py applying the verified tree's field names until no rename is asked for
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l18v; f=work/$1/candidate.cpp
for i in 1 2 3 4 5 6; do out=$(python3 tools/match.py 0x0000000$1 2>&1); l=$(echo "$out" | grep -m1 "is .* in the verified tree.*not .*: use that name"); [ -z "$l" ] && { echo "$out" | grep -m3 "^EQUAL\|^INCONS\|^DIFF\|removed\|use that"; break; }; echo "$l"; old=$(echo "$l" | sed -E 's/.*tree \([^)]*\), not ([A-Za-z0-9_]+):.*/\1/'); new=$(echo "$l" | sed -E 's/.* is ([A-Za-z0-9_]+) in the verified.*/\1/'); sed -i "s/\b$old\b/$new/g" $f; done
