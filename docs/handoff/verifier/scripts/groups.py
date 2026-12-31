import json,os
p='/home/claude/judged.json'; d=json.load(open(p)); q=set(os.listdir('/tmp/boardrepo/queue/submitted')); d={k:v for k,v in d.items() if k in q}; json.dump(d,open(p,'w'))
def cls(v):
    if v.get('error') or v['r']['status']!='EQUAL': return 'noteq'
    if v.get('warn') or v.get('two') or v.get('unrev'): return 'warn'
    f={x[0] for x in v['flags']}
    if f&{'restrict'}: return 'restrict'
    if f&{'barrier','emptyloop','selfstore','assume'}: return 'look'
    if f&{'volatile','atomic'}: return 'vol'
    if f&{'pragma'}: return 'pragma'
    return 'clean'
g={}
for k,v in d.items(): g.setdefault(cls(v),[]).append(k)
for k,v in g.items(): print(k,len(v),' '.join(sorted(v)))
json.dump(g,open('/home/claude/groups.json','w'))
