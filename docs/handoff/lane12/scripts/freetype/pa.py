# pa.py [VA…] : plan-mode sources for the functions still open
import sys,os,pickle; sys.path.insert(0,'/root/ftdl'); import plan as P, slice as S
from bt import *
res=pickle.load(open('/root/x/ft/%s.res'%S.V,'rb')); only=set(sys.argv[1:]); 
if '-m' in only or not only:
    have={r[0][9:] for r in res if r[3]>=.5}
    for n_,a_ in sorted(P.manual.MAN.items(),key=lambda z:z[1]):
        v_='%X'%a_
        if v_ in have or os.path.exists('/root/x/ft/done/'+v_): continue
        for m_ in (('tom',) if S.BM=='tom' else ('ftbase','truetype','psaux','cff','sfnt','pshinter','smooth','type1')):
            if 'def' in S.tu(m_)[1].get(n_,{}): res.append(('0x0000000'+v_,0,'',.6,m_,n_,0,99)); only and only.add(v_); break
only.discard('-m'); d='/root/x/ft/plan'; os.makedirs(d,exist_ok=True); ps=[]; meta={}; best={}
for r in res:
    va=r[0][9:]
    if (only and va not in only) or (not only and (os.path.exists('/root/x/ft/done/'+va) or r[3]<.5)): continue
    nm=S.base(r[5]); mod=r[4].split('@')[0]
    for kn,k in enumerate(({},{'fullauto':True},{'noinl':True},{'noinl':True,'depth':1},{'noinl':True,'depth':2},{'tables':True},{'tables':True,'noinl':True})):
        try: t,bad,unk,f=P.build(va,nm,mod,**dict(k))
        except BaseException as e: print(va,nm,'GEN',repr(e)[:150]); break
        p='%s/%s%s.cpp'%(d,va,'v%d'%kn); open(p,'w').write(t); meta[p]=(mod,dict(k)); ps.append((va,nm+'/%d'%kn,p,bad,unk,f))
import common
def errs(p): return [l.split('): ',1)[-1] for l in common.run_cl([p],d,[])[1].splitlines() if 'error' in l]
R=compile_units([x[2] for x in ps]); fo={}
for rnd in range(4):
    re_=[]
    for i,(va,nm,p,bad,unk,f) in enumerate(ps):
        if R[p]: continue
        e=' '.join(errs(p)); A={x or y for x,y in re.findall(r"undefined (?:type|struct|class) '(\w+)'|'(\w+)(?: \*)?': unknown size",e)}; B={x for x in re.findall(r"C2039: '(\w+)': is not a member",e)}
        o=fo.setdefault(p,[set(),set()])
        if A<=o[0] and B<=o[1]: continue
        o[0]|=A; o[1]|=B
        try: t,bad,unk,f=P.build(va,nm.split('/')[0],meta[p][0],**dict(meta[p][1],force=o[0],ff=o[1]))
        except BaseException as x: continue
        open(p,'w').write(t); re_.append(p); ps[i]=(va,nm,p,bad,unk,f)
    if not re_: break
    R.update(compile_units(re_))
for va,nm,p,bad,unk,f in ps:
    if not R[p]:
        e=[l.split('): ',1)[-1] for l in common.run_cl([p],d,[])[1].splitlines() if 'error' in l]; print(va,nm,'ERR',e[:3],[hex(u) for u in unk]); continue
    q=score(p.replace('.cpp','.obj'),va,lambda n:'sub_0000000%s@'%va in n)
    if q[0]<=1:
        import shutil; o_='/root/x/ft/ok/%s.cpp'%va
        if not os.path.exists(o_) or best.get(va,9)>q[0]: shutil.copy(p,o_); best[va]=q[0]
    print(va,nm,q,F['0x0000000'+va]['size'],bad or '',[hex(u) for u in unk])
