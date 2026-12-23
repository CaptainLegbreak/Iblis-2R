#!/bin/bash
# sub.sh VA..: copy new/VA.cpp to work, warn check, claim + match + submit
. /home/claude/s/env.sh; cd /home/claude/iblis-2r
for v in $@; do mkdir -p work/$v; cp /home/claude/new/$v.cpp work/$v/candidate.cpp; done
python3 /home/claude/s/warn.py $(for v in $@; do echo work/$v/candidate.cpp; done) 2>&1 | tail -$#
bash /home/claude/s/batch2.sh -c $@
