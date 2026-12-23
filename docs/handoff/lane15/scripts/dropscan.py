# dropscan.py VA:ARG ... : count the call sites of each callee and what they do with that argument; writes /tmp/dropscan.json
import where
import sys,struct,bisect,json,re
import idx,capstone
from common import *
import ltcg
pairs=[(int(x.split(':')[0],16),int(x.split(':')[1])) for x in sys.argv[1:]]
want={v:0 for v,_ in pairs}
print(len(want))
fn=json.load(open(where.REPO+'/build/functions.json'))['functions']
F=sorted((int(e[0],16),e[1]) for e in fn); K=[f[0] for f in F]
import numpy as np
sites={}
for s in idx.secs:
    if not (s[0].rstrip(b'\0')==b'.text' or b'text' in s[0]): continue
    b=np.frombuffer(idx.img[s[4]:s[4]+s[3]],dtype=np.uint8); base=0x140000000+s[2]
    for op in (0xE8,0xE9):
        p=np.nonzero(b[:-5]==op)[0]
        d=b[p+1].astype(np.int64)|(b[p+2].astype(np.int64)<<8)|(b[p+3].astype(np.int64)<<16)|(b[p+4].astype(np.int64)<<24)
        d=np.where(d>=1<<31,d-(1<<32),d); t=base+p+5+d
        for i in np.nonzero(np.isin(t,np.array(list(want),dtype=np.int64)))[0]:
            sites.setdefault(int(t[i]),[]).append((base+int(p[i]),op))
md=ltcg._md(); cache={}
out={}
for v,a in pairs:
    n=st=0; bad=[]
    for (x,op) in sites.get(v,[]):
        i=bisect.bisect_right(K,x)-1; f,l=F[i]
        if x>=f+l: bad.append('%X outside'%x); continue
        if f not in cache: cache[f]=list(md.disasm(idx.rd(f,l),f))
        I=cache[f]; k=next((q for q,z in enumerate(I) if z.address==x),None)
        if k is None: continue
        n+=1; starts=set()
        for q in range(k-1,max(-1,k-25),-1):
            z=I[q]
            if z.mnemonic in('call','ret') or (z.mnemonic=='jmp'): break
            if a<4 and ltcg._writes(z,ltcg.ARG_REGS[a]):
                r=any(ltcg._reads(y,ltcg.ARG_REGS[a]) for y in I[q+1:k])
                bad.append('%X writes at %X%s: %s %s'%(x,z.address,' (read before the call)' if r else '',z.mnemonic,z.op_str)); break
            if a>=4 and ltcg._stack_store(z,a): bad.append('%X stack %X'%(x,z.address)); break
    # callee: first use
    l=dict(F).get(v); first=None
    for z in md.disasm(idx.rd(v,l or 64),v):
        if a<4:
            if ltcg._reads(z,ltcg.ARG_REGS[a]) and not (z.mnemonic=='xor'): first='READ '+z.mnemonic+' '+z.op_str; break
            if ltcg._writes(z,ltcg.ARG_REGS[a]) or z.mnemonic=='call': first='ok '+z.mnemonic; break
    out['%X:%d'%(v,a)]=dict(arg=a,sites=n)
    print('%X arg %d sites %d callee %s %s'%(v,a,n,first,'; '.join(bad[:3])))
json.dump(out,open('/tmp/dropscan.json','w'))
