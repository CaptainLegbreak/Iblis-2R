#!/bin/bash
# bulk.sh ROOT LISTFILE OUT JOBS : recheck.py over a long list in the background, 200 at a time, resumable by OUT.*
R=$1; L=$2; O=$3; sed "s/Pool(4)/Pool($4)/" /home/claude/scripts/recheck.py > /tmp/recheck_$4.py; rm -f $O.*; k=0
tr ' ' '\n' < $L | grep . | shuf --random-source=<(yes) | split -l 200 -a 3 -d - $O.list.
for f in $O.list.*; do env -u TMPDIR python3 -I /tmp/recheck_$4.py $R $(cat $f) > $O.out.${f##*.} 2>&1; done; touch $O.done
