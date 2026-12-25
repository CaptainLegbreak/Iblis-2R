#!/usr/bin/env python3
"""Fast random walk: python3 contrib/permute/fastwalk.py VA source.cpp SECONDS [jobs]

The rewrites are those of steps.py; each round compiles 16 of them in one go and ranks them by differing instructions only (as contrib/vary.py does), so
it tries about 8 to 12 sources a second per job, where walk.py's full judge gives one or two. Equal scores are accepted, now and then a worse one, and the jobs
share the best source: <temporary folder>/iblis_fastwalk/VA.best, first line the score, the rest the source. 40 seconds say whether a near miss moves at all.
No new barrier, volatile or __restrict, and at most one empty loop. The score counts dropped arguments the judge would accept, so ask
match.py --scratch about the result, then take back what isn't needed with fastwalk_reduce.py before you submit (2r-l33k).
"""
import sys,os,re,random,time,difflib,shutil,tempfile,collections
R=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); SRCP=os.path.abspath(sys.argv[2]); os.chdir(R); sys.path[:0]=[R+'/contrib/permute',R+'/tools',R+'/contrib']
import multiprocessing as mp
VA,SRC,SECS=sys.argv[1],SRCP,float(sys.argv[3]); J=int(sys.argv[4]) if len(sys.argv)>4 else 4
from common import *
import pgo,capstone,steps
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
kind=lambda k: re.match(r'[A-Z]?[A-Za-z]+',k)[0]
OUT=os.path.join(tempfile.gettempdir(),'iblis_fastwalk'); os.makedirs(OUT,exist_ok=True)
def evl(L,d):
    os.makedirs(d); fs={}
    for i,t in enumerate(L):
        f=f'{d}/v{i}.cpp'; open(f,'w').write(t); fs[f]=i
    out=[]
    for f,ob in compile_units(list(fs)).items():
        i=fs[f]
        if not ob: continue
        try:
            O=Obj(ob); defs,_=markers(f); vk=va_key
            t=[k for k,v in defs.items() if vk(v)==vk('0x'+VA)][0]
            ub=undecorate_base
            s=([x for x in O.functions() if ub(x['name'])==t] or [x for x in O.functions() if ub(x['name']).split('::')[-1]==t.split('::')[-1]])[0]
            if pgo.interesting(O,s):
                O2,n=pgo.normalise(O,s)
                if O2 is not None: O=O2; s=O.symbols[s['idx']]
            sec,x,y=O.extent(s); A=clean(norm(cut(O,sec,x,y)))
            sm=difflib.SequenceMatcher(None,A,ORIG,autojunk=False)
            out.append((sum(max(b-a,q-p) for tg,a,b,p,q in sm.get_opcodes() if tg!='equal'),i))
        except Exception as e: pass
    shutil.rmtree(d,ignore_errors=True); return sorted(out)
SRC0=open(SRC).read()
def chain(seed):
    rnd=random.Random(seed); t0=time.time(); D=tempfile.mkdtemp(prefix='fw_'); cur=open(SRC).read(); share=f'{OUT}/{VA}.best'
    r=evl([cur],D+'/b'); cs=best=r[0][0]; bt=cur; how=[]; n=0; seen={cur}; k=0; bad=collections.Counter()
    if seed==0: print('base',cs,flush=True)
    while time.time()-t0<SECS and best>0:
        k+=1
        if rnd.random()<0.12 and os.path.exists(share):
            try:
                a,b=open(share).read().split('\n',1)
                if int(a)<cs: cs=int(a); cur=b; how=['shared']
            except Exception: pass
        M=steps._allm(cur,int(VA,16)); bn=steps.banned(cur); un=steps.unused(cur); K=collections.defaultdict(list)
        for x,t in M:
            if kind(x) not in ('vol','Ecp','Epar','Eparall'): K[kind(x)].append((x,t))
        if not K: break
        L=[]; H=[]
        for _ in range(60):
            if len(L)>=16: break
            x,t=rnd.choice(K[rnd.choice(sorted(K))])
            if t in seen or len(t)>60000: continue
            seen.add(t)
            if 'volatile' in t and 'volatile' not in cur or steps.banned(t)>bn or t.count('Sample')>cur.count('Sample') and len(re.findall(r'Sample[AB]_E\(',t))>len(re.findall(r'Sample[AB]_E\(',cur)) and '_ReadWriteBarrier' in t and len(re.findall(r'Sample[AB]_E\(',t))>2: continue
            if len(re.findall(r'nNone = 0|nOnce = 1|VanishingLoop\(\d',t))>max(1,len(re.findall(r'nNone = 0|nOnce = 1|VanishingLoop\(\d',SRC0))) or '__restrict' in t and '__restrict' not in SRC0: continue
            L.append(t); H.append(x)
        if not L: 
            seen.clear(); continue
        r=evl(L,f'{D}/{k}'); n+=len(L)
        if not r: continue
        lo=r[0][0]; i=rnd.choice([i for s,i in r if s==lo])
        if lo<=cs or rnd.random()<0.05 and lo<=cs+4:
            cs=lo; cur=L[i]; how.append(H[i])
            if cs<best:
                best=cs; bt=cur
                try: old=int(open(share).read().split('\n',1)[0])
                except Exception: old=99999
                if cs<old: open(share+f'.{seed}','w').write(f'{cs}\n{cur}'); os.replace(share+f'.{seed}',share); print(int(time.time()-t0),seed,n,cs,'+'.join(how[-6:]),flush=True)
        elif rnd.random()<0.03: cs=best; cur=bt
    return n
if __name__=='__main__':
    share=f'{OUT}/{VA}.best'
    if os.path.exists(share): os.remove(share)
    with mp.Pool(J) as p: print('tried',p.map(chain,range(J)),flush=True)
