"""best.py out.json : the best draft of every open function over all result files"""
import json,sys,collections,os
b={}
done=json.load(open('done.json'))
for f in ['o400b.json','r1.json','a2.jsonl','p2.jsonl','a3.old.jsonl','a3b.jsonl','a4.jsonl','p5.jsonl']:
    if not os.path.exists(f): continue
    L=[json.loads(l) for l in open(f)] if f.endswith('l') else json.load(open(f))
    for y in L:
        if 'ratio' in y and y['r'] not in done and y['ratio']>b.get(y['r'],{}).get('ratio',-1): b[y['r']]=y
o={r[0] for r in json.load(open('../open.json'))}
L=[y for y in b.values() if y['r'] in o]; json.dump(L,open(sys.argv[1],'w'))
print(len(L),sorted(collections.Counter(int(y['ratio']*10) for y in L).items()))
