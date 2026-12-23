#!/usr/bin/env python3
"""Cross-reference D2R functions with Iblis-Codex (1.14d) by growing outwards from the known pairs, and add the result to build/codex_pairs.json.

  codex_xref.py --test [seed]   hold 90 of the known pairs back and count how many come out right (2026-12-22: 34 of 34, then 55 of 56, the odd one a second name)
  codex_xref.py --write         write the pairs (method "growth", with the lead over the runner-up as "margin")
  codex_xref.py                 only count

Needs ~/refs/Iblis-Codex and the image. Seeds: functions whose name Codex has once (names.csv, build/registry.json) and the high pairs of
tools/codex_pairs.py. A candidate is scored by the known functions both call (Codex callees are followed three levels down, since link-time code
generation inlined many), by known callers, by constants (rare ones count more; Codex enums and defines are resolved), strings and size. Each round
takes only one-to-one matches with a clear lead, then uses them for the next. Run it again when many more functions have names: it only gets better.
Rerun it after tools/codex_pairs.py, which writes the file anew. The file holds addresses and names only.
"""
import csv,json,collections,os,re,struct,sys,math,random,multiprocessing as mp
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R); sys.path.insert(0,'tools')
CX=os.path.expanduser('~/refs/Iblis-Codex')
if not os.path.isdir(CX+'/Source'): sys.exit('no Iblis-Codex checkout at '+CX)
import capstone
from capstone import x86
from common import settings
# ---- Codex: per function text, callees, numbers, strings
cname={}
for r in csv.DictReader(open(CX+'/names.csv')): cname[r['name']]=int(r['address'],16)
mark=re.compile(r'^//\s*0x([0-9A-Fa-f]{6,8})\s*$')
cf={}
strip=lambda s: re.sub(r'/\*.*?\*/',' ',re.sub(r'//[^\n]*','',s),flags=re.S)
defs={}
for d,_,fs in os.walk(CX+'/Source'):
    for f in fs:
        if not f.lower().endswith(('.cpp','.c','.h')): continue
        p=os.path.join(d,f); L=open(p,errors='replace').read().split('\n')
        for m in re.finditer(r'^\s*#define\s+(\w+)\s+\(?(-?0x[0-9A-Fa-f]+|-?\d+)[uUlL]*\)?\s*$','\n'.join(L),re.M): defs[m[1]]=int(m[2],0)
        for m in re.finditer(r'\b([A-Z][A-Z0-9_]{3,})\s*=\s*(-?0x[0-9A-Fa-f]+|-?\d+)','\n'.join(L)): defs.setdefault(m[1],int(m[2],0))
        i=0
        while i<len(L):
            m=mark.match(L[i])
            if m:
                a=int(m[1],16); dep=0; st=False; b=[]
                for l in L[i+1:]:
                    c=re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'','""',l.split('//')[0]); b.append(l); dep+=c.count('{')-c.count('}'); st|='{' in c
                    if st and dep<=0: break
                    if not st and ';' in c and len(b)>30: break
                cf[a]=(os.path.relpath(p,CX),'\n'.join(b))
            i+=1
num=re.compile(r"(?<![\w.])(0x[0-9A-Fa-f]+|\d+)[uUlL]*(?![\w.])")
C={}
rev={v:k for k,v in cname.items()}
for a,(f,t) in cf.items():
    s=strip(t); strs=set(x for x in re.findall(r'"((?:\\.|[^"\\])*)"',s) if len(x)>4 and not re.search(r'\.\.?\\\\|\.cpp|\.h$',x,re.I)); s2=re.sub(r'"(?:\\.|[^"\\])*"','""',s)
    ids=set(re.findall(r'\b[A-Za-z_]\w*\b',s2)); cal={cname[i] for i in ids if i in cname and cname[i]!=a}
    ns=collections.Counter(int(x,0) if not re.fullmatch(r'0\d+',x) else int(x) for x in num.findall(s2) if x)
    for i in ids:
        if i in defs: ns[abs(defs[i])]+=1
    C[a]=dict(name=rev.get(a,''),file=f,calls=cal,nums=set(ns),strs=strs,len=len(s2))
print('codex functions',len(C))
# ---- D2R
D=open(settings()['image'],'rb').read(); pe=struct.unpack_from('<I',D,0x3c)[0]; n,opt=struct.unpack_from('<H',D,pe+6)[0],struct.unpack_from('<H',D,pe+20)[0]
S=[struct.unpack_from('<IIII',D,pe+24+opt+40*i+8) for i in range(n)]
def rd(r,k):
    for vs,va,rs,ro in S:
        if va<=r<va+max(vs,rs): return D[ro+r-va:ro+r-va+k]
    return b''
fj=json.load(open('build/functions.json')); F={int(f[0],16):f for f in fj['functions']}; frag=collections.defaultdict(list)
for x in fj.get('fragments',[]): frag[int(x[2],16)].append((int(x[0],16),x[1]))
cg={int(k,16):{int(y,16) for y in v} for k,v in json.load(open('build/callgraph.json'))['callees'].items()}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=True; B=0x140000000
G={}
for va,f in F.items():
    if f[2] in('middleware','protected','missing'): continue
    if not (0x1401F0000<=va<0x140480000 or 0x140040000<=va<0x140240000 or 0x1407B0000<=va<0x1407F0000): continue
    ns=set(); st=set(); cnt=0
    for a,l in [(va,f[1])]+frag.get(va,[]):
        for i in md.disasm(rd(a-B,l),a):
            cnt+=1
            if i.mnemonic in('call',) or i.group(capstone.CS_GRP_JUMP): continue
            for o in i.operands:
                if o.type==x86.X86_OP_IMM:
                    v=o.imm&0xffffffffffffffff
                    if v>=1<<63: v=(1<<64)-v
                    elif 1<<31<=v<1<<32: ns.add((1<<32)-v)
                    if i.mnemonic in('sub','add') and i.operands[0].type==x86.X86_OP_REG and i.reg_name(i.operands[0].reg)=='rsp': continue
                    ns.add(v)
                elif o.type==x86.X86_OP_MEM and o.mem.base==x86.X86_REG_RIP and i.mnemonic=='lea':
                    s=rd(i.address+i.size+o.mem.disp-B,200).split(b'\0')[0]
                    if len(s)>4 and all(32<=c<127 for c in s): st.add(s.decode())
    G[va]=dict(calls=cg.get(va,set()),nums=ns,strs=st,n=cnt,size=f[1],name=f[3] if len(f)>3 else '')
print('d2r functions in range',len(G))
byn={}
for a,c in C.items(): byn.setdefault(c['name'],[]).append(a)
seed={}
reg=json.load(open(R+'/build/registry.json'))['functions']
def add(va,n):
    n=n.split('::')[-1]
    if not n or n.startswith('sub_'): return
    if len(byn.get(n,[]))==1 and va in G: seed.setdefault(va,byn[n][0])
for r in csv.DictReader(open(R+'/names.csv')): add(int(r['address'],16),r['name'])
for k,v in reg.items(): add(int(k,16),v.get('name','') or '')
for p in json.load(open(R+'/build/codex_pairs.json'))['pairs']:
    if p['confidence']=='high' and p['method']!='growth' and int(p['va'],16) in G: seed.setdefault(int(p['va'],16),int(p['codex'],16))
cnt=collections.Counter(seed.values()); seed={k:v for k,v in seed.items() if cnt[v]==1}
# codex: things reachable by inlining: callees two levels down, with a weight; numbers and strings of callees one level down
SM=900
def exp(a,depth=3):
    out={}; fr=[(a,0)]; seen={a}
    while fr:
        nf=[]
        for x,d in fr:
            for y in C.get(x,{}).get('calls',()):
                if y not in out: out[y]=d
                if d<depth and y not in seen and y in C and C[y]['len']<SM: seen.add(y); nf.append((y,d+1))
        fr=nf
    return out
E={a:exp(a) for a in C}
NU={}; ST={}
for a in C:
    n={x:1.0 for x in C[a]['nums']}; s=set(C[a]['strs'])
    for y,d in E[a].items():
        if y in C and C[y]['len']<SM and d<2:
            for x in C[y]['nums']: n.setdefault(x,.6)
            s|=C[y]['strs']
    NU[a]=n; ST[a]=s
dfc=collections.Counter(y for a in C for y in E[a]); dfn=collections.Counter(x for a in C for x in C[a]['nums']); dgn=collections.Counter(x for g in G.values() for x in g['nums'])
N=len(C); M=len(G)
idc=lambda y: math.log(N/(1+dfc[y])); idn=lambda x: min(math.log(N/(1+dfn[x])),math.log(M/(1+dgn[x])))
callers=collections.defaultdict(set)
for v,g in G.items():
    for y in g['calls']: callers[y].add(v)
ccall=collections.defaultdict(set)
for a in C:
    for y in E[a]: ccall[y].add(a)
nidx=collections.defaultdict(set)
for a in C:
    for x in C[a]['nums']:
        if dfn[x]<60 and x>=16: nidx[x].add(a)
sidx=collections.defaultdict(set)
for a in C:
    for s in ST[a]: sidx[s].add(a)
def score(v,K,topk=5,skip=()):
    g=G[v]; A={K[y] for y in g['calls'] if y in K}; P={K[y] for y in callers[v] if y in K}
    cand=set()
    for y in A:
        if len(ccall[y])<1500: cand|=ccall[y]
    for p in P: cand|=set(E[p])
    for x in g['nums']: cand|=nidx.get(x,set())
    for s in g['strs']: cand|=sidx.get(s,set())
    tot=sum(idc(y) for y in A)+.001; tn=sum(idn(x) for x in g['nums'] if x>=8)+.001; R_=[]
    for a in cand:
        if a not in C or a in skip: continue
        e=E[a]; h=sum(idc(y)*(1 if e[y]==0 else .8 if e[y]==1 else .6) for y in A if y in e)
        miss=tot-sum(idc(y) for y in A if y in e)
        # what Codex calls directly, is known on the 2R side and is not there (it may be inlined)
        ko=sum(idc(y) for y in C[a]['calls'] if y in KV and y not in A)
        nn=NU[a]; q=sum(idn(x)*nn[x] for x in g['nums'] if x>=8 and x in nn); own=sum(idn(x) for x in C[a]['nums'] if x>=8 and dfn[x]<400)+.001
        qo=sum(idn(x) for x in C[a]['nums'] if x>=8 and dfn[x]<400 and x in g['nums'])
        pc=sum(1 for p in P if a in E[p]); pm=len(P)-pc
        ss=sum(6 for s in g['strs'] if s in ST[a])
        sz=abs(math.log((g['n']*4.5+20)/(C[a]['len']+40)))
        R_.append((h-.8*miss-.25*ko+.9*q-.35*(tn-q)-.35*(own-qo)+ss+3.0*pc-1.0*pm-1.0*sz,a))
    R_.sort(reverse=True); return R_[:topk]
KV=set(seed.values())

def one(v): return v,score(v,K,3,skip=KV)
if __name__=='__main__':
    test='--test' in sys.argv; H=set()
    if test:
        a=[x for x in sys.argv[1:] if x.isdigit()]; random.seed(int(a[0]) if a else 5); ks=sorted(seed); random.shuffle(ks); H=set(ks[:90])
    K={k:v for k,v in seed.items() if k not in H}; info={k:99 for k in K}; todo=[v for v in G if G[v]['n']>=8]
    print('seeds',len(K))
    for rnd,(mg,sc) in enumerate([(9,12),(7,10),(6,9),(5,8),(5,8),(4.5,7),(4.5,7),(4,7),(4,7),(4,7)]):
        KV=set(K.values())
        T=[v for v in todo if v not in K and (any(y in K for y in G[v]['calls']) or any(p in K for p in callers[v]) or G[v]['strs'])]
        with mp.Pool(int(os.environ.get('JOBS','2'))) as P: res=P.map(one,T,chunksize=100)
        best=collections.defaultdict(list); new=0
        for v,s in res:
            if s: best[s[0][1]].append((s[0][0],s[0][0]-(s[1][0] if len(s)>1 else s[0][0]-9),v))
        for a,l in best.items():
            l.sort(reverse=True); s,m,v=l[0]; m2=s-l[1][0] if len(l)>1 else 9
            if m>=mg and s>=sc and m2>=3: K[v]=a; info[v]=round(min(m,m2),1); new+=1
        h=[v for v in H if v in K]; print('round',rnd,'new',new,'total',len(K),*(('held back and found',len(h),'right',sum(K[v]==seed[v] for v in h)) if test else ()),flush=True)
        if not new: break
    if '--write' in sys.argv and not test:
        p='build/codex_pairs.json'; d=json.load(open(p)); d['pairs']=[x for x in d['pairs'] if x['method']!='growth']; have={int(x['va'],16) for x in d['pairs']}|set(); ch={int(x['codex'],16) for x in d['pairs']}
        for v in sorted(K):
            a=K[v]
            if v in have or a in ch: continue
            d['pairs'].append({'va':'0x%016X'%v,'codex':'0x%08X'%a,'codex_name':C[a]['name'],'codex_file':C[a]['file'],'method':'growth' if info[v]!=99 else 'name','confidence':'high' if info[v]>=7 else 'medium','margin':info[v]})
        d['pairs'].sort(key=lambda x:x['va']); json.dump(d,open(p,'w'),indent=1); open(p,'a').write('\n'); print('wrote',len(d['pairs']),'pairs')
