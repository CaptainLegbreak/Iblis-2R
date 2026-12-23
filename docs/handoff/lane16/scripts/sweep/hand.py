import os,re,json,subprocess,collections,hashlib
R='/home/claude/iblis-2r/'; q=lambda s:set(x[:-5] if x.endswith('.json') else x for x in os.listdir(R+'queue/'+s))
M,S,A,C=q('matched'),q('submitted'),q('attempted'),q('claimed')
T=json.load(open('/root/sweep/tree.json')); cov={v[-9:] for t in T for v in (t['fv'] or [])}|M
F={e[0][-9:]:e[2] for e in json.load(open(R+'build/functions.json'))['functions']}
out=[];c=collections.Counter(); seen=set()
for d,_,fs in os.walk('/mnt/project-files/d2r'):
    for f in fs:
        if not f.endswith(('.cpp','.c','.cc')): continue
        p=os.path.join(d,f); s=open(p,'rb').read(); t=s.decode('utf8','replace')
        m=re.search(r'14[01][0-9A-Fa-f]{6}',f) or re.search(r'14[01][0-9A-Fa-f]{6}',os.path.basename(d)); 
        if not m: c['no address']+=1; continue
        v=m[0].upper(); st='matched' if v in cov else 'submitted' if v in S else F.get(v,'not a function') if F.get(v) in(None,'middleware','protected','missing') else 'open'
        c[st]+=1
        if st=='open':
            h=hashlib.sha256(s).hexdigest()
            if (v,h) in seen: continue
            seen.add((v,h)); out.append((v,p,bool(re.search(r'//\s*0x0*'+v,t,re.I)),'claimed' if v in C else 'attempted' if v in A else 'untouched'))
print(c); print('open sources',len(out),'functions',len({o[0] for o in out}),collections.Counter(o[3] for o in out),collections.Counter('/'.join(o[1].split('/')[4:6]) for o in out).most_common(40))
json.dump(out,open('/root/sweep/hand.json','w'))
