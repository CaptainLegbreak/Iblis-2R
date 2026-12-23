#!/bin/bash
# v.sh VA template [max]: vary then diff of the best
bash /home/user/s/vary.sh $1 $2 ${3:-400} && env -u TMPDIR python3 /home/user/s/dd.py $1 /tmp/iblis_vary/$1.best.cpp 1
