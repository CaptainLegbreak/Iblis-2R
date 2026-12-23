#!/bin/bash
# cs.sh DIR VA... (at most 7): claim, copy DIR/VA.cpp to work/, logged match (parallel), submit all in one push
d=$1; shift; cd /home/claude/iblis-2r; for v in "$@"; do mkdir -p work/$v; cp $d/$v.cpp work/$v/mine.cpp; done; /root/s/cyc.sh mine "$@" 2>&1 | grep -v "^- \|^  0x\|^  handler\|^##\|^  [a-z(_]"
