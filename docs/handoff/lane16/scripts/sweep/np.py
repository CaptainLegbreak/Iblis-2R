import json,subprocess,collections,re,os
N=set(json.load(open('/root/sweep/noprev.json'))); os.chdir('/root/hist')
c=None;last={};first={};ev=collections.defaultdict(list)
for l in open('/root/sweep/matched.log'):
    l=l.rstrip('\n')
    if l.startswith('C '): c=l.split(' ')[1]
    elif l:
        s,*p=l.split('\t'); m=re.match(r'queue/matched/([^/]+)/candidate\.cpp$',p[-1])
        if m and m[1] in N: ev[m[1]].append((s[0],c))
S={}
def sj(h):
    if h not in S: S[h]=subprocess.run(['git','log','-1','--format=%ci|%an|%s',h],capture_output=True,text=True).stdout.strip()[:150]
    return S[h]
g=collections.defaultdict(list)
for d,e in ev.items(): g[tuple((s,h[:10]) for s,h in e)].append(d)
for k,v in sorted(g.items(),key=lambda x:-len(x[1]))[:25]:
    print(len(v),v[:2]); 
    for s,h in k: print('    ',s,h,sj(h))
print(len(g))
