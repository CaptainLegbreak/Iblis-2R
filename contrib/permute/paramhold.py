#!/usr/bin/env python3
"""Puts parameters of a near miss through a small class with a constructor: python3 contrib/permute/paramhold.py OUTDIR [VA ...]

In a function with a stack cookie the compiler keeps a parameter's home slot free while the parameter goes on to a call. The
image often saves a register there, and ours then has a larger frame or other slots. `ParamHold<T> tX(x);` near the top, with
tX.v at every use, gives the slot away (docs/MATCHING_LESSONS.md, "A parameter's home slot in a function with a stack cookie").
This tries every set of parameters of the unfinished sources in queue/attempted and writes the ones that come closer to
OUTDIR/<VA>.cpp. With no VA: every unfinished function with a cookie whose image saves registers in the home slots. "all" takes
every unfinished function with a cookie. Claim a function, copy its file to work/<VA>/candidate.cpp and judge it with
tools/match.py as usual. A distance of 0 here can still miss a jump target.
"""
import sys,re,os,itertools,shutil,difflib,tempfile
ROOT_=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0]=[os.path.join(ROOT_,'tools')]
from common import *
import pgo,capstone,multiprocessing as mp
CLASS='''// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

'''
D=os.path.join(tempfile.gettempdir(),'iblis_paramhold')
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
def dis(b): return [(i.mnemonic,i.op_str) for i in md.disasm(b,0)]
def norm(L): return [m+' '+(re.sub(r'rip( [+-] 0x\w+)?','rip',o) if m[0]!='j' and m!='call' else '') for m,o in L]
def home_saves(b):
    """Registers the code stores in the four home slots of its caller's frame."""
    sp=psh=0; r=[]
    for n,(m,o) in enumerate(dis(b)):
        if m=='push' and n<14: psh+=8
        q=re.match(r'rsp, (0x\w+|\d+)$',o)
        if m=='sub' and q and not sp: sp=int(q[1],0)
        q=re.match(r'qword ptr \[rsp \+ (\w+)\], (rbx|rbp|rsi|rdi|r1[2-5])$',o) if m=='mov' else None
        if q and 0<=int(q[1],0)-sp-psh-8<32: r.append(q[2])
    return r
def split(a):
    r=[]; d=0; c=''
    for ch in a:
        d+=(ch in '(<[{')-(ch in ')>]}')
        if ch==',' and d==0: r.append(c); c=''
        else: c+=ch
    return r+[c] if c.strip() else r
def end(s,i,o,c):
    d=0
    for z in range(i,len(s)):
        d+=(s[z]==o)-(s[z]==c)
        if d==0: return z
    return -1
def variants(va,s):
    for m in re.finditer(r'//[^\n]*0x0*%s\b[^\n]*\n'%va,s,re.I):
        i=m.end(); b=s.find('{',i); p=s.find('(',i); sc=s.find(';',i)
        if b<0 or p<0 or p>b or 0<sc<b: continue
        e=end(s,p,'(',')'); z=end(s,b,'{','}'); body=s[b+1:z]; P=[]
        for k,a in enumerate(split(s[p+1:e])):
            q=re.match(r'\s*(.*?[\s\*&])(\w+)\s*$',a,re.S)
            if q and q[1].strip() not in ('const','unsigned') and re.search(r'(?<![\w.>])%s\b'%q[2],body): P.append((k,q[1].strip(),q[2]))
        out=[]
        for n in range(1,len(P)+1):
            for S in itertools.combinations(P,n):
                b2=body; pre=''
                for k,t,nm in S:
                    b2=re.sub(r'(?<![\w.])(?<!->)%s\b(?!\s*:)'%nm,'t_%s.v'%nm,b2); pre+='\n    ParamHold<%s> t_%s(%s);'%(t,nm,nm)
                out.append((tuple(k for k,_,_ in S),s[:m.start()]+CLASS+s[m.start():b+1]+pre+b2+s[z:]))
        return out[:31]
    return []
def one(va):
    try:
        src=open('queue/attempted/%s/best.cpp'%va,errors='replace').read(); G=[((),src)]+variants(va,src)
        if len(G)==1: return va,None,None
        B=norm(dis(Image(settings()['image']).read(int(va,16)-BASE,functions()[va_key('0x'+va)]['size'])))
        d=os.path.join(D,va); os.makedirs(d); fs={}
        for i,(k,s) in enumerate(G): f='%s/v%d.cpp'%(d,i); open(f,'w').write(s); fs[f]=(k,s)
        R=[]
        for f,ob in compile_units(list(fs)).items():
            if not ob: continue
            O=Obj(ob); defs,_=markers(f); t=[q for q,w in defs.items() if va_key(w)==va_key('0x'+va)][0].split('::')[-1]
            s=[x for x in O.functions() if undecorate_base(x['name']).split('::')[-1]==t][0]
            try:
                if pgo.interesting(O,s):
                    O2,_=pgo.normalise(O,s)
                    if O2 is not None: O=O2; s=O.symbols[s['idx']]
            except Exception: pass
            sec,x,y=O.extent(s); A=norm(dis(sec['data'][x:y])); k,c=fs[f]
            R.append((sum(max(i2-i1,j2-j1) for g,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes() if g!='equal'),len(k),k,c))
        base=[r[0] for r in R if not r[1]]; shutil.rmtree(d,ignore_errors=True)
        return va,base[0] if base else None,min(R,key=lambda r:r[:3])
    except Exception as e: return va,None,None
if __name__=='__main__':
    if len(sys.argv)<2: sys.exit(__doc__)
    out=os.path.abspath(sys.argv[1]); os.chdir(ROOT_); os.makedirs(out,exist_ok=True); shutil.rmtree(D,ignore_errors=True); os.makedirs(D)
    every=sys.argv[2:]==['all']; want=[] if every else ['%09X'%int(v,16) for v in sys.argv[2:]]
    if not want:
        im=Image(settings()['image'])
        for k,f in functions().items():
            v='%09X'%int(k,16)
            if not 60<=f['size']<=4000 or not os.path.exists('queue/attempted/%s/best.cpp'%v) or any(os.path.exists('queue/%s/%s'%(q,v)) for q in ('matched','submitted')): continue
            b=im.read(int(k,16)-BASE,f['size'])
            if b'\x48\x33\xc4' in b[:90] and (every or home_saves(b[:900])): want.append(v)
    print(len(want),'sources',flush=True); n=0
    with mp.Pool(4) as p:
        for va,base,r in p.imap_unordered(one,want):
            if r is None or base is None or r[0]>=base: continue
            n+=1; print(va,'before',base,'best',r[0],'parameters',r[2],flush=True); open('%s/%s.cpp'%(out,va),'w').write(r[3])
    print(n,'closer, in',out)
