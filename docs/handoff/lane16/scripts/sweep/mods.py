import collections,json,subprocess,os,re
os.chdir('/root/hist'); O={o['d']:o for o in json.load(open('/root/sweep/tree.json'))}
ch=collections.defaultdict(dict); order=[];c=None
for l in open('/root/sweep/matched.log'):
    l=l.rstrip('\n')
    if l.startswith('C '): c=l.split(' ')[1]; order.append(c)
    elif l:
        s,*p=l.split('\t'); m=re.match(r'queue/matched/([^/]+)/(candidate\.cpp|result\.json)$',p[-1])
        if m: ch[c].setdefault(m[1],{})[m[2]]=s[0]
g=collections.defaultdict(set)
for c in order:
    for d,x in ch[c].items():
        if x.get('candidate.cpp')=='M' and 'result.json' not in x: g[c].add(d)
bad={d for d,o in O.items() if o['sha'] not in o['h']}
print('mismatch now',len(bad),'ever source changed without result',len(set().union(*g.values())), 'mismatch never changed since', len(bad-set().union(*g.values())))
ag=collections.defaultdict(set); n=collections.Counter(); 
for c,ds in g.items():
    s=subprocess.run(['git','log','-1','--format=%ci|%an|%s',c],capture_output=True,text=True).stdout.strip(); k=re.sub(r'0x[0-9A-F]+|\d+','N',s.split('|',2)[2])[:90]+' | '+s.split('|')[1]; ag[k]|=ds; n[k]+=1
for k,v in sorted(ag.items(),key=lambda x:-len(x[1]))[:40]: print(len(v),n[k],k)
json.dump(sorted(bad-set().union(*g.values())),open('/root/sweep/mm.json','w'))
print(list(sorted(bad-set().union(*g.values())))[:10])
