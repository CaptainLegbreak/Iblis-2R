"""p8mk.py : accepted link changes of p7.jsonl -> p8.json {debug: release or null}, chg.json (debug functions whose link changed)"""
import json,collections,os
B=collections.defaultdict(list)
for l in open('p7.jsonl'):
    d,r,old,o=json.loads(l); z=[(b or 0)-(a or 0) for _,a,b in o if a is not None or b is not None]
    if not z: continue
    m=sum(z)/len(z)
    if m<-.002 or sum(x<-.002 for x in z)>sum(x>.002 for x in z): continue
    B[d].append((m,len(z),r,old))
P=json.load(open('p8.json')) if os.path.exists('p8.json') else {}; G=set()
for d,L in B.items():
    L=[x for x in L if x[2]] or L; L.sort(key=lambda x:(x[0],x[1]),reverse=True); m,n,r,old=L[0]
    if len(L)>1 and L[0][:2]==L[1][:2] and m<.002: continue
    P[d]=r
    if r!=old: G.add(d)
json.dump(P,open('p8.json','w')); json.dump(sorted(G),open('chg.json','w')); print(len(P),len(G),sum(v is None for v in P.values()))
