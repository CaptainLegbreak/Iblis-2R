import sys; sys.path[:0]=['/home/claude/iblis-2r/tools','/root/s/perm']
from score import *
from workqueue import *
import hashlib
st=queue_state(); f=FN; L=[]
for v,(s,i) in st.items():
    if s!='attempted' or v not in f or f[v]['state'] in NOT_TARGETS or f[v]['size']>1500: continue
    if not os.path.exists(os.path.join(attempted_dir(v),'best.cpp')): continue
    d=best_distance(i['history'])
    if d is None: continue
    if d<=100: k=d/8
    elif 1000<=d<=1008: k=(d-1000)*2+3
    else: continue
    T=Target(v); h=hashlib.md5('\n'.join(T.T).encode()).hexdigest()
    L.append((k+f[v]['size']/200,short(v),h))
L.sort(); seen={}; out=[]; dup=[]
for k,v,h in L:
    if h in seen: dup.append((v,seen[h]))
    else: seen[h]=v; out.append(v)
open('/root/s/perm/list1.txt','w').write('\n'.join(out)); open('/root/s/perm/dup1.txt','w').write('\n'.join(' '.join(x) for x in dup)); print(len(out),len(dup))
