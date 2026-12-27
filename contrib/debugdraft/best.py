"""best.py out.json : the best draft of every open function over all result files.
a7.jsonl's sources replaced the older w/c files; older ones that were still there are kept in w/c5"""
import json,sys,collections,os
b={}; done=json.load(open('done.json')); C5=set(os.listdir('w/c5')); new=set()
L7=[json.loads(l) for f in ('a7.jsonl','b7.jsonl','b8.jsonl','p9.jsonl','k1.jsonl','k2.jsonl','k3.jsonl','c9.jsonl') if os.path.exists(f) for l in open(f)]
new={y['src'] for y in L7 if 'src' in y}
def add(y):
    if 'ratio' in y and y['r'] not in done and y['ratio']>b.get(y['r'],{}).get('ratio',-1): b[y['r']]=y
last={}
for f in ['o400b.json','r1.json','a2.jsonl','p2.jsonl','a3.old.jsonl','a3b.jsonl','a4.jsonl','a5.jsonl','a6.jsonl']:
    if not os.path.exists(f): continue
    for y in ([json.loads(l) for l in open(f)] if f.endswith('l') else json.load(open(f))):
        if y.get('src'): last[y['src']]=y
for s,y in last.items():
    if s in new or s.startswith('/home/claude/s/rfd/w/c/'):
        n=os.path.basename(s)
        if n in C5: y=dict(y,src='/home/claude/s/rfd/w/c5/'+n)
        elif s in new: continue
    add(y)
for y in L7:
    if 'ratio' in y and y['r'] not in done and y['ratio']+.004>b.get(y['r'],{}).get('ratio',-1): b[y['r']]=y
o={r[0] for r in json.load(open('../open.json'))}
L=[y for y in b.values() if y['r'] in o and os.path.exists(y['src'])]; json.dump(L,open(sys.argv[1],'w'))
print(len(L),sorted(collections.Counter(int(y['ratio']*10) for y in L).items())); print('from c5:',sum('/c5/' in y['src'] for y in L))
