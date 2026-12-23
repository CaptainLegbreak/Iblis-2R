#!/bin/bash
# gg.sh VA... : mfgen3 draft + scratch match, 4 at a time
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l13k; unset TMPDIR
if [ $# -gt 1 ]; then printf '%s\n' "$@" | xargs -P4 -n1 $0; exit; fi
r=$(python3 /root/s/mfgen3.py $1 mf3 2>&1 | tail -1 | cut -c1-300); case "$r" in *ok) /root/s/m.sh $1 mf3;; *) echo "$1 $r";; esac
