mkdir -p /home/claude/iblis-2r/work/$1
cp $2 /home/claude/iblis-2r/work/$1/candidate.cpp; cd /home/claude/iblis-2r; bash /home/claude/s/m.sh $1 400 full | grep -v '^   0' | cut -c1-105 | head -${3:-60}
