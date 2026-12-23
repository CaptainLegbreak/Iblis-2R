#!/bin/bash
# usage: odiff.sh VA SYMBOL
cd /home/claude/iblis-2r
python3 -I /home/claude/scripts/dis_obj.py work/$1/candidate.obj "$2" | tail -n +2 | sed -E 's/^ +[0-9a-f]+ +//; s/ +/ /g; s/ +;.*//; s/ +$//' > /tmp/o.txt
awk '/^```$/{f=!f;next} f' work/$1/BRIEF.md | sed -E 's/^[0-9A-Fa-f]+ +//; s/ +;.*//; s/ +/ /g; s/ +$//' > /tmp/r.txt
diff <(sed -E 's/0x[0-9a-f]{6,}/X/g' /tmp/r.txt) <(sed -E 's/0x[0-9a-f]{6,}/X/g' /tmp/o.txt)
