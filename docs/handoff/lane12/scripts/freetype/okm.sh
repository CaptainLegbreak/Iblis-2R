#!/bin/bash
# scratch match of generated sources: okm.sh VA…  prints one line each
cd /home/claude/iblis-2r; export IBLIS_CHAT=2r-l12x TZ=UTC; unset TMPDIR
for v in "$@"; do mkdir -p work/$v; cp /root/x/ft/ok/$v.cpp work/$v/candidate.cpp; done
printf '%s\n' "$@" | xargs -P 4 -I{} sh -c 'timeout 170 python3 tools/match.py 0x{} --scratch > /root/out.{} 2>&1'
for v in "$@"; do echo "$v $(head -c 700 /root/out.$v | tr '\n' ' ' | cut -c1-${W:-330})"; done
