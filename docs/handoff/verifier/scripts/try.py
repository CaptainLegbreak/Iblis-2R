# try.py VA FILE [VA FILE ...] : compile and compare a source, record nothing
import os,sys,shutil,tempfile
root='/tmp/boardrepo'; sys.path.insert(0,root+'/tools'); os.chdir(root)
from common import *
import match
img=Image(settings()['image'])
a=sys.argv[1:]
for v,f in zip(a[::2],a[1::2]):
    t=tempfile.mkdtemp(dir='/home/claude/chk'); p=t+'/candidate.cpp'; shutil.copy(f,p)
    r=match.run(va_key(v),p,img,log=False); shutil.rmtree(t)
    print(v,r['status'],r.get('build'),'passes:',[k for k in('ltcg','pgo','homeslot') if r.get(k)],(r['problems'] or [''])[:3], [x[-9:] for x in r.get('functions_verified',[])])
