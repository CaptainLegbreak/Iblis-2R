# inj.py VER SET names… : modules with functions of ftbase put in as static __forceinline, as SET-named copies
import sys,os,glob,re; os.environ['FTV']=sys.argv[1]; sys.path.insert(0,'/root/ftdl'); import slice as S
from bt import *
V,tag,names=sys.argv[1],sys.argv[2],sys.argv[3:]
IB,DB=S.tu('ftbase'); ps=[]
for p in sorted(glob.glob(S.PP+'/*.cpp')):
    m=os.path.basename(p)[:-4]
    if '@' in m or m in('ftbase',): continue
    if m in('ftgzip','ftlzw','ftbase'): continue
    I,D=S.tu(m); t=open(p).read(); t=re.sub(r'^[ \t]*#[^\n]*$','',t,flags=re.M); n=0; defs=[]
    for q in names:
        x=D.get(q,{})
        if 'proto' in x and 'def' not in x and 'def' in DB.get(q,{}):
            d=IB[DB[q]['def']]; d=re.sub(r'^\s*(?:(?:extern(\s*"C")?|static|inline|__forceinline)\s+)+','',d)
            pr=I[x['proto']]
            if pr in t:
                pp=re.sub(r'^\s*(?:(?:extern(\s*"C")?)\s+)+','',pr); t=t.replace(pr,'static __forceinline '+pp,1); defs.append('static __forceinline '+d); n+=1
    fd=min([z['def'] for k,z in D.items() if 'def' in z and I[z['def']] in t],default=None)
    if not n or fd is None: continue
    k=t.index(I[fd]); ex='' if 'FT_Int64' in D else 'typedef signed __int64 FT_Int64;\ntypedef unsigned __int64 FT_UInt64;\n'
    en=''
    for e in ('Ok','Out_Of_Memory','Invalid_Argument','Array_Too_Large'):
        if 'FT_Err_'+e not in D: en=''
    t=t[:k]+'\n'+ex+'\n'.join(defs)+'\n'+t[k:]
    if not n: continue
    o='%s/%s@%s.cpp'%(S.PP,m,tag); open(o,'w').write(t); q='%s/%s@%s.cpp'%(S.OD,m,tag); open(q,'w').write(t); ps.append(q)
R=compile_units(ps)
import common
for p in ps:
    if not R[p]: print(os.path.basename(p),[l.split('): ',1)[-1] for l in common.run_cl([p],os.path.dirname(p),[])[1].splitlines() if 'error' in l][:2])
print(len(ps),sum(1 for p in ps if R[p]))
