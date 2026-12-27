"""known.py: put the matched release source of a callee into a unit, because the release's link step knew its registers and writes.

  python3 contrib/known.py VA                      the calls of VA after which the release still uses a volatile register
  python3 contrib/known.py VA cand.cpp [all] > x   the unit with the bodies of those callees (all: of every small matched callee)

A callee's declaration needs its `// 0x...` marker. Each body stands in `namespace Known_<VA>` as `static __declspec(noinline)`;
the declaration becomes a small forwarding function. Not for `lang:c` units. (2r-w4zu, 2026-12-27)"""
import sys,os,re,functools
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0,R+'/tools')
from common import *
import capstone
FN=functions(); IMG=None
def orig(va):
    global IMG
    IMG=IMG or Image(settings()['image']); return IMG.read(int(va,16)-BASE,FN[va_key(va)]['size'])
from capstone.x86 import *
BI=set('void int char short long float double bool unsigned signed __int64 __int32 __int16 __int8 wchar_t int64_t uint64_t int32_t uint32_t uint8_t uint16_t int8_t int16_t size_t intptr_t uintptr_t ptrdiff_t char16_t char32_t DWORD BOOL BYTE WORD HRESULT __m128 __m128i'.split())
def mask(t):
    """same length, comments / strings blanked"""
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'',lambda m:re.sub(r'[^\n]',' ',m[0]),t,flags=re.S)
def splitargs(a):
    a=a.strip()
    if a in('','void'): return []
    out=[];d=0;c=''
    for ch in a+',':
        if ch==',' and d==0: out.append(c.strip());c='';continue
        if ch in '(<[{': d+=1
        if ch in ')>]}': d-=1
        c+=ch
    return out
def param(p):
    """-> (type, name)"""
    p=re.sub(r'\s*=.*$','',p.strip())
    if p=='...': return ('...','')
    m=re.match(r'^(.*?)\(\s*(?:__\w+\s*)?(\*|&)\s*(\w*)\s*\)\s*(.*)$',p,re.S)
    if m: return (f'{m[1]}({m[2]}){m[4]}',m[3])
    m=re.match(r'^(.*?)(\w+)\s*\[[^\]]*\]$',p,re.S)
    if m: return (m[1].strip()+'*',m[2])
    m=re.match(r'^(.*[\s\*&])([A-Za-z_]\w*)$',p,re.S)
    if m and m[2] not in BI and m[2]!='const' and not re.fullmatch(r'\s*((const|volatile|struct|class|union|enum)\s*)*',m[1]): return (m[1].strip(),m[2])
    return (p,'')
M2=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); M2.detail=True
REG={}
for n,A in {'rcx':'rcx ecx cx cl ch','rdx':'rdx edx dx dl dh','r8':'r8 r8d r8w r8b','r9':'r9 r9d r9w r9b','r10':'r10 r10d r10w r10b','r11':'r11 r11d r11w r11b','rax':'rax eax ax al ah'}.items():
    for a in A.split(): REG[a]=n
for i in range(6): REG[f'xmm{i}']=f'xmm{i}'
def ins(va):
    b=orig(va); s=int(va,16); L=[]
    for i in M2.disasm(b,s):
        r,w=i.regs_access(); r={REG[i.reg_name(x)] for x in r if i.reg_name(x) in REG}; w={REG[i.reg_name(x)] for x in w if i.reg_name(x) in REG}
        m=i.mnemonic; o=i.op_str
        if m in('xor','sub','xorps','xorpd','pxor') and len(set(o.replace(' ','').split(',')))==1: r=set()
        L.append((i.address,i.size,m,o,r,w))
    return L
def leaks(va):
    try: L=ins(va)
    except Exception: return va,[]
    ix={x[0]:k for k,x in enumerate(L)}; out=[]
    for k,x in enumerate(L):
        if x[2]!='call' or not x[3].startswith('0x'): continue
        st=[(k+1,frozenset(['rcx','rdx','r8','r9','r10','r11','xmm1','xmm2','xmm3','xmm4','xmm5']))]; seen=set(); bad=set(); n=0
        while st and n<400:
            j,live=st.pop(); n+=1
            if j>=len(L) or (j,live) in seen or not live: continue
            seen.add((j,live)); a,sz,m,o,r,w=L[j]
            if m=='push': r=set()
            bad|=live&r
            if m=='call' or m=='int3' or m=='ret': continue
            live=live-w-bad
            if m=='jmp':
                if o.startswith('0x') and int(o,16) in ix: st.append((ix[int(o,16)],live))
                continue
            if m[0]=='j' and o.startswith('0x') and int(o,16) in ix: st.append((ix[int(o,16)],live))
            st.append((j+1,live))
        if bad: out.append(('%09X'%int(x[3],16),x[0]-int(va,16),sorted(bad)))
    return va,out
SKIP={'1414E06E0'}
def leakof(v): return [x for x in dict.fromkeys(y[0] for y in leaks(v)[1]) if x not in SKIP and x!=v]
def src(x):
    for q in ('matched','submitted'):
        p=f'{R}/queue/{q}/{x.lstrip("0")}/candidate.cpp'
        if os.path.exists(p): return open(p,errors='replace').read()
def ns(x): return 'Known_'+x.lstrip('0')
def close(m,i):
    d=0
    for k in range(i,len(m)):
        if m[k]=='(': d+=1
        elif m[k]==')':
            d-=1
            if not d: return k
    return -1
def header(t,x):
    """-> (start of the definition, its '{', return type, class or None, name, [(type,name)], const) of the function marked x"""
    m0=re.search(r'^[ \t]*// 0x0*'+x.lstrip('0')+r'\b[^\n]*\n',t,re.M)
    while m0:
        i=m0.end(); q=re.compile(r'(?:[ \t]*//[^\n]*\n|\s*\n)*').match(t,i); i=q.end(); m=mask(t[i:i+3000]); o=m.find('('); 
        b=m.find('{'); s=m.find(';')
        if 0<o<b and (s<0 or b<s):
            e=close(m,o); h=t[i:i+o]; z=re.match(r'(.*?[\s\*&]|)((?:\w+::)*~?\w+)\s*$',h,re.S)
            if not z or 'operator' in h or 'template' in h: return None
            ret=re.sub(r'\bextern\s*"C"|\bextern\b|\bstatic\b|\binline\b|__forceinline|__declspec\(\w+\)|__(?:fastcall|cdecl|stdcall|vectorcall)|//[^\n]*','',z[1]).strip()
            full=z[2]; cl,_,nm=full.rpartition('::'); a=t[i+o+1:i+e].strip()
            A=[] if a in('','void') else [param(re.sub(r'//[^\n]*|/\*.*?\*/','',p)) for p in splitargs(a)]
            tail=t[i+e+1:i+b].strip()
            if ':' in tail: return None
            return i,i+b,ret,cl or None,nm,A,tail
        m0=re.compile(r'^[ \t]*// 0x0*'+x.lstrip('0')+r'\b[^\n]*\n',re.M).search(t,m0.end())
    return None
def split(t):
    """includes and pragmas in front of the first code -> (includes, rest)"""
    inc=re.findall(r'^[ \t]*#[ \t]*include[^\n]*\n',t,re.M); return inc,re.sub(r'^[ \t]*#[ \t]*include[^\n]*\n','\n',t,flags=re.M)
def unit(x,depth=0,seen=None):
    """-> (includes, namespace text, header) or None"""
    seen=seen if seen is not None else {}
    if x in seen: return seen[x]
    seen[x]=None; t=src(x)
    if not t or 'iblis:' in re.sub(r'iblis: (?:differs|lib)','',t) and 'lang:c' in t: return None
    inc=[];pre=''
    if depth<3:
        t,i2,p2=embed(t,x,leakof(x),depth+1,seen); inc+=i2; pre=p2
    i,t=split(t); inc=i+inc; h=header(t,x)
    if not h: return None
    a,b,ret,cl,nm,A,tail=h
    if cl:
        # declarations of other functions and of data stay outside the unnamed namespace
        f=t[:a]; m=mask(f); d=0; o=[]; i=0
        for ln in f.splitlines(True):
            z=m[i:i+len(ln)]
            if d==0 and re.match(r'(?!\s*(?:struct\s+\w+\s*;|class\s+\w+\s*;|union|enum|typedef|using|static|template|return|const\b.*=|constexpr|friend|#|\}|;))\s*[^\n{}]*\w[^\n{}]*;\s*$',z) and ('(' in z or 'extern' in z): o.append('}\n'+ln.rstrip('\n')+'\nnamespace {\n')
            else: o.append(ln)
            d+=z.count('{')-z.count('}'); i+=len(ln)
        f=''.join(o); t=f+t[a:]; b+=len(f)-a; a=len(f)
    hd=re.sub(r'\bextern\s*"C"\s*|\bextern\s+|\bstatic\s+|\binline\s+|__forceinline\s*|__declspec\(\w+\)\s*','',t[a:b])
    t=t[:a]+('' if cl else 'static ')+'__declspec(noinline) '+hd+t[b:]
    N=ns(x); n=len(A); T=[f'A{k}' for k in range(n+(1 if cl else 0))]
    def cast(p,k):
        p=p.strip()
        if p.endswith('&&') : return f'({p})a{k}'
        if p.endswith('&'): return f'*({p[:-1]}*)KnownPtr(a{k})'
        if p.endswith('*') or '(*)' in p or SC.fullmatch(p) or re.fullmatch(r'(?:const )?(?:unsigned )?__int(?:8|16|32|64)|u?int\d+_t|size_t',p): return f'({p})a{k}'
        return f'*({p}*)KnownPtr(a{k})'
    P=[cast(p[0],k) for k,p in enumerate(A)]
    if any(p[0]=='...' for p in A): return None
    # the adapter: takes the unit's own types
    sig=', '.join(f'{q}&& a{k}' for k,q in enumerate(T))
    if cl: call=f"(({cl}*)KnownPtr(a0))->{nm}({', '.join(cast(p[0],k+1) for k,p in enumerate(A))})"
    else: call=f"{nm}({', '.join(P)})"
    ad=(f"template<{', '.join('class '+q for q in T)}> " if T else '')+f"__forceinline {ret} Call({sig})\n{{\n    {'return ' if ret!='void' else ''}{call};\n}}\n"
    body=f"// The body of a function this one calls: the release was linked with it known, so its registers are known too.\nnamespace {N}\n{{\n{'namespace {' if cl else ''}\n{t.strip()}\n{'}' if cl else ''}\n{ad}}}\n"
    seen[x]=(inc,pre+body,(ret,cl,n,N)); return seen[x]
HELP="""template<class T> __forceinline void* KnownPtr(T* p) { return (void*)p; }
template<class T> __forceinline void* KnownPtr(T& r) { return (void*)&r; }
"""
def embed(t,v,L,depth=0,seen=None):
    """-> (text with the declarations of the callees L turned into calls of the known bodies, includes, namespaces)"""
    seen=seen if seen is not None else {}; inc=[]; pre=''
    for x in L:
        q=re.compile(r'^([ \t]*)((?:extern\s+"C"\s+|extern\s+)?)((?!return\b|typedef\b|//|#)[^\n;{}=]*?[\s\*&])(\w+)[ \t]*(\([^\n;{}]*\))[ \t]*;[ \t]*//[ \t]*0x0*'+x.lstrip('0')+r'\b[^\n]*$',re.M)
        M=list(q.finditer(t))
        if not M: continue
        new=x not in seen; u=unit(x,depth,seen)
        if not u: continue
        i2,p2,(ret,cl,n,N)=u; inc+=i2; ok=0
        for m in reversed(M):
            if 'operator' in m[3] or 'virtual' in m[3]: continue
            r0=re.sub(r'__declspec\(\w+\)|\binline\b|\bstatic\b|__(?:fastcall|cdecl)','',m[3]).strip(); a=m[5][1:-1].strip()
            A=[] if a in('','void') else [param(p) for p in splitargs(a)]
            if any(p[0]=='...' for p in A): continue
            ind=bool(m[1]); k=n+(1 if cl else 0); this=ind and not re.search(r'\bstatic\b',m[3]) and inclass(t,m.start())
            ar=(['this'] if this else [])+[f'a{i}' for i in range(len(A))]
            if len(ar)<k: continue
            if (r0=='void')!=(ret=='void') and ret=='void': continue
            c=f"::{N}::Call({', '.join(z if z!='this' else '(*const_cast<void**>((void* const*)&kThis))' for z in ar[:k])})"
            if r0=='void': b=c+';'
            elif w(r0)==w(ret) and re.sub(r'\W','',r0) in('int','unsignedint','bool','float','double','short','char','unsignedchar','unsignedshort','longlong','unsignedlonglong','void'): b=f'return ({r0}){c};'
            elif r0.endswith('*') and ret.endswith('*'): b=f'return ({r0}){c};'
            elif r0.endswith('&') and ret.endswith('&'): b=f'return ({r0}){c};'
            elif r0.endswith('&') and ret.endswith('*'): b=f'return *({r0[:-1]}*){c};'
            elif r0.endswith('*') and ret.endswith('&'): b=f'return ({r0})&{c};'
            elif SC.fullmatch(ret) and SC.fullmatch(r0): b=f'return ({r0}){c};'
            else: b=f'auto r = {c}; return *({r0.rstrip("&")}*)&r;'
            if this: b='const void* kThis = this; '+b
            sg=', '.join(arg(p[0],i) for i,p in enumerate(A))
            nl=f"{m[1]}{'static ' if not this else ''}__forceinline {re.sub(r'__declspec.(?:noinline|dllimport).','',m[3]).replace('static ','')}{m[4]}({sg}) {{ {b} }}"
            t=t[:m.start()]+nl+t[m.end():]; ok+=1
        if ok==len(M):
            for nm in {m[4] for m in M}:
                if re.match(r'sub_0*[0-9A-F]{9}$',nm): t=re.sub(r'(?<!\w)'+nm+r'\b','Ask_'+nm,t)
        if ok and new: pre+=p2
    return t,inc,pre
SC=re.compile(r'(?:const )?(?:unsigned |signed )?(?:int|bool|char|short|long long|long|float|double|wchar_t)(?: const)?|unsigned')
w=lambda s:re.sub(r'\s+|\bconst\b','',s)
def arg(p,i):
    m=re.match(r'(.*\((?:\w+::)?[\*&])(\).*)$',p,re.S)
    return f'{m[1]}a{i}{m[2]}' if m else f'{p} a{i}'
def inclass(t,i):
    d=0; m=mask(t[:i])
    for k in range(len(m)-1,-1,-1):
        if m[k]=='}': d+=1
        elif m[k]=='{':
            if d: d-=1
            else: return bool(re.search(r'\b(?:struct|class|union)\s[^;{}]*$',m[:k]))
    return False
def callees(v,mx=400):
    """the callees of v whose release source is known and that are small"""
    L=[('%09X'%int(x[3],16)) for x in ins(v) if x[2]=='call' and x[3].startswith('0x')]
    return [x for x in dict.fromkeys(L) if x not in SKIP and x!=v and FN.get(va_key(x),{}).get('size',9999)<=mx and src(x)]
def apply(t,v,L=None):
    """the draft t of the function v with its known callees; '' when nothing changes"""
    if L is None: L=leakof(v)
    if not L: return ''
    n,inc,pre=embed(t,v,L)
    if n==t or not pre: return ''
    I,n=split(n); I=list(dict.fromkeys(I+inc)); top=re.match(r'(?:[ \t]*//[^\n]*\n|\s*\n)*',n).end() if n.startswith('// iblis') else 0
    return n[:top]+''.join(I)+(HELP if 'KnownPtr(' in pre else '')+pre+n[top:]
if __name__=='__main__':
    v='%09X'%int(sys.argv[1],16)
    if len(sys.argv)<3:
        for x,o,r in leaks(v)[1]: print('+0x%x: after the call of 0x%s the release still uses %s'%(o,x.zfill(16),', '.join(r)),'' if src(x) else '(no matched source yet)')
    else:
        t=open(sys.argv[2]).read(); print(apply(t,v,callees(v) if 'all' in sys.argv[3:] else None) or t,end='')
