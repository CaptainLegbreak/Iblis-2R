import json,run,judge,os,collections,sys,time
from askeys import keys
from multiprocessing import Pool
b=json.load(open('best.json')); b=b if isinstance(b,list) else list(b.values())
def work(it):
    k,ys=it; out=[]
    try:
        ps=[]
        for v,p in ys:
            t=open(p).read().split('\n'); 
            for n,ns,fn,l in keys('\n'.join(t)):
                if (ns,fn,l)==k: t[n]=''
            q=f'/tmp/as_{os.getpid()}_{v}_x.cpp'; o=f'/tmp/as_{os.getpid()}_{v}_o.cpp'
            open(q,'w').write('\n'.join(t)); open(o,'w').write(open(p).read()); ps.append((v,o,q))
        R=run.compile_all([x for z in ps for x in z[1:]])
        for v,o,q in ps:
            r=[]
            for z in (o,q):
                try: r.append(round(judge.loose(R[z],z,v)["ratio"],3))
                except Exception: r.append(None)
            out.append((v,*r))
    except Exception as e: return k,repr(e)[:100]
    return k,out
if __name__=='__main__':
    ex=collections.defaultdict(list)
    for y in sorted(b,key=lambda y:y['osize']):
        p=f"w/c/{y['r']}_{y['T']}.cpp"
        if not .4<y['ratio']<1 or not os.path.exists(p) or not run.haltin(y['r']): continue
        for k in set(k[1:] for k in keys(open(p).read())):
            if k[0]!='ROOT' and len(ex[k])<8: ex[k].append((y['r'],p))
    L=sorted(ex.items(),key=lambda x:-len(x[1])); print(len(L),flush=True)
    f=open('astest.jsonl','a')
    for r in Pool(int(os.environ.get('JOBS',3)),run.init).imap_unordered(work,L): f.write(json.dumps(r)+'\n'); f.flush()
