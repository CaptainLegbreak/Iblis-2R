import collections,json,subprocess,os,re
os.chdir('/root/hist')
ev=collections.defaultdict(list); c=None
for l in open('/root/sweep/matched.log'):
    l=l.rstrip('\n')
    if l.startswith('C '):
        p=l.split(' ',3); c=(p[1],int(p[2]),p[3])
    elif l:
        s,*path=l.split('\t'); m=re.match(r'queue/matched/([^/]+)/candidate\.cpp$',path[-1])
        if m: ev[m[1]].append((s[0],c))
now=set(x.split('/')[2] for x in subprocess.run(['git','ls-tree','-r','--name-only','HEAD','queue/matched'],capture_output=True,text=True).stdout.split('\n') if x.endswith('candidate.cpp'))
gone={d:e for d,e in ev.items() if d not in now}
print('ever',len(ev),'now',len(now),'gone',len(gone),'now but never seen',len(now-set(ev)))
json.dump({d:[(s,k[0],k[1]) for s,k in e] for d,e in gone.items()},open('/root/sweep/gone.json','w'))
main=set(subprocess.run(['git','rev-list','HEAD'],capture_output=True,text=True).stdout.split())
subj={}
def S(h):
    if h not in subj: subj[h]=subprocess.run(['git','log','-1','--format=%ci|%an|%s',h],capture_output=True,text=True).stdout.strip()
    return subj[h]
g=collections.defaultdict(list)
for d,e in gone.items():
    dl=[k for s,k in e if s=='D']; g[dl[0][0] if dl else 'none'].append(d)
for h,ds in sorted(g.items(),key=lambda x:-len(x[1]))[:60]: print(len(ds),h[:10],h in main,S(h)[:170] if h!='none' else '',ds[:3])
print('commits',len(g))
