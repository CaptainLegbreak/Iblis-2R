# pv.py: from pv import *; pv(VA, basefile, [ [alt0, alt1, ...], ... ]) ; each alt = [(old,new),...] ([] = unchanged). all products, best to wv.cpp
import itertools; from wv import *
def pv(v,base,axes,top=8,cap=400):
    s=open('work/%s/%s.cpp'%(v,base)).read(); V={}
    for c in itertools.product(*[range(len(a)) for a in axes]):
        t=s; ok=1
        for a,i in zip(axes,c):
            for o,n in a[i]:
                if o not in t: ok=0; print('missing',c,o[:50]) if sum(c)<=i else 0; break
                t=t.replace(o,n)
        if ok: V['_'.join(map(str,c))]=t
    V=dict(list(V.items())[:cap]); return run(v,V,top)
