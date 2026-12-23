#!/bin/bash
# twinrun.sh VA...: port from verified twin, repair mis-resolved markers, logged match; prints verdict
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l18v
for v in "$@"; do
  python3 tools/brief.py 0x$v >/dev/null 2>&1
  timeout 200 python3 tools/clone_port.py 0x$v >/dev/null 2>&1 || { echo "$v NOPORT"; continue; }
  cp work/$v/clone_draft.cpp work/$v/candidate.cpp
  for i in 1 2 3 4 5 6 7 8; do
    out=$(timeout 250 python3 tools/match.py $v 2>&1)
    l=$(echo "$out" | grep -o '[A-Za-z0-9_:?@$]* is marked 0x[0-9a-f]* but the original uses 0x[0-9a-f]*' | head -1)
    [ -z "$l" ] && break
    bad=$(echo $l | awk '{print $4}'); good=$(echo $l | awk '{print $NF}')
    B=$(printf '%016X' $bad); G=$(printf '%016X' $good); b9=$(printf '%X' $bad); g9=$(printf '%X' $good)
    sed -i "s/$B/$G/g; s/sub_0*$b9\b/sub_$G/g; s/_$b9\b/_$g9/g" work/$v/candidate.cpp
  done
  verdict=$(echo "$out" | sed -n 1p); tls=$(echo "$out" | grep -c "TLS read put in the image's order")
  echo "$v $verdict tls=$tls :: $(echo "$out" | grep -v 'bodies not' | sed -n 2,3p | tr '\n' ' ' | cut -c1-220)"
done
