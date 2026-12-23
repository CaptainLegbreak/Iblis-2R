#!/bin/bash
# c17.sh VA:file... : does the C++17 order bring the source closer? prints both m.sh diff-line counts
cd /home/claude/iblis-2r
for x in "$@"; do ( v=${x%%:*}; f=${x##*:}; (echo "// iblis: std:c++17"; cat work/$v/$f.cpp) > work/$v/c17.cpp; a=$(D=1 C=0 L=1 N=900 /root/s/m.sh $v $f 2>&1 | grep -c "^[-+]"); b=$(D=1 C=0 L=1 N=900 /root/s/m.sh $v c17 2>&1 | grep -c "^[-+]"); echo "$v $f $a -> $b" ) & done; wait
