import sys,os,pickle,collections
os.chdir('/home/claude/iblis-2r'); sys.path.insert(0,'tools')
import workqueue as W
S={x[0]:x for x in pickle.load(open('/home/claude/simidx.pkl','rb'))}
op=[(int(va,16),n,size) for size,va,r,n in W.open_functions(dict(all=True))]
O={v:(n,s) for v,n,s in op if v in S and s>=120}
inv=collections.defaultdict(list)
for v in O:
    for h in S[v][3]: inv[h].append(v)
adj=collections.defaultdict(dict)
for v in O:
    c=collections.Counter()
    for h in S[v][3]:
        l=inv[h]
        if len(l)<=300:
            for u in l: c[u]+=1
    for u,k in c.most_common(60):
        if u==v: continue
        j=len(S[v][3]&S[u][3])/len(S[v][3]|S[u][3])
        if j>=.6: adj[v][u]=j
seen=set(); G=[]
for v in sorted(O,key=lambda v:-sum(O[u][1] for u in adj[v])):
    if v in seen: continue
    g=[v]+[u for u in adj[v] if u not in seen]
    if len(g)<3: continue
    seen|=set(g); G.append(g)
G.sort(key=lambda g:-sum(O[u][1] for u in g)/min(O[u][1] for u in g)**.5)
pickle.dump(G,open('/home/claude/clus.pkl','wb'))
print(len(G),sum(len(g) for g in G),sum(O[u][1] for g in G for u in g))
for g in G[:70]:
    f=sum(O[u][0]==0 for u in g); print('%X'%g[0],'n',len(g),'fresh',f,'sz',O[g[0]][1],'min',min(O[u][1] for u in g),'bytes',sum(O[u][1] for u in g),'maxtries',max(O[u][0] for u in g))
