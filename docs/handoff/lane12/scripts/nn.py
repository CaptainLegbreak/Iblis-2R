import pickle,json,math,collections,multiprocessing as mp,sys
g=pickle.load(open('g.pkl','rb')); op={x[0]:x for x in json.load(open('/root/open.json'))}
ver=[v for v in g if v not in op]; fresh=[v for v in g if v in op and op[v][2]==0 and not op[v][4]]
df=collections.Counter()
for v in g: df.update(g[v][2])
N=len(g); idf={k:math.log(N/c) for k,c in df.items()}
W={v:sum(idf[k] for k in g[v][2]) for v in g}
def index(vs):
    ix=collections.defaultdict(list)
    for v in vs:
        for k in g[v][2]:
            if df[k]<=400: ix[k].append(v)
    return ix
IV=index(ver); IF=index(fresh)
def best(v,ix):
    c=collections.Counter()
    for k in g[v][2]:
        if df[k]<=400:
            i=idf[k]
            for u in ix.get(k,()):
                if u!=v: c[u]+=i
    r=[]
    for u,_ in c.most_common(8):
        inter=sum(idf[k] for k in g[v][2]&g[u][2]); r.append((round(inter/(W[v]+W[u]-inter+1e-9),3),round(inter/(W[v]+1e-9),3),u))
    r.sort(reverse=True); return r[:3]
def job(v): return v,g[v][0],best(v,IV),best(v,IF)
if __name__=='__main__':
    with mp.Pool(4) as p: R=p.map(job,fresh,chunksize=50)
    json.dump(R,open('nn.json','w'))
    h=collections.Counter(); 
    for v,s,a,b in R: h[int((a[0][0] if a else 0)*20)/20]+=1
    print(sorted(h.items()))
    R.sort(key=lambda r:-(r[2][0][0] if r[2] else 0))
    for r in R[:40]: print(r[0],r[1],r[2][:2])
