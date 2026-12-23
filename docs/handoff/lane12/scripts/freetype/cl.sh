#!/bin/bash
# claim VAs (max 7), keeping my candidate files
cd /home/claude/iblis-2r; for v in "$@"; do cp work/$v/candidate.cpp /root/keep/$v.cpp; done
env -u TMPDIR TZ=UTC IBLIS_CHAT=2r-l12x python3 tools/claim.py --chat 2r-l12x --va $(printf '0x0000000%s ' "$@") 2>&1 | grep -v stands | tail -5 | cut -c1-160
for v in "$@"; do cp /root/keep/$v.cpp work/$v/candidate.cpp; done
