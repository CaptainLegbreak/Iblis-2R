"""released near misses that call a function in the dropped-argument table, closest first; marks if the release note speaks of a dropped argument"""
import json,os,re,glob
os.chdir('/home/claude/iblis-2r')
T={k[-9:]:v['dropped'] for k,v in json.load(open('build/ltcg_dropped_args.json'))['callees'].items() if k[-9:]!='1407C0350'}
import sys; sys.path.insert(0,'/root/s/perm')
sys.argv=['x']
from calleesweep2 import calls
out=[]
for v in os.listdir('queue/attempted'):
    if any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json'): continue
    try: h=json.load(open(f'queue/attempted/{v}/history.json'))
    except Exception: continue
    h=h if isinstance(h,list) else h.get('attempts',[])
    d=min([x.get('distance') or 9999 for x in h] or [9999]); note=str(h)
    c=[x for x in calls(v) if x in T]
    if c: out.append((d,v,c[:4],bool(re.search(r'drop|unused arg|unset|dead arg|never read',note,re.I)),max(x.get('released') or '' for x in h)))
out.sort()
print(len(T),len(out))
for x in out[:120]: print(*x)
