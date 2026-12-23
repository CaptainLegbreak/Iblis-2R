# feat.py VA gen.py REGEX [globalhex] : groups variants by count of target lines matching REGEX (normalised; [G] = global), best score each
import sys,os,re,importlib.util,collections
os.environ.pop('TMPDIR',None); sys.path.insert(0,'/root/s/perm'); import perm,score
from multiprocessing import Pool
va=sys.argv[1]; RX=re.compile(sys.argv[3]); GL=int(sys.argv[4],16) if len(sys.argv)>4 else None
def feat(T,p,obj,dr):
    defs,refs=dr; o=score.Obj(obj); f=score.find(o,defs,T.k)
    if not f: return -1
    sec,a,b=o.extent(f); L=score.lst(sec['data'][a:b],0); rel={}
    for off,sym,t in sec['relocs']:
        if a<=off<b:
            n0=o.symbols[sym]['name']; m=GL if GL and ('%09X'%GL) in n0 else None
            if m: rel[off-a]=m
    n=0
    for x in L:
        if RX.search(x[1]):
            r=[rel[x[0]+d] for d in range(x[2].size) if x[0]+d in rel]
            if GL is None or GL in r: n+=1
    return n
def job(a):
    i,ch=a; d='/root/s/pv/%s/f%d'%(va,i); os.makedirs(d,exist_ok=True); T=score.Target('0x'+va)
    p=d+'/b.cpp'; open(p,'w').write(ch[0][1]); dr=score.markers(p); ps=[]
    for k,(l,t) in enumerate(ch):
        q=f'{d}/v{k}.cpp'; open(q,'w').write(t); ps.append(q)
    r=perm.compile_units(ps); out=[]; k0=1
    for q,(l,t) in zip(ps,ch):
        try: out.append((feat(T,q,r[q],dr),score.score(T,q,r[q],dr),str(l),t))
        except Exception as e:
            if k0: import traceback; traceback.print_exc()
            k0=0; out.append((-2,9999,str(l),t))
    return out
if __name__=='__main__':
    sp=importlib.util.spec_from_file_location('g',sys.argv[2]); g=importlib.util.module_from_spec(sp); sp.loader.exec_module(g)
    it=list(g.gen()); ch=[(i,it[i:i+24]) for i in range(0,len(it),24)]
    with Pool(4) as p: res=[r for x in p.imap(job,ch) for r in x]
    by=collections.defaultdict(list)
    for r in res: by[r[0]].append(r)
    os.makedirs('/tmp/feat',exist_ok=True)
    for n in sorted(by):
        x=sorted(by[n],key=lambda r:r[1]); print(n,len(x),x[0][1],[y[2] for y in x[:3]]); open('/tmp/feat/%s_%d.cpp'%(va,n),'w').write(x[0][3])
