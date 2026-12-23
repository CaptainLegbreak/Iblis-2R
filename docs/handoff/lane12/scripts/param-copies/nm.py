# nm.py I N : baseline scores of all attempted drafts, shard I of N -> /root/x/nm/base.I
import sys,os,shutil; sys.path.insert(0,'/root')
I,N=int(sys.argv[1]),int(sys.argv[2])
from bt import *
import json,time
S=w.queue_state(); L=[]
for d in sorted(os.listdir('queue/attempted')):
    k='0x'+d.zfill(16)
    if S.get(k,('open',))[0]=='attempted' and os.path.exists('queue/attempted/%s/best.cpp'%d): L.append(d)
L=L[I::N]; out=open('/root/x/nm/base.%d'%I,'a'); done={l.split()[0] for l in open('/root/x/nm/base.%d'%I)}
L=[d for d in L if d not in done]
def frame(ins):
    p=0;sub=0
    for _,t in ins[:25]:
        if t.startswith('push '): p+=8
        m=re.match(r'sub rsp, (0x[0-9a-f]+|\d+)$',t)
        if m: sub=int(m.group(1),0); break
    base=p+sub; h=set()
    for _,t in ins:
        m=re.search(r'\[rsp \+ (0x[0-9a-f]+)\]',t)
        if m and sub and int(m.group(1),16)>=base+8: h.add((int(m.group(1),16)-base)//8)
    return base,sorted(h)
def best(o,v):
    B=dis("0x"+v); b=[nz(t) for _,t in B]; R=None
    try: ob=Obj(o)
    except Exception: return None
    for s in ob.functions():
        n=s['name']
        if n.startswith('$'): continue
        try: A,l=code(o,v,lambda x,n=n:x==n)
        except Exception: continue
        if not (0.5*len(B)<=len(A)<=2*len(B)): continue
        a=[nz(t) for _,t in A]; sm=difflib.SequenceMatcher(None,a,b,autojunk=False); sc=max(len(a),len(b))-sum(x.size for x in sm.get_matching_blocks())
        if R is None or sc<R[0]: R=(sc,n,A)
    return R and (R[0],R[1],frame(R[2]),frame(B),len(B))
T=time.time()
for i in range(0,len(L),40):
    ch=L[i:i+40]; Q=[]
    for d in ch:
        q='/root/x/nm/%s.cpp'%d; shutil.copy('queue/attempted/%s/best.cpp'%d,q); Q.append(q)
    R=compile_units(Q)
    for d,q in zip(ch,Q):
        try: r=best(R[q],d) if R[q] else None
        except Exception: r=None
        out.write('%s\t%s\n'%(d,json.dumps(r)))
        try: os.remove(R[q])
        except Exception: pass
    out.flush()
    if time.time()-T>float(sys.argv[3]): break
print(I,'left',len(L)-i-40)
