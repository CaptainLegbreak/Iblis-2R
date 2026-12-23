import json,sys,struct,re,collections,bisect
import numpy as np
sys.path.insert(0,'/root/scripts'); import scanmem as M
D=M.data; G=json.load(open('/root/sweep/gaps.json')); st=[g[0] for g in G]
def ing(a):
    i=bisect.bisect_right(st,a)-1; return i>=0 and a<G[i][0]+G[i][1]
B=0x140000000; o=M.off(0x1000); t=np.frombuffer(D,np.uint8,count=0x15dae00,offset=o)
idx=np.nonzero((t[:-5]==0xe8)|(t[:-5]==0xe9))[0]; rel=(t[idx+1].astype(np.int64)|t[idx+2].astype(np.int64)<<8|t[idx+3].astype(np.int64)<<16|t[idx+4].astype(np.int64)<<24); rel=np.where(rel>=2**31,rel-2**32,rel); tg=idx+5+rel+B+0x1000
S=collections.defaultdict(list)
fn=json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']; FA=[int(e[0],16) for e in fn]; FL=[e[1] for e in fn]
for i,a in zip(idx,tg):
    a=int(a)
    if ing(a): S[a].append(('call' if t[i]==0xe8 else 'jmp')+' %X'%(int(i)+B+0x1000))
rb=0x7FF76C4C0000
for va,rs in((0x15dc000,0x3ae600),(0x198b000,0x3afa00)):
    w=np.frombuffer(D,np.uint64,count=rs//8,offset=M.off(va)); 
    for base in(B,rb):
        k=np.nonzero((w>=base+0x1000)&(w<base+0x15dbdc0))[0]
        for i in k:
            a=int(w[i])-base+B
            if ing(a): S[a].append('ptr %X'%(va+B+int(i)*8))
P=lambda a:D[M.off(a-B)-1] 
real={}
for a,r in S.items():
    pb=P(a); code=D[M.off(a-B):M.off(a-B)+8]
    q=[x for x in r]
    if (pb in(0xcc,0xc3,0x90) or a%16==0) and code[:1]!=b'\xcc': real[a]=r
print('targets in gaps',len(S),'plausible starts',len(real))
bn=collections.Counter(a>>16<<16 for a in real); print([(hex(k),v) for k,v in bn.most_common(12)])
print([(hex(a),len(r),r[0],D[M.off(a-B):M.off(a-B)+10].hex()) for a,r in sorted(real.items())][:70])
json.dump({hex(a):r for a,r in real.items()},open('/root/sweep/gapfn.json','w'))
