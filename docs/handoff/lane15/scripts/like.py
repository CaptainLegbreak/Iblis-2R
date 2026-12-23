# like.py VA... : matched functions most like VA (idf-weighted 3-gram overlap, references kept)
import where
import pickle,os,sys,collections,math
D=pickle.load(open(os.path.expanduser('~/idx.pkl'),'rb')); R=where.REPO+'/queue/'
done={int(x,16) for q in('matched','submitted') for x in os.listdir(R+q) if len(x)==9}
G={}
df=collections.Counter()
for v,(t,x) in D.items():
    g={hash(tuple(t[k:k+3])) for k in range(len(t)-2)}|{('r',y) for y in x}; G[v]=g; df.update(g)
N=len(D); w=lambda g: math.log(N/df[g])*(3 if isinstance(g,tuple) else 1)
for a in sys.argv[1:]:
    v=int(a,16); g=G[v]; W={k:w(k) for k in g}; tot=sum(W.values()); r=[]
    for u in done:
        if u in G and u!=v:
            c=g&G[u]
            if c:
                s=sum(W[k] for k in c); r.append((s/tot,s/(tot+len(G[u])*4-s),u))
    r.sort(reverse=True)
    print('==%X (%d ins)'%(v,len(D[v][0])))
    for s,j,u in r[:10]: print('  %.2f %.2f %X %d ins'%(s,j,u,len(D[u][0])))
