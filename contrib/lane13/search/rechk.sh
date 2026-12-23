#!/bin/bash
# rechk.sh VA: scratch match of a waiting submission against the tree as it is now
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l13k; unset TMPDIR; v=$1; mkdir -p work/$v; cp queue/submitted/$v/candidate.cpp work/$v/rechk.cpp 2>/dev/null || exit; L=6 /root/s/m.sh $v rechk | grep -v ": EQUAL\|home slots\|LTCG"
