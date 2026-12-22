# set E: argument classes, parameter classes, padded locals, sampled loads. Used through runE.py
import re
PRE='''
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
'''
KW={'if','for','while','switch','return','sizeof','catch','alignof','decltype','static_cast','reinterpret_cast','const_cast','defined','_ReadWriteBarrier','new','delete','operator','alignas','__declspec'}
def end(s,i,o='{',c='}'):
    d=0
    for k in range(i,len(s)):
        if s[k]==o: d+=1
        elif s[k]==c:
            d-=1
            if d==0: return k
    return -1
def split(s,a,b):
    """argument spans between a and b"""
    r=[];d=0;p=a;q=0
    for k in range(a,b):
        ch=s[k]
        if q:
            if ch=='"' and s[k-1]!='\\': q=0
            continue
        if ch=='"': q=1
        elif ch in '([{': d+=1
        elif ch in ')]}': d-=1
        elif ch==',' and d==0: r.append((p,k)); p=k+1
    if s[a:b].strip(): r.append((p,b))
    out=[]
    for x,y in r:
        while x<y and s[x].isspace(): x+=1
        while y>x and s[y-1].isspace(): y-=1
        out.append((x,y))
    return out
def mutsE(s,va):
    out=[]
    mk=[x for x in re.finditer(r'^\s*//\s*0x0*([0-9A-Fa-f]+)[^\n]*\n',s,re.M) if int(x.group(1),16)==va]
    if not mk: return out
    # insertion place of the prelude: behind the leading comments and the last include
    h=0
    for m in re.finditer(r'^(#[^\n]*|\s*//[^\n]*|\s*)\n',s,re.M):
        if m.start()!=h: break
        h=m.end()
    if h>=mk[-1].start(): h=mk[-1].start()
    for m in re.finditer(r'^#include[^\n]*\n',s,re.M): h=max(h,m.end())
    pre=PRE
    if '_ReadWriteBarrier(void)' in s or '_ReadWriteBarrier();' in s.split('{')[0] or re.search(r'#include\s*<intrin',s): pre=PRE.replace('extern "C" void _ReadWriteBarrier(void);\n#pragma intrinsic(_ReadWriteBarrier)\n','')
    def ed(k,es):
        t=s
        for a,b,x in sorted(es,reverse=True): t=t[:a]+x+t[b:]
        out.append((k,t[:h]+pre+t[h:]))
    t0=mk[-1].end()
    m0=re.compile(r'(?:[ \t]*//[^\n]*\n)*').match(s,t0); t1=m0.end()
    b=s.find('{',t1)
    if b<0: return out
    e=end(s,b)
    # parameters
    p1=s.find('(',t1)
    ps=[]
    if 0<p1<b:
        p2=end(s,p1,'(',')')
        for x,y in split(s,p1+1,p2):
            m=re.match(r'^(.*?[\s*&])([A-Za-z_]\w*)$',s[x:y],re.S)
            if m and '&' not in m[1] and m[2] not in('int','char','long','short','void'): ps.append((x,y,m[1].strip(),m[2]))
    allp=[]
    for i,(x,y,ty,nm) in enumerate(ps):
        es=[(x,y,f'Par_E<{ty}> {nm}_c')]
        es+=[(b+1+q.start(),b+1+q.end(),nm+'_c.n') for q in re.finditer(r'(?<![\w.])(?<!->)(?<!::)'+nm+r'\b',s[b+1:e])]
        es=[z for z in es if not(z[0]>b and '//' in s[s.rfind('\n',0,z[0])+1:z[0]])]
        ed(f'par{i}',es); allp+=es
    if len(ps)>1: ed('parall',allp)
    # inline bodies too: from the first '{' of a function-like
    regions=[(b,e)]
    for m in re.finditer(r'\)\s*(?:const\s*)?(?:noexcept\s*)?(?::[^;{}]*)?\{',s[h:mk[-1].start()]):
        q=h+m.end()-1; z=end(s,q)
        if z>0 and not any(a<=q<=c for a,c in regions): regions.append((q,z))
    calls=[]
    for a,c in regions[:12]:
        for m in re.finditer(r'(?<!\w)([A-Za-z_][\w:]*)(?:<[\w:*, ]*>)?\s*\(',s[a:c]):
            if m[1] in KW or m[1].split('::')[-1] in KW: continue
            if '//' in s[s.rfind('\n',0,a+m.start())+1:a+m.start()]: continue
            before=s[a:a+m.start()].rstrip()
            if re.search(r'\b(?!return\b|else\b)\w+$',before) and not before.endswith(('return','else')): continue   # a declaration
            o=a+m.end()-1; z=end(s,o,'(',')')
            if z<0 or z>c: continue
            ar=[(x,y) for x,y in split(s,o+1,z) if not re.match(r'^(?:["\'L]|nullptr$|true$|false$|-?[\d.]|\{|\[)',s[x:y]) and 'void*' not in s[x:y][:6]]
            if ar: calls.append((m[1],ar))
    for i,(n,ar) in enumerate(calls[:14]):
        for f in ('ArgCopy_E','ArgValue_E'):
            for j,(x,y) in enumerate(ar[:6]): ed(f'{f[3:7]}{i}.{j}',[(x,x,f+'('),(y,y,')')])
            if len(ar)>1: ed(f'{f[3:7]}{i}.all',[z for x,y in ar for z in ((x,x,f+'('),(y,y,')'))])
    # callee parameter types
    nd=0
    for m in re.finditer(r'^([^\n;{}()/#]*?[\s*&])(\w+)\(([^\n;{}()]*)\)[^\n;{}]*;[ \t]*//[ \t]*0x[0-9A-Fa-f]{8,}[ \t]*\n',s,re.M):
        if re.match(r'\s*(virtual|typedef|using)',m[1]): continue
        P=[]
        for x,y in split(s,m.start(3),m.end(3)):
            q=re.match(r'^(.*?[\s*])([A-Za-z_]\w*)$',s[x:y])
            ty,nm=(q[1].strip(),q[2]) if q and q[2] not in('int','char','long','short') else (s[x:y],'')
            if '&' in ty or '...' in ty or ty in('void',''): continue
            P.append((x,y,ty,nm))
        for i,(x,y,ty,nm) in enumerate(P[:6]): ed(f'cp{nd}.{i}',[(x,y,f'Par_E<{ty}> {nm}'),(m.end(),m.end(),'// iblis: differs the argument is passed as a small class\n')])
        nd+=1
        if nd>8: break
    # padded locals
    body=s[b:e]
    for m in re.finditer(r'^\s*(?:struct|class|union)\s+(?:__declspec\([^)]*\)\s*|alignas\(\d+\)\s*)?(\w+)[^;{}()]*\{',s[:t0],re.M):
        n=m[1]
        if not any(re.search(r'(?<![\w<])(?:const\s+)?'+n+r'(?:\s+\w+\s*[;=({\[]|\s*[({])',s[a:c]) for a,c in regions[:12]): continue
        z=end(s,m.end()-1)
        if z<0: continue
        for k in (1,2,3,4): ed(f'pad{n}.{k}',[(z,z,f' long long aPad_E[{k}]; ')])
    # sampled loads: initialisers, assignments, conditions
    q=0
    for a,c in regions[:12]:
        for m in re.finditer(r'(?:=\s*|\(|&&\s*|\|\|\s*|return\s+)((?:\*?\w+(?:->|\.))*\w+(?:->|\.)\w+(?:\[\w+\])?|\*\w+|\w+\[\w+\])(?=\s*(?:;|\)|,|[=!<>]=|[<>&|+*-]\s))',s[a:c]):
            x,y=a+m.start(1),a+m.end(1)
            if '//' in s[s.rfind('\n',0,x)+1:x]: continue
            for f in ('SampleA_E','SampleB_E'): ed(f'{f[6]}{q}',[(x,x,f+'('),(y,y,')')])
            q+=1
            if q>16: break
    seen=set(); r=[]
    for k,t in out:
        if t not in seen: seen.add(t); r.append((k,t))
    return r
