# surv.py out.json workers : score every attempted best.cpp of a function that is still open
import sys,os,re,glob,json,time
import where; from common import *
import capstone,idx,difflib,ltcg
from concurrent.futures import ThreadPoolExecutor
out=sys.argv[1]; W=int(sys.argv[2]); R='/home/claude/iblis-2r/queue/'; F=functions(); TAB=ltcg.table(False)
raw={x[0][-9:]:x for x in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']}
D=json.load(open(out)) if os.path.exists(out) else {}
L=[]
for f in glob.glob(R+'attempted/*/best.cpp'):
    v=f.split('/')[-2]
    if v in D or os.path.isdir(R+'matched/'+v) or os.path.isdir(R+'submitted/'+v): continue
    if raw.get(v,[0,0,'middleware'])[2] in('middleware','library','protected'): continue
    s=open(f,errors='replace').read()
    bad=[w for w in ('__restrict','_ReadWriteBarrier','#pragma optimize','__asm','opt:s') if w in s]
    if re.search(r'\*\s*\(\s*volatile|volatile\s+[\w ]+\*\s*(const\s*)?>?\s*\(|<\s*(const )?volatile|<\s*[\w ]+ volatile',s): bad.append('volatile')
    L.append((v,f,bad))
print(len(L),'to do',flush=True)
def norm(i):
    s=i.op_str
    if (i.mnemonic[0]=='j' or i.mnemonic=='call') and s.startswith('0x'): s='T' if i.mnemonic!='call' else 'F'
    return i.mnemonic+' '+re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',s)
os.makedirs('/tmp/su',exist_ok=True)
def sc(a):
    v,f,bad=a
    try:
        va=int(v,16); n=F[va_key(va)]['size']; o='/tmp/su/%s.obj'%v
        r=compile_unit(f,o)
        if not r[0]: return v,-1,0,n,bad
        obj=Obj(o); os.remove(o); defs,refs=markers(f); nm=[a for a,x in defs.items() if x==va]
        g=[s for s in obj.symbols.values() if s['type']==0x20 and s['sec']>0 and nm and undecorate_base(s['name']).split('::')[-1]==nm[0].split('::')[-1]]
        if not g: return v,-1,0,n,bad
        g=g[0]
        def mk(y):
            b=undecorate_base(y['name'])
            return refs.get(b,defs.get(b)) or (lambda m:int(m[1],16) if m else None)(re.search(r'0000000(14[0-9A-Fa-f]{7})',y['name']))
        for h in (False,True):
            o2,recs=ltcg.strip(obj,g,mk,TAB,h)
            if o2 is not None: obj=o2; g=o2.symbols[g['idx']]; break
        d=obj.sections[g['sec']-1]['data'][g['value']:]
        dis=lambda b,x:[norm(i) for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64).disasm(b,x)]
        A,B=dis(d,0),dis(idx.rd(va,n),va)
        if abs(len(A)-len(B))>.2*len(B): return v,0,len(d),n,bad
        return v,difflib.SequenceMatcher(None,A,B,autojunk=False).ratio(),len(d),n,bad
    except Exception as e: return v,-2,0,0,[str(e)[:60]]
t0=time.time(); T=float(os.environ.get('T','1e9'))
with ThreadPoolExecutor(W) as ex:
    for i in range(0,len(L),64):
        if time.time()-t0>T: break
        for r in ex.map(sc,L[i:i+64]): D[r[0]]=r[1:]
        json.dump(D,open(out,'w')); print(len(D),int(time.time()-t0),flush=True)
print('done')
