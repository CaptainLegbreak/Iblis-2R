#!/bin/bash
# famport.sh VA TWIN: claim VA, copy the verified look-alike's source, rename, repair markers; prints verdict
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l18v
v=$1; t=$2
python3 tools/claim.py --chat 2r-l18v --mine 2>&1 | grep -q "0x0000000$v" || python3 tools/claim.py --chat 2r-l18v --va 0x$v 2>&1 | head -1 | grep -q "^  0x0000000$v" || { echo "$v claim refused"; exit 1; }
python3 tools/brief.py 0x$v >/dev/null 2>&1; mkdir -p work/$v
src=$(ls queue/matched/$t/candidate.cpp queue/submitted/$t/candidate.cpp 2>/dev/null | head -1)
[ -z "$src" ] && { echo "$v no twin source"; exit 1; }
T16=$(printf '%016X' 0x$t); V16=$(printf '%016X' 0x$v); tl=$(echo $t | tr A-F a-f); vl=$(echo $v | tr A-F a-f)
sed "s/$T16/$V16/g; s/\b$t\b/$v/g; s/_$t\b/_$v/g; s/0x$tl\b/0x$vl/g" $src > work/$v/candidate.cpp
for i in $(seq 1 12); do
  out=$(timeout 250 python3 tools/match.py --scratch 0x$v 2>&1)
  l=$(echo "$out" | grep -o '[A-Za-z0-9_:?@$]* is marked 0x[0-9a-f]* but the original uses 0x[0-9a-f]*' | head -1)
  [ -z "$l" ] && break
  bad=$(echo $l | awk '{print $4}'); good=$(echo $l | awk '{print $NF}')
  B=$(printf '%016X' $bad); G=$(printf '%016X' $good); b9=$(printf '%X' $bad); g9=$(printf '%X' $good)
  sed -i "s/$B/$G/g; s/sub_0*$b9\b/sub_$G/g; s/_$b9\b/_$g9/g" work/$v/candidate.cpp
done
echo "$v <- $t: $(echo "$out" | sed -n 2,3p | tr '\n' ' ' | cut -c1-230)"
