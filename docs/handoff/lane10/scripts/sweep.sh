#!/bin/bash
# sweep.sh DIR OUT: compare every DIR/VA_n.cpp and the best attempt of VA; lines: file ours/orig insns equal | base
f(){ b=$(basename $2 .cpp); v=${b%%_*}; t=$1/cmp/$b; mkdir -p $t; g(){ bash /home/claude/s/one.sh $v $1 9 | grep -oE '^EQUAL|INCONS|[0-9]+ vs [0-9]+ insns, [0-9]+' | sed 's/insns, //'; }
a=$(g $2); c=$(g /home/claude/iblis-2r/queue/attempted/$v/best.cpp); echo "$b | $a | $c"; }
export -f f
ls $1/*.cpp | xargs -P${P:-3} -I{} timeout 60 bash -c "f $1 {}" > $2 2>/dev/null
echo done >> $2
