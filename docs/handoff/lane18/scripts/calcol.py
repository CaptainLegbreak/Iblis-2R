import json
r=[json.loads(l) for l in open('/root/s/perm/cal.jsonl')]
i=[x for x in r if x.get('b0') and x['best']<x['b0']]; i.sort(key=lambda x:x['best'])
print(len(r),len(i))
for x in i[:70]: print(x['va'],x['b0'],x['best'],'+'.join(x['used']),(x.get('res') or '')[:90])
