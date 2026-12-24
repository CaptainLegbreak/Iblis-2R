#!/usr/bin/env python3
"""Parameter and home-slot forms of a near miss, tried at once: python3 contrib/paramforms.py <VA without 0x> [source.cpp]

For a source that is right but for swapped registers, a register saved one home slot off, a local in the wrong home slot or
a load on the wrong side of a call. Takes the best source on file (queue/equivalent, then queue/attempted) or the one named,
and compiles up to 100 forms of it: each parameter (and each pair) read through a reference, copied, or passed as a
one-member struct by value; one or two unused trailing parameters; an inlined helper with a dropped byte buffer; noalias on
one callee or on all. The best goes to <temporary folder>/iblis_vary/<VA>.best.cpp: judge it with match.py --scratch --src.
Each form is labelled non-original in the source. Two seconds a function. (2r-l35k, 2026-12-24)
"""
import sys,re,os,itertools,subprocess
VA=sys.argv[1]; src=sys.argv[2] if len(sys.argv)>2 else ('queue/equivalent/%s/candidate.cpp'%VA if os.path.exists(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),'queue/equivalent/%s/candidate.cpp'%VA)) else 'queue/attempted/%s/best.cpp'%VA)
ROOT_=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src=os.path.abspath(src) if len(sys.argv)>2 else os.path.join(ROOT_,src)
os.chdir(ROOT_)
s=open(src).read()
m=[x for x in re.finditer(r'//[^\n]*0x0*%s[^\n]*\n'%VA,s,re.I)]
sig=None
for x in m:
    y=re.compile(r'(?:(?://[^\n]*|template[^\n]*)\n)*([^\n;{}]*?\b[\w:~]+\s*\(([^{};]*?)\)\s*(?:const\s*)?(?:noexcept\s*)?)\n?\s*\{').match(s,x.end())
    if y: sig=y; break
if not sig: print(VA,'no signature'); sys.exit(1)
a,b=sig.span(2); ps=s[a:b]; e=sig.end()
def split(t):
    r=[];d=0;c=''
    for ch in t:
        if ch in '(<[': d+=1
        if ch in ')>]': d-=1
        if ch==',' and d==0: r.append(c);c=''
        else: c+=ch
    if c.strip(): r.append(c)
    return [z.strip() for z in r]
P=[p for p in split(ps) if p!='void']
opts=[]
for i,p in enumerate(P):
    q=re.match(r'(.*?[\s\*&])(\w+)$',p,re.S)
    if not q or '&' in p or '[' in p or '=' in p: opts.append([(p,'')]); continue
    T,n=q[1].strip(),q[2]
    if not re.search(r'\b%s\b'%n,s[e:]): opts.append([(p,'')]); continue
    o=[(p,''),('%s p_%s'%(T,n),'\n    %s& %s = p_%s;   // non-original: read through a reference, for the register and home-slot order'%(T,n,n)),('%s p_%s'%(T,n),'\n    %s %s = p_%s;'%(T,n,n)),('Hold_%s<%s> p_%s'%(VA,T,n),'\n    %s %s = p_%s.p;'%(T,n,n))]
    opts.append(o)
x0=x.start()
while x0>0:
    z=s.rfind('\n',0,x0-1)+1
    if s[z:x0].startswith('//') and 'include' not in s[z:x0] and '// 0x' not in s[z:x0]: x0=z
    else: break
combos=[c for c in itertools.product(*[range(len(o)) for o in opts]) if sum(x>0 for x in c)<=2]
tails=['',', int nUnused1',', void* pUnused1, void* pUnused2'] if len(P)<3 else ([''] + ([', int nUnused1'] if len(P)<4 else []))
V=[]
for c in combos:
    for t in tails:
        for db in (0,1):
            pl=', '.join(opts[i][k][0] for i,k in enumerate(c)); hd=''.join(opts[i][k][1] for i,k in enumerate(c))
            if not P: pl=t[2:]
            else: pl+=t
            pre=''
            if 3 in c: pre+='// non-original: a one-member struct by value, for the register order.\ntemplate <typename T_> struct Hold_%s { T_ p; };\n'%VA
            if db: pre+='// non-original: stands for inlined code whose byte buffer the compiler dropped again; it frees the home slots as the original has them.\n__forceinline void DroppedBuffer_%s(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }\n'%VA; hd+='\n    DroppedBuffer_%s(3);'%VA
            if db and sum(c)>0 and len(V)>200: continue
            st=s.rfind('\n',0,sig.start(1))+1
            V.append(((c,t,db),s[:x0]+pre+('\n' if pre else '')+s[x0:a]+pl+s[b:e]+hd+s[e:]))
# noalias on one callee, or on all of them
D=[x for x in re.finditer(r'^(?!inline|static|__|typedef|extern "C"|using|return|//)([\w:\*&<> ]+?\b\w+\([^;{}\n]*\);)(?=[^\n]*//\s*0x)',s[:x0],re.M)]
D=[x for x in D if re.search(r'\b%s\b'%re.search(r'(\w+)\(',x[1])[1],s[x.end():])]
NA='// non-original: the link had seen that it keeps none of the addresses it gets.\n__declspec(noalias) '
for x in D[:14]: V.append((((0,),'noalias '+re.search(r'(\w+)\(',x[1])[1],0),s[:x.start()]+NA+s[x.start():]))
if len(D)>1:
    z=s
    for x in reversed(D): z=z[:x.start()]+NA+z[x.start():]
    V.append((((0,),'noalias all',0),z))
V.sort(key=lambda v:sum(x>0 for x in v[0][0])+(v[0][1]!="")+v[0][2]); V=V[:100]
import sys,os,re,itertools,random,difflib,shutil,struct,json,tempfile
sys.path.insert(0,os.path.join(ROOT_,'tools'))
from common import *
import pgo,capstone,multiprocessing as mp

combos=[(i,) for i in range(len(V))]; total=len(V)
def render(c): return V[c[0]][1]
TMP=os.path.join(tempfile.gettempdir(),'iblis_vary'); D=os.path.join(TMP,VA); shutil.rmtree(D,ignore_errors=True)
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
def norm(code):
    r=[]
    for i in md.disasm(code,0):
        s=i.mnemonic+' '+re.sub(r'rip( [+-] 0x[0-9a-f]+)?','rip',i.op_str)
        if i.mnemonic=='call' and re.match(r'-?0x|\d',i.op_str): s='call X'
        elif i.mnemonic[0]=='j' and re.match(r'-?(0x|\d)',i.op_str): s=i.mnemonic
        if i.mnemonic=='nop': s='nop'
        r.append(s)
    return [re.sub(r'\[(r\w+(?: \+ r\w+(?:\*\d)?)+) \+ 0x1[0-9a-f]{6}\]',r'[\1]',re.sub(r'\[(r\w+(?: \+ r\w+(?:\*\d)?)+) \+ 0x[0-9a-f]{6}\]',r'[\1]',z)) for z in r]
def cut(O,sec,x,y):
    # up to the end of the section when a jump table's labels end the symbol early
    d=sec['data']
    return d[x:] if any(q['name'].startswith('$LN') and q.get('sec')==None for q in ()) or len(d)-y>0 and y-x<SZ else d[x:y]
def clean(L):
    # the unused message argument of an assert (match.py removes it)
    return [l for i,l in enumerate(L) if not (l=='lea rdx, [rip]' and i+1<len(L) and 'exit' not in l and any(z.startswith('xor r9d') for z in L[i+1:i+3]) and any(z=='call X' for z in L[max(0,i-1):i]))]
SZ=functions()[va_key('0x'+VA)]['size']
ORIG=clean(norm(Image(settings()['image']).read(int(VA,16)-BASE,SZ)))
def work(a):
    k,cs=a; d='%s/%d'%(D,k); os.makedirs(d); fs={}
    for i,c in cs:
        f='%s/v%d.cpp'%(d,i); open(f,'w').write(render(c)); fs[f]=(i,c)
    out=[]
    for f,ob in compile_units(list(fs)).items():
        i,c=fs[f]
        if not ob: out.append((9999,0,i,c)); continue
        try:
            O=Obj(ob); defs,_=markers(f)
            t=[k for k,v in defs.items() if va_key(v)==va_key('0x'+VA)][0]
            s=[x for x in O.functions() if undecorate_base(x['name'])==t] or [x for x in O.functions() if undecorate_base(x['name']).split('::')[-1]==t.split('::')[-1]]
            s=s[0]
            if pgo.interesting(O,s):
                O2,n=pgo.normalise(O,s)
                if O2 is not None: O=O2; s=O.symbols[s['idx']]
            sec,x,y=O.extent(s); L=clean(norm(cut(O,sec,x,y)))
            sm=difflib.SequenceMatcher(None,L,ORIG,autojunk=False)
            bad=sum(max(i2-i1,j2-j1) for t_,i1,i2,j1,j2 in sm.get_opcodes() if t_!='equal')
            out.append((bad,y-x,i,c))
        except Exception as e: out.append((9998,repr(e)[:60],i,c))
    return out
if __name__=='__main__':
    n=4; idx=list(enumerate(combos)); B=min(25,max(1,(len(idx)+n-1)//n)); ch=[(k,idx[j:j+B]) for k,j in enumerate(range(0,len(idx),B))]
    with mp.Pool(n) as p: R=[r for x in p.imap_unordered(work,ch) for r in x]
    R.sort(key=lambda r:(r[0],abs(r[1]-SZ) if isinstance(r[1],int) else 9999,r[2]))
    print('variants %d of %d, orig %d B %d insns'%(len(R),total,SZ,len(ORIG)))
    for r in R[:4]: print(r[:3],V[r[3][0]][0])
    print(VA,'base',[r[0] for r in R if r[3][0]==0],'best',R[0][0])
    if R[0][0]==9999:
        ok,out=compile_unit([os.path.join(p,f) for p,_,fs in os.walk(D) for f in fs if f=='v0.cpp'][0],os.path.join(D,'x.obj')); print('first compile error:',out[-900:])
    best=R[0]; shutil.copy([os.path.join(p,f) for p,_,fs in os.walk(D) for f in fs if f=='v%d.cpp'%best[2]][0],os.path.join(TMP,VA+'.best.cpp'))
