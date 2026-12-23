# name -> address of FreeType functions and data, from every function whose code is exact
import sys,os,pickle; os.environ.setdefault('FTV','2.9.1'); sys.path.insert(0,'/root/ftdl'); import slice as S
from collections import Counter,defaultdict
res=pickle.load(open('/root/x/ft/%s.res'%S.V,'rb')); N=defaultdict(Counter)
for r in res:
    if r[3]<.999 or r[7]<9: continue
    b=S.base(r[5]); N[b][int(r[0],16)]+=3
    try: sm=S.symmap(r[0][9:],b,r[4])
    except Exception: continue
    for n,a in sm.items():
        q=S.base(n)
        if len(a)==1 and not n.startswith(('$','__real','__xmm','??_C')): N[q][list(a)[0]]+=1
M={}
for q,c in N.items():
    (a,k),*o=c.most_common(2)
    if not o or o[0][1]<k: M[q]=a
pickle.dump(M,open('/root/x/ft/names.%s.pkl'%S.V,'wb')); print(len(M),len(set(M.values())))
