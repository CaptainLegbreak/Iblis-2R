"""nacomb.py VA [src..] : all on/off combinations (up to 6 declarations) of noalias on the source, with and without c++17; prints the best"""
import sys,re,itertools,os; sys.path.insert(0,'/root/s/perm')
from perm import evalb,Target,markers,final
R='/home/claude/iblis-2r'; v=sys.argv[1]
srcs=sys.argv[2:] or [p for p in (f'{R}/queue/attempted/{v}/best.cpp',f'{R}/work/{v}/tog.cpp',f'{R}/work/{v}/mem.cpp',f'{R}/work/{v}/permbest.cpp',f'{R}/work/{v}/bf.cpp',f'{R}/work/{v}/pfx.cpp') if os.path.exists(p)]
TT=Target('0x'+v); d=f'/root/s/perm/w/n{v}'; os.makedirs(d,exist_ok=True); best=[]; seen=set()
D=re.compile(r'(?m)^([^\S\n]*)(?!return\b|typedef\b|template\b|using\b|virtual\b|//|extern "C")((?:extern\s+(?!"C"))?)((?:static\s+)?[\w:\*&<>, ~]*?[\s\*&]?~?\w+\([^;{}]*\)\s*(?:const)?\s*;[^\S\n]*//[^\n]*0x0*14[0-9A-Fa-f]{7}\b)')
for p in srcs:
    t=re.sub(r'__declspec\(noalias\)[ \t]*','',open(p,errors='replace').read()); ms=list(D.finditer(t)); T=[];N=[]
    idx=range(len(ms)); combos=[c for k in range(len(ms)+1) for c in itertools.combinations(idx,k)] if len(ms)<=6 else [()]+[(i,) for i in idx]+[tuple(j for j in idx if j!=i) for i in idx]+[tuple(idx)]
    for c in combos:
        u=t
        for i in reversed(c): x=ms[i]; u=u[:x.start()]+x[1]+'__declspec(noalias) '+x[3]+u[x.end():]
        for s17 in(0,1):
            w=u if ('std:c++17' in u)==bool(s17) else ('// iblis: std:c++17\n'+u if s17 else re.sub(r'(?m)^// iblis: std:c\+\+17[ \t]*\n','',u))
            if w not in seen: seen.add(w); T.append(w); N.append((os.path.basename(p),[re.search(r'0x0*(14\w{7})',ms[i][3])[1] for i in c],s17))
    dr=None
    open(d+'/b.cpp','w').write(t); dr=markers(d+'/b.cpp')
    for i in range(0,len(T),48): best+=list(zip(evalb(TT,d,T[i:i+48],dr),N[i:i+48],T[i:i+48]))
best.sort(key=lambda x:x[0]); print(v,len(best))
for s,n,_ in best[:4]: print('  ',round(s,2),n)
os.makedirs(f'{R}/work/{v}',exist_ok=True); open(f'{R}/work/{v}/na.cpp','w').write(best[0][2])
if best[0][0]<=0.05: print('  ',str(final(v,best[0][2]))[:300])
