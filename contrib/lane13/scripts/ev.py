# ev.py: from ev import *; ev(VA,{name:src}) -> ranks by the instruction-level cost (fast, batch compiled); best to work/VA/wv.cpp; pe(VA,base,axes): products
import sys,os; sys.path.insert(0,"/root/s/perm"); ARGV=sys.argv; sys.argv=["x"]
import perm as P, itertools
from score import *
def ev(v,V,top=10,q=0):
    T=P.Target('0x'+v); d='/root/s/perm/w/ev_'+v; os.makedirs(d,exist_ok=True); K=list(V); p=d+'/base.cpp'; open(p,'w').write(V[K[0]]); dr=P.markers(p); r=[]
    for i in range(0,len(K),32): r+=list(zip(P.evalb(T,d,[V[k] for k in K[i:i+32]],dr),K[i:i+32]))
    r.sort(key=lambda x:x[0])
    for x in r[:top]: print(*x)
    st='-'
    if r[0][0]<=0.65:
        for c,k in r[:6]:
            if c<=0.65:
                st,pr=P.final(v,V[k]); print(k,st,pr[:2])
                if st in('EQUAL','INCONSISTENT'): r[0]=(c,k); break
    open('/home/claude/iblis-2r/work/%s/wv.cpp'%v,'w').write(V[r[0][1]]); shutil.rmtree(d,ignore_errors=True); return r
def prod(s,axes,cap=600):
    V={}
    for c in itertools.product(*[range(len(a)) for a in axes]):
        t=s; ok=1
        for a,i in zip(axes,c):
            for o,n in a[i]:
                if o not in t: ok=0; break
                t=t.replace(o,n)
        if ok: V['_'.join(map(str,c))]=t
    if not V: print('no variants')
    return dict(list(V.items())[:cap])
def pe(v,base,axes,top=10): return ev(v,prod(open('/home/claude/iblis-2r/work/%s/%s.cpp'%(v,base)).read(),axes),top)
