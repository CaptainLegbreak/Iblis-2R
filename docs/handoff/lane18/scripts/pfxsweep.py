"""pfxsweep.py OUT PROCS LIST : PopcornFX forms (vector constructor with an array, SSE min/max/sqrt, set1, memset) applied one at a time, keeping what helps"""
import sys,os,json,re,shutil; sys.path.insert(0,'/root/s/perm')
import multiprocessing as mp, memsweep
E1=r'(?:[\w\.\->\[\]&\*]|\((?:[^()]|\([^()]*\))*\))+'
def tern(m):
    a,o,b,c,d=m[1],m[2],m[3],m[4],m[5]
    if a==c and b==d: f='min' if o in('<','<=') else 'max'
    elif a==d and b==c: f='max' if o in('<','<=') else 'min'
    else: return None
    return f,c,d
T=re.compile(r'\(?\b(%s) (<=|>=|<|>) (%s)\)? \? (%s) : (%s)(?=[;,)])'%((E1,)*4))
def edits(t):
    out=[]
    # min / max
    for m in T.finditer(t):
        r=tern(m)
        if not r: continue
        f,a,b=r
        for x,y in ((a,b),(b,a)): out.append((m.start(),m.end(),'_mm_cvtss_f32(_mm_%s_ss(_mm_set_ss(%s), _mm_set_ss(%s)))'%(f,x,y)))
    for m in re.finditer(r'if \((%s) (<|>) (%s)\)\s*(?:\{\s*)?\1 = \3;(?:\s*\})?'%(E1,E1),t):
        out.append((m.start(),m.end(),'%s = _mm_cvtss_f32(_mm_%s_ss(_mm_set_ss(%s), _mm_set_ss(%s)));'%(m[1],'max' if m[2]=='<' else 'min',m[1],m[3])))
        out.append((m.start(),m.end(),'%s = _mm_cvtss_f32(_mm_%s_ss(_mm_set_ss(%s), _mm_set_ss(%s)));'%(m[1],'max' if m[2]=='<' else 'min',m[3],m[1])))
    # sqrt
    for m in re.finditer(r'\bsqrtf?\((%s)\)|_mm_cvtss_f32\(_mm_sqrt_ss\(_mm_set_ss\((%s)\)\)\)'%(E1,E1),t): out.append((m.start(),m.end(),'PkSqrt_(%s)'%(m[1] or m[2])))
    # constructors
    for m in re.finditer(r'(\w+)\(((?:float \w+, ){1,3}float \w+)\)\s*(?::([^{}]*))?\{([^{}]*)\}',t):
        P=[x.split()[1] for x in m[2].split(', ')]; n=len(P); body=(m[3] or '')+' '+m[4]
        D=[]
        for p in P:
            q=re.search(r'([\w\[\]]+)\s*(?:\(\s*%s\s*\)|=\s*%s\s*;)'%(p,p),body)
            if not q: break
            D.append(q[1])
        if len(D)!=n: continue
        h='%s(%s)'%(m[1],m[2])
        dst='v' if D[0]=='v[0]' else None
        base=D[0][:-3] if D[0].endswith('[0]') else '(&%s)'%D[0]
        out.append((m.start(),m.end(),h+' { const float aIn[%d] = { %s }; for (int i = 0; i < %d; ++i) %s[i] = aIn[i]; }'%(n,', '.join(P),n,base)))
        out.append((m.start(),m.end(),h+' { %s }'%' '.join('%s = %s;'%z for z in zip(D,P))))
        out.append((m.start(),m.end(),re.sub(r'float (\w+)',r'const float& \1',h)+' { %s }'%' '.join('%s = %s;'%z for z in zip(D,P))))
    # three stores in a row to one vector
    for m in re.finditer(r'(%s)(\.x|\.fX|->x|\[0\]|\.v\[0\]|\.a\[0\]) = ([^;=]+);\s*\1(\.y|\.fY|->y|\[1\]|\.v\[1\]|\.a\[1\]) = ([^;=]+);(?:\s*\1(\.z|\.fZ|->z|\[2\]|\.v\[2\]|\.a\[2\]) = ([^;=]+);)?'%E1,t):
        V=[m[3],m[5]]+([m[7]] if m[7] else [])
        for idx in ('int','unsigned int'):
            out.append((m.start(),m.end(),'{ const float aIn[%d] = { %s }; for (%s i = 0; i < %d; ++i) (&%s%s)[i] = aIn[i]; }'%(len(V),', '.join(V),idx,len(V),m[1],m[2])))
    # set1
    for m in re.finditer(r'_mm_shuffle_ps\(_mm_set_ss\((%s)\), _mm_set_ss\(\1\), 0(?:x0+)?\)'%E1,t): out.append((m.start(),m.end(),'_mm_set1_ps(%s)'%m[1]))
    return out
NEED=('_mm_set_ss','_mm_min_ss','_mm_max_ss','_mm_cvtss_f32','_mm_sqrt_ss','_mm_store_ss','_mm_set1_ps')
DEC={'_mm_set_ss':'__m128 _mm_set_ss(float)','_mm_min_ss':'__m128 _mm_min_ss(__m128, __m128)','_mm_max_ss':'__m128 _mm_max_ss(__m128, __m128)','_mm_cvtss_f32':'float _mm_cvtss_f32(__m128)','_mm_sqrt_ss':'__m128 _mm_sqrt_ss(__m128)','_mm_store_ss':'void _mm_store_ss(float*, __m128)','_mm_set1_ps':'__m128 _mm_set1_ps(float)'}
SQ='static __forceinline float PkSqrt_(float f)\n{\n    float r;\n    _mm_store_ss(&r, _mm_sqrt_ss(_mm_set_ss(f)));\n    return r;\n}\n'
def fix(t):
    m=re.match(r'(?:\s*//[^\n]*\n)*',t); k=m.end(); hd=t[:k]; b=t[k:]
    if 'PkSqrt_(' in b and 'float PkSqrt_(' not in b: b=SQ+b
    if any(n in b for n in NEED) and 'mmintrin.h' not in b and 'intrin.h' not in b:
        if '__m128' in t[k:].replace('_mm_',''):
            q=re.search(r'(?:union|struct|typedef)[^;{]*__m128\b[^{;]*\{[^}]*\};\s*\n|typedef[^;]*__m128;\s*\n',b)
            d=''.join('extern "C" %s;\n'%DEC[n] for n in NEED if n in b and not re.search(r'extern "C"[^;\n]*\b%s\('%n,b))
            if q and d:
                p=q.end(); pre=b[:p]; 
                if SQ in pre: pre=pre.replace(SQ,''); return hd+pre+d+SQ+b[p:]
                return hd+pre+d+b[p:]
            return hd+b if q else hd+'#include <xmmintrin.h>\n'+b
        return hd+'#include <xmmintrin.h>\n'+b
    return hd+b
def cands(t):
    E=edits(t); r=[fix(t[:a]+x+t[b:]) for a,b,x in E]
    if len(E)>1:                       # all of one kind at once
        for pick in (0,1,2):
            u=t; last=len(t)+1; by={}
            for a,b,x in E: by.setdefault((a,b),[]).append(x)
            for (a,b),X in sorted(by.items(),key=lambda z:-z[0][0]):
                if b<=last: u=u[:a]+X[min(pick,len(X)-1)]+u[b:]; last=a
            r.append(fix(u))
    r+=memsweep.cands(t)
    return [x for x in dict.fromkeys(r) if x!=t][:60]
def work(v):
    if os.path.exists('/root/s/perm/STOP'): return None
    from perm import evalb,R,Target,markers,final
    if any(os.path.isdir(f'{R}/queue/{q}/{v}') for q in('matched','submitted')): return dict(va=v,skip=1)
    p=f'{R}/queue/attempted/{v}/best.cpp'
    if not os.path.exists(p): return dict(va=v,skip=2)
    t=open(p,errors='replace').read().replace('\r',''); d=f'/root/s/perm/w/p{v}'; os.makedirs(d,exist_ok=True)
    try:
        TT=Target('0x'+v); open(d+'/b.cpp','w').write(t); dr=markers(d+'/b.cpp'); cur=b0=None; s=t; n=0
        for rnd in range(8):
            C=cands(s)
            if not C: break
            sc=evalb(TT,d,([s] if cur is None else [])+C,dr)
            if cur is None: cur=b0=sc.pop(0)
            n+=len(C); k=min(range(len(C)),key=lambda i:sc[i])
            if sc[k]>=cur: break
            cur,s=sc[k],C[k]
        r=dict(va=v,b0=b0,best=cur,n=n)
        if cur is not None and cur<b0:
            os.makedirs(f'{R}/work/{v}',exist_ok=True); open(f'{R}/work/{v}/pfx.cpp','w').write(s)
            if cur<=0.05: f=final(v,s); r['res']=' '.join([f[0]]+f[1][:2])[:300]
        return r
    except (Exception,SystemExit) as e: return dict(va=v,err=repr(e)[:150])
    finally: shutil.rmtree(d,ignore_errors=True)
if __name__=='__main__':
    out,pr,lf=sys.argv[1:4]; L=open(lf).read().split(); done={json.loads(l)['va'] for l in open(out)} if os.path.exists(out) else set()
    L=[v for v in dict.fromkeys(L) if v not in done and v!='-']
    with mp.Pool(int(pr),maxtasksperchild=30) as p, open(out,'a') as f:
        for r in p.imap_unordered(work,L):
            if r: f.write(json.dumps(r)+'\n'); f.flush()
