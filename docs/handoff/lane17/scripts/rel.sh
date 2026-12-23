#!/bin/bash
# rel.sh VA source notes-file "reason": scratch-compare the best source, store notes, release
cd /home/user; f=$(realpath $2); n=$(realpath $3); cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l17k
cp $f work/$1/candidate.cpp; env -u TMPDIR python3 tools/match.py 0x$1 --scratch 2>&1 | sed -n 2,4p | cut -c1-200
cat $n >> work/$1/NOTES.md; env -u TMPDIR python3 tools/release.py 0x$1 "$4" --chat 2r-l17k 2>&1 | tail -2
