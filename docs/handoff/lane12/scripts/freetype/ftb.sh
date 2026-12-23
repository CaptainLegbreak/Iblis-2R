#!/bin/bash
# submit a list in batches of 7: ftb.sh FILE N_BATCHES
f=$1; for i in $(seq ${2:-1}); do b=$(head -7 $f | tr '\n' ' '); [ -z "$b" ] && break; /root/go7.sh $b 2>&1 | grep -v "build= unit" | cut -c1-200 | tail -12; /root/sub.sh $b 2>&1 | tail -1; sed -i '1,7d' $f; done
