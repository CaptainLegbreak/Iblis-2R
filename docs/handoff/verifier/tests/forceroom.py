"""recorded units: give the target's frame 0x10..0x60 more by force, check with sem.py"""
import sys,os,random,re,collections; sys.path.insert(0,'/tmp/oa/tools'); sys.path.insert(0,'/tmp/sa'); os.chdir('/tmp/boardrepo')
from common import *; import stackargs,sem
from stackargs import Refused
real=stackargs._frame
class U: pass
def fr(o,s): return (None,None,o.p,o.f) if isinstance(o,U) else real(o,s)
stackargs._frame=fr
random.seed(int(sys.argv[1])); L=[v for v in os.listdir('queue/matched') if len(v)==9]; 
if len(sys.argv)>3:
    im=Image(settings()['image']); L=[v for v in L if re.search(rb'\x48\x8d[\x6c\xac]\x24',im.read(int(v,16)-BASE,40))]; print(len(L),'with rbp')
L=random.sample(sorted(L),min(len(L),int(sys.argv[2])))
import shutil
W='/tmp/boardrepo/queue/zz_scratch/%s'%sys.argv[1]; shutil.rmtree(W,ignore_errors=True); os.makedirs(W); P=[]
for v in L: shutil.copy('/tmp/boardrepo/queue/matched/%s/candidate.cpp'%v,W+'/'+v+'.cpp'); P.append(W+'/'+v+'.cpp')
O={}
for k in range(0,len(P),50): O.update(compile_units(P[k:k+50])); C=collections.Counter(); bad=[]
for v,p in zip(L,P):
    if not O.get(p): C['nocompile']+=1; continue
    o=Obj(O[p])
    for s in o.functions():
        try: ins,dep,push,f=real(o,s)
        except Exception as e: C['frame: '+str(e)[:40]]+=1; continue
        for delta in (16,32,64,96):
            u=U(); u.p,u.f=push,f+delta; N=None; why=''
            for area in range(0x20,0xB0,0x10):
                try: M,d=stackargs.room(u,None,o,s,(area+delta)//8,area//8 if area>0x20 else 4)
                except Refused as e: why=re.sub(r'\+?0x\w+','N',str(e)); continue
                bb=sem.check(o,s,M,M.symbols[s['idx']],delta)
                if N is None or not bb: N,b,ar=M,bb,area
                if not b: break
            if N is None: C['refused: '+why]+=1; continue
            area=ar; mv='moved' if len(N.sections[s['sec']-1]['data'])!=len(o.sections[s['sec']-1]['data']) else 'in place'
            fr_='rbp' if any(i.mnemonic=='lea' and i.op_str.startswith('rbp, [rsp') for i in ins) else 'rsp'
            C[('ok' if not b else 'BAD',mv,fr_)]+=1
            if b: bad.append((v,s['name'][:40],delta,area,b[:3]))
for k,n in C.most_common(): print(n,k)
for x in bad[:12]: print(x)
shutil.rmtree(W)
