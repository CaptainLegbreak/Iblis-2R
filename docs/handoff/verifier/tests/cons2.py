import sys,os,json,subprocess,collections; R='/tmp/boardrepo'; sys.path.insert(0,R+'/tools'); os.chdir(R)
from multiprocessing import Pool
import consistency as c
old=json.loads(subprocess.run(['git','show','a9705dcf5c:build/registry.json'],capture_output=True).stdout); new=json.load(open('build/registry.json'))
def f(a):
    p,v,w=a
    try: return p,v,w,c.check(p,v,reg=(old,new)[w])
    except Exception as e: return p,v,w,['EXC'+repr(e)]
if __name__=='__main__':
    J=[]; q=sys.argv[1]
    for v in sorted(os.listdir('queue/'+q)):
        p='queue/%s/%s/candidate.cpp'%(q,v)
        if os.path.exists(p): J.append((p,'0x%016X'%int(v,16)))
    if len(sys.argv)>2: J=J[::int(sys.argv[2])]
    R={}
    for w in (0,1):
        with Pool(4) as P:
            for p,v,w,r in P.imap_unordered(f,[(p,v,w) for p,v in J],chunksize=20): R.setdefault(v,[0,0])[w]=r
    st=collections.Counter(('ok' if not o else 'bad')+'->'+('ok' if not n else 'bad') for o,n in R.values()); print(q,st)
    k=0
    for v,(o,n) in R.items():
        if bool(o)!=bool(n):
            k+=1
            if k<=25: print(v,'now ok' if o else 'now bad',(n or o)[0][:260])
