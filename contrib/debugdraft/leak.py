"""leak.py [VA…|all]: calls after which the release still uses a volatile register: the caller knew its callee's registers"""
import sys,json,re,collections
from judge import *
import capstone
from capstone.x86 import *
from multiprocessing import Pool
M2=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); M2.detail=True
REG={}
for n,A in {'rcx':'rcx ecx cx cl ch','rdx':'rdx edx dx dl dh','r8':'r8 r8d r8w r8b','r9':'r9 r9d r9w r9b','r10':'r10 r10d r10w r10b','r11':'r11 r11d r11w r11b','rax':'rax eax ax al ah'}.items():
    for a in A.split(): REG[a]=n
for i in range(6): REG[f'xmm{i}']=f'xmm{i}'
def ins(va):
    b=orig(va); s=int(va,16); L=[]
    for i in M2.disasm(b,s):
        r,w=i.regs_access(); r={REG[i.reg_name(x)] for x in r if i.reg_name(x) in REG}; w={REG[i.reg_name(x)] for x in w if i.reg_name(x) in REG}
        m=i.mnemonic; o=i.op_str
        if m in('xor','sub','xorps','xorpd','pxor') and len(set(o.replace(' ','').split(',')))==1: r=set()
        L.append((i.address,i.size,m,o,r,w))
    return L
def leaks(va):
    try: L=ins(va)
    except Exception: return va,[]
    ix={x[0]:k for k,x in enumerate(L)}; out=[]
    for k,x in enumerate(L):
        if x[2]!='call' or not x[3].startswith('0x'): continue
        st=[(k+1,frozenset(['rcx','rdx','r8','r9','r10','r11','xmm1','xmm2','xmm3','xmm4','xmm5']))]; seen=set(); bad=set(); n=0
        while st and n<400:
            j,live=st.pop(); n+=1
            if j>=len(L) or (j,live) in seen or not live: continue
            seen.add((j,live)); a,sz,m,o,r,w=L[j]
            if m=='push': r=set()
            bad|=live&r
            if m=='call' or m=='int3' or m=='ret': continue
            live=live-w-bad
            if m=='jmp':
                if o.startswith('0x') and int(o,16) in ix: st.append((ix[int(o,16)],live))
                continue
            if m[0]=='j' and o.startswith('0x') and int(o,16) in ix: st.append((ix[int(o,16)],live))
            st.append((j+1,live))
        if bad: out.append(('%09X'%int(x[3],16),x[0]-int(va,16),sorted(bad)))
    return va,out
if __name__=='__main__':
    V=sys.argv[1:]
    if V==['all']: V=sorted({x[0] if isinstance(x,list) else x for x in json.load(open('/home/claude/s/open.json'))}) 
    with Pool(2) as p: R=dict(p.imap_unordered(leaks,V,chunksize=20))
    if len(V)<30: print(R)
    json.dump(R,open('leak.json','w'))
    c=collections.Counter(t for v in R.values() for t in {x[0] for x in v}); print(len(V),'functions,',sum(1 for v in R.values() if v),'with a leak,',len(c),'callees'); print(c.most_common(40))
