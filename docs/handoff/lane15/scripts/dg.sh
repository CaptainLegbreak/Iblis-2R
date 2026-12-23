#!/bin/bash
# dg.sh VA obj [from-hex-digit] : diff without lines that differ only in frame slots; lone + or - runs over 12 lines are cut
python3 "$(dirname "$0")"/dd.py $1 $2 | grep -v "^ [-+] .*rbp - 0x" | python3 -c "
import sys
run=[];last=''
def fl():
    global run
    if len(run)>14: print('\n'.join(run[:6]+['   ... %d more'%(len(run)-6)]))
    elif run: print('\n'.join(run))
    run=[]
for l in sys.stdin.read().splitlines():
    k=l[:2]
    if k!=last: fl(); last=k
    run.append(l)
fl()"
