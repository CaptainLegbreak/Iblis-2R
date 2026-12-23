#!/usr/bin/env python3
"""Try many shapes of one source at once: python3 contrib/vary.py <VA without 0x> <template.cpp> [max variants]

The template is a candidate with choices written {{a||b||c}} ({{name:a||b}} links choices of the same name). Every
combination (a random sample above max, default 400) is compiled with the project flags (tools/common.py
compile_units, about 40 a second) in a temporary folder and ranked by how many instructions differ from the image;
the last lines show the best result each choice reached, which says what matters. The best source is copied to
<temporary folder>/iblis_vary/<VA>.best.cpp: compare that with match.py --scratch, which stays the only judge.
"""
import sys,os,re,itertools,random,difflib,shutil,struct,json,tempfile
ROOT_='/home/claude/iblis-2r'
sys.path.insert(0,os.path.join(ROOT_,'tools'))
sys.argv[2:3]=[os.path.abspath(sys.argv[2])] if len(sys.argv)>2 else sys.exit(__doc__); os.chdir(ROOT_)
from common import *
def ext_(O,s):
    """extent, but not stopped by the $LN labels of a jump table (2r-l17k)"""
    sec,x,y=O.extent(s)
    later=[t['value'] for t in O.symbols.values() if t['sec']==s['sec'] and t['value']>s['value'] and t['cls'] in (2,3,6) and not t['name'].startswith('$LN')]
    return sec,x,(min(later) if later else len(sec['data']))
import pgo,capstone,multiprocessing as mp
VA=sys.argv[1]; T=open(sys.argv[2]).read(); MAX=int(sys.argv[3]) if len(sys.argv)>3 else 400
CH=[]; parts=[]; names={}
pos=0
for m in re.finditer(r'\{\{(?:(\w+):)?(.*?)\}\}',T,re.S):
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
        elif i.mnemonic[0]=='j' and re.match(r'-?(0x|\d)',i.op_str): s=i.mnemonic+str(i.size)
        if i.mnemonic=='nop': s='nop'
        r.append(s)
    return r
SZ=functions()[va_key('0x'+VA)]['size']
ORIG=norm(Image(settings()['image']).read(int(VA,16)-BASE,SZ))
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
            sec,x,y=ext_(O,s); L=norm(sec['data'][x:y])
            sm=difflib.SequenceMatcher(None,L,ORIG,autojunk=False)
            bad=sum(max(i2-i1,j2-j1) for t_,i1,i2,j1,j2 in sm.get_opcodes() if t_!='equal')
            out.append((bad,y-x,i,c))
        except Exception as e: out.append((9998,repr(e)[:60],i,c))
    return out
if __name__=='__main__':
    n=4; idx=list(enumerate(combos)); B=min(25,max(1,(len(idx)+n-1)//n)); ch=[(k,idx[j:j+B]) for k,j in enumerate(range(0,len(idx),B))]
    with mp.Pool(n) as p: R=[r for x in p.imap_unordered(work,ch) for r in x]
    R.sort(key=lambda r:(r[0],abs(r[1]-SZ) if isinstance(r[1],int) else 9999))
    print('variants %d of %d, orig %d B %d insns'%(len(R),total,SZ,len(ORIG)))
    for r in R[:12]: print(r)
    if R[0][0]==9999:
        ok,out=compile_unit([os.path.join(p,f) for p,_,fs in os.walk(D) for f in fs if f=='v0.cpp'][0],os.path.join(D,'x.obj')); print('first compile error:',out[-900:])
    best=R[0]; shutil.copy([os.path.join(p,f) for p,_,fs in os.walk(D) for f in fs if f=='v%d.cpp'%best[2]][0],os.path.join(TMP,VA+'.best.cpp'))
    # marginal effect of each choice
    for q,cn in enumerate(CH):
        print('choice %d:'%q,' '.join('%d=%s'%(v,min([r[0] for r in R if r[3][q]==v] or [None])) for v in range(cn)))
