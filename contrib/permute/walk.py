# random walk with the smooth judge, neutral steps taken (a permuter): walk.py LIST|VA OUT   env: SECS per function, SRC/IN sources, JOBS, BATCH, SEED (a list's second pass)
# one VA: JOBS chains with their own seeds that share the best source; a list: one chain a function.
import sys,os,json,re,random,time,multiprocessing as mp
H=os.path.dirname(os.path.abspath(__file__)); R=os.path.dirname(os.path.dirname(H))
sys.path[:0]=[H]
import steps,automut,shutil
def kind(k): return re.match(r'[A-Z]?[A-Za-z]+',k)[0]
def chain(a):
    va,src,seed,secs,share=a; t0=time.time(); rnd=random.Random(f'{va}{seed}'); B=int(os.environ.get('BATCH','20'))
    r=steps.ev(va,[('base',src)])
    if not r: return dict(va=va,base=None,best=None,how='nocompile',n=0,t=0,src=None,msg='')
    b=best=cur=r[0]; n=0; seen={src}; how=[]; ML={}
    while time.time()-t0<secs and best[0]>0:
        if share and os.path.exists(share) and rnd.random()<0.25:
            try: x=json.load(open(share))
            except Exception: x=None
            if x and x[0]<cur[0]: cur=(x[0],'shared',x[1],''); how=x[2]
            if x and x[0]==0: break
        its=[]
        for _ in range(B*3):
            if len(its)>=B: break
            t=cur[2]; ks=[]
            for _ in range(rnd.choice((1,1,1,2,2,3))):
                if t not in ML:
                    if len(ML)>40: ML.clear()
                    kk={}
                    for k,x in steps.allm(t,int(va,16)): kk.setdefault(kind(k),[]).append((k,x))
                    ML[t]=kk
                kk=ML[t]
                if not kk: break
                k,t=rnd.choice(kk[rnd.choice(sorted(kk))]); ks.append(k)
            if t in seen or len(t)>40000: continue
            seen.add(t); its.append(('+'.join(ks),t))
        if not its: break
        R=steps.ev(va,its); n+=len(its)
        if not R: continue
        R.sort(key=lambda x:(x[0],rnd.random()))
        x=R[0]
        if x[0]<=cur[0] or rnd.random()<0.03 and x[0]<cur[0]+15:
            how=how+[x[1]]; cur=x
            if x[0]<best[0]:
                best=x
                if share: open(share+f'.{seed}','w').write(json.dumps([x[0],x[2],how])); os.replace(share+f'.{seed}',share); print(int(time.time()-t0),seed,n,x[0],x[1],flush=True)
        elif rnd.random()<0.02: cur=best
    return dict(va=va,base=b[0],best=best[0],how='+'.join(how)[:600],n=n,t=round(time.time()-t0,1),src=best[2] if best[0]<b[0] else None,msg=best[3])
if __name__=='__main__':
    os.makedirs(automut.TMP,exist_ok=True); L=sys.argv[1]; out=sys.argv[2]; J=int(os.environ.get('JOBS','4')); secs=float(os.environ.get('SECS','300'))
    vs=[l.split()[0] for l in open(L) if l.strip()] if os.path.exists(L) else L.split(',')
    IN={x['va']:x['src'] for x in map(json.loads,open(os.environ['IN'])) if x.get('src')} if os.environ.get('IN') else {}
    def src(v):
        if os.environ.get('SRC'): return open(os.environ['SRC']).read()
        if v in IN: return IN[v]
        p=f'{automut.R}/queue/attempted/{v}/best.cpp'
        return open(p,errors='replace').read() if os.path.exists(p) else None
    have={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) and len(vs)>1 else set()
    if len(vs)==1:
        sh=f'/tmp/iblis_share_{vs[0]}.json'
        if os.path.exists(sh): os.remove(sh)
        jobs=[(automut.va_key('0x'+vs[0]),src(vs[0]),i,secs,sh) for i in range(J)]
    else: jobs=[(automut.va_key('0x'+v),src(v),int(os.environ.get('SEED','0')),secs,None) for v in vs if v not in have and src(v)]
    with mp.Pool(J) as P, open(out,'a') as o:
        for r in P.imap_unordered(chain,jobs):
            r['va']=automut.short(r['va']); o.write(json.dumps(r)+'\n'); o.flush(); print(r['va'],r['base'],'->',r['best'],r['how'][:120],r['n'],r['t'],r['msg'][:60],flush=True)
