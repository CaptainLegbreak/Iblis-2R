#!/bin/bash
# go.sh VA.. : claim, start from the scanned copy (known changes applied), judge; candidate in work/
. ~/s/env.sh
N=0 bash ~/s/take.sh "$@" >/dev/null 2>&1
for v in "$@"; do ls queue/claimed/$v* >/dev/null 2>&1 || echo "$v not claimed"; cp /tmp/scan/work/$v/candidate.cpp work/$v/candidate.cpp; done
for v in "$@"; do echo $v; done | xargs -P 3 -I{} bash -c 'python3 ~/s/fix.py -c {} 2>&1 | head -5 | cut -c1-260 > /tmp/k_{}.txt; python3 ~/s/cmp.py {} 1 > /tmp/c_{}.txt 2>&1'
for v in "$@"; do grep -m1 "$v" /tmp/k_$v.txt; done
