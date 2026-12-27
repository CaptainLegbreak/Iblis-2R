# subc.sh c.jsonl : submit what clb found EQUAL
cd /home/claude/s/rfd
E=$(python3 -c "
import json
d=json.load(open('done.json'))
print(' '.join(dict.fromkeys(y['r'] for y in map(json.loads,open('$1')) if y.get('st')=='EQUAL' and y['r'] not in d)))")
[ -n "$E" ] && python3 sub.py 2r-w4zu $E | grep -v "^  0x\|^submitted"
python3 - "$E" <<P
import json,sys
d=json.load(open('done.json')); d.update({v:1 for v in sys.argv[1].split()}); json.dump(d,open('done.json','w'))
P
