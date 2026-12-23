# hcls.py VA : over /tmp/gx_VA units compiled with DIST=1: groups functions by the instructions from the first imul to the first je after the seed load
import sys,pickle,subprocess,os,re
from collections import defaultdict
va=sys.argv[1]; P=[]
for w in range(4):
    e=dict(os.environ,DIST='1'); e.pop('TMPDIR',None)
    P.append(subprocess.Popen([sys.executable,'/home/claude/s/gcmp.py','/tmp/gx_%s/u%d.cpp'%(va,w),va,'0','Do@'],stdout=subprocess.DEVNULL,env=e))
for p in P: p.wait()
def key(c):
    i=next((k for k,s in enumerate(c) if '0x6ac690c5' in s),None)
    if i is None: return 'none'
    a=i
    while a>0 and not c[a-1].startswith('j'): a-=1
    j=i
    while j<len(c) and not c[j].startswith('j'): j+=1
    return ' '.join(s.split()[0]+('*' if '+ 0x2c]' in s.split(',')[0] else '') for s in c[a:j+1])
D=defaultdict(list)
for w in range(4):
    for sc,sz,n,c in pickle.load(open('/tmp/gx_%s/u%d.pkl'%(va,w),'rb')): D[key(c)].append((sc,n.split('Do@n')[1].split('@')[0]))
print('IMAGE',key(pickle.load(open('/tmp/gx_%s/u0.g'%va,'rb'))))
for k,v in sorted(D.items(),key=lambda t:-len(t[1])): print(len(v),max(v)[0],k,'|',' '.join(x[1] for x in v[:int(os.environ.get('N',4))]))
