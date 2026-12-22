# slice.py LO HI : open ranked functions with LO<=diff lines<HI, with diffs and earlier reasons
import os,sys,json
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../..')); B={}
for f in('/tmp/rank10','/tmp/rank11','/tmp/rank12'):
    for l in open(f): n,v,t=l.split(); B[v]=(int(n),t)
lo,hi=int(sys.argv[1]),int(sys.argv[2])
for v,(n,t) in sorted(B.items(),key=lambda x:x[1]):
    if not lo<=n<hi or any(os.path.isdir(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json'): continue
    H=[]
    p=f'queue/attempted/{v}/history.json'
    if os.path.exists(p): H=[(x.get('chat'),x.get('distance'),(x.get('reason') or '')[:150]) for x in json.load(open(p))]
    if '-l' in sys.argv: print(n,v,t,[h[1] for h in H]); continue
    print('##',n,v,t,H[-2:]); print('\n'.join(open('/tmp/nd_'+v).read().split('\n')[1:]).rstrip())
