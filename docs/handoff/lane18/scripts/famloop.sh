#!/bin/bash
# Claim from /home/claude/exp/fam.txt and run oidbatch until the list yields nothing or a function needs hand work.
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l18v
for i in $(seq 1 $1); do
  vas=$(python3 tools/claim.py --chat 2r-l18v --list /home/claude/exp/fam.txt 2>&1 | grep -oP '^  0x\K[0-9A-F]+')
  [ -z "$vas" ] && { echo "nothing claimed"; break; }
  out=$(${BATCH:-/home/claude/scripts/oidbatch.sh} $vas); echo "$out"
  echo "$out" | grep -qv SUBMITTED && { echo "STOP: hand work needed"; break; }
done
python3 tools/claim.py --mine --chat 2r-l18v 2>&1 | tail -8
