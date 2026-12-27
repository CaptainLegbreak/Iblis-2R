"""nm.py c.jsonl lo hi [skip n]: compact diffs of what clb left at score lo..hi"""
import json,sys,run,judge,difflib,os
from sd import nm
L=[json.loads(l) for l in open(sys.argv[1])]; lo,hi=int(sys.argv[2]),int(sys.argv[3]); sk,n=(int(sys.argv[4]),int(sys.argv[5])) if len(sys.argv)>5 else (0,99)
L=[y for y in L if lo<=y.get('sc',99)<=hi][sk:sk+n]; ps=[]
for y in L: p=f'/tmp/nm_{y["r"]}.cpp'; open(p,'w').write(y['src']); ps.append(p)
O=run.compile_all(ps)
for y,p in zip(L,ps):
    o=O.get(p)
    if not o: continue
    v=y['r']; ob=judge.Obj(o); t=judge.target(ob,p,v); b,rel=judge.ours(ob,t); a=judge.decode(b,0x10000000,rel); a0=len(a); a=judge.stripdrop(a) or a; q=judge.odec(v)
    print('=====',v,y['d'],len(q),'sc',y['sc'],'stripped' if a0!=len(a) else '')
    sm=difflib.SequenceMatcher(None,[x[0] for x in a],[x[0] for x in q],autojunk=False)
    for tag,i1,i2,j1,j2 in sm.get_opcodes():
        if tag!='equal':
            if i1: print('     ',a[i1-1][0])
            for x in a[i1:i2]: print('  - ',x[0].ljust(49),nm(x[3])[:50])
            for x in q[j1:j2]: print('  + ',x[0].ljust(49),nm(x[3])[:50])
