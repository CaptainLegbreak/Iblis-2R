#!/bin/bash
# spcr.sh VA...: write the growth body out in candidate.cpp, then const reference search
cd /home/claude/s
for v in "$@"; do (python3 -c "
import sys; sys.argv=['x','none']; exec(open('/home/claude/s/vx.py').read())
try: spell('$v')
except Exception as e: print('no spell',e)
" >/dev/null; cd /home/claude/iblis-2r; LIM=${LIM:-45} timeout 58 cr $v 2>&1 | tail -1 | cut -c1-220) & done; wait 2>/dev/null
