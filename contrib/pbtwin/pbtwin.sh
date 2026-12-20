#!/bin/bash
# protobuf twin pipeline: clone_port, then retarget each mis-marked accessor (fixpb2) until clean; two-field fallback
cd "$(dirname "$0")/../.."
for v in "$@"; do
  env -u TMPDIR python3 tools/brief.py 0x$v >/dev/null 2>&1
  rm -f work/$v/clone_draft.cpp
  env -u TMPDIR python3 tools/clone_port.py 0x$v >/dev/null 2>&1
  if [ -f work/$v/clone_draft.cpp ]; then
    cp work/$v/clone_draft.cpp work/$v/candidate.cpp
    for i in 1 2 3 4 5 6; do
      out=$(env -u TMPDIR python3 tools/match.py 0x$v --scratch 2>&1)
      mm=$(echo "$out" | grep -oE '::[a-zA-Z_0-9]+ is marked 0x[0-9a-f]+ but the original uses 0x[0-9a-f]+' | head -1)
      [ -z "$mm" ] && break
      mem=$(echo "$mm" | sed -E 's/^::([a-zA-Z_0-9]+) .*/\1/'); acc=$(echo "$mm" | grep -oE '0x[0-9a-f]+$')
      cp work/$v/candidate.cpp work/$v/clone_draft.cpp
      python3 -I contrib/pbtwin/fixpb2.py $v $mem ${acc#0x} 2>/dev/null || break
    done
  else
    c=$(grep -E "call 0x1" work/$v/BRIEF.md | grep -v runtime | grep -oE 'call 0x[0-9a-f]+' | cut -c8- | tr '\n' ' ')
    if [ $(echo $c | wc -w) -eq 4 ] && grep -q "ReadTagWithCutoff\|0x140a6b080" work/$v/BRIEF.md; then python3 -I contrib/pbtwin/pbgen2.py $v $c; else echo "$v: no draft"; continue; fi
    out=$(env -u TMPDIR python3 tools/match.py 0x$v --scratch 2>&1)
  fi
  echo "$v: $(echo "$out" | grep -v 'bodies not\|scratch\|^  data\|^  function' | head -3 | tr '\n' ' ' | cut -c1-260)"
done
