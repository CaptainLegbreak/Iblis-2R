#!/bin/bash
# ps.sh VA... : submit PCRE functions from /root/pcre/ok
for v in "$@"; do mkdir -p /home/claude/iblis-2r/work/$v; cp /root/pcre/ok/$v.cpp /home/claude/iblis-2r/work/$v/candidate.cpp; done; /root/s/sm.sh "$@"
