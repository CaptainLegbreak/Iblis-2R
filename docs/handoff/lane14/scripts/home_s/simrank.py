# rank open functions by similarity to a solved one: simrank.py [--tried] > list
import sys,os,pickle,collections
os.chdir('/home/claude/iblis-2r'); sys.path.insert(0,'tools'); os.environ.setdefault('IBLIS_CHAT','2r-l14a')
import workqueue as W
S={x[0]:x for x in pickle.load(open('/home/claude/simidx.pkl','rb'))}
st=W.queue_state()
solved={int(v,16) for v,(s,i) in st.items() if s in('matched','submitted')}
tried='--tried' in sys.argv
op=W.open_functions(dict(all=True) if tried else dict(fresh=True),'2r-l14a')
inv=collections.defaultdict(list)
for v in solved:
    if v in S:
        for h in S[v][3]: inv[h].append(v)
out=[]
for size,va,r,n in op:
    if tried and not n: continue
    v=int(va,16)
    if v not in S: continue
    x=S[v]; c=collections.Counter(); 
    for h in x[3]:
        l=inv.get(h,())
        w=1
        if len(l)>400: l=l[:0]
        for u in l: c[u]+=1
    if not c: continue
    best=[]
    for u,k in c.most_common(12):
        full=len(x[3]&S[u][3]); best.append((full/len(x[3]|S[u][3]),u))
    best.sort(reverse=True)
    out.append((best[0][0],v,x[1],[(round(b,2),'%X'%u) for b,u in best[:3]],n))
out.sort(reverse=True)
pickle.dump(out,open('/home/claude/simrank%s.pkl'%('_t' if tried else ''),'wb'))
import bisect
for t in (.95,.9,.8,.7,.6,.5): print(t,sum(o[0]>=t for o in out), sum(o[2] for o in out if o[0]>=t))
for o in out[:40]: print('%.2f %X %d %s %d'%(o[0],o[1],o[2],o[3],o[4]))
