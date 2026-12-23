# units whose match strips arguments: same result with and without 'movabs' in ltcg.SETUP, and who uses it
import sys,os,random,json,re; root='/tmp/boardrepo'; sys.path.insert(0,root+'/tools'); os.chdir(root)
from multiprocessing import Pool
from common import *
import match,ltcg
img=Image(settings()['image']); NEW=ltcg.SETUP; OLD=tuple(x for x in NEW if x!='movabs'); assert NEW!=OLD
def one(a):
    d,v=a; p='queue/%s/%s/candidate.cpp'%(d,v); r=[]
    for S in (NEW,OLD):
        ltcg.SETUP=S
        try: x=match.run(v,p,img,log=False); x.pop('time',None); r.append(x)
        except BaseException as e: r.append(dict(status='EXC '+repr(e)[:200]))
    ltcg.SETUP=NEW
    return d,v,r[0]==r[1],r[0]['status'],r[1]['status'],[y.get('removed') for y in r[0].get('ltcg',[]) if 'movabs' in str(y.get('removed'))][:2]
if __name__=='__main__':
    import collections
    L=[]
    for d in ('matched','submitted'):
        for v in os.listdir('queue/'+d):
            p='queue/%s/%s/'%(d,v)
            if not os.path.exists(p+'candidate.cpp'): continue
            if d=='submitted': L.append((d,v)); continue
            try: j=json.load(open(p+'result.json'))
            except Exception: continue
            if j.get('ltcg'): L.append((d,v))
    M=[x for x in L if x[0]=='matched']; print(len(M),len(L)-len(M),flush=True); random.seed(3)
    L=[x for x in L if x[0]=='submitted']+random.sample(M,min(int(sys.argv[1]),len(M)))
    c=collections.Counter()
    with Pool(8) as P:
        for d,v,s,a,b,m in P.imap_unordered(one,L):
            c[(d,s,a,b)]+=1
            if not s or m: print(d,v,a,b,m,flush=True)
    print(c)
