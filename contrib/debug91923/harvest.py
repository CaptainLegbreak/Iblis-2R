import sys; sys.path.insert(0,'.')
from dbgfn import *
R=pickle.load(open('dbgrec.pkl','rb'))
rec={r[0]:(r[1],r[2],r[5]) for r in R if r[4]=='Assertion Failed' and r[5]}
print('asserts',len(rec),flush=True)
lam={}
for m in re.finditer(rb'\x48\x8d\x0d',im[T0:T1]):
    a=m.start()+T0; t=a+7+struct.unpack_from('<i',im,a+3)[0]
    if t in rec: lam[fn(a)]=t
print('lambdas',len(lam),flush=True)
calls=[];fs=set(st)
for m in re.finditer(rb'\xe8',im[T0:T1]):
    a=m.start()+T0
    if a+5>T1: break
    t=a+5+struct.unpack_from('<i',im,a+1)[0]
    if T0<=t<T1:
        t=thunk(t)
        if t in fs: calls.append((a,t))
print('calls',len(calls),flush=True)
votes=collections.defaultdict(collections.Counter); fnas=collections.defaultdict(list); par=[]
for i,(a,t) in enumerate(calls):
    if t in lam:
        f=fn(a); r=rec[lam[t]]; fnas[f].append((a,)+r)
        e=re.sub(r'"[^"]*"','',r[2][len('BC_ASSERT: '):]); ids=re.findall(r'((?:\w+(?:::|->|\.))*\w+)\s*\(',e)
        ids=[x for x in ids if not re.search(r'(sizeof|decltype|size_t|uint\w*|int\w*|ASSERT|max|min|ABS)$',x)]
        if len(ids)==1 and i and calls[i-1][1] not in lam and fn(calls[i-1][0])==f and a-calls[i-1][0]<70:
            votes[calls[i-1][1]][ids[0].split('->')[-1].split('.')[-1]]+=1
print('functions with asserts',len(fnas),'named callees',len(votes))
good={t:c.most_common(1)[0] for t,c in votes.items() if len(c)==1 or c.most_common(2)[1][1]*3<=c.most_common(1)[0][1]}
g=collections.Counter(n for n,_ in good.values()); print(len(good),len(g)); print(sorted((c,n) for n,c in g.items())[-10:])
print([(hex(t),n) for t,(n,k) in good.items() if n[0].isupper() or n[0]=='s'][:80])
pickle.dump((good,dict(fnas),calls,lam),open('harvest.pkl','wb'))
