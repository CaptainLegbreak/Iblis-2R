# go.sh res.json lo out.json : near + submit
cd /home/claude/s/rfd
python3 near.py $1 $2 $3 || exit 1
E=$(python3 -c "import json,sys;print(' '.join(v for v,(s,_) in json.load(open('$3')).items() if s=='EQUAL'))")
[ -n "$E" ] && python3 sub.py 2r-w4zu $E | grep -v "^  0x\|^submitted"
python3 - <<P
import json
d=json.load(open('done.json')); d.update({v:1 for v,(s,_) in json.load(open('$3')).items() if s=='EQUAL'}); json.dump(d,open('done.json','w'))
P
