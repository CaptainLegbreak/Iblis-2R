import json,sys,os
for f in sys.argv[1:]:
    R=[json.loads(l) for l in open(f)]; X=[r for r in R if not r.get('skip')]; ok=[r for r in X if r.get('res') and not r['res'].startswith('UNCLEAN')]
    print(f,'done',len(R),'run',len(X),'solved',len(ok),'err',sum('err' in r for r in X),'improved',sum(1 for r in X if r.get('best',9)<r.get('b0',0) and not r.get('res')))
    for r in ok:
        if not any(os.path.isdir('/home/claude/iblis-2r/queue/%s/%s'%(q,r['va'])) for q in('submitted','matched')): print('  ',r['va'],r['b0'],r['tries'],r['res'][:260])
