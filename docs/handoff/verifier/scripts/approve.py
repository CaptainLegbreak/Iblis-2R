# approve.py VA:idx ... : add entries I have checked and passed to approved_args.json
import json, sys
p='/home/claude/approved_args.json'; d=json.load(open(p))
for a in sys.argv[1:]:
    v,i=a.split(':'); k='0x%016X'%int(v,16); d[k]=sorted(set(d.get(k,[]))|{int(i)})
json.dump(d,open(p,'w'),indent=0); print(len(d), sum(map(len,d.values())))
