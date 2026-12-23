# fv.py VA template [max] : fast vary, in one process (compile + instruction diff only; no match.py). env N=results T=seconds, HC=1 hill climb (START=a_b_c, SEED)
import where
import sys,re,os,itertools,random,difflib,time
from common import *
import capstone, idx
from concurrent.futures import ThreadPoolExecutor
va=int(sys.argv[1],16); t=open(sys.argv[2]).read(); mx=int(sys.argv[3]) if len(sys.argv)>3 else 200
parts=re.split(r'<<<(.*?)>>>',t,flags=re.S); alts=[p.split('|||') for p in parts[1::2]]; fix=parts[0::2]
import math
tot=math.prod(len(a) for a in alts)
if tot<=mx: combos=list(itertools.product(*[range(len(a)) for a in alts]))
else:
    random.seed(int(os.environ.get('SEED','1'))); base=(0,)*len(alts); combos=[base]
    for i,a in enumerate(alts):
        for k in range(1,len(a)): combos.append(base[:i]+(k,)+base[i+1:])
    S=set(combos)
    while len(S)<min(mx,tot):
        c=tuple(random.randrange(len(a)) for a in alts)
        if c not in S: S.add(c); combos.append(c)
W='/tmp/fv/%X'%va; os.makedirs(W,exist_ok=True)
n=functions()[va_key(va)]['size']; name=None
STRIP=os.environ.get('STRIP','1')=='1'
import ltcg
TAB=ltcg.table(False)
def mk(y,defs,refs):
    nm=undecorate_base(y['name']); 
    for D in (defs,refs):
        if nm in D: return D[nm]
        b=nm.split('::')[-1]
        for k,v in D.items():
            if k.split('::')[-1]==b: return v
    m=re.search(r'0000000(14[0-9A-Fa-f]{7})',y['name'])
    return int(m[1],16) if m else None
def norm(i):
    s=i.op_str
    if (i.mnemonic[0]=='j' or i.mnemonic=='call') and s.startswith('0x'): s='T' if i.mnemonic!='call' else 'F'
    return i.mnemonic+' '+re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',s)
orig=[norm(i) for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64).disasm(idx.rd(va,n),va)]
import hashlib
fnk=lambda k: k if len(k)<200 else 'h'+hashlib.md5(k.encode()).hexdigest()
t0=time.time(); lim=float(os.environ.get('T','55'))
def one(c):
    if time.time()-t0>lim: return None
    k='_'.join(map(str,c)); f='%s/v%s'%(W,fnk(k)); s=fix[0]
    for i,x in enumerate(c): s+=alts[i][x]+fix[i+1]
    open(f+'.cpp','w').write(s); r=compile_unit(f+'.cpp',f+'.obj')
    if not r[0]: return -1,k,str(r[1])[:200]
    obj=Obj(f+'.obj'); defs,_=markers(f+'.cpp'); nm=[a for a,v in defs.items() if v==va][0]
    g=[s for s in obj.symbols.values() if s['type']==0x20 and s['sec']>0 and undecorate_base(s['name']).split('::')[-1]==nm.split('::')[-1]][0]
    if STRIP:
        for h in (False,True):
            o2,recs=ltcg.strip(obj,g,lambda y,M=None:mk(y,defs,_),TAB,h)
            if o2 is not None: obj=o2; g=o2.symbols[g['idx']]; break
    d=obj.sections[g['sec']-1]['data'][g['value']:]
    ours=[norm(i) for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64).disasm(d,0)]
    return difflib.SequenceMatcher(None,ours,orig,autojunk=False).ratio(),k,'%dB/%d'%(len(d),n)
if os.environ.get('HC'):
    # hill climb: from random starts (or START=a_b_c), take the best single change until none helps
    memo={}; rnd=random.Random(int(os.environ.get('SEED','1')))
    with ThreadPoolExecutor(4) as ex:
        def score(cs):
            todo=[c for c in dict.fromkeys(cs) if c not in memo]
            for c,r in zip(todo,ex.map(one,todo)):
                if r: memo[c]=r
            return [(memo[c][0],c) for c in cs if c in memo]
        start=os.environ.get('START'); first=True
        while time.time()-t0<lim and not any(r[0]>=0.99999 for r in memo.values()):
            if start and first: cur=max(score([tuple(map(int,start.split('_')))]))
            else:
                z=score([tuple(rnd.randrange(len(a)) for a in alts) for _ in range(12)])
                if not z: break
                cur=max(z)
            first=False
            while True:
                q,c=cur; z=score([c[:i]+(k,)+c[i+1:] for i,a in enumerate(alts) for k in range(len(a)) if k!=c[i]])
                if not z or max(z)[0]<=q+1e-9: break
                cur=max(z)
    res=list(memo.values())
else:
    with ThreadPoolExecutor(4) as ex: res=[r for r in ex.map(one,combos) if r]
res.sort(reverse=True); print(len(res),'of',tot,'in %.0fs'%(time.time()-t0))
seen={}
for q,k,p in res: seen.setdefault((round(q,4),p),[]).append(k)
for (q,p),ks in list(seen.items())[:int(os.environ.get('N','8'))]: print('%.4f %s x%d %s'%(q,p,len(ks),' '.join(ks[:3])))
