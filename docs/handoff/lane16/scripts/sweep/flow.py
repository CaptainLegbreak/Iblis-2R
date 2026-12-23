import collections,re,subprocess,os,json
os.chdir('/root/hist')
main=subprocess.run(['git','rev-list','--reverse','HEAD'],capture_output=True,text=True).stdout.split(); ms=set(main)
E=collections.defaultdict(lambda:collections.defaultdict(dict))   # commit -> fn -> state -> A/D/M
for f,st in(('matched','matched'),('sub','submitted'),('att','attempted')):
    c=None
    for l in open('/root/sweep/%s.log'%f):
        l=l.rstrip('\n')
        if l.startswith('C '): c=l.split(' ')[1]
        elif l and c in ms:
            s,*p=l.split('\t'); m=re.match(r'queue/%s/([^/]+)/([^/]+)$'%st,p[-1])
            if m and m[2] in('candidate.cpp','best.cpp','history.json','result.json'): E[c][m[1]].setdefault(st,{})[m[2]]=s[0]
cl=set()
subj=dict(l.split(' ',1) for l in subprocess.run(['git','log','--format=%H %ci|%an|%s','HEAD'],capture_output=True,text=True).stdout.splitlines())
state=collections.defaultdict(set); lostsub=[];over=[];lostatt=[]
for c in main:
    for fn,x in E[c].items() if c in E else ():
        s=x.get('submitted',{}); m=x.get('matched',{}); a=x.get('attempted',{})
        if s.get('candidate.cpp')=='D':
            state[fn].discard('S')
            if 'candidate.cpp' not in m and not a: lostsub.append((c[:10],fn))
        if s.get('candidate.cpp') in('A','M'): state[fn].add('S')
        if m.get('candidate.cpp')=='D': state[fn].discard('M')
        if m.get('candidate.cpp')=='A': state[fn].add('M')
        if m.get('candidate.cpp')=='M':
            if subj[c].split('|')[2].startswith(('submit','release','claim')): over.append((c[:10],fn))
        if a.get('history.json')=='D' and s.get('candidate.cpp') not in('A','M') and 'candidate.cpp' not in m: lostatt.append((c[:10],fn))
print('submission removed without a record or an attempt',len(lostsub)); print('verified source overwritten by a submit',len(over),collections.Counter(h for h,_ in over).most_common(20))
now=lambda st:set(x.split('/')[2] for x in subprocess.run(['git','ls-tree','-r','--name-only','HEAD','queue/'+st],capture_output=True,text=True).stdout.split('\n') if x.count('/')>2)
M=now('matched');S=now('submitted');A=now('attempted'); 
ls=[(h,f) for h,f in lostsub if f not in M and f not in S and f not in A]; print('... and nowhere now',len(ls),ls[:30]); print(collections.Counter(subj[[c for c in main if c.startswith(h)][0]] for h in {h for h,_ in lostsub}).most_common(12) if len({h for h,_ in lostsub})<200 else '')
la=[(h,f) for h,f in lostatt if f not in M and f not in S and f not in A]; print('attempt removed',len(lostatt),'nowhere now',len(la),la[:20])
print('both matched and submitted',len(M&S),sorted(M&S)[:9],'matched and attempted',len(M&A),sorted(M&A)[:20])
json.dump(dict(over=over,lostsub=lostsub,lostatt=la),open('/root/sweep/flow.json','w'))
