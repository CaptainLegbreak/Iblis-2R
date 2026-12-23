# ga.py VER [va…]: generate, compile and compare candidates for the open functions whose code FreeType gives exactly
import sys,os,pickle; os.environ['FTV']=sys.argv[1]; sys.path.insert(0,'/root/ftdl'); import slice as S
from bt import *
res=pickle.load(open('/root/x/ft/%s.res'%sys.argv[1],'rb')); only=set(sys.argv[2:])
meta={}; d='/root/x/ft/gen'; os.makedirs(d,exist_ok=True); ps=[]
for r in res:
    va=r[0][9:]
    if only and va not in only: continue
    if not only and (os.path.exists('/root/x/ft/done/%s'%va) or r[3]<.999 or r[7]<=8): continue
    nm=S.base(r[5])
    T=set()
    for fa in (0,1,2,3):
        try: t,bad=S.gen(va,nm,r[4],fullauto=bool(fa&1),noinl=bool(fa&2))
        except Exception as e: print(va,nm,'GEN',repr(e)[:200]); continue
        if t in T: continue
        T.add(t); p='%s/%s%s.cpp'%(d,va,['','f','n','fn'][fa]); open(p,'w').write(t); ps.append((va,nm+['','/f','/n','/fn'][fa],p,bad)); meta[p]=(va,nm,r[4],fa)
import common
def errs(p): return [l.split('): ',1)[-1] for l in common.run_cl([p],d,[])[1].splitlines() if 'error' in l]
force={}
for rnd in range(3):
    R=compile_units([p for *_,p,_ in ps]) if rnd==0 else {**R,**compile_units(re_)}
    re_=[]
    for va,nm,p,bad in ps:
        if R[p]: continue
        e=errs(p); f=set(re.findall(r"undefined (?:type|struct|class) '(\w+)'|'(\w+)': unknown size",' '.join(e))); f={x or y for x,y in f}
        new=f-force.get(p,set())
        if not new: continue
        force.setdefault(p,set()).update(new); v_,n_,m_,fa=meta[p]
        try: t,_=S.gen(v_,n_,m_,fullauto=bool(fa&1),noinl=bool(fa&2),force=force[p])
        except Exception: continue
        open(p,'w').write(t); re_.append(p)
    if not re_: break
import common
for va,nm,p,bad in ps:
    if not R[p]:
        e=[l.split('): ',1)[-1] for l in common.run_cl([p],d,[])[1].splitlines() if 'error' in l]; print(va,nm,'ERR',e[:3],bad or ''); continue
    try: q=score(p.replace('.cpp','.obj'),va,lambda n:'sub_0000000%s@'%va in n)
    except Exception as e: q=repr(e)
    print(va,nm,q,bad or '')
    if not isinstance(q,str) and q[0]<=1 and not os.path.exists('/root/x/ft/ok/%s.cpp'%va):
        import shutil; os.makedirs('/root/x/ft/ok',exist_ok=True); shutil.copy(p,'/root/x/ft/ok/%s.cpp'%va)
