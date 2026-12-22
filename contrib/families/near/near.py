# open functions whose code equals a solved one's up to numbers; prints the numeric differences
import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import json,sys,re,collections,pickle,os
_o.chdir(_R); exec(open(_D+'/clusterlib.py').read())
from capstone import x86
def body(va,n):
    out=[]
    for i in md.disasm(rd(va,n),va):
        s=i.op_str
        if i.mnemonic[0]=='j' or i.mnemonic=='call': s=re.sub(r'^0x[0-9a-f]+$','T',s)
        s=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',s); out.append(i.mnemonic+' '+s)
    return out
ok=[e for e in fn if e[2] in('unattributed','named_unfiled') and 40<=e[1]<=4000]
g=collections.defaultdict(lambda:[[],[]])
for e in ok:
    va=int(e[0],16); b=[re.sub(r'0x[0-9a-f]+|\b\d+\b','N',x) for x in body(va,e[1])]
    g[hashlib.md5('\n'.join(b).encode()).hexdigest()][0 if va in done else 1].append((va,e[1]))
res=[]
for d,o in g.values():
    if not d or not o: continue
    for va,n in o:
        b=body(va,n); best=None
        for w,m in d[:40]:
            c=body(w,m); k=[(j,x,y) for j,(x,y) in enumerate(zip(c,b)) if x!=y]
            if best is None or len(k)<len(best[1]): best=(w,k)
        res.append((len(best[1]),n,'%X'%va,'%X'%best[0],va in att,best[1]))
res.sort(); pickle.dump(res,open(_R+'/work/_near/near.pkl','wb')); print(len(res))
print(collections.Counter(min(r[0],20) for r in res))
for r in res[:70]: print(r[:5],r[5][:3])
