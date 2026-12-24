"""judge2.py OUT LIST: compile in batches (one compiler start for many units), judge each with match.run"""
import sys,os,shutil; sys.path.insert(0,os.getcwd()+'/tools')
from common import *
import common,match
from multiprocessing import Pool
import json as _j
_L=_j.load; _C={}
def load(f,**k):
    n=getattr(f,'name','')
    if not n or k or '/build/' not in str(n) and not str(n).startswith('build/'): return _L(f,**k)
    if n not in _C: _C[n]=_L(f)
    return _C[n]
_j.load=load; _F=common.functions; _FC=[]
def functions(*a,**k):
    if a or k: return _F(*a,**k)
    if not _FC: _FC.append(_F())
    return _FC[0]
common.functions=match.functions=functions
import consistency; consistency.functions=functions
IMG=None; PRE={}; REAL=match.compile_unit
def cu(src,out,extra=()):
    o=PRE.get(os.path.abspath(src))
    if o and not extra: shutil.copy(o,out); return True,''
    return REAL(src,out,extra)
match.compile_unit=cu
def batch(a):
    global IMG
    k,vs=a; IMG=IMG or Image(settings()['image']); d=os.path.join(ROOT,'work/_j2',str(k)); os.makedirs(d,exist_ok=True); PRE.clear(); fs=[]
    for v in vs: shutil.copy(os.path.join(ROOT,'queue/matched',v,'candidate.cpp'),d+'/u%s.cpp'%v); fs.append(d+'/u%s.cpp'%v)
    for s,o in common.compile_units(fs).items():
        if o: os.replace(o,o+'.pre'); PRE[os.path.abspath(s)]=o+'.pre'
    r=[]
    for v,f in zip(vs,fs):
        try: q=match.run(va_key(v),f,IMG,log=False)
        except SystemExit as e: q=dict(status='EXIT',problems=[str(e)])
        except Exception as e: q=dict(status='ERROR',problems=[repr(e)])
        r.append((v,q['status'],' '.join((q.get('problems') or [''])[:2]).replace('\n',' ')[:400]))
    for f in fs+list(PRE.values()): os.path.exists(f) and os.remove(f)
    return r
if __name__=='__main__':
    out=sys.argv[1]; L=[x.strip() for x in open(sys.argv[2])]; done={l.split(' ',1)[0] for l in open(out)} if os.path.exists(out) else set(); L=[v for v in L if v not in done]; print(len(L),flush=True)
    with Pool(int(os.environ.get('J','2'))) as p, open(out,'a') as f:
        for r in p.imap_unordered(batch,[(i,L[i:i+30]) for i in range(0,len(L),30)]):
            for x in r: f.write(' '.join(x)+'\n')
            f.flush()
