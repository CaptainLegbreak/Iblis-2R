"""top.py OUT N PROCS MAXSCORE SEED : perm over every near miss from the best source any sweep left, closest first; keeps bests"""
import sys,os,json,random,time
sys.path.insert(0,'/root/s/perm')
import multiprocessing as mp
R='/home/claude/iblis-2r'; W=R+'/work/'
def bests():
    b={}
    for f,n in(('ms','mem'),('px','pfx'),('cal','cal'),('cal2','cal2'),('bf','bf'),('tog','tog'),('out3','permbest'),('out4','permbest'),('top','permbest')):
        p=f'/root/s/perm/{f}.jsonl'
        if not os.path.exists(p): continue
        for l in open(p):
            x=json.loads(l); v=x['va']
            if x.get('b0') is None or x.get('best') is None: continue
            q=W+v+'/'+n+'.cpp'
            for s,u in((x['b0'],None),(x['best'],q)):
                if u and not os.path.exists(u): continue
                if s<b.get(v,(1e9,))[0]: b[v]=(s,u or f'{R}/queue/attempted/{v}/best.cpp')
    return b
def work(a):
    va,src,n,sd=a
    if os.path.exists('/root/s/perm/STOPT'): return None
    import perm
    if any(os.path.isdir(f'{R}/queue/{q}/{va}') for q in('matched','submitted')) or os.path.exists(f'{R}/queue/claimed/{va}.json'): return dict(va=va,skip=1)
    try:
        s=open(src,errors='replace').read(); os.makedirs(W+va,exist_ok=True); random.seed(int(va,16)+sd); t=time.time()
        r=perm.run(va,s,n); return dict(va=va,b0=r[1],best=r[2],tries=r[3],res=r[4],t=round(time.time()-t))
    except (Exception,SystemExit) as e: return dict(va=va,err=repr(e)[:200])
if __name__=='__main__':
    out,n,pr,mx,sd=sys.argv[1:6]; done={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    LIB={x[0][-9:]:x[2] for x in json.load(open(R+'/build/functions.json'))['functions']}
    b=bests(); L=sorted((s,v) for v,(s,p) in b.items() if 0<s<float(mx) and v not in done and LIB.get(v)!='middleware'); print(len(L))
    with mp.Pool(int(pr),maxtasksperchild=20) as p, open(out,'a') as f:
        for r in p.imap_unordered(work,[(v,b[v][1],int(n),int(sd)) for s,v in L]):
            if r: f.write(json.dumps(r)+'\n'); f.flush()
