# rank.py OUT MIN : open similar functions ranked by number of differing lines; diffs cached in /tmp/nd_<VA>, only new or improved ones
import pickle,os,subprocess,sys
from concurrent.futures import ThreadPoolExecutor as T
os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../..'))); old={}
for f in ('/tmp/rank10','/tmp/rankall'):
    if os.path.exists(f):
        for l in open(f): n,v,t=l.split(); old[v]=(int(n),t)
R=sorted(pickle.load(open(os.path.expanduser('~/sim.pkl'),'rb')),reverse=True); best={}
for r in R:
    v=r[2]
    if r[0]<float(sys.argv[2]) or v in best or any(os.path.isdir(f'queue/{q}/{v}') for q in('matched','submitted')): continue
    best[v]=r
def f(v):
    r=best[v]; t=r[3]
    if v in old and old[v][1]==t: return None
    o=subprocess.run(['python3',os.path.join(os.path.dirname(os.path.abspath(__file__)),'neardiff.py'),v,t,'0'],capture_output=True,text=True).stdout
    n=sum(1 for l in o.split('\n') if l[:1] in '+-' )
    if v in old and n>=old[v][0]: return None
    open('/tmp/nd_'+v,'w').write(o); return n,v,t,r[1],os.path.isdir('queue/attempted/'+v)
with T(2) as p: X=[x for x in p.map(f,best) if x]
X.sort(); open(sys.argv[1],'w').write(''.join('%d %s %s\n'%x[:3] for x in X)); print(len(best),len(X))
for x in X[:70]: print(*x)
