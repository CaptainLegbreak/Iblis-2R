"""near.py : for every open function, the solved function whose instructions are most alike (Levenshtein-like ratio on mnemonics); then groups of open look-alikes"""
import pickle,os,collections,difflib
R={}
for p in range(4): R.update(pickle.load(open(f'/home/claude/exp/grams.pkl.{p}','rb')))
Q='/home/claude/iblis-2r/queue/'
M=set(os.listdir(Q+'matched'))|set(os.listdir(Q+'submitted')); CL=set(x[:-5] for x in os.listdir(Q+'claimed'))
AT=set(os.listdir(Q+'attempted'))
def grams(m): return set(tuple(m[i:i+4]) for i in range(len(m)-3))
G={k:grams(m) for k,m in R.items()}
inv=collections.defaultdict(list)
for k,g in G.items():
    for x in g: inv[x].append(k)
out=[];grp=collections.defaultdict(list)
for k,g in G.items():
    if k in M or k in CL: continue
    c=collections.Counter()
    for x in g:
        l=inv[x]
        if len(l)<400:
            for y in l: c[y]+=1
    best=None;bo=[]
    for y,n in c.most_common(12):
        if y==k: continue
        j=n/len(g|G[y])
        if y in M:
            if not best or j>best[0]: best=(j,y)
        elif j>.6: bo.append((round(j,2),y))
    out.append((best or (0,'-'),k,len(R[k]),'A' if k in AT else '',bo))
out.sort(reverse=True)
with open('/home/claude/exp/near.txt','w') as f:
    for (j,y),k,n,a,bo in out: print(f'{j:.2f} {k} {y} {n} {a}',' '.join(f'{b}:{a1}' for a1,b in bo),file=f)
print(len(out))
