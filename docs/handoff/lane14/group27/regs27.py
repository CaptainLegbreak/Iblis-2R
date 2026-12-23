import sys,os,collections
os.environ.pop('TMPDIR',None); os.chdir('/home/claude/iblis-2r'); sys.path[:0]=['/root/s/perm','tools']
import perm,score
from score import *
ns={};exec(open(sys.argv[1]).read(),ns); X=ns['TEXTS'];L=ns['LAB']
T=perm.Target('0x140183680'); d='/root/s/perm/w/r27'; os.makedirs(d,exist_ok=True); b=d+'/base.cpp'; open(b,'w').write(X[0]); defs,refs=perm.markers(b)
C=collections.defaultdict(list)
for i in range(0,len(X),32):
    ps=[]
    for k,t in enumerate(X[i:i+32]): p=f'{d}/v{k}.cpp'; open(p,'w').write(t); ps.append(p)
    r=compile_units(ps)
    for k,p in enumerate(ps):
        if not r.get(p): continue
        o=Obj(r[p]); f=find(o,defs,T.k); sec,a,e=o.extent(f); LL=lst(sec['data'][a:e],0); s=[z[1] for z in LL if 0x147<=z[0]<=0x175]
        g=lambda m:next((q.split()[1].rstrip(',') for q in s if m in q),'-')
        C[(g('[rsi + 8]'),g('[rsi]'),g('[rsp + 0x80]'),e-a)].append(L[i+k])
for k,v in sorted(C.items(),key=lambda x:-len(x[1])): print(k,len(v),v[:3])
