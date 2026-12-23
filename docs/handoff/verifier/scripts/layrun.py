import sys,os; root=sys.argv[1]; sys.path.insert(0,root+'/tools'); os.chdir(root)
from common import *
import match,multiprocessing,glob
img=Image(settings()['image'])
def src(v):
    for p in ('/tmp/lay/all/tools/ltcg_tests/layout_%s.cpp'%v,'/mnt/project-files/d2r/lane13/fix/%s.cpp'%v,'/tmp/boardrepo/queue/attempted/%s/best.cpp'%v,'/tmp/boardrepo/queue/matched/%s/candidate.cpp'%v,'/tmp/boardrepo/queue/submitted/%s/candidate.cpp'%v):
        if os.path.exists(p): return p
def one(v):
    s=src(v)
    if not s: return v,'no source',''
    d='/tmp/sa/L/%s_%s'%(os.path.basename(root),v); os.makedirs(d,exist_ok=True); p=d+'/candidate.cpp'; open(p,'w').write(open(s,errors='replace').read())
    r=match.run_build('0x'+v,p,img,False,'unit')
    return v,r['status'],(r['problems'] or [''])[0][:110] if r['status']!='EQUAL' else ('hoisted ' if any(x.get('hoisted') for x in r['ltcg']) else '')+s.split('/')[-3]
if __name__=='__main__':
    with multiprocessing.get_context('fork').Pool(2) as p:
        for x in p.imap(one,sys.argv[2:]): print(os.path.basename(root),*x,flush=True)
