#!/usr/bin/env python3
"""Compile many sources of many functions in one go and score each against the image (2r-l42k).

One function costs one compile, about 50 a second on four cores, so one idea can be tried on every open function in a
minute. The score is contrib/vary.py's: how many normalised instructions differ (0 can still be DIFF for match.py, which
stays the only judge). run(items) takes (VA, tag, source) and gives (score, our size, the original's size, VA, tag).
"""
import sys,os,re,itertools,random,difflib,shutil,struct,json,tempfile
ROOT_=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0,os.path.join(ROOT_,'tools'))
os.chdir(ROOT_)
from common import *
import pgo,capstone,multiprocessing as mp
TMP=os.path.join(tempfile.gettempdir(),'iblis_sweep','%d'%os.getpid())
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
F=functions(); IMG=Image(settings()['image'])
import importlib.util
GEN=None; DIFFS=False; DT=[]
def one(f,ob,VA):
    global SZ
    e=F.get(va_key('0x'+VA)); SZ=e['size']; raw=IMG.read(int(VA,16)-BASE,SZ); COLD=cold(raw); ORIG=clean(norm(raw))
    O=Obj(ob); defs,_=markers(f)
    t=[k for k,v in defs.items() if va_key(v)==va_key('0x'+VA)][0]
    s=[x for x in O.functions() if undecorate_base(x['name'])==t] or [x for x in O.functions() if undecorate_base(x['name']).split('::')[-1]==t.split('::')[-1]]
    s=s[0]
    if pgo.interesting(O,s):
        O2,n=pgo.normalise(O,s)
        if O2 is not None: O=O2; s=O.symbols[s['idx']]
    sec,x,y=O.extent(s)
    lb=[q['value'] for q in O.symbols.values() if q['sec']==s['sec'] and q['cls']==6 and q['value']>x]
    if lb and x==0:
        y=len(sec['data'])
        while y>4 and sec['data'][y-4:y]==b'\0\0\0\0': y-=4
    code=cut(O,sec,x,y); L=clean(norm(code))
    sm=difflib.SequenceMatcher(None,L,ORIG,autojunk=False)
    bad=sum(max(i2-i1,j2-j1) for t_,i1,i2,j1,j2 in sm.get_opcodes() if t_!='equal')
    if cold(code)!=COLD: bad+=1
    if DIFFS: DT.append((bad,VA,[(t_,L[i1:i2],ORIG[j1:j2]) for t_,i1,i2,j1,j2 in sm.get_opcodes() if t_!='equal']))
    return bad,y-x,SZ
def work(a):
    k,items=a; d='%s/%d'%(TMP,k); shutil.rmtree(d,ignore_errors=True); os.makedirs(d); fs={}
    for i,(VA,tag,src) in enumerate(items):
        f='%s/v%d.cpp'%(d,i); open(f,'w').write(src); fs[f]=(VA,tag)
    out=[]
    try: R=compile_units(list(fs))
    except (Exception,SystemExit) as e: return [(9997,0,0)+fs[f] for f in fs]
    for f,ob in R.items():
        VA,tag=fs[f]
        if not ob: out.append((9999,0,0,VA,tag)); continue
        try: out.append(one(f,ob,VA)+(VA,tag))
        except Exception as e: out.append((9998,0,0,VA,tag))
    shutil.rmtree(d,ignore_errors=True)
    return out
def run(items,jobs=4,B=24,log=None):
    ch=[(k,items[j:j+B]) for k,j in enumerate(range(0,len(items),B))]
    res=[]
    with mp.Pool(jobs) as p:
        for r in p.imap_unordered(work,ch):
            res+=r
            if log: open(log,'a').write(''.join(json.dumps(x)+'\n' for x in r))
    return res
