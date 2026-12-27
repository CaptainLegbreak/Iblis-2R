"""argset.py: which argument slots do the release's direct call sites set?  argset.json {callee:[sites,[count per slot 0..15]]}"""
import json,collections,re,sys
import judge
from multiprocessing import Pool
RG={}
for i,g in enumerate((('rcx','ecx','cx','cl','xmm0'),('rdx','edx','dx','dl','xmm1'),('r8','r8d','r8w','r8b','xmm2'),('r9','r9d','r9w','r9b','xmm3'))):
    for x in g: RG[x]=i
ST=re.compile(r'^\w+ ptr \[rsp(?: \+ (0x[0-9a-f]+|\d+))?\]$')
NW=('cmp','test','push','jmp','ucomiss','ucomisd','comiss','comisd','bt')
def one(v):
    out=[]
    try: b=judge.orig(v)
    except Exception: return out
    va=int(v,16); cur=set()
    for i in judge.MD.disasm(b,va):
        m=i.mnemonic; t=i.op_str
        if m=='call' or m=='jmp':
            if t.startswith('0x'):
                a=int(t,16)
                if not va<=a<va+len(b): out.append(('%09X'%a,sorted(cur) if m=='call' else None))
                if m=='jmp': continue
            elif m=='jmp': continue
            cur=set(); continue
        if m in NW or m[0]=='j': continue
        d=t.split(',')[0]
        if d in RG: cur.add(RG[d])
        else:
            q=ST.match(d)
            if q:
                o=int(q[1],16) if q[1] else 0
                if 0x20<=o<0x20+12*8 and o%8==0: cur.add(4+(o-0x20)//8)
    return out
if __name__=='__main__':
    C={}
    with Pool(3) as p:
        for l in p.imap_unordered(one,[k[2:].lstrip('0').zfill(9) for k,x in judge.FN.items() if x.get('size')],200):
            for a,s in l:
                if s is None: continue
                e=C.setdefault(a,[0,[0]*16]); e[0]+=1
                for k in s: e[1][k]+=1
    json.dump(C,open('argset.json','w')); print(len(C)); print(C.get('140B58AC0'),C.get('140B653E0'))
