#!/bin/bash
# claim.sh VA... (at most 7): one claim, one push; also takes functions this chat attempted before
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l13k
python3 tools/claim.py --chat 2r-l13k --va $(printf '0x0000000%s ' "$@") 2>&1 | grep -E '^  0x.* B |claimed|hold|refus|error|not ' | head -20
