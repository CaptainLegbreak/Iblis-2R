import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import json,sys,re,collections,pickle,os,difflib
_o.chdir(_R); exec(open(_D+'/clusterlib.py').read())
def body(va,n):
    out=[]
    for i in md.disasm(rd(va,n),va):
        s=i.op_str
        if i.mnemonic[0]=='j' or i.mnemonic=='call': s=re.sub(r'^0x[0-9a-f]+$','T',s)
        s=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',s); out.append(i.mnemonic+' '+re.sub(r'0x[0-9a-f]+|\b\d+\b','N',s))
    return out
A=_s.argv[1:]; MIN=float(A[0]) if A else 0.9; LO=int(A[1]) if len(A)>1 else 60; HI=int(A[2]) if len(A)>2 else 1500
ok=[e for e in fn if e[2] in('unattributed','named_unfiled') and LO<=e[1]<=HI]
B={}; inv=collections.defaultdict(list)
for e in ok:
    va=int(e[0],16); b=body(va,e[1]); B[va]=b
    if va in done:
        for g in {hash(tuple(b[k:k+4])) for k in range(len(b)-3)}: inv[g].append(va)
res=[]
for e in ok:
    va=int(e[0],16)
    if va in done: continue
    b=B[va]; c=collections.Counter()
    gs={hash(tuple(b[k:k+4])) for k in range(len(b)-3)}
    for g in gs:
        l=inv.get(g,())
        if len(l)<400:
            for w in l: c[w]+=1
    best=(0,None)
    for w,_ in c.most_common(6):
        r=difflib.SequenceMatcher(None,b,B[w],autojunk=False).ratio()
        if r>best[0]: best=(r,w)
    if best[0]>=MIN: res.append((round(best[0],3),e[1],'%X'%va,'%X'%best[1],va in att))
res.sort(reverse=True); pickle.dump(res,open(_R+'/work/_near/sim.pkl','wb'))
print(len(res)); print(collections.Counter(int(r[0]*100) for r in res))
for r in res[:80]: print(*r)
