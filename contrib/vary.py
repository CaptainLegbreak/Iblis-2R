#!/usr/bin/env python3
"""Try many shapes of one source at once: python3 contrib/vary.py <VA without 0x> <template.cpp> [max variants]

The template is a candidate with choices written {{a||b||c}} ({{name:a||b}} links choices of the same name). Every
combination (a random sample above max, default 400) is compiled with the project flags (tools/common.py
compile_units, about 40 a second) in a temporary folder and ranked by how many instructions differ from the image;
the last lines show the best result each choice reached, which says what matters. The best source is copied to
<temporary folder>/iblis_vary/<VA>.best.cpp: compare that with match.py --scratch, which stays the only judge.
"""
import sys,os,re,itertools,random,difflib,shutil,struct,json,tempfile
ROOT_=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0,os.path.join(ROOT_,'tools'))
sys.argv[2:3]=[os.path.abspath(sys.argv[2])] if len(sys.argv)>2 else sys.exit(__doc__); os.chdir(ROOT_)
from common import *
import pgo,capstone,multiprocessing as mp
VA=sys.argv[1]; T=open(sys.argv[2]).read(); MAX=int(sys.argv[3]) if len(sys.argv)>3 else 400
CH=[]; parts=[]; names={}
pos=0
for m in re.finditer(r'\{\{(?:(\w+):)?(.*?)\}\}(?!\})',T,re.S):
    parts.append(T[pos:m.start()]); pos=m.end(); o=m.group(2).split('||'); n=m.group(1)
    if n and n in names: parts.append((names[n],o)); continue
    if n: names[n]=len(CH)
    parts.append((len(CH),o)); CH.append(len(o))
parts.append(T[pos:])
def render(c): return ''.join(p if isinstance(p,str) else p[1][c[p[0]]] for p in parts)
total=1
for c in CH: total*=c
if total<=MAX: combos=list(itertools.product(*[range(c) for c in CH]))
else:
    random.seed(1); s=set()
    while len(s)<MAX: s.add(tuple(random.randrange(c) for c in CH))
    combos=list(s)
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
def cold(code):
    I=list(md.disasm(code,0)); A={i.address:k for k,i in enumerate(I)}
    def bad(t):
        k=A.get(t); return k is not None and I[k].mnemonic=='call' and k+1<len(I) and I[k+1].op_str=='r9d, r9d'
    T=[int(i.op_str,16) for i in I if i.mnemonic[0]=='j' and re.match(r'0x[0-9a-f]+$',i.op_str)]; T=[t for t in T if bad(t)]
    o=sorted(set(T)); return tuple(o.index(t) for t in T)
def clean(L):
    # the unused message argument of an assert (match.py removes it)
    return [l for i,l in enumerate(L) if not (l=='lea rdx, [rip]' and i+1<len(L) and 'exit' not in l and any(z.startswith('xor r9d') for z in L[i+1:i+3]) and any(z=='call X' for z in L[max(0,i-1):i]))]
SZ=functions()[va_key('0x'+VA)]['size']
COLD=cold(Image(settings()['image']).read(int(VA,16)-BASE,SZ))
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
            cd=cold(cut(O,sec,x,y))
            if cd!=COLD: bad+=1; open('%s/v%d.cold'%(d,i),'w').write('%s want %s'%(cd,COLD))
            open('%s/v%d.dis'%(d,i),'w').write('\n'.join(L)); open('%s/v%d.txt'%(d,i),'w').write('\n'.join('%s %s'%(L[i1:i2],ORIG[j1:j2]) for t_,i1,i2,j1,j2 in sm.get_opcodes() if t_!='equal')); out.append((bad,y-x,i,c))
        except Exception as e: out.append((9998,repr(e)[:60],i,c))
    return out
if __name__=='__main__':
    n=4; idx=list(enumerate(combos)); B=min(25,max(1,(len(idx)+n-1)//n)); ch=[(k,idx[j:j+B]) for k,j in enumerate(range(0,len(idx),B))]
    with mp.Pool(n) as p: R=[r for x in p.imap_unordered(work,ch) for r in x]
    R.sort(key=lambda r:(r[0],abs(r[1]-SZ) if isinstance(r[1],int) else 9999))
    import pickle;open('/tmp/vary_last','w').write('\n'.join(repr(r) for r in R));print('variants %d of %d, orig %d B %d insns'%(len(R),total,SZ,len(ORIG)))
    for r in R[:12]: print(r)
    if R[0][0]==9999:
        ok,out=compile_unit([os.path.join(p,f) for p,_,fs in os.walk(D) for f in fs if f=='v0.cpp'][0],os.path.join(D,'x.obj')); print('first compile error:',out[-900:])
    best=R[0]; shutil.copy([os.path.join(p,f) for p,_,fs in os.walk(D) for f in fs if f=='v%d.cpp'%best[2]][0],os.path.join(TMP,VA+'.best.cpp'))
    # marginal effect of each choice
    for q,cn in enumerate(CH):
        print('choice %d:'%q,' '.join('%d=%s'%(v,min([r[0] for r in R if r[3][q]==v] or [None])) for v in range(cn)))
