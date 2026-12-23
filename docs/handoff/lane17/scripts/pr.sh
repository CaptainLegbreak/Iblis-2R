#!/bin/bash
# pr.sh VA...: how the verified sources declare each function (most used first), or its definition line
cd /home/claude/iblis-2r/queue/matched
for v in "$@"; do echo "== $v"; grep -rh --include=candidate.cpp "$v" . | grep "(.*;" | sed 's/^ *//' | sort | uniq -c | sort -rn | head -3 | cut -c1-260; [ -f $v/candidate.cpp ] && grep -A2 "// 0x0*$v" $v/candidate.cpp | grep "(" | grep -v ";" | head -1; done
