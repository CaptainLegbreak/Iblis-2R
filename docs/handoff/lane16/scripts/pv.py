# pv.py VA gen.py [CALLEE "[4,5]"]... : like perm.py but compiles 32 variants per compiler start (lane 13's scorer). N=lines shown
import sys,os,re,json,importlib.util
os.environ.pop('TMPDIR',None); sys.path.insert(0,'/root/s/perm'); import perm,score,ltcg
from multiprocessing import Pool
va=sys.argv[1]
for k in range(3,len(sys.argv),2): 
    a=int(sys.argv[k],16); d=score.DROPS.setdefault(a,dict(dropped=[])); d['dropped']=sorted(set(d['dropped'])|set(json.loads(sys.argv[k+1])))
WHATIF=len(sys.argv)>3
def job(a):
    i,ch=a; d='/root/s/pv/%s/%d'%(va,i); os.makedirs(d,exist_ok=True)
    T=score.Target('0x'+va); p=d+'/b.cpp'; open(p,'w').write(ch[0][1]); dr=score.markers(p)
    return [(s,str(l),t) for s,(l,t) in zip(perm.evalb(T,d,[t for _,t in ch],dr),ch)]
if __name__=='__main__':
    sp=importlib.util.spec_from_file_location('g',sys.argv[2]); g=importlib.util.module_from_spec(sp); sp.loader.exec_module(g)
    seen=set(); it=[]
    for l,t in g.gen():
        if t not in seen: seen.add(t); it.append((l,t))
    ch=[(i,it[i:i+24]) for i in range(0,len(it),24)]
    with Pool(4) as p: res=[r for x in p.imap(job,ch) for r in x]
    res.sort(key=lambda r:r[0]); out='/tmp/pv/'+va; os.makedirs(out,exist_ok=True)
    print(len(res),'tried')
    for k,(s,l,t) in enumerate(res[:int(os.environ.get('N','8'))]):
        open(out+'/%d.cpp'%k,'w').write(t); f=''
        if s<=0.05 and not WHATIF: f=str(perm.final(va,t))[:200]
        print(k,s,l,f)
