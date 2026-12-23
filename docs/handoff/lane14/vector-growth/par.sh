#!/bin/bash
# par.sh SPEC VA...: run each spec in parallel, best four lines each
cd /home/claude/s; f=$1; shift
for v in "$@"; do (timeout ${T:-55} python3 $f $v > /home/claude/v/o_$v 2>&1; grep -v "^ *File\|^ *~" /home/claude/v/o_$v | cut -c1-110 | head -${H:-3}) & done; wait 2>/dev/null
