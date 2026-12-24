"""pairs functions that stand at the same place of equal data tables in Debug and Release"""
import struct,collections,pickle,pefile,sys
sys.path.insert(0,'.'); sys.path.insert(0,'/home/claude/scripts')
import dbgfn, match311 as M
from ev import cstr
D='/mnt/user-data/uploads/Downloads/'
def relocs(path):
    p=pefile.PE(path,fast_load=True); d=p.OPTIONAL_HEADER.DATA_DIRECTORY[5]; b=p.get_memory_mapped_image(max_virtual_address=0x10000000)[d.VirtualAddress:d.VirtualAddress+d.Size]; o=0; s=set()
    while o+8<=len(b):
        pg,sz=struct.unpack_from('<II',b,o)
        if sz<8: break
        for i in range(o+8,o+sz,2):
            v=struct.unpack_from('<H',b,i)[0]
            if v>>12==10: s.add(pg+(v&4095))
        o+=sz
    return s
def run():
    im1=dbgfn.im; im2,fn2,(t0,t1)=M.load(D+'d2r (1).exe'); r1,r2=relocs(D+'d2r.exe'),relocs(D+'d2r (1).exe'); print('relocs',len(r1),len(r2))
    S1=set(dbgfn.st); B=0x140000000
    q1=lambda a:struct.unpack_from('<Q',im1,a)[0]; q2=lambda a:struct.unpack_from('<Q',im2,a)[0]
    def e1(a):
        if a not in r1: return ('v',q1(a))
        t=q1(a)-B
        if dbgfn.T0<=t<dbgfn.T1: return ('f',dbgfn.thunk(t))
        s=cstr(im1,t,0x5b80000,0x9942000); return ('s',s) if s else ('p',t)
    def e2(a):
        if a not in r2: return ('v',q2(a))
        t=q2(a)-B
        if t0<=t<t1: return ('f',t)
        s=cstr(im2,t,0x154e000,0x189c000); return ('s',s) if s else ('p',t)
    P1,P2=collections.defaultdict(list),collections.defaultdict(list); L1,L2=len(im1)-8,len(im2)-8
    X1={a:e1(a) for a in r1 if a%8==0 and a<L1}; X2={a:e2(a) for a in r2 if a%8==0 and a<L2}
    for a,x in X1.items(): P1[x].append(a)
    for a,x in X2.items(): P2[x].append(a)
    return X1,X2,P1,P2,q1,q2,L1,L2
if __name__=='__main__':
    X1,X2,P1,P2,q1,q2,L1,L2=run(); g1=lambda a:X1.get(a) or ('v',q1(a)); g2=lambda a:X2.get(a) or ('v',q2(a))
    pr=pickle.load(open('link2.pkl','rb')); rv={b:a for a,b in pr.items()}; how=pickle.load(open('how.pkl','rb'))
    def seg(a,b):
        out=[]; 
        for step in(8,-8):
            i,j=(a,b) if step==8 else (a-8,b-8); z=0
            while 0x5b80000<=i<L1 and 0x154e000<=j<L2 and len(out)<4000:
                x,y=g1(i),g2(j)
                if x[0]!=y[0] or x[0] in 'vs' and x[1]!=y[1]: break
                z=z+1 if x==('v',0) else 0
                if z>24: break
                out.append((x,y)); i+=step; j+=step
        return out
    seen=set(); segs=[]
    def tryat(a,b):
        if (a-b,a>>12) in seen and any(1 for _ in ()): return
        s=seg(a,b); segs.append((a,b,s))
    for d,r in pr.items():
        A,B_=P1.get(('f',d),()),P2.get(('f',r),())
        if len(A)<=6 and len(B_)<=6:
            for a in A:
                for b in B_: tryat(a,b)
    for x,A in P1.items():
        if x[0]=='s' and len(A)<=2 and 1<=len(P2.get(x,()))<=2:
            for a in A:
                for b in P2[x]: tryat(a,b)
    print('segments',len(segs)); best={}
    for a,b,s in segs:
        f=[(x[1],y[1]) for x,y in s if x[0]=='f']; ok=sum(pr.get(d)==r for d,r in f); no=sum(d in pr and pr[d]!=r or r in rv and rv[r]!=d for d,r in f)
        dist=len({y for _,y in f}); info=sum(1 for x,y in s if x[0]=='s')+len({x[1] for x,y in s if x[0]=='v' and x[1]>8})/2
        k=ok*2+min(info,30)-no*1.0
        if len(f)<2 and info<2: continue
        for d,r in set(f):
            if k>best.get((d,r),(-9,))[0]: best[d,r]=(k,len(f),ok,no,round(info,1))
    v1,v2=collections.defaultdict(list),collections.defaultdict(list)
    for (d,r),k in best.items(): v1[d].append((k,r)); v2[r].append((k,d))
    new=chg=0; T={}
    for (d,r),k in sorted(best.items(),key=lambda x:-x[1][0]):
        if k[0]<4 or k[3]>k[2] and k[4]<3: continue
        if max(v1[d])[1]!=r or max(v2[r])[1]!=d: continue
        # one release function in many slots is a folded one
        if len({q for _,q in v2[r]})>2: continue
        T[d]=r
    print('table pairs',len(T),'already',sum(pr.get(d)==r for d,r in T.items()),'contradict',sum(d in pr and pr[d]!=r or r in rv and rv[r]!=d for d,r in T.items()),'new',sum(d not in pr and r not in rv for d,r in T.items()))
    pickle.dump(T,open('table_pairs.pkl','wb'))
    good,fnas,calls,lam=pickle.load(open('harvest.pkl','rb')); c=collections.Counter()
    for d in T:
        for x in fnas.get(d,()): c[x[1].split('Source\\')[-1].split('\\')[0]]+=1; break
    print(c.most_common(10))
