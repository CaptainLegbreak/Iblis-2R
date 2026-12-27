"""tune.py out.jsonl [minuse] : improve the source of helpers that many drafts inline, by the sum over the drafts"""
import json,run,judge,gen,dmut,os,re,sys,collections,time,random
from multiprocessing import Pool
def setov(v,t):
    if t is None: gen.OV.pop(v,None)
    else: gen.OV[v]=t
    gen.raw.cache_clear(); gen.unit.cache_clear()
def drafts(v,t,U,tag):
    setov(v,t); o={}
    for r,d,T in U:
        try: x=run.C.draft(r,d,T)[1]
        except Exception: continue
        p=f'/tmp/tu_{os.getpid()}_{tag}_{r}.cpp'; open(p,'w').write(x); o[r]=p
    setov(v,None); return o
def ratios(P):
    a=[p for o in P for p in o.values()]; R={}
    for i in range(0,len(a),12): R.update(run.compile_all(a[i:i+12]))
    out=[]
    for o in P:
        q={}
        for r,p in o.items():
            try: q[r]=judge.loose(R[p],p,r)['ratio']
            except Exception: pass
        out.append(q)
    for p in a:
        for e in ('',): 
            try: os.remove(p); os.remove(p[:-4]+'.obj')
            except OSError: pass
    return out
def gain(b,q): 
    d=[q[r]-b[r] if r in q else -.2 for r in b]; return sum(d)/max(1,len(d)),sum(x>.002 for x in d),sum(x<-.002 for x in d)
def muts(t,rnd):
    i=t.rfind('\n// 0x'); M=[]
    for k,x in dmut.dm(t):
        if re.match(r'files|str',k): continue
        M.append((k,x))
    s=set(); M=[m for m in M if not(m[1] in s or s.add(m[1]))]; rnd.shuffle(M); return M
def one(a):
    v,U,secs=a; t0=time.time(); rnd=random.Random(int(v,16)); hist=[]
    try:
        cur=gen.raw(v); A=U[:6]; B=U[6:22]
        b=ratios([drafts(v,None,A,'b')])[0]
        if not b: return dict(v=v,err='nobase')
        for rd in range(5):
            M=muts(cur,rnd)[:70]; res=[]
            for i in range(0,len(M),6):
                if time.time()-t0>secs: break
                ch=M[i:i+6]; Q=ratios([drafts(v,x,A,f'm{j}') for j,(k,x) in enumerate(ch)])
                for (k,x),q in zip(ch,Q):
                    g=gain(b,q)
                    if g[0]>.0015 and g[1]>g[2]: res.append((g,k,x,q))
            res.sort(key=lambda z:-z[0][0]); ok=False
            for g,k,x,q in res[:4]:
                if B:
                    bb,qq=ratios([drafts(v,cur if hist else None,B,'c'),drafts(v,x,B,'d')]); h=gain(bb,qq)
                    if h[0]<=0 or h[1]<h[2]: continue
                else: h=None
                cur=x; b=q; hist.append((k,[round(g[0],4),*g[1:]],h and [round(h[0],4),*h[1:]])); ok=True; break
            if not ok or time.time()-t0>secs: break
        if hist: open(f'hfix.new/{v}.cpp','w').write(cur)
        return dict(v=v,n=len(U),hist=hist,t=round(time.time()-t0))
    except Exception as e:
        import traceback; return dict(v=v,err=traceback.format_exc()[-300:])
if __name__=='__main__':
    os.makedirs('hfix.new',exist_ok=True)
    b=json.load(open('best.json')); b=b if isinstance(b,list) else list(b.values()); ex=collections.defaultdict(list)
    for y in b:
        p=f"w/c/{y['r']}_{y['T']}.cpp"
        if .35<y['ratio']<.999 and y['osize']<1300 and os.path.exists(p):
            for v in set(re.findall(r'\nnamespace dbg_(\w+) \{',open(p).read())): ex[v].append((-round(y['ratio'],1),y['osize'],y['r'],y['d'],y['T']))
    m=int(sys.argv[2]) if len(sys.argv)>2 else 5
    done={json.loads(l)['v'] for l in open(sys.argv[1])} if os.path.exists(sys.argv[1]) else set()
    L=[(v,[tuple(z[2:]) for z in sorted(e)],600) for v,e in sorted(ex.items(),key=lambda x:-len(x[1])) if len(e)>=m and v not in done and gen.raw(v)]
    print(len(L),[(v,len(u)) for v,u,_ in L[:10]],flush=True)
    if len(sys.argv)>3: L=L[:int(sys.argv[3])]
    f=open(sys.argv[1],'a')
    for r in Pool(int(os.environ.get('JOBS',3)),run.init).imap_unordered(one,L): f.write(json.dumps(r)+'\n'); f.flush()
