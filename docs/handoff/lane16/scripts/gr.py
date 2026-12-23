# gr.py VA gen.py REFVA : for each variant print score and the register the first load of REFVA goes to
import sys,importlib.util,collections,os
sys.path.insert(0,'/root/s/perm'); import perm,score
from multiprocessing import Pool
va,gf,ref=sys.argv[1],sys.argv[2],int(sys.argv[3],16)
_c=score.cost; LAST=[None]
def cost(T,L,refs):
    LAST[0]=[x[1].split(',')[0] for x in L if refs.get(x[0])==ref][:1]
    return _c(T,L,refs)
score.cost=cost
def job(a):
    i,ch=a; d='/root/s/pv/%s/g%d'%(va,i); os.makedirs(d,exist_ok=True); T=score.Target('0x'+va); p=d+'/b.cpp'; open(p,'w').write(ch[0][1]); dr=score.markers(p)
    ps=[]
    for k,(l,t) in enumerate(ch): q='%s/v%d.cpp'%(d,k); open(q,'w').write(t); ps.append(q)
    r=perm.compile_units(ps); out=[]
    for q,(l,t) in zip(ps,ch):
        LAST[0]=None
        s=score.score(T,q,r[q],dr) if r.get(q) else 9999
        out.append((s,str(LAST[0]),l,t))
    return out
if __name__=='__main__':
    sys.path.insert(0,os.path.dirname(gf)); sp=importlib.util.spec_from_file_location('g',gf); g=importlib.util.module_from_spec(sp); sp.loader.exec_module(g)
    seen=set(); it=[]
    for l,t in g.gen():
        if t not in seen: seen.add(t); it.append((l,t))
    with Pool(4) as p: res=[r for x in p.imap(job,[(i,it[i:i+24]) for i in range(0,len(it),24)]) for r in x]
    h=collections.defaultdict(list)
    for r in res: h[r[1]].append(r)
    for k,v in h.items():
        v.sort(key=lambda r:r[0]); print(k,len(v),[(r[0],r[2]) for r in v[:3]])
        open('/tmp/pv/%s/r_%s.cpp'%(va,''.join(c for c in k if c.isalnum())),'w').write(v[0][3])
