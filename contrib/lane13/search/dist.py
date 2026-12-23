import json,collections
R=[json.loads(l) for l in open('/root/s/perm/out1.jsonl')]
R=[r for r in R if 'b0' in r]; b=lambda x: next(i for i in(0,.5,1,2,4,8,16,32,64,1e9) if x<=i)
c=collections.defaultdict(lambda:[0,0])
for r in R: c[b(r['b0'])][0]+=1; c[b(r['b0'])][1]+=bool(r.get('res'))
for k in sorted(c): print(k,c[k])
print(sorted((r['tries'],r['b0']) for r in R if r.get('res')))
