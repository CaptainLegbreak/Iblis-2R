# allnoalias.py K N : worker K of N; every released near miss with noalias on all its callees' declarations against the source as it is
import sys,os,re,json,shutil
A=sys.argv; sys.argv=A[:1]; sys.path.insert(0,'/root/s/perm')
from perm import *
K,NN=int(A[1]),int(A[2]); out=open(f'/root/s/na{K}.txt','a')
done=set(l.split()[0] for l in open(f'/root/s/na{K}.txt'))
D=re.compile(r'^(\s*)(extern "C" |static )?((?!extern|class|struct|virtual|using|typedef|inline|template|#|//|friend|return|__declspec\(noalias\)|__forceinline)[A-Za-z_][^;={}]*\([^;{}]*\)( const)?;[ \t]*//.*0x0*14[0-9A-Fa-f]{7})',re.M)
def al(t,pred=lambda s:True): return D.sub(lambda m:(m[1]+(m[2] or '')+'__declspec(noalias) '+m[3]) if pred(m[3]) else m[0],t)
vs=[v for v in sorted(os.listdir(f'{R}/queue/attempted')) if os.path.exists(f'{R}/queue/attempted/{v}/best.cpp') and not os.path.isdir(f'{R}/queue/matched/{v}') and not os.path.isdir(f'{R}/queue/submitted/{v}')]
for n,v in enumerate(vs):
    if n%NN!=K or v in done: continue
    try:
        b=open(f'{R}/queue/attempted/{v}/best.cpp',errors='replace').read()
        a=al(b); 
        if a==b: continue
        voids=al(b,lambda s:s.startswith('void ') or s.startswith('bool '))
        noal=al(b,lambda s:not re.search(r'Alloc|140BB4BD0|14014E5[0-9A-F]0|operator',s))
        T=Target('0x'+v); d=f'/root/s/perm/w/{v}_n{K}'; os.makedirs(d,exist_ok=True); p=f'{d}/b.cpp'; open(p,'w').write(b); dr=markers(p)
        t=list(dict.fromkeys([b,a,voids,noal])); s=evalb(T,d,t,dr); shutil.rmtree(d,ignore_errors=True)
        i=min(range(len(s)),key=lambda i:s[i]); r=f'{v} {s[0]:.2f} {s[i]:.2f}'
        if i and s[i]<s[0]:
            os.makedirs(f'{R}/work/{v}',exist_ok=True); open(f'{R}/work/{v}/na.cpp','w').write(t[i]); r+=' *'
            if s[i]<=0.05: r+=' '+str(final(v,t[i]))[:200]
    except Exception as e: r=f'{v} 9999 9999 ERR {str(e)[:80]}'
    print(r,file=out,flush=True)
