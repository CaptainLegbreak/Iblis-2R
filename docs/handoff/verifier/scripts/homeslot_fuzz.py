# frameless home slots: random straight-line functions, the "original" a random (often wrong) change of ours; whatever normalise() accepts is run symbolically byte by byte and must do the same
import sys,random,collections; sys.path.insert(0,'/tmp/lay/h/tools')
from common import *
import homeslot
random.seed(int(sys.argv[1])); RN=['rax','rcx','rdx','rbx','rsp','rbp','rsi','rdi','r8','r9','r10','r11','r12','r13','r14','r15']; CS={3,5,6,7,12,13,14,15}
def enc(op):
    k,reg,d,sz=op
    if k=='xor': return bytes([0x48|(4 if reg>7 else 0)|(1 if d>7 else 0),0x33,0xC0|(reg&7)<<3|(d&7)])
    rex=(8 if sz==8 else 0)|(4 if reg>7 else 0); p=bytes([0x40|rex]) 
    return p+bytes([0x89 if k=='st' else 0x8b,0x44|(reg&7)<<3,0x24,d])
class Img:
    def __init__(s,code,uw): s.c=code; s.u=uw
    def read(s,rva,n):
        b=s.c if rva==0x1000 else s.u; return (b+b'\0'*n)[:n]
    def unwind_chain(s,rva): return [(0x1000,0x1000+len(s.c),0x2000)]
def uw(ops):
    codes=[]; off=0
    for i,o in enumerate(ops):
        off+=len(enc(o))
        if o[0]=='st' and o[1] in CS and o[3]==8 and i<3: codes.append((off,o[1],o[2]//8))
    pro=codes[-1][0] if codes else 0
    b=bytes([1,pro,2*len(codes),0])
    for of,r,s in reversed(codes): b+=bytes([of,4|r<<4,s,0])
    return b
def mk(code,u):
    class O: pass
    o=O(); o.sections=[dict(name='.text',data=code,relocs=[]),dict(name='.xdata',data=u,relocs=[]),dict(name='.pdata',data=bytes(4)+struct.pack('<I',len(code))+bytes(4),relocs=[(0,1,'ADDR32NB'),(4,1,'ADDR32NB'),(8,2,'ADDR32NB')])]
    o.symbols={1:dict(name='f',sec=1,value=0,type=0x20),2:dict(name='$unwind$f',sec=2,value=0,type=0)}; return o
def sim(ops,ren):
    # registers and stack bytes hold symbols; an untouched home slot byte is named by the slot it stands for on our side
    R={r:[('r',r,i) for i in range(8)] for r in range(16)}; M={}
    def rd(a):
        if a in M: return M[a]
        s=a//8
        return ('u',ren.get(s,s) if 1<=s<=4 else s,a%8)
    n=0
    for k,reg,d,sz in ops:
        if k=='st':
            for i in range(sz): M[d+i]=R[reg][i]
        elif k=='ld': R[reg]=[rd(d+i) if i<sz else 0 for i in range(8)]
        else: n+=1; R[reg]=[('x',n,R[reg][i],R[d][i]) for i in range(8)]
    return {r:tuple(v) for r,v in R.items()},{a:v for a,v in M.items() if a>=40}
C=collections.Counter(); N=int(sys.argv[2]); bad=0
for t in range(N):
    regs=[0,1,2,8,9,10,3,7]; ops=[]
    sv=random.sample([3,7,6],random.choice([0,1,1,2])); sl=random.sample([8,16,24,32],len(sv)); ops+=[('st',r,s,8) for r,s in zip(sv,sl)]
    for _ in range(random.randint(1,5)):
        k=random.choice(['st','ld','xor','st','ld']); r=random.choice(regs[:6]+sv)
        if k=='xor': ops.append((k,r,random.choice(regs),8))
        else:
            sz=random.choice([8,8,4]); ops.append((k,r,random.choice([8,16,24,32,40])+(random.choice([0,4]) if sz==4 else 0),sz))
    ops+=[('ld',r,s,8) for r,s in zip(sv,sl)]
    mode=random.random(); per=random.sample([1,2,3,4],4); m={i+1:per[i] for i in range(4)}
    if mode<.25: m={i:i for i in m}; a,b=random.sample([1,2,3,4],2); m[a],m[b]=b,a
    o2=[]
    for i,o in enumerate(ops):
        o=list(o)
        if o[0]!='xor':
            s=o[2]//8
            if 1<=s<=4 and (mode<.8 or random.random()<.6): o[2]=m[s]*8+o[2]%8
            if mode>.9 and random.random()<.3: o[2]=random.choice([8,16,24,32,40])+o[2]%8
        o2.append(tuple(o))
    a=b''.join(map(enc,ops))+b'\xc3'; b=b''.join(map(enc,o2))+b'\xc3'
    if a==b or len(a)!=len(b): C['same']+=1; continue
    obj=mk(a,uw(ops))
    new,why=homeslot.normalise(obj,obj.symbols[1],Img(b,uw(o2)),0x140001000)
    if new is None: C['refused: '+why[0][:70]]+=1; continue
    if new.sections[0]['data']!=b: C['accepted, still differs']+=1; continue
    if new.sections[1]['data']!=uw(o2): C['accepted, unwind record differs (compare fails)']+=1; continue
    # the renaming the pass used: our slot -> theirs; name their untouched slots by ours
    ren={y[2]//8:x[2]//8 for x,y in zip(ops,o2) if x[0]!='xor' and 1<=x[2]//8<=4}
    same=sim(ops,{})==sim(o2,ren); C['EQUAL, same meaning' if same else 'EQUAL, WRONG']+=1
    if not same and bad<4: bad+=1; print(why); print([(o[0],RN[o[1]],hex(o[2]),o[3]) for o in ops]); print([(o[0],RN[o[1]],hex(o[2]),o[3]) for o in o2])
for k,v in C.most_common(): print(v,k)
