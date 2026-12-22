#!/bin/bash
# cmp.sh VA src... : status of each source; for the last non-EQUAL one print a normalised diff if D=1
cd "$(dirname "$0")/../../.."
v=$1; shift
for f in "$@"; do
  out=$(env -u TMPDIR python3 tools/match.py 0x$v --scratch --src work/$v/$f.cpp 2>&1)
  st=$(echo "$out" | grep -v 'bodies not\|scratch\|^  data\|^  function' | head -4 | tr '\n' ' ' | cut -c1-420)
  echo "$f: $st"
  if [ -n "$D" ] && ! echo "$st" | grep -q "^EQUAL"; then
    python3 contrib/objdis.py work/$v/$f.obj ${S:-$v} | tail -n +2 | cut -c7-70 > /tmp/o1.$$; grep -E "^00000001" work/$v/BRIEF.md | cut -c19-110 > /tmp/o2.$$
    norm(){ sed -E 's/ *;.*$//;s/ *$//;s/0x[0-9a-f]{6,}/X/g;s/^(j[a-z]+) .*/\1 X/;s/^call (0x|X).*/call X/;s/\[rip( [+-] (X|0x[0-9a-f]+))?\]/[rip]/' $1 | grep -v '^$'; }
    diff <(norm /tmp/o1.$$ | head -$(($(wc -l < /tmp/o2.$$)+3))) <(norm /tmp/o2.$$) | head -${N:-60}
  fi
done
rm -f /tmp/o1.$$ /tmp/o2.$$
