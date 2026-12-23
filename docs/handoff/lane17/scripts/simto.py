"""simto.py [GROUP...]: for each open member of a look-alike group, the nearest solved functions (3-instruction runs, registers blanked).
simto.py -v VA...: the same for single functions.  Solved shapes are cached in /tmp/simto.pkl (delete to refresh)."""
import sys,os,re,pickle
os.chdir('/home/claude/iblis-2r'); sys.path[:0]=['/home/user/s','tools']; import fam
from common import functions
F={int(k,16):v for k,v in functions().items()}
def g(va,n):
    L=[re.sub(r'0x[0-9a-f]+|\b(r\d+[dwb]?|[er]?[abcd][xl]|[er]?[sd]i[l]?|[er]?bp[l]?)\b','_',q) for q in fam.dis(va,n)]
    return frozenset(hash(x) for x in zip(L,L[1:],L[2:]))
P='/tmp/simto.pkl'; os.environ.setdefault('PYTHONHASHSEED','0')
if os.path.exists(P): S=pickle.load(open(P,'rb'))
else:
    S={}
    for va,v in F.items():
        f='%X'%va
        if 100<v['size']<3500 and any(os.path.exists('queue/%s/%s/candidate.cpp'%(q,f)) for q in('matched','submitted')): S[f]=(v['size'],g(va,v['size']))
    pickle.dump(S,open(P,'wb'))
def near(va,k=3):
    n=F[va]['size']; s=g(va,n)
    return n,sorted(((round(len(s&t)/max(1,len(s|t)),2),f,m) for f,(m,t) in S.items() if n/2<m<2*n),reverse=True)[:k]
if __name__=='__main__':
    if sys.argv[1]=='-v': vs=[int(x,16) for x in sys.argv[2:]]
    else:
        vs=[]
        for l in open('/mnt/project-files/d2r/lane14/clusters.txt'):
            p=l.split()
            if p[0] in sys.argv[1:]: vs+=[int(x.split('/')[0],16) for x in p[4:]]
    for v in vs:
        if '%X'%v in S or os.path.exists('queue/submitted/%X'%v): continue
        print('%X'%v,*near(v))
