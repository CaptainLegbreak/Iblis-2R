# recorded/submitted units whose match uses the stack-argument pass (plus callers of callees with reviewed stack args): main's stackargs vs the branch's
import sys,os,json,re,random; sys.path.insert(0,'/tmp/oa/tools'); os.chdir('/tmp/boardrepo')
from multiprocessing import Pool
from common import *
import match,stackargs,types,ltcg
old=types.ModuleType('stackargs_old'); old.__file__='/tmp/oa/tools/stackargs.py'; exec(compile(open('/tmp/boardrepo/tools/stackargs.py').read(),'old','exec'),old.__dict__)
img=Image(settings()['image'])
import inspect
def one(a):
    d,v=a; p='queue/%s/%s/candidate.cpp'%(d,v); r=[]
    for m in (stackargs,old):
        sys.modules['stackargs']=m
        if hasattr(match,'stackargs'): match.stackargs=m
        try: x=match.run_build(va_key(int(v,16)),p,img,False,'unit'); x.pop('time',None); r.append(x)
        except BaseException as e: r.append(dict(status='EXC '+repr(e)[:200]))
    return d,v,r[0]==r[1],r[0]['status'],r[1]['status'],any(y.get('stack') for y in r[0].get('ltcg',[]))
if __name__=='__main__':
    import collections
    t=json.load(open('build/ltcg_dropped_args.json'))['callees']; st={k[-9:] for k,x in t.items() if any(q>=4 for q in x['dropped'])}
    L=[]
    for d in ('matched','submitted'):
        for v in os.listdir('queue/'+d):
            p='queue/%s/%s/'%(d,v)
            if not os.path.exists(p+'candidate.cpp') or not os.path.exists(p+'result.json'): continue
            s=open(p+'result.json').read(); 
            if '"stack": true' in s: L.append((d,v)); continue
            c=open(p+'candidate.cpp',errors='replace').read()
            if any('0x'+k.zfill(16) in c or '0x'+k in c for k in ()) or any(m[-9:] in st for m in set(re.findall(r'// 0x([0-9A-Fa-f]{9,16})',c))): L.append((d,v))
    random.seed(1); random.shuffle(L); print(len(L),'units;', sum(1 for d,v in L if '"stack": true' in open('queue/%s/%s/result.json'%(d,v)).read()),'with the pass',flush=True)
    L.sort(key=lambda a:'"stack": true' not in open('queue/%s/%s/result.json'%a).read()); lo,hi=int(sys.argv[1]),int(sys.argv[2]); L=L[lo:hi]
    c=collections.Counter()
    with Pool(8) as P:
        for d,v,s,a,b,u in P.imap_unordered(one,L):
            c[(s,a,b,'pass' if u else '-')]+=1
            if not s: print(d,v,a,b,u,flush=True)
    print(c)
