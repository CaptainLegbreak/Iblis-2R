import sys,os,random,collections; R='/tmp/oc'; sys.path.insert(0,R+'/tools'); os.chdir(R)
from common import *
import match,homeslot
img=Image(settings()['image']); va=0x1407E32A0; cap=[]; N=homeslot.normalise; C=match.Comparer; cargs=[]
def n(o,f,i,v): cap.append((o,f)); return N(o,f,i,v)
class CC(C):
    def __init__(s,*a,**k): cargs.append(a); super().__init__(*a,**k)
homeslot.normalise=n; match.Comparer=CC
r=match.run_build(va_key(va),'tools/homeslot_tests/pushed_1407E32A0.cpp',img,False,'unit'); print(r['status'],len(cap))
o,f=cap[-1]; defs,refs=cargs[-1][2],cargs[-1][3]
F=va-BASE; b,e,info=img.unwind(F); plain=img.read; patch={}
def read(rva,n):
    x=bytearray(plain(rva,n))
    for a,v in patch.items():
        if rva<=a<rva+n: x[a-rva]=v
    return bytes(x)
img.read=read
def judge():
    try: o2,why=N(o,f,img,va)
    except Exception as ex: return 'EXC',repr(ex)[:120]
    if o2 is None: return 'refused',why[0]
    c=C(img,o2,defs,refs)
    try: c.reference(o2.symbols[f['idx']],va,0,'target'); return 'EQUAL',''
    except match.Mismatch as ex: return 'compare differs',str(ex)[:100]
print(judge()); rnd=random.Random(4); cnt=collections.Counter(); code=plain(F,e-b); ln=4+2*plain(info,4)[2]
md=homeslot._md(); I=list(md.disasm(code,0)); D=[F+i.address+i.disp_offset for i in I if homeslot._rsp_mem(i) is not None and i.disp_size==1]
rel=set()
for off,idx,k in o.sections[f['sec']-1]['relocs']: rel.update(range(off-f['value'],off-f['value']+4))
for t in range(int(sys.argv[1])):
    patch.clear(); m=rnd.randrange(4)
    if m==0: a=rnd.choice([x for x in range(len(code)) if x not in rel]); patch[F+a]=rnd.randrange(256)
    elif m==1: a=rnd.randrange(ln); patch[info+a]=rnd.randrange(256)
    elif m==2:
        for a in rnd.sample(D,rnd.randrange(1,4)): patch[a]=rnd.choice([0x48,0x50,0x58,0x60,0x68,0x70,0x20,0x28,0x30])
    else: # swap two whole slots everywhere: same meaning; may be accepted
        x,y=rnd.sample([0x50,0x58,0x60,0x68],2)
        for a in D:
            v=plain(a,1)[0]
            if v&~7 in(x,y): patch[a]=(y if v&~7==x else x)|v&7
    for a in list(patch):
        if plain(a,1)[0]==patch[a]: del patch[a]
    if not patch: continue
    s,w=judge(); cnt[m,s]+=1
    if s in('EQUAL','EXC') and m!=3: print(m,{hex(a-F if a<info or a>=info+64 else a-info):(plain(a,1).hex(),hex(v)) for a,v in patch.items()},s,w)
print(cnt,flush=True)
