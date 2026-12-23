#!/bin/bash
# msr.sh VA FILE [lines]: scratch match with the unreviewed stack-room branch in /tmp/sr (never for a submit)
cd /tmp/sr; mkdir -p work/$1; cp $2 work/$1/candidate.cpp
env -u TMPDIR IBLIS_CHAT=2r-l17k python3 tools/match.py 0x$1 --scratch 2>&1 | grep -v '^(scratch' | tee /tmp/sm_$1.log | cut -c1-400 | head -${3:-14}
