# scan.py [max] : every open source ported from 95032, with the known changes applied to a copy, compiled once; the distance of each
import subprocess,re,sys,os,shutil
from concurrent.futures import ThreadPoolExecutor
out=subprocess.run(['python3','contrib/lane32/ported.py','400'],capture_output=True,text=True).stdout.split('\n')
vas=[(l.split()[2],int(l.split()[1]),l.split()[3]) for l in out[1:] if len(l.split())>3]
held=set(os.listdir('/tmp/skip')) if os.path.isdir('/tmp/skip') else set()
os.makedirs('/tmp/scan/work',exist_ok=True); os.makedirs('/tmp/scan/tpl',exist_ok=True)
sys.argv=[sys.argv[0]]+sys.argv[1:]
def one(x):
    va,n,area=x
    try:
        d='/tmp/scan/work/'+va; os.makedirs(d,exist_ok=True)
        shutil.copy('queue/attempted/%s/best.cpp'%va,d+'/candidate.cpp')
        for t in ('panel','unit','evt','cons','ai','known','packet'):
            if os.path.exists('/root/s/%s.py'%t): subprocess.run(['python3','/root/s/%s.py'%t,va],cwd='/tmp/scan',capture_output=True,timeout=20)
        r=subprocess.run(['python3','/root/s/vary.py',va,d+'/candidate.cpp','1'],capture_output=True,text=True,timeout=60).stdout
        m=re.search(r"^\((\d+), (\d+),",r,re.M)
        return (int(m[1]) if m else 9999,va,n,area)
    except Exception as e: return (9998,va,n,area)
with ThreadPoolExecutor(3) as ex:
    res=list(ex.map(one,vas))
res.sort()
open('/tmp/scan/result.txt','w').write('\n'.join('%d %s %d %s'%r for r in res))
print(len(res),sum(1 for r in res if r[0]<9998))
