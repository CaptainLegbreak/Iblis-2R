# idt.py VER : for each original function in the FreeType range, the best compiled FreeType function
import sys,glob,pickle; sys.path.insert(0,'/root'); from bt import *
from common import Obj
V=sys.argv[1]; LO,HI=int(os.environ.get("LO","0x1409C8000"),16),int(os.environ.get("HI","0x140A20000"),16)
def nrm(t): return re.sub(r'^(j\w+) .*',r'\1',nz(t))
ours=[]
for p in sorted(glob.glob('/root/x/ft/%s/*.obj'%V)):
    o=Obj(p); fs=o.functions(); vals={}
    for f in fs: vals.setdefault(f['sec'],[]).append(f['value'])
    for f in fs:
        sec=o.sections[f['sec']-1]; e=[x for x in vals[f['sec']] if x>f['value']]
        b=sec['data'][f['value']:min(e) if e else None]
        L=[]
        for i in md.disasm(b,0):
            L.append(nrm(i.mnemonic+' '+i.op_str))
        while L and (L[-1].startswith('nop') or L[-1].startswith('int3')): L.pop()
        ours.append((os.path.basename(p)[:-4],f['name'],L,len(b)))
st=w.queue_state(); K=[k for k in F if LO<=int(k,16)<HI]; res=[]
from collections import Counter
C=[Counter(x[2]) for x in ours]
for k in sorted(K):
    B=[nrm(t) for _,t in dis(k[9:])]; c=Counter(B); cand=[]
    for i,x in enumerate(ours):
        n=max(len(B),len(x[2]))
        if min(len(B),len(x[2]))<0.5*n: continue
        q=sum((c&C[i]).values())/n
        if q>0.4: cand.append((q,i))
    cand.sort(reverse=True); best=(0,None)
    for q,i in cand[:8]:
        r=difflib.SequenceMatcher(None,B,ours[i][2],autojunk=False); m=sum(z.size for z in r.get_matching_blocks())/max(len(B),len(ours[i][2]))
        if m>best[0]: best=(m,i)
    if best[1] is not None:
        x=ours[best[1]]; res.append((k,F[k]['size'],st.get(k,('open',))[0],round(best[0],3),x[0],x[1],x[3],len(B)))
pickle.dump(res,open('/root/x/ft/%s.res'%V,'wb'))
import collections
print(len(K),'exact',sum(r[3]>=.999 for r in res),'>.9',sum(r[3]>.9 for r in res),'open exact',sum(r[3]>=.999 and r[2] not in('matched','submitted') for r in res))
for r in res:
    if r[2] not in('matched','submitted') and r[3]>0.75 and r[7]>8: print(*r)
