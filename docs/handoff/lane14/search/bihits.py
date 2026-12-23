import json,re,sys,os
f=sys.argv[1] if len(sys.argv)>1 else '/root/s/perm/bi.jsonl'
L=[json.loads(l) for l in open(f)]; Q='/home/claude/iblis-2r/queue/'
print(len(L),'done; compiled',sum(r.get('comp',0) for r in L),'of',sum(r.get('n',0) for r in L),'; err',sum('err' in r for r in L))
bad=re.compile(r'volatile\*\)|_ReadWriteBarrier|__restrict|__iso_volatile|__assume')
for r in sorted(L,key=lambda r:r.get('best') if r.get('best') is not None else 9999):
    if r.get('b0') is None: continue
    v=r['va']
    if os.path.isdir(Q+'matched/'+v) or os.path.isdir(Q+'submitted/'+v): continue
    if not (r.get('st') or r.get('best') is not None and r['best']<r['b0'] and r['best']<12): continue
    t=open(f'/root/s/perm/bibest/{v}.cpp').read() if os.path.exists(f'/root/s/perm/bibest/{v}.cpp') else ''
    b=open(Q+f'attempted/{v}/best.cpp').read(); h=json.load(open(Q+f'attempted/{v}/history.json'))[-1].get('reason','')
    print(v,r['b0'],r['best'],r.get('st') or '-',r['lab'][-9:],'BAD' if bad.search(b) else '', 'curl' if 'curl' in h else '',h[:90].replace('\n',' '))
