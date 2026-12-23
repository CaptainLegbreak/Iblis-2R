"""recheck.py lo hi : score the released best.cpp of every open near miss with lo..hi changed lines by today's rules; prints those at 1.0 or less"""
import sys; sys.path.insert(0,'/home/claude/scripts'); from arrsweep import *
sys.path.insert(0,'tools'); import json,glob; from common import *
F=functions(); lo,hi=int(sys.argv[1]),int(sys.argv[2])
R=sorted((r for f in glob.glob('/tmp/dk?.jsonl') for r in map(json.loads,open(f))),key=lambda r:(r[3],r[1]))
for v,sz,D,c in R:
    if not lo<=c<=hi: continue
    f=F.get(va_key('0x'+v)) or {}
    if f.get('state') in('middleware','protected','missing') or any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json'): continue
    p=f'queue/attempted/{v}/best.cpp'; d='/root/s/perm/w/r'+v; os.makedirs(d,exist_ok=True)
    try: x=evalb(Target('0x'+v),d,[open(p).read()],markers(p))[0]
    except Exception as e: continue
    if x<=1.0: print(v,sz,round(x,2),' | '.join(D)[:160],flush=True)
