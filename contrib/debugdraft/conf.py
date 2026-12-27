"""conf.py : what compiling the drafts says about each pair -> p5.json (accepted {r:[d,ratio]}), bad.json (pairs the compile speaks against)"""
import json,collections,os,glob
R=collections.defaultdict(dict); n={}
for f in ['o400b.json','r1.json','best.json','a2.jsonl','p2.jsonl','a3.jsonl']+sorted(glob.glob('u*.jsonl')):
    if not os.path.exists(f): continue
    for y in ([json.loads(l) for l in open(f)] if f.endswith('l') else json.load(open(f))):
        if 'ratio' in y: R[y['r']][y['d']]=max(y['ratio'],R[y['r']].get(y['d'],0)); n[y['r']]=y['n']
import run
sure=run.load(); p2=json.load(open('p2.json')); p3=json.load(open('p3.json'))
acc={};bad=[]
c=[]
for r,l in R.items():
    if r in sure: continue
    l=sorted(((x,d) for d,x in l.items()),reverse=True); x,d=l[0]; s=l[1][0] if len(l)>1 else 0
    if n[r]>=6 and (x>=.4 and x>=1.3*s or x>=.7 and x>s+.04): c.append((x*min(1,n[r]/15),x,r,d))
    cur=(p2.get(r) or p3.get(r) or [None])[0]
    if cur in R[r] and n[r]>=12 and R[r][cur]<.13: bad.append(r)
c.sort(reverse=True); used=set(sure.values())
for w,x,r,d in c:
    if d in used: continue
    used.add(d); acc[r]=[d,x,9]
json.dump(acc,open('p5.json','w')); json.dump(bad,open('bad.json','w'))
print('accepted',len(acc),'new',sum(r not in p2 and r not in p3 for r in acc),'changed',sum((p2.get(r) or p3.get(r) or [d])[0]!=d for r,(d,x,e) in acc.items()),'bad',len(bad))
