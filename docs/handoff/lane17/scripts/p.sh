#!/bin/bash
# p.sh VA file [n]: near-miss search on my own source; result in work/VA/permok.cpp or permbest.cpp
f=$(realpath $2); cd /root/s/perm; N=${3:-1000} env -u TMPDIR timeout 100 python3 perm.py $1:$f 2>&1 | cut -c1-400
