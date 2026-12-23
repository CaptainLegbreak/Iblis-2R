import json,os,sys
Q='/home/claude/iblis-2r/queue/'
F=sys.argv[1] if len(sys.argv)>1 else '/root/s/perm/one.jsonl'; mx=float(sys.argv[2]) if len(sys.argv)>2 else 0.05
st=set(open('/root/s/perm/skip.txt').read().split()) if os.path.exists('/root/s/perm/skip.txt') else set()
n=0;seen={}
for l in open(F):
    try:r=json.loads(l)
    except: continue
    n+=1
    if r.get('best',99)<=mx or r.get('st') in('EQUAL','INCONSISTENT'): seen[r['va']]=r
print('done',n)
for v,r in seen.items():
    if v in st or any(os.path.isdir(Q+q+'/'+v) for q in('matched','submitted','claimed')): continue
    print(v,r['b0'],r.get('lab'),r['best'],r.get('st'),(r.get('pr') or [''])[-1][:230])
