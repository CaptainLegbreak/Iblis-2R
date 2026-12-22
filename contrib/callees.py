"""callees.py: does a near miss need the body of a function it calls in its unit?

LTCG knew every callee's real register use, and what it does with its pointer arguments. A declaration doesn't give the
compiler that; the callee's body as `static __declspec(noinline)` does (docs/MATCHING_LESSONS.md, "What the caller knows
about its callee"). This wraps each solved callee's source in a namespace, forwards the calls to it and measures the
difference, so nothing has to be merged by hand to find out which callee matters.

  callees.py <VA> [file.cpp]    each solved callee alone, then all of them (default: work/<VA>/candidate.cpp or the best attempt)

It is a diagnostic: a unit that gets closer still has to be written out (the callee's body in place of its declaration, the
types shared) and judged by tools/match.py, for a function you hold. Written by 2r-m14k, 2026-12-22.
"""
import difflib, os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
os.chdir(ROOT)

def lists(V,d):
    out=subprocess.run(['python3','contrib/pgodis.py',d+'/candidate.obj','0x'+V],capture_output=True,text=True).stdout.splitlines()
    a=[];b=[]
    for l in out:
        x,_,y=l[2:].partition(' | '); a.append(re.sub(r'\s+',' ',x).strip()); b.append(re.sub(r'\s+',' ',y).strip())
    n=lambda s:re.sub(r'\[rip[^\]]*\]','[rip]',re.sub(r'^(j\w+|call) (-?0x[0-9a-f]+|\d+)$',r'\1 X',s))
    while a and not a[-1]: a.pop()
    while b and b[-1] in('','int3','nop'): b.pop()
    if 'int3' in b: b=b[:b.index('int3')] if a.count('int3')==0 else b
    return list(map(n,a)),list(map(n,b))

FW='''
template<class T, bool B> struct Cv_L { template<class U> static __forceinline T c(U&& u) { return (T)u; } };
template<class T> struct Cv_L<T, true> { template<class U> static __forceinline T c(U&& u) { return *(T*)&u; } };
template<class F, F f> struct FW_L;
template<class R, class... P, R (*f)(P...)> struct FW_L<R (*)(P...), f> { template<class... A> static __forceinline R call(A&&... a) { return f(Cv_L<P, __is_class(P)>::c(a)...); } };
template<class R, class C, class... P, R (C::*f)(P...)> struct FW_L<R (C::*)(P...), f> { template<class T, class... A> static __forceinline R call(T* p, A&&... a) { return (((C*)p)->*f)(Cv_L<P, __is_class(P)>::c(a)...); } };
template<class R, class C, class... P, R (C::*f)(P...) const> struct FW_L<R (C::*)(P...) const, f> { template<class T, class... A> static __forceinline R call(T* p, A&&... a) { return (((C*)p)->*f)(Cv_L<P, __is_class(P)>::c(a)...); } };
'''
def src(v):
    for q in ('matched','submitted'):
        p='queue/%s/%s/candidate.cpp'%(q,v)
        if os.path.exists(p): return open(p).read()
def split(a):
    o=[];d=0;c=''
    for ch in a:
        if ch in '(<[{': d+=1
        if ch in ')>]}': d-=1
        if ch==',' and d==0: o.append(c); c=''
        else: c+=ch
    if c.strip() and c.strip()!='void': o.append(c)
    return [x.strip() for x in o]
DEF=lambda v:re.compile(r'//\s*0x0*%s\s*\n((?://[^\n]*\n)*)([^\n;{]*?)([\w:~<>]+)\(([^;{]*?)\)(\s*const)?\s*\n?\{'%v)
def callee(v):
    s=src(v)
    if not s: return None
    m=DEF(v).search(s)
    if not m or '~' in m.group(3) or 'operator' in m.group(3): return None
    pre=m.group(2)
    if not pre.strip(): return None       # constructor
    name=m.group(3)
    q='' if '::' in name else ('' if 'static' in pre else 'static ')
    s=s[:m.start(2)]+q+'__declspec(noinline) '+re.sub(r'__declspec\(noinline\)|extern "C"','',s[m.start(2):])
    inc=re.findall(r'^\s*#\s*include[^\n]*',s,re.M); s=re.sub(r'^\s*#\s*include[^\n]*','',s,flags=re.M)
    pn=re.compile(r'^[^\n]*operator new\((?:size_t|unsigned (?:long long|__int64)|std::size_t)[^,\n]*,\s*void\s*\*[^\n]*\n(?:\{[^\n]*\}\n|\{\n[^}]*\}\n)?',re.M)
    if pn.search(s): s=pn.sub('',s); inc=inc+['#include <new>']
    hdr=[l for l in s.split('\n') if l.startswith('// iblis:') and 'differs' not in l]
    return name,s,inc,hdr
def build(s,vs):
    """candidate text with the given callees defined in the unit"""
    top='';incs=[];used=[]
    for v in vs:
        c=callee(v)
        if not c: continue
        m=re.search(r'^([ \t]*)((?:extern "C"\s+|static\s+|virtual\s+)*)([^\n;(){}]*?[\s\*&])(~?\w+)\(([^;\n{}]*)\)(\s*const)?(\s*noexcept)?\s*;[ \t]*//\s*0x0*%s\b[^\n]*'%v,s,re.M)
        if not m or m.group(4).startswith('~') or 'virtual' in m.group(2) or '...' in m.group(5) or 'operator' in m.group(3): continue
        ps=split(m.group(5)); names=[];out=[]
        for i,p in enumerate(ps):
            p=re.sub(r'\s*=.*$','',p)
            if '(' in p or '[' in p:
                mm=re.search(r'\(\s*\*\s*(\w+)\s*\)',p) or re.search(r'(\w+)\s*\[',p)
                if not mm: break
                names.append(mm.group(1)); out.append(p); continue
            mm=re.search(r'[\*&\s](\w+)$',p)
            if mm and mm.group(1) not in('int','char','short','long','float','double','bool','__int64','unsigned','const','wchar_t') and len(p.split())>1 and not re.match(r'^(const\s+)?(struct|class|enum|unsigned)\s+\w+$',p): names.append(mm.group(1)); out.append(p)
            else: names.append('aa%d'%i); out.append(p+' aa%d'%i)
        else:
            name,cs,inc,hdr=c
            ns='L_'+v; mem=m.group(1)!='' and '::' in name
            if ('::' in name)!=(m.group(1)!=''): 
                if '::' in name: mem=True
                else: continue
            stat='static ' if 'static' in m.group(2) and m.group(1) else ''
            args=list(names)
            if '::' in name:
                if m.group(1): args=['this']+args
            elif m.group(1): args=(['this'] if not stat else [])+args
            ret=re.sub(r'__fastcall|__cdecl|inline|__declspec\(\w+\)','',m.group(3)).strip()
            f='FW_L<decltype(&%s::%s), &%s::%s>::call(%s)'%(ns,name,ns,name,', '.join(args))
            body='%s%s;'%('' if ret=='void' else 'return ', f if ret=='void' else ('(%s)%s'%(ret,f) if not re.search(r'^\w+$',ret) or re.match(r'(int|bool|char|short|long|float|double)$',ret) or 'unsigned' in ret else f))
            s=s[:m.start()]+'%s%s__forceinline %s %s(%s)%s { %s }'%(m.group(1),stat,ret,m.group(4),', '.join(out),m.group(6) or '',body)+s[m.end():]
            top+='namespace %s {\n%s\n}\n'%(ns,cs); incs+=inc+[]; 
            for h in hdr:
                if h not in s: s=h+'\n'+s
            used.append(v)
    if not used: return None,[]
    if '#include <new>' in incs: s=re.sub(r'^[^\n]*operator new\((?:size_t|unsigned (?:long long|__int64)|std::size_t)[^,\n]*,\s*void\s*\*[^\n]*\n(?:\{[^\n]*\}\n|\{\n[^}]*\}\n)?','',s,flags=re.M)
    L=s.split('\n'); h=[l for l in L if l.startswith('// iblis:') and 'differs' not in l]; r=[l for l in L if not(l.startswith('// iblis:') and 'differs' not in l)]
    inc=[l for l in r if re.match(r'\s*#\s*include',l)]; r=[l for l in r if not re.match(r'\s*#\s*include',l)]
    return '\n'.join(h+list(dict.fromkeys(x.strip() for x in incs+inc)))+'\n'+FW+top+'\n'.join(r),used
def dist(A,B): return sum(max(j-i,l-k) for t,i,j,k,l in difflib.SequenceMatcher(None,A,B,autojunk=False).get_opcodes() if t!='equal')
def judge(V,text,tag):
    import match,common
    d='/tmp/callees_%s%s_%d'%(V,tag,os.getpid()); os.makedirs(d,exist_ok=True); f=d+'/candidate.cpp'; open(f,'w').write(text)
    try:
        r=match.run(common.va_key('0x'+V),f,common.Image(common.settings()['image']),log=False); st=r['status']; det=str(r.get('detail') or r.get('output') or r)[:300] if st not in('EQUAL','DIFF') else ''
    except BaseException as e: st='ERR'; det=repr(e)[:300]
    n=None
    try: n=dist(*lists(V,d)) if os.path.exists(d+'/candidate.obj') else None
    except Exception: pass
    shutil.rmtree(d,ignore_errors=True)
    return st,n,det

if __name__ == '__main__':
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    V = '%X' % int(sys.argv[1], 16)
    cands = sys.argv[2:3] or ['work/%s/candidate.cpp' % V, 'queue/attempted/%s/best.cpp' % V]
    s = open([p for p in cands if os.path.exists(p)][0]).read()
    vs = [x for x in dict.fromkeys(re.findall(r';[ \t]*//\s*0x0*([0-9A-Fa-f]{8,9})\b', s)) if x != V and src(x)]
    print('as it is: %s, %s lines differ; solved callees: %s' % (judge(V, s, 'z')[:2] + (', '.join(vs) or 'none',)))
    for w in [[x] for x in vs] + ([vs] if len(vs) > 1 else []):
        text, used = build(s, w)
        name = w[0] if len(w) == 1 else 'all together'
        if not used:
            print('%-14s not tried (constructor, virtual, or its declaration has another shape)' % name)
            continue
        st, n, det = judge(V, text, 'z')
        print('%-14s %s %s' % (name, st, '%d lines differ' % n if n is not None else det[:200]))
