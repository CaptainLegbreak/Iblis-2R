import sys,os,json,random,collections,importlib.util,re; R='/tmp/oc'; sys.path.insert(0,R+'/tools'); os.chdir(R)
from multiprocessing import Pool
from common import *
import match,homeslot,subprocess
open('/tmp/sa/homeslot_old.py','wb').write(subprocess.run(['git','show','85b1901f49~1:tools/homeslot.py'],capture_output=True,cwd='/tmp/boardrepo').stdout)
sp=importlib.util.spec_from_file_location('hold','/tmp/sa/homeslot_old.py'); hold=importlib.util.module_from_spec(sp); sp.loader.exec_module(hold)
img=Image(settings()['image']); N=homeslot.normalise; LOG=[]
def both(obj,f,i,va):
    a=N(obj,f,i,va); b=hold.normalise(obj,f,i,va)
    x=lambda r,o:(r[0] is not None, r[1] if r[0] is not None else '', bytes(r[0].sections[f['sec']-1]['data']) if r[0] is not None else b'')
    if x(a,0)!=x(b,0): LOG.append((a[1],b[1]))
    LOG.append(None); return a
homeslot.normalise=both
def f(v):
    LOG.clear()
    try: s=match.run_build('0x'+v,'queue/matched/%s/candidate.cpp'%v,img,False,'unit')['status']
    except Exception as e: s='EXC'+repr(e)[:90]
    return v,s,[x for x in LOG if x],len(LOG)
if __name__=='__main__':
    L=[]
    for v in sorted(os.listdir('queue/matched')):
        try: r=json.load(open('queue/matched/%s/result.json'%v))
        except Exception: continue
        if r.get('homeslot'): L.append(v)
    print(len(L),flush=True); random.seed(9); L=random.sample(L,min(len(L),int(sys.argv[1]))); c=collections.Counter()
    with Pool(3) as P:
        for v,s,d,n in P.imap_unordered(f,L):
            c[s,bool(d),n>0]+=1
            if d or s not in('EQUAL','INCONSISTENT'): print(v,s,str(d)[:300],flush=True)
    print(c)
