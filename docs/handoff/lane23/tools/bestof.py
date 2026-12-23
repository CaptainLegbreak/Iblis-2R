# bestof.py glob : for each VA (file name starts with it) the best scoring source; skips ones in queue/matched|submitted
import sys,os,re,glob
import where; from common import *
import capstone,idx,difflib,json
from concurrent.futures import ThreadPoolExecutor
F=functions()
fs=[f for g in sys.argv[1:] for f in glob.glob(g)]
by={}
for f in fs:
    m=re.match(r'(14[0-9A-F]{7})',os.path.basename(f))
    if m and not os.path.isdir('/home/claude/iblis-2r/queue/matched/'+m[1]) and not os.path.isdir('/home/claude/iblis-2r/queue/submitted/'+m[1]): by.setdefault(m[1],[]).append(f)
def norm(i):
    s=i.op_str
    if (i.mnemonic[0]=='j' or i.mnemonic=='call') and s.startswith('0x'): s='T' if i.mnemonic!='call' else 'F'
    return i.mnemonic+' '+re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',s)
os.makedirs('/tmp/bo',exist_ok=True)
def sc(a):
    v,f=a
    if '__restrict' in open(f).read(): return v,-1,f,0,0
    va=int(v,16); n=F[va_key(va)]['size']; o='/tmp/bo/%s_%s.obj'%(v,abs(hash(f))%10**8)
    r=compile_unit(f,o)
    if not r[0]: return v,-1,f,0,n
    obj=Obj(o); defs,_=markers(f); nm=[a for a,x in defs.items() if x==va]
    if not nm: return v,-1,f,0,n
    g=[s for s in obj.symbols.values() if s['type']==0x20 and s['sec']>0 and undecorate_base(s['name']).split('::')[-1]==nm[0].split('::')[-1]]
    if not g: return v,-1,f,0,n
    d=obj.sections[g[0]['sec']-1]['data'][g[0]['value']:]
    dis=lambda b,x:[norm(i) for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64).disasm(b,x)]
    return v,difflib.SequenceMatcher(None,dis(d,0),dis(idx.rd(va,n),va),autojunk=False).ratio(),f,len(d),n
best={}
with ThreadPoolExecutor(4) as ex:
    for v,q,f,l,n in ex.map(sc,[(v,f) for v in by for f in by[v]]):
        if q>best.get(v,(-1,))[0]: best[v]=(q,f,l,n)
for v,b in sorted(best.items(),key=lambda x:-x[1][0]): print(v,'%.4f'%b[0],b[2],b[3],b[1])
