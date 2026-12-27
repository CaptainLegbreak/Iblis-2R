"""Turn a function solved in the Debug build into a draft for the Release build (see README)."""
import fixvoid
import re,os,json,collections,functools
DBG=os.environ.get('IBLIS_DEBUG','/home/claude/captainlegbreak/iblis-2r-debug')
Q=DBG+'/queue/matched/'
def s9(v): return '%09X'%(v if isinstance(v,int) else int(v,16))
MARK=re.compile(r'//[ \t]*0x0*([0-9A-Fa-f]{9})[ \t]*$')
BI=set('void int char short long float double bool unsigned signed __int64 __int32 __int16 __int8 wchar_t int64_t uint64_t int32_t uint32_t uint8_t uint16_t int8_t int16_t size_t intptr_t uintptr_t ptrdiff_t char16_t char32_t DWORD BOOL BYTE WORD HRESULT __m128 __m128i'.split())
SCAL=set('int char short long float double bool unsigned signed __int64 __int32 __int16 __int8 wchar_t int64_t uint64_t int32_t uint32_t uint8_t uint16_t int8_t int16_t size_t intptr_t uintptr_t ptrdiff_t char16_t char32_t DWORD BOOL BYTE WORD HRESULT'.split())
INTR='memcpy memset memmove memcmp strlen strcmp strcpy strcat strncmp abs labs fabs fabsf sqrt sqrtf floorf ceilf wcslen'.split()
NOAS=set()
try: NOAS={(k[0],k[2]) for k in __import__('json').load(open(__import__('os').path.dirname(__import__('os').path.abspath(__file__))+'/nas.json'))}
except OSError: pass
ASSERTS='''#define BC_ASSERT(...) ((void)0)
'''
class Bad(Exception): pass
GONE={'141962F20','143A72220'}
HALT='((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))'
LOGF='1437D6450'

def nocomment(l): return l.split('//')[0]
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
def closing(s,i):
    """index after the bracket that closes s[i]"""
    o=s[i];c={'(':')','{':'}','[':']'}[o];d=0;n=len(s);q=None
    while i<n:
        ch=s[i]
        if ch in '"\'':
            j=i+1
            while j<n and s[j]!=ch and s[j]!='\n': j+=2 if s[j]=='\\' else 1
            i=j+1;continue
        if s.startswith('//',i):
            i=s.find('\n',i); 
            if i<0: break
            continue
        if ch==o: d+=1
        elif ch==c:
            d-=1
            if d==0: return i+1
        i+=1
    raise Bad('brackets')

_CP=None
def copies():
    global _CP
    if _CP is None:
        _CP={}
        for k,v in json.load(open(DBG+'/build/copies.json'))['copies'].items():
            t=s9(k)
            for x in v.split(): _CP['%09X'%(0x140000000+int(x,16))]=t
    return _CP
_LEN=None
def length(v):
    global _LEN
    if _LEN is None: _LEN={s9(x[0]):x[1] for x in json.load(open(DBG+'/build/functions.json'))['functions']}
    return _LEN.get(v) or _LEN.get(copies().get(v),0)
class Dbg:
    def __init__(s):
        import mmap,struct
        f=open(os.environ.get('IBLIS_DEBUG_IMAGE','/root/image/d2r91923-debug.exe'),'rb'); s.m=mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ)
        pe=struct.unpack_from('<I',s.m,0x3c)[0]; n,=struct.unpack_from('<H',s.m,pe+6); o,=struct.unpack_from('<H',s.m,pe+20)
        s.sec=[]
        for i in range(n):
            a=pe+24+o+40*i; vs,va,rs,ro=struct.unpack_from('<IIII',s.m,a+8); s.sec.append((va,max(vs,rs),ro,rs))
    def read(s,va,n):
        r=va-0x140000000
        for a,z,o,rs in s.sec:
            if a<=r<a+z: return s.m[o+r-a:o+r-a+n]
        return b''
    def through(s,va):
        for _ in range(3):
            b=s.read(va,5)
            if b[:1]!=b'\xe9': break
            va=va+5+int.from_bytes(b[1:5],'little',signed=True)
        return va
_DI=None;_MD=None
@functools.lru_cache(100000)
def drefs(v):
    """addresses the Debug function uses, in order"""
    global _DI,_MD
    if _DI is None:
        import capstone
        _DI=Dbg(); _MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
    a=int(v,16); n=length(v); out=[]
    for i in _MD.disasm(_DI.read(a,n),a):
        if (i.mnemonic=='call' or i.mnemonic[0]=='j') and i.op_str.startswith('0x'):
            t=int(i.op_str,16)
            if not a<=t<a+n: out.append(_DI.through(t))
        elif '[rip' in i.op_str:
            q=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',i.op_str)
            t=i.address+i.size+((int(q[2],16) if q[1]=='+' else -int(q[2],16)) if q else 0)
            out.append(_DI.through(t) if i.mnemonic=='lea' else t)
    return out
HFIX=os.path.dirname(os.path.abspath(__file__))+'/hfix/'; OV={}
@functools.lru_cache(60000)
def raw(v):
    if v in OV: return OV[v]
    if os.path.exists(HFIX+v+'.cpp'): return open(HFIX+v+'.cpp').read()
    return raw0(v)
def raw0(v):
    p=Q+v+'/candidate.cpp'
    if os.path.exists(p): return open(p,errors='replace').read().replace('\r','')
    t=copies().get(v)
    if not t: return None
    p=Q+t+'/candidate.cpp'
    if not os.path.exists(p): return None
    s=open(p,errors='replace').read().replace('\r','')
    a,b=drefs(t),drefs(v)
    if len(a)!=len(b): return None
    mp={t:v}
    for x,y in zip(a,b):
        x='%09X'%x;y='%09X'%y
        if x==t: continue
        if mp.setdefault(x,y)!=y: return None
    used=set(re.findall(r'//[ \t]*0x0*([0-9A-Fa-f]{9})[ \t]*$',s,re.M))
    # an address the code doesn't use directly can't be moved; it stays as it is
    s=re.sub(r'(?<![0-9A-Za-z])((?:sub|g)_0{7})([0-9A-F]{9})(?![0-9A-Za-z])',lambda m:m[1]+mp.get(m[2],m[2]),s)
    return re.sub(r'(//[ \t]*0x0*)([0-9A-Fa-f]{9})(?=[ \t]*$)',lambda m:m[1]+mp.get(m[2].upper(),m[2]),s,flags=re.M)

SIG=re.compile(r'^(?P<ret>(?:.*?[\s\*&>])??)(?:__fastcall\s+|__cdecl\s+|__stdcall\s+|__vectorcall\s+)?(?P<n>(?:[A-Za-z_]\w*::)*~?[A-Za-z_]\w*|(?:[A-Za-z_]\w*::)*operator\s*[^\s\w(]+)\s*\(',re.S)
def sig(t):
    """declaration text up to ; or { -> dict"""
    t=t.strip()
    m=SIG.match(t)
    if not m: return None
    i=m.end()-1
    try: j=closing(t,i)
    except Bad: return None
    rest=t[j:].strip()
    ini=None
    k=re.match(r'^((?:const|noexcept|override|final)\s*)*:(?!:)',rest)
    if k: ini=rest[k.end()-1:]; rest=rest[:k.end()-1]
    ret=m['ret'].strip(); st=bool(re.search(r'\bstatic\b',ret))
    ret=re.sub(r'\b(static|extern|inline|__inline|__forceinline|virtual|explicit|constexpr)\b|"C"|__declspec\([^()]*\)|\[\[\w+\]\]','',ret).strip()
    ps=[param(p) for p in splitargs(t[i+1:j-1])]
    return dict(ret=ret,name=m['n'],params=ps,rest=rest,ini=ini,static=st,virtual='virtual' in m['ret'],decl=t)

_SH=None
def structs(t):
    """what the unit uses of the Debug build's D2R/Structs.h, copied (the header itself doesn't go with the Release one)"""
    global _SH
    if _SH is None:
        h=open(DBG+'/Source/Include/D2R/Structs.h',errors='replace').read(); _SH={}
        for m in re.finditer(r'^typedef [^\n;]*\(\*\s*(\w+)\)\([^\n;]*\);\n',h,re.M): _SH.setdefault(m[1],m[0])
        for m in re.finditer(r'^((?:#pragma pack\(push[^\n]*\n)?)struct (\w+)[^\n;]*\n\{\n(.*?)^\};\n((?:#pragma pack\(pop\)\n)?)',h,re.M|re.S): _SH.setdefault(m[2],re.sub(r'(//\s*\+0x[0-9A-Fa-f]+)[^\n]*',r'\1',m[0]))
    have=set(re.findall(r'\b(?:struct|class|union|enum)\s+(\w+)[^;(){}]*\{',t)); out=[];st=set();fw=[]
    def need(n):
        if n in st or n in have: return
        st.add(n); d=_SH.get(n)
        if d is None: return
        for w in re.findall(r'^\s+(?:struct )?(\w+) \w+(?:\[[^\]]*\])*;',d,re.M):
            if w not in BI: need(w)
        for w in re.findall(r'^\s+(?:struct )?(\w+)\s*\*',d,re.M):
            if w not in BI and w not in SCAL: fw.append(w)
        out.append(d)
    for w in dict.fromkeys(re.findall(r'\b[A-Za-z_]\w+\b',t)):
        if w in _SH: need(w)
    return ''.join(f'struct {x};\n' for x in dict.fromkeys(fw))+'\n'.join(out)
@functools.lru_cache(20000)
def unit(v):
    s=raw(v)
    if s is None: return None
    if '1409A7A00' in s and '1409AC000' in s:
        a=re.search(r'(\w+)\([^)]*\)\s*;[ \t]*//[ \t]*0x0*1409A7A00',s); b=re.search(r'(\w+)\([^)]*\)\s*;[ \t]*//[ \t]*0x0*1409AC000',s)
        if a and b: s=re.sub(r'\b'+a[1]+r'\(\);(\s*(?:\\\n)?)((?:[ \t]*#line[^\n]*\n)?\s*(?:\w+\((?:[^"\n]|"(?:[^"\\\n]|\\.)*")*\);)?\s*(?:\\\n)?\s*)'+b[1]+r'\(\);\s*(?:\\\n)?\s*exit\(-1\);','D2HALT_();',s)
    if '"D2R/Structs.h"' in s: s=re.sub(r'^[ \t]*#[ \t]*include[ \t]*"D2R/Structs.h"[^\n]*\n',lambda m: structs(s),s,count=1,flags=re.M)
    dirs=re.findall(r'^[ \t]*//[ \t]*iblis:[ \t]*((?:std|eh|lang|fp|opt|tls):\S+)',s,re.M)
    inc=re.findall(r'^[ \t]*#[ \t]*include[ \t]*(\S+)',s,re.M)
    out=[];macros=[];lines=s.split('\n');i=0
    amac=[]
    while i<len(lines):
        l=lines[i]
        if re.match(r'\s*#\s*(line|include)\b',l): i+=1;continue
        m=re.match(r'\s*#\s*define\s+(\w+)(\([^)]*\))?(.*)',l)
        if m:
            j=i
            while lines[j].endswith('\\') and j+1<len(lines): j+=1
            body='\n'.join(lines[i:j+1])
            if '__debugbreak' in body or 'D2AssertSite' in body or '_ReportAssert' in body:
                amac.append((re.sub('^D2_ASSERT','BC_ASSERT',m[1]),m[2] or ''))
            else: macros.append(m[1]); out.extend(lines[i:j+1])
            i=j+1;continue
        if re.match(r'\s*//',l) and not MARK.search(l): i+=1;continue
        out.append(l.rstrip()); i+=1
    t=re.sub(r'\bD2_ASSERT','BC_ASSERT','\n'.join(out))
    m=re.search(r'^[ \t]*//[ \t]*0x0*'+v+r'[ \t]*\n',t,re.M|re.I)
    if not m: return None
    a=m.end(); b=t.find('{',a)
    if b<0: return None
    h=t[a:b]
    # an initializer list may hold braces; good enough
    sg=sig(h)
    if not sg: return None
    try: e=closing(t,b)
    except Bad: return None
    if re.match(r'\s*template\b',h): sg['template']=True
    if re.search(r'\boperator$',sg['ret']): sg['template']=True
    if '::' not in sg['name']:
        enc=None
        for k in re.finditer(r'\b(?:struct|class|union)\s+(?:__declspec\([^)]*\)\s*)?([A-Za-z_]\w*)[^;{}()]*\{',t[:m.start()]):
            try: z=closing(t,k.end()-1)
            except Bad: continue
            if z>e: enc=k[1]
        if enc: sg['name']=enc+'::'+sg['name']; sg['inclass']=True; sg['static']=sg['static'] or bool(re.match(r'\s*static\b',h))
    if not sg.get('inclass'):
        ch=[]
        for k in re.finditer(r'\bnamespace\s+(\w+)\s*\{',t[:m.start()]):
            try: z=closing(t,k.end()-1)
            except Bad: continue
            if z>e: ch.append(k[1])
        if ch: sg['name']='::'.join(ch+[sg['name']]); sg['inspace']=True
    types=set(re.findall(r'\b(?:struct|class|union|enum(?:\s+class|\s+struct)?)\s+(?:__declspec\([^)]*\)\s*)?([A-Za-z_]\w*)',t))|set(re.findall(r'\btypedef\b[^;]*?\b(\w+)\s*;',t))|set(re.findall(r'\btypedef\b[^;]*?\(\s*\w*\s*\*\s*(\w+)\s*\)',t))|set(re.findall(r'\busing\s+(\w+)\s*=',t))|set(re.findall(r'\bnamespace\s+(\w+)',t))
    tpath={}; rg=[]
    for k in re.finditer(r'\b(?:namespace|struct|class)\s+(\w+)[^;{}()]*\{',t):
        try: rg.append((k.end(),closing(t,k.end()-1),k[1]))
        except Bad: pass
    if rg:
        for k in list(re.finditer(r'\b(?:struct|class|union|enum(?:\s+class|\s+struct)?)\s+([A-Za-z_]\w*)\s*(?:[:{;])',t))+list(re.finditer(r'\btypedef\b[^;]*?\b(\w+)\s*;',t))+list(re.finditer(r'\busing\s+(\w+)\s*=',t)):
            pt=''.join(n+'::' for a_,b_,n in rg if a_<=k.start()<b_)
            if k[1] not in tpath or not pt: tpath[k[1]]=pt
    enums=set(re.findall(r'\benum\s+(?:class\s+|struct\s+)?(\w+)',t))
    asserts={x:p for x,p in amac}
    if '"D2Assert.h"' in inc: asserts.setdefault('BC_ASSERT','(expr)')
    return dict(v=v,text=t,dirs=dirs,inc=inc,macros=macros,asserts=asserts,sig=sg,hdr=(m.start(),a,b,e),types=types,tpath=tpath,spaces=set(re.findall(r'\bnamespace\s+(\w+)',t)),enums=enums,decls=decls(t,m.start()))

def decls(t,defpos):
    """marked declarations: [(start,end,va,kind,sig or name,inclass)]"""
    out=[];pos=0
    # class ranges
    cl=[]
    for m in re.finditer(r'\b(?:struct|class|union)\s+(?:__declspec\([^)]*\)\s*)?([A-Za-z_]\w*)[^;{}()]*\{',t):
        try: cl.append((m.end()-1,closing(t,m.end()-1),m[1]))
        except Bad: pass
    for m in re.finditer(r'^([^\n]*?)[ \t]*//[ \t]*0x0*([0-9A-Fa-f]{9})[ \t]*$',t,re.M):
        if not m[1].strip(): continue
        code=m[1].rstrip()
        end=m.start()+len(code)
        # back to the start of the declaration
        k=end-1
        if t[k]!=';': 
            continue
        j=k-1;d=0
        while j>=0:
            ch=t[j]
            if ch in ')]': d+=1
            elif ch in '([': d-=1
            elif d==0 and ch in ';{}': break
            elif d==0 and ch=='\n' and re.match(r'\s*(//|#)',t[t.rfind('\n',0,j)+1:j]+' ' if j>0 else ''): break
            elif d==0 and ch==':' and t[max(0,j-7):j].strip().endswith(('public','private','protected')): break
            j-=1
        st=j+1
        # skip comments in between
        txt=t[st:k]
        while True:
            x=re.match(r'\s*//[^\n]*\n',txt)
            if not x: break
            st+=x.end(); txt=t[st:k]
        lead=len(txt)-len(txt.lstrip()); st+=lead; txt=txt.lstrip()
        incl=None
        for a,b,n in cl:
            if a<st<b and (incl is None or a>incl[0]): incl=(a,b,n)
        kind='g';sg=None
        if '(' in re.sub(r'__declspec\([^)]*\)','',txt):
            sg=sig(txt)
            kind='f' if sg else '?'
            if re.match(r'\s*typedef',txt): kind='?'
        nm=sg['name'] if sg else (re.findall(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*$',txt) or [None])[0]
        out.append(dict(a=st,b=m.end(),semi=k,va=m[2].upper(),kind=kind,sig=sg,name=nm,cls=incl[2] if incl else None,txt=txt))
    return out

def isptr(T): return T.rstrip().endswith('*') or '(*)' in T or '__fastcall*' in T
def isref(T): return T.rstrip().endswith('&')
def words(T): return [w for w in re.findall(r'[A-Za-z_]\w*',T) if w not in('const','volatile','struct','class','union','enum')]
def isscalar(T,enums): 
    w=words(T); return not isptr(T) and not isref(T) and bool(w) and (all(x in SCAL for x in w) or w[-1] in enums)
def isclass(T,enums): return not isptr(T) and not isref(T) and not isscalar(T,enums) and words(T)!=['void']
def bare(T): return re.sub(r'\bconst\b','',T.rstrip().rstrip('&').rstrip()).strip()
def qual(T,u,ns):
    T=re.sub(r'\b(struct|class|union|enum)\s+','',T)
    return re.sub(r'(?<![\w:])([A-Za-z_]\w*)',lambda m: ns+'::'+u['tpath'].get(m[1],'')+m[1] if m[1] in u['types'] else m[1],T)
def conv(a,Ta,Tp,ea,ep,qp):
    """expression a of type Ta (caller's) as Tp (callee's, spelled qp)"""
    if isref(Tp):
        b=bare(qp); c='const ' if 'const' in qp.split() else ''
        x=f'*({c}{b}*)' + (f'&{a}' if (isref(Ta) or isclass(Ta,ea) or isscalar(Ta,ea)) else a)
        return f'({c}{b}&&){x}' if Tp.rstrip().endswith('&&') else x
    if isclass(Tp,ep):
        b=bare(qp)
        if Tp.rstrip().endswith('&&'): return f'({b}&&)*({b}*)'+(a if isptr(Ta) else f'&{a}')
        return f'*({b}*)'+(a if isptr(Ta) else f'&{a}')
    if isref(Ta) or isclass(Ta,ea):
        if isptr(Tp): return f'({qp})&{a}'
        return f'*({bare(qp)}*)&{a}'
    if isptr(Tp):
        if isptr(Ta): return f'({qp}){a}'
        return f'({qp})(unsigned long long){a}'
    if isptr(Ta):
        if set(words(Tp))&{'float','double'}: raise Bad('float from pointer')
        return f'({qp})(unsigned long long){a}'
    if set(words(Ta))&{'float','double'} and not set(words(Tp))&{'float','double'}: raise Bad('float/int')
    if set(words(Tp))&{'float','double'} and not set(words(Ta))&{'float','double'}: raise Bad('float/int')
    return a if Ta==Tp and Ta in BI else f'({qp}){a}'

def adapter(u,d,f):
    """body text for declaration d of unit u, calling unit f's function"""
    ns='dbg_'+f['v']; F=f['sig']; S=d['sig']
    if F.get('template'): raise Bad('template')
    fn=F['name'].split('::')[-1]; fcls=F['name'].split('::')[-2] if '::' in F['name'] else None
    path=F['name']
    if fcls and fcls in f['spaces']: fcls=None
    if fcls and fcls not in f['types']: raise Bad('foreign class')
    ps=[(T,f'a{i}') for i,(T,n) in enumerate(S['params'])]
    if any(T=='...' for T,_ in ps) or any(T=='...' for T,_ in F['params']): raise Bad('varargs')
    src=list(ps)
    dn=S['name'].split('::')[-1]
    member=d['cls'] and not S['static']
    ctor=d['cls'] and dn==d['cls']; dtor=dn.startswith('~')
    if member: src=[(d['cls']+'*','this')]+src
    fstat=F['static'] or bool(fcls and re.search(r'\bstatic\b[^;(){}]*\b'+re.escape(fn)+r'\s*\(',f['text'][:f['hdr'][0]]))
    fctor=fcls and fn==fcls; fdtor=fcls and fn.startswith('~')
    if ctor:
        for bs in re.findall(r'\b(?:struct|class)\s+'+re.escape(d['cls'])+r'\s*:\s*([^{;]*)\{',u['text']):
            for B in re.findall(r'(\w+)\s*(?:,|$)',bs.strip()):
                if re.search(r'(?<![\w~:])'+B+r'\s*\(\s*[^)\s][^)]*\)\s*[;{:]',u['text']) and not re.search(r'(?<![\w~:])'+B+r'\s*\(\s*\)\s*[;{:]',u['text']): raise Bad('base constructor')
    want=[(T,qual(T,f,ns)) for T,_ in F['params']]
    pre=''
    hidden=False
    rc=S['ret'] and isclass(S['ret'],u['enums']) and not ctor and not dtor
    n_want=len(want)+(1 if fcls and not fstat else 0)
    if rc and not isclass(F['ret'],f['enums']) and n_want==len(src)+1: 
        hidden=True; src=[(S['ret']+'*','&r_')]+src
        if member: src[0],src[1]=src[1],src[0]
    if len(src)<n_want: raise Bad(f'argument count {len(src)}<{n_want} {d["txt"][:80]} | {F["decl"][:80]}')
    ex=[]
    if fcls and not fstat:
        slf=src[0]; src=src[1:]
        o=conv(slf[1],slf[0],'void*',u['enums'],f['enums'],'void*') if not isref(slf[0]) else '&'+slf[1]
        o=slf[1] if isptr(slf[0]) else ('(void*)&'+slf[1] if isref(slf[0]) or isclass(slf[0],u['enums']) else '(void*)(unsigned long long)'+slf[1])
    for (T,q),(Ta,a) in zip(want,src): ex.append(conv(a,Ta,T,u['enums'],f['enums'],q))
    A=', '.join(ex)
    if fctor: call=f'new (Rel_Place(), (void*){o}) {ns}::{fcls}({A})'
    elif fdtor: call=f'(({ns}::{fcls}*){o})->~{fcls[0:]}()'
    elif fcls and not fstat: call=f'(({ns}::{fcls}*){o})->{fn}({A})'
    elif fcls: call=f'{ns}::{fcls}::{fn}({A})'
    else: call=f'{ns}::{path}({A})'
    R=S['ret']; FR=F['ret']
    if fctor: FR='void*'
    if fdtor: FR='void'
    if hidden and re.search(r'\b(struct|class) '+re.escape(bare(R))+r'\b[^;{}]*\{[^{}]*?(?<![\w~])'+re.escape(bare(R))+r'\s*\(',u['text']): body=f'alignas({R}) char b_[sizeof({R})]; {call.replace("&r_","b_")}; return ({R}&&)b_;'
    elif hidden: body=f'{R} r_; {call}; return r_;'
    elif ctor or dtor or R in('void',''): body=call+';'
    elif words(FR)==['void'] and not isptr(FR):
        if isref(R) or isclass(R,u['enums']): raise Bad('returns nothing')
        body=f'{call}; return ({R})0;'
    elif isref(R): 
        b=bare(R); c='const ' if 'const' in R.split() else ''
        rr=f'({b}&&)' if R.rstrip().endswith('&&') else ''
        if isref(FR): body=f'return {rr}*({c}{b}*)&{call};'
        elif isptr(FR): body=f'return {rr}*({c}{b}*){call};'
        else: raise Bad('ref from value')
    elif isclass(R,u['enums']):
        if isclass(FR,f['enums']): body=f'auto r_ = {call}; return *({bare(R)}*)&r_;'
        elif isref(FR): body=f'return *({bare(R)}*)&{call};'
        else: raise Bad('class from scalar')
    elif isref(FR): body=f'return ({R})&{call};' if isptr(R) else f'return *({bare(R)}*)&{call};'
    elif isclass(FR,f['enums']): raise Bad('scalar from class')
    elif isptr(R)!=isptr(FR): body=f'return ({R})(unsigned long long){call};'
    else: body=f'return ({R}){call};' if R!=FR or R not in BI else f'return {call};'
    # the head
    head=d['txt']
    if S['virtual']: raise Bad('virtual')
    i=SIG.match(head).end()-1; j=closing(head,i)
    parts=[]
    for i2,(T,_) in enumerate(S['params']):
        if '(*)' in T: parts.append(T.replace('(*)',f'(*a{i2})',1))
        elif re.search(r'\([&]\)',T): raise Bad('array ref')
        else: parts.append(f'{T} a{i2}')
    hd=re.sub(r'\[\[\w+\]\]|\bextern\b\s*("C")?|\b(inline|__inline)\b','',head[:i]).strip()
    st='' if d['cls'] else 'static '
    if hd.startswith('static '): hd=hd[7:]; st='static '
    if BYTES and R=='bool' and FR!='bool' and not isptr(FR) and not isref(FR) and words(FR)!=['void'] and not ctor and not dtor and set(words(FR))<=set(BI) and not set(words(FR))&{'float','double'} and not re.search(r'(?<![\w])'+re.escape(dn)+r'\b(?!\s*\()',u['text'].replace(d['txt'],'')) and re.match(r'bool\b',hd) and body.startswith('return (bool)'):
        hd='unsigned char'+hd[4:]; body='return (unsigned char)'+body[13:]
    return f'{st}__forceinline {hd}({", ".join(parts)}) {head[j:].strip()} {{ {body} }}'.replace('  ',' ')

def stub_asserts(u):
    o=[]
    for n,p in u['asserts'].items():
        if n=='BC_ASSERT' and p=='(expr)': o.append(f'#define {n}(...) ((void)0)'); continue
        a=[x.strip() for x in p.strip('()').split(',')] if p else []
        if 'VERIF' in n:
            o.append(f'#define {n}{p} ((bool)({a[0]}))' if a and a[0] not in('...','') else f'#define {n}{p} (true)')
        elif 'VALUE' in n or 'HAND' in n or 'SAY' in n: o.append(f'#define {n}{p} (true)')
        else: o.append(f'#define {n}{p} ((void)0)')
    return o

BYTES=True
PLACE=re.compile(r'^(sub|g|unk|func)_0*[0-9A-Fa-f]{6,}')
MASKS='static const int g_dwBitMasks[32] = {'+', '.join('0x%X'%(1<<i) for i in range(31))+', (int)0x80000000};'
class Draft:
    asserts=False
    def __init__(self,rva,dva,fmap,gmap,relname,inline,maxdepth=9,budget=60000):
        """inline(D va, unit or None, depth)->bool for callees"""
        self.rva=rva;self.dva=dva;self.fmap=fmap;self.gmap=gmap;self.relname=relname;self.inline=inline
        self.blocks=[];self.done={};self.inc=[];self.dirs=[];self.ext={};self.fail=[];self.stack=[];self.inl=set();self.maxd=maxdepth
        self.place=False; self.glob={}; self.budget=budget
    def rename(self,name,va,kind):
        m=(self.fmap if kind=='f' else self.gmap).get(va)
        if m:
            e=self.tree(m,kind)
            n=e['name'].split('::')[-1] if e and re.fullmatch(r'[\w:]+',e['name']) else self.relname(m) if kind=='f' else None
            if n is None: n=('sub_' if kind=='f' else 'g_')+'%016X'%int(m,16)
            return n,m
        return ('sub_' if kind=='f' else 'g_')+'%016X'%int(va,16),None
    TREE=None
    def tree(self,m,kind):
        if not self.TREE: return None
        return self.TREE.registry()['functions' if kind=='f' else 'data'].get('0x'+m.zfill(16))
    def treedata(self,d,nn,m):
        e=self.tree(m,'g'); C=self.TREE
        if not e or not e.get('proto'): return None
        txt=re.sub(r'(?<!\w)'+re.escape(d['name'])+r'(?!\w)',nn,d['txt'])+';'
        g=C.global_type(txt,{})
        if not g or g[1]==e['proto'] or C.unified(g[1])==C.unified(e['proto']): return None
        mk=f'   // 0x{m.zfill(16)}'
        T=e['proto']; b=T[:-2] if T.endswith('[]') else T
        w=words(b)
        if '(' in T or '<' in T or '::' in T or (isclass(b,()) and True) or '[' in g[1].replace('[]','') or '(' in g[1]:
            return nn,txt+mk+'\n// iblis: differs the debug build\'s source gives it this type'
        fw=''.join(f'struct {x};\n' for x in dict.fromkeys(w) if x not in BI and x not in SCAL); nn=nn[0]+chr(1)+nn[1:]
        dcl=f'extern {b} {nn}'+('[]' if T.endswith('[]') else '')+';'+mk
        o=g[1]
        if o.endswith('[]'): r=f'(({o[:-2]}*){"" if T.endswith("[]") else "&"}{nn})'
        else: r=f'(*({o}*){"" if T.endswith("[]") else "&"}{nn})'
        return r,fw+dcl
    PLAIN=False
    WIDE=__import__('os').environ.get('WIDE','1')=='1'
    FV='1'
    def treefunc(self,u,d,nn,m):
        e=self.tree(m,'f'); C=self.TREE
        if '...' in d['txt']: return None
        if not e or not e.get('proto'): return self.dropfunc(u,d,nn,m)
        txt=re.sub(r'(?<!\w)'+re.escape(d['name'])+r'(?!\w)',nn,d['txt'])+';'
        g=C.prototype(txt,{})
        if not g or g[1]==e['proto'] or C.unified(g[1])==C.unified(e['proto']): return None
        mk=f'   // 0x{m.zfill(16)}'
        if re.search(r'(?<![\w])'+re.escape(d['name'])+r'\b(?!\s*\()',u['text'][d['b']:]): return None
        dif=nn,txt+mk+'\n// iblis: differs the debug build\'s source gives it this prototype'
        if self.PLAIN: return dif
        P=e['proto']; k=re.match(r'^([^()]*)\(([^()]*)\)$',P)
        if not k or '<' in P or '::' in P or '...' in P: return dif
        ret=k[1].strip(); ps=[x for x in k[2].split(',') if x and x!='void']; S=d['sig']
        if len(ps)>len(S['params']) or not ret: return dif
        PP=S['params']
        if len(ps)<len(PP):
            ix=self.align(u,m,PP,ps)
            if ix is None: return dif
        else: ix=list(range(len(ps)))
        ty=[ret]+ps
        if any(isclass(T,()) and words(T)!=['void'] and not isptr(T) and not isref(T) for T in ty): return dif
        if isref(ret) or isref(S['ret']) or isclass(S['ret'],u['enums']): return dif
        if self.WIDE and int(m,16)<0x1414D0000 and any(isptr(PP[i][0]) and PP[i][0].replace(' ','')!='void*' and not isptr(Q) and re.fullmatch(r'(?:unsigned |signed )?(?:int|short|char)|bool|long|unsigned long|unsigned',Q.strip()) for i,Q in zip(ix,ps)): return dif
        fw=dict.fromkeys(x for T in ty for x in words(T) if x not in BI and x not in SCAL and x not in u['enums'])
        try: A=', '.join(conv(f'a{i}',PP[i][0],Q,u['enums'],(),Q) for i,Q in zip(ix,ps))
        except Bad: return dif
        R=S['ret']; call=f'{nn}({A})'
        if set(words(R))&{'float','double'} and R!=ret: return dif
        if words(R)==['void'] and not isptr(R): body=call+';'
        elif words(ret)==['void'] and not isptr(ret): return dif
        else: body=f'return ({R})'+('(unsigned long long)' if isptr(R)!=isptr(ret) else '')+call+';'
        if any('(*)' in T for T,_ in S['params']): return dif
        w='Call_'+nn
        if nn in INTR:
            self.inc.append('<string.h>'); return w,f'static __forceinline {R} {w}('+', '.join(f'{T} a{i}' for i,(T,_) in enumerate(S['params']))+f') {{ {body} }}'
        nn=nn[0]+chr(1)+nn[1:]; body=body.replace(nn.replace(chr(1),'')+'(',nn+'(')
        return w,''.join(f'struct {x};\n' for x in fw)+f'{ret} {nn}({", ".join(ps)});{mk}\nstatic __forceinline {R} {w}('+', '.join(f'{T} a{i}' for i,(T,_) in enumerate(S['params']))+f') {{ {body} }}'
    def align(self,u,m,PP,ps):
        """which of the debug build's parameters the release prototype kept"""
        import itertools
        d=None
        for x,r in self.fmap.items():
            if r==m: d=x; break
        q=unit(d) if d else None; body=q['text'][q['hdr'][2]:q['hdr'][3]] if q else ''
        nm=[p[1] for p in q['sig']['params']] if q and len(q['sig']['params'])==len(PP) else [None]*len(PP)
        used=[bool(x and re.search(r'(?<!\w)'+re.escape(x)+r'(?!\w)',body)) for x in nm]
        if len(PP)>12: return None
        if Draft.ARGS is None:
            import json; Draft.ARGS=json.load(open('/home/claude/s/rfd/argset.json'))
        a=Draft.ARGS.get(m.zfill(9))
        if a and a[0]>1 and sum(c>=.8*a[0] for c in a[1][:len(PP)])>len(ps): return None
        def kind(T):
            if isptr(T) or isref(T): return 'p'
            w=words(T)
            return 'f' if set(w)&{'float','double'} else 'i' if any(x in SCAL or x in BI for x in w) else 'c'
        def sc(T,Q):
            k,l=kind(T),kind(Q)
            if (k=='f')!=(l=='f') or 'c' in (k,l) and k!=l: return -9
            return 2*(k==l)+(re.sub(r'\s|const','',T)==re.sub(r'\s|const','',Q))
        best=None
        for ix in itertools.combinations(range(len(PP)),len(ps)):
            v=sum(sc(PP[i][0],Q)+1.5*used[i]-.01*i for i,Q in zip(ix,ps))
            if best is None or v>best[0]: best=(v,list(ix))
        return best[1] if best and best[0]>-5 else ([] if not ps else None)
    ARGS=None
    def dropfunc(self,u,d,nn,m):
        """a function the tree has no prototype for: leave out trailing arguments that no call site of the release sets"""
        if Draft.ARGS is None:
            import json; Draft.ARGS=json.load(open('/home/claude/s/rfd/argset.json'))
        a=Draft.ARGS.get(m.zfill(9)); S=d['sig']; PP=S['params']; n=len(PP)
        if not a or a[0]<2 or n>12 or n<1 or self.PLAIN or '...' in d['txt']: return None
        while n and a[1][n-1]<=(.04 if n<=4 else .15)*a[0]: n-=1
        if n==len(PP) or n==0: return None
        if isref(S['ret']) or isclass(S['ret'],u['enums']): return None
        if any('(*)' in T or isclass(T,u['enums']) for T,_ in PP): return None
        if re.search(r'(?<![\w])'+re.escape(d['name'])+r'\b(?!\s*\()',u['text'][d['b']:]): return None
        mk=f'   // 0x{m.zfill(16)}'; R=S['ret']; A=', '.join(f'a{i}' for i in range(n))
        w='Call_'+nn; nn=nn[0]+chr(1)+nn[1:]
        return w,f'{R} {nn}({", ".join(T for T,_ in PP[:n])});{mk}\nstatic __forceinline {R} {w}('+', '.join(f'{T} a{i}' for i,(T,_) in enumerate(PP))+f') {{ {"" if words(R)==["void"] and not isptr(R) else "return "}{nn}({A}); }}'
    def make(self,v,root=False):
        u=unit(v)
        if not u: raise Bad('no unit')
        if v in self.stack: raise Bad('recursion '+v)
        if len(self.stack)>self.maxd: raise Bad('depth')
        self.total=getattr(self,'total',0)+length(v)
        if self.total>self.budget and not root: raise Bad('budget')
        self.stack.append(v)
        try:
            t=u['text']; ed=[]; ren={}; gone=[]; seen=set()
            if self.asserts and 'BC_ASSERT' in t and re.search(r'\\\\Source\\\\D2',raw(v)) and not re.search(r'\bexit\s*\(int',t):
                a0,a1,b0,b1=u['hdr']
                for m in re.finditer(r'(?:(?<=\n)|(?<=[;{] ))([ \t]*)(BC_ASSERT(?:_TEXT|_MESSAGE|_TEXT_MESSAGE|_CAPTURE)?)(\()',t[:b1]):
                    if m.start()<b0: continue
                    try: j=closing(t,m.start(3))
                    except Bad: continue
                    a=splitargs(t[m.start(3)+1:j-1])
                    if m[2]=='BC_ASSERT_CAPTURE': a=a[1:]
                    if not a or not re.match(r'\s*;',t[j:]): continue
                    if not root and not getattr(self,'KEEPAS',0) and (v,f'D2_ASSERT({a[0]});') in NOAS: continue
                    ed.append((m.start(2),j,f'D2_ASSERT({a[0]})')); self.halt=True
            conv0={x[0] for x in ed}; dead=[]
            if 'BC_ASSERT' in t:
                for m in re.finditer(r'\b(BC_ASSERT\w*)(\()',t):
                    if 'VERIF' in m[1] or m[1] not in u['asserts'] or m.start() in conv0 or t[t.rfind('\n',0,m.start())+1:m.start()].lstrip().startswith('#'): continue
                    try: dead.append((m.start(),closing(t,m.start(2))))
                    except Bad: pass
            def unused(d):
                n=d['name'].split('::')[-1]; k=0
                if not dead or not re.fullmatch(r'\w+',n): return False
                for m in re.finditer(r'(?<!\w)'+n+r'(?!\w)',t):
                    if d['a']<=m.start()<d['b']: continue
                    if any(a<=m.start()<b for a,b in dead): k+=1; continue
                    return False
                return k>0
            for d in u['decls']:
                if d['kind']=='?': continue
                if d['kind']!='g' and not d['cls'] and '::' not in d['name'] and unused(d):
                    ed.append((d['a'],d['b'],'')); continue
                if d['kind']=='g':
                    if d['cls'] : continue
                    nn,m=self.rename(d['name'],d['va'],'g')
                    ren[d['name']]=nn
                    self.ext[nn]=(d['va'],'g'); x=self.treedata(d,nn,m) if m else None
                    if x: ren[d['name']]=x[0]; ed.append((d['a'],d['b'],x[1]))
                    else: ed.append((d['semi']+1,d['b'],f'   // 0x{m.zfill(16)}' if m else ''))
                    continue
                nm=d['name'].split('::')[-1]
                if nm in INTR and not d['cls']:
                    ed.append((d['a'],d['b'],'')); self.inc.append('<string.h>'); 
                    if nm in('fabs','fabsf','sqrt','sqrtf','floorf','ceilf','abs'): self.inc.append('<math.h>')
                    continue
                va=d['va']; done=False
                if va==v:
                    if not root:
                        if d['cls']: ed.append((d['semi']+1,d['b'],''))
                        elif '::' not in u['sig']['name']: ed.append((d['a'],d['b'],''))
                    else: ed.append((d['semi']+1,d['b'],''))
                    continue
                if va=='143A72220' and re.search(r'\\\\Source\\\\D2',raw(v)):
                    if 'exit' in [x['name'] for x in u['decls']]: raise Bad('own exit')
                    self.halt=self.halt or self.asserts if hasattr(self,'halt') else self.asserts; ed.append((d['a'],d['b'],f'#define {d["name"]}(...) '+(HALT if self.asserts else '((void)0)'))); gone.append(d['name']); continue
                if va==LOGF:
                    nn='sub_0000000140B57020'; self.ext[nn]=(va,'f'); w='LogWrite' if d['name']!='LogWrite' else 'LogWrite_'
                    ren[d['name']]='LogRelease'
                    ed.append((d['a'],d['b'],'void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020\n#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))'))
                    gone.append('LogRelease'); continue
                if va in GONE and not d['cls']:
                    ed.append((d['a'],d['b'],f'#define {d["name"]}(...) ((void)0)')); gone.append(d['name']); continue
                if d['sig']['ret'].endswith('operator') and not d['cls']:
                    ed.append((d['a'],d['b'],'')); m=self.fmap.get(va); self.glob[d['txt']+';'+(f'   // 0x{m.zfill(16)}' if m else '')]=1; self.ext['operator '+d['name']]=(va,'f'); continue
                if not d['cls']:
                    kk=(d['name'],tuple(re.sub(r'\bstruct |\s','',p[0]) for p in d['sig']['params']))
                    if kk in seen: ed.append((d['a'],d['b'],'')); continue
                    seen.add(kk)
                # a function handed over as a callback stays a function of the image
                adr=not d['cls'] and re.fullmatch(r'\w+',d['name']) and any(not(d['a']<=q.start()<d['b']) and t[t.rfind('\n',0,q.start())+1:q.start()].count('"')%2==0 and '//' not in t[t.rfind('\n',0,q.start())+1:q.start()] for q in re.finditer(r'(?<![\w:.>])'+d['name']+r'\b(?!\s*\()',t))
                if not d['sig']['virtual'] and not adr and self.inline(va,len(self.stack)):
                    try:
                        f=self.sub(va); ad=adapter(u,d,f)
                        if 'Rel_Place' in ad: self.place=True
                        ed.append((d['a'],d['b'],ad)); self.inl.add(va); done=True
                    except Bad as e: self.fail.append((va,str(e)))
                if done: continue
                if d['cls'] or '::' in d['name'] or d['name'].startswith('operator') or d['sig']['ret'].endswith('operator'):
                    m=self.fmap.get(va)
                    e=self.tree(m,'f') if m else None
                    if e and re.fullmatch(r'[\w:]+',e['name']) and re.fullmatch(r'\w+',d['name']) and d['name']!=d['cls'] and not PLACE.match(e['name'].split('::')[-1]) and not '~' in e['name']:
                        q=e['name'].split('::')[-1]
                        if q!=d['name'] and len(re.findall(r'(?<!\w)'+d['name']+r'(?!\w)',t))<40 and not re.search(r'(?<!\w)'+q+r'(?!\w)',t): ren[d['name']]=q
                    self.ext[(d['cls'] or '')+'::'+ren.get(d['name'],d['name'])]=(va,'f'); ed.append((d['semi']+1,d['b'],f'   // 0x{m.zfill(16)}' if m else ''))
                else:
                    nn,m=self.rename(d['name'],va,'f'); 
                    if len([x for x in u['decls'] if x['kind']=='f' and x['name']==d['name']])==1: ren[d['name']]=nn
                    else: nn=d['name']
                    self.ext[nn]=(va,'f'); x=self.treefunc(u,d,nn,m) if m else None
                    if x: ren[d['name']]=x[0]; ed.append((d['a'],d['b'],x[1]))
                    elif nn in INTR and m: ed.append((d['a'],d['b'],'')); self.inc.append('<string.h>')
                    else: ed.append((d['semi']+1,d['b'],f'   // 0x{m.zfill(16)}' if m else ''))
            a0,a1,b0,b1=u['hdr']
            F=u['sig']; fcls='::' in F['name'] and F['name'].split('::')[-2] not in u['spaces']
            if root:
                ed.append((a0,a1,f'// 0x{self.rva.zfill(16)}\n'))
            else:
                h=t[a1:b0]; h=re.sub(r'\bextern\s*("C")?|\bstatic\b|__declspec\(noinline\)|__forceinline|\binline\b','',h).lstrip()
                nr='[[noreturn]] ' if '[[noreturn]]' in h else ''; h=h.replace('[[noreturn]]','').lstrip()
                ed.append((a0,b0,nr+('__forceinline ' if fcls and not (F.get('inclass') and F['static']) else 'static __forceinline ')+h))
                if fcls and '~' not in F['name'] : pass
            for a,b,x in sorted(ed,reverse=True): t=t[:a]+x+t[b:]
            if root and not fcls and '::' not in F['name']:
                self.rootname=self.relname(self.rva) or 'sub_'+self.rva.zfill(16)
                ren[F['name']]=self.rootname
            elif not root:
                # drop an earlier plain declaration of itself
                if not fcls: t=re.sub(r'^(?![ \t]*return\b)[ \t]*[A-Za-z_][^\n;{}/=()]*[\s*&]'+re.escape(F['name'])+r'\s*\(([^;{}]*)\)\s*;[^\n]*$',lambda m: '' if len(splitargs(m[1]))==len(F['params']) else m[0],t,flags=re.M)
            if ren:
                t=re.sub(r'(?<![\w])('+'|'.join(sorted(map(re.escape,ren),key=len,reverse=True))+r')\b',lambda m: ren[m[1]],t)
            t=re.sub(r'\n[ \t]*(?=\n[ \t]*\n)','',t).replace(chr(1),'')
            self.inc+=[x for x in u['inc'] if x!='"D2Assert.h"']; self.dirs+=(u['dirs'] if root else [x for x in u['dirs'] if x.startswith('std')])
            pre=stub_asserts(u); undef=[f'#undef {x}' for x in list(u['asserts'])+u['macros']+gone]
            self.uses_assert=getattr(self,'uses_assert',False)
            return u,'\n'.join(pre+[t.strip()]) + '\n',undef
        finally: self.stack.pop()
    def sub(self,v):
        if v in self.done:
            if self.done[v] is None: raise Bad('failed before')
            return self.done[v]
        self.done[v]=None
        if unit(v) is None: raise Bad('no unit')
        if any('/' in x and 'D2R/' not in x for x in unit(v)['inc']) : raise Bad('library header')
        u,t,undef=self.make(v)
        self.blocks.append(f'namespace dbg_{v} {{\n{t}{chr(10).join(undef)}\n}}\n')
        self.done[v]=u
        return u
    RD=None
    def consts(self,z):
        """read-only scalars of the Debug build are constants in the Release one"""
        bm=r'(?:\(\(int\*\)\(\((?:unsigned )?\w+\*\)g_dwBitMasks\)\)|\(\((?:unsigned )?\w+\*\)g_dwBitMasks\)|\bg_dwBitMasks)\[(\d+)\]'
        z=re.sub(bm,lambda m:'0x%X'%(1<<int(m[1])) if int(m[1])<31 else '0x80000000',z)
        import struct as S
        F={'float':'<f','double':'<d','int':'<i','unsigned int':'<I','unsigned':'<I','long':'<i','unsigned long':'<I','bool':'<B','char':'<b','unsigned char':'<B','short':'<h','unsigned short':'<H','__int64':'<q','long long':'<q','unsigned __int64':'<Q','unsigned long long':'<Q'}
        def f(m):
            a=int(m[3],16)-0x140000000; b=m[1].replace('const ','').replace(' const','').strip()
            if not 0x5b80000<=a<0x9942000 or b not in F or Draft.RD is None: return m[0]
            v=S.unpack(F[b],Draft.RD(a,S.calcsize(F[b])))[0]
            if b=='float':
                q=next(('%.*g'%(p,v) for p in range(1,10) if abs(v)<3e38 and S.pack('<f',float('%.*g'%(p,v)))==S.pack('<f',v)),None)
                if q is None or 'n' in q: return m[0]
                v=(q if '.' in q or 'e' in q else q+'.0')+'f'
            elif b=='double':
                q=repr(v); 
                if 'n' in q: return m[0]
                v=q
            elif b in('__int64','long long','unsigned __int64','unsigned long long'): v='0x%Xull'%(v&(1<<64)-1)
            elif b=='bool': v='true' if v else 'false'
            else: v=str(v) if v>-2**31 else '(-2147483647 - 1)'
            return f'static const {b} {m[2]} = {v};'
        return re.sub(r'^extern ([^\n;{}()\[\]*]*?) *\b(g_0*(14[0-9A-F]{7}));(?![^\n]*//)',f,z,flags=re.M)
    def text(self):
        u,t,undef=self.make(self.dva,True)
        dirs=list(dict.fromkeys(d for d in self.dirs if not d.startswith('lang')))
        std=[d for d in dirs if d.startswith('std')][:1]
        o=[f'// iblis: {d}' for d in std+[d for d in dirs if not d.startswith('std')]]
        zz=t+''.join(self.blocks)+''.join(self.glob)
        if '__m128' in zz and not any('intrin' in x for x in self.inc): self.inc.append('<emmintrin.h>')
        if 'va_start' in zz and not any('stdarg' in x for x in self.inc): self.inc.append('<stdarg.h>')
        inc=list(dict.fromkeys(self.inc)); w2=[x for x in inc if x.lower().strip('<>"') in('winsock2.h','ws2tcpip.h')]
        if w2 and any('indows.h' in x for x in inc): inc=['<winsock2.h>']+[x for x in inc if 'insock2.h' not in x.lower()]
        o+=[f'#include {x}' for x in inc]
        if self.place: o.append('struct Rel_Place {};\n__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }\n__forceinline void operator delete(void*, Rel_Place, void*) {}')
        if 'D2HALT_()' in t or any('D2HALT_()' in x for x in self.blocks): self.halt=True; 
        if getattr(self,'halt',False): o.append('#include "D2Assert.h"')
        if getattr(self,'halt',False) and ('D2HALT_()' in t or any('D2HALT_()' in x for x in self.blocks)): o.append('#define D2HALT_() (FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1))' if self.asserts else '#define D2HALT_() ((void)0)')
        o+=list(self.glob)
        z=''.join(self.blocks)+t
        if 'D2AssertSite' in z: o.append('struct D2AssertSite;'); z=re.sub(r'\bstruct D2AssertSite\s*\{[^}]*\};','',z)
        z=self.consts(z)
        z=re.sub(r'extern int g_dwBitMasks\[\];',MASKS,z)
        hd=f'// The Debug build\'s source for this function (Iblis-2R-Debug 0x{self.dva}) with the calls the Release build inlines\n// written out; the asserts exist only in the Debug build.\n'
        return fixvoid.fix(hd+'\n'.join(o)+'\n'+z,self.FV)[0]
