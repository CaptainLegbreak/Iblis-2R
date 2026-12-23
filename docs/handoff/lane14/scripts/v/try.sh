#!/bin/bash
# try.sh VA gen.py : qz with VA, load best, show diff
cd /home/claude/iblis-2r; mkdir -p work/$1; VA=$1 LIM=${LIM:-400} qz $1 $2 ${N:-6} | cut -c1-200; unset N; cp work/$1/qz.cpp work/$1/candidate.cpp; mm $1 | sed -n 2,5p | cut -c1-300; python3 /home/claude/s/dd.py $1 0 | grep "^\*" | cut -c1-103 | head -${D:-50}
