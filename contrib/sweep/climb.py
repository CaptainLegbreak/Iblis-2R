# climb.py VA FILE [steps] [width] [cap] [gens]: beam search over the mutation generators; keeps the best at work/VA.climb.cpp
import sys,os,random; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from sweeplib import *
import muts
GEN='rangefor,nest,nullpair,condnew,makeret,params,noexc,std17,ifs,swaps,ltypes,hoist,unhoist,quals,atmix,ctorparam,statics,interl,once,adds,loops'
def climb(va,s0,steps=5,width=3,cap=350,G=GEN.split(','),say=print):
    if 'nOnce' in s0: G=[g for g in G if g!='once']
    r=run([(va,'base',s0)]); b=r[0][0]; best=(b,abs(r[0][1]-r[0][2]),'base',s0); beam=[best]; seen={s0}; start=b
    for st in range(steps):
        it=[]; src={}
        for k,(sc,sz,tg,s) in enumerate(beam):
            L=[]
            for g in G:
                if g=='once' and 'nOnce' in s: continue
                try:
                    for t,x in getattr(muts,g)(s):
                        if x not in seen: seen.add(x); L.append((t,x))
                except Exception: pass
            if len(L)>cap: L=random.sample(L,cap)
            for t,x in L: n='%d|%s'%(k,t); 
            for t,x in L:
                n='%d|%s'%(k,t); src[n]=(tg+' + '+t,x); it.append((va,n,x))
        if not it: break
        r=run(it); c=[(x[0],abs(x[1]-x[2]),src[x[4]][0],src[x[4]][1]) for x in r if x[0]<9000]
        random.shuffle(c); c.sort(key=lambda x:(x[0],x[1]))
        if not c: break
        nb=[]; 
        for x in c:
            nb.append(x)
            if len(nb)>=width: break
        beam=nb if nb[0][0]<=best[0] else ([best]+nb)[:width]
        if (nb[0][0],nb[0][1])<best[:2]: best=nb[0]
        say(va,'step',st,'of',len(it),'best',best[0],best[1],best[2][-160:],flush=True)
        if best[0]==0: break
    os.makedirs('work',exist_ok=True)
    if best[0]<start or best[0]==0: open('work/%s.climb.cpp'%va,'w').write(best[3])
    return start,best
if __name__=='__main__':
    a=sys.argv; random.seed(7)
    climb(a[1],open(a[2]).read(),int(a[3]) if len(a)>3 else 5,int(a[4]) if len(a)>4 else 3,int(a[5]) if len(a)>5 else 350,(a[6] if len(a)>6 else GEN).split(','))
