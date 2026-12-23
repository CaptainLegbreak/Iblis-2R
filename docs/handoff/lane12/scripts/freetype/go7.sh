#!/bin/bash
# claim the given VAs (max 7) that already match in scratch, run the logged match, print kinds
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l12x TZ=UTC; unset TMPDIR
mkdir -p /root/keep; for v in "$@"; do cp work/$v/candidate.cpp /root/keep/$v.cpp; echo 0x0000000$v | sed 's/0x0000000\(.........\)$/0x0000000\1/'; done > /root/c7.txt
python3 tools/claim.py --chat 2r-l12x --va $(cat /root/c7.txt) 2>&1 | grep -v "^ .*stands for" | tail -12
for v in "$@"; do cp /root/keep/$v.cpp work/$v/candidate.cpp; done
/root/fin.sh "$@"
