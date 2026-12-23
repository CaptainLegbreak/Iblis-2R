import json,os,sys
R='/home/claude/iblis-2r/'
c=json.load(open(R+'build/callgraph.json'))
f=json.load(open(R+'build/functions.json'))
f={x[0]:{'size':x[1],'state':x[2]} for x in f['functions']}
fs={}
it=f.items() if isinstance(f,dict) else [(x.get('va') or x.get('address'),x) for x in f]
for k,x in it: fs[str(k).upper().replace('0X','').lstrip('0')]=x
if '-d' in sys.argv: print(type(c),list(c)[:5] if isinstance(c,dict) else c[:2]); k=next(iter(fs)); print(k,fs[k]); sys.exit()
import re
def norm(x): return str(x).upper().replace('0X','').lstrip('0')
rev={}
cg=c['callees']
for a,l in cg.items():
    if isinstance(l,(list,tuple)):
        for b in l: rev.setdefault(norm(b if not isinstance(b,(list,dict)) else b[0]),[]).append(norm(a))
for t in sys.argv[1:]:
    r=[]
    for a in sorted(set(rev.get(t,[]))):
        st='open'
        for d in ('matched','submitted','claimed'):
            if os.path.exists(R+f'queue/{d}/{a}') or os.path.exists(R+f'queue/{d}/{a}.json'): st=d;break
        if st!='open': continue
        x=fs.get(a,{})
        if x.get('state') in ('middleware','protected','stub','missing'): continue
        r.append((x.get('size') or x.get('length') or 0,a,'att' if os.path.exists(R+f'queue/attempted/{a}') else 'new'))
    r.sort(); print(t,len(r),' '.join(f'{a}({s},{k})' for s,a,k in r[:60]))
