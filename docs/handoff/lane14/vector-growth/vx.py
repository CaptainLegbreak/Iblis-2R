# vx.py: vector growth units with every helper declared as the verified tree has it
import sys,re,glob,os
_a=sys.argv; sys.argv=['x','none']; exec(open('/home/claude/s/rl2.py').read()); sys.argv=_a
Q='/home/claude/iblis-2r/queue/'
def split_args(s):
    r=[];d=0;c=''
    for ch in s:
        if ch in '(<': d+=1
        if ch in ')>': d-=1
        if ch==',' and d==0: r.append(c.strip()); c=''
        else: c+=ch
    if c.strip() and c.strip()!='void': r.append(c.strip())
    return r
def pty(x):
    x=re.sub(r'^(?:struct|class) ','',x.strip()); m=re.search(r'^(.*[*&\s])\s*(\w+)$',x)
    if m and m[2] not in('int','long','char','short','bool','float','double','void','unsigned','const','__int64') and re.sub(r'\b(const|struct)\b','',m[1]).strip(): return m[1].strip()
    return x
DECL={}
for l_ in open('/home/claude/v/decls.txt'):
    m_=re.match(r'\s*\d+ (.*?)\bsub_0000000(\w{9})\((.*)\);$',l_)
    if m_ and m_[2] not in DECL: DECL[m_[2]]=(m_[1].strip(),m_[3])
class Fn:
    """a verified helper: decl text and call(...) with casts; member functions and unrecorded ones get a default"""
    def __init__(s,f,default=None):
        s.f=f; p=[x for q in('matched','submitted') for x in glob.glob(Q+f'{q}/{f}/candidate.cpp')]; m=None
        if p:
            t=open(p[0]).read(); m=re.search(r'^// 0x0*%s[^\n]*\n((?:[^\n{;]*\n)?[^\n{;]*?)\b(sub_\w+|\w+::\w+)\s*\(([^{;]*)\)\s*(noexcept)?\s*(?:\n// iblis[^\n]*)?[\s]*[{:]'%f,t,re.M)
        if m and '::' in m[2] and not m[1].strip() and ')' in m[3]: m=[m[0],m[1],m[2],m[3].split(')')[0]]
        s.ok=bool(m) and '::' not in m[2]
        if m and '::' in m[2]: s.member=(m[1].strip(),m[2],split_args(m[3]))
        else: s.member=None
        if s.ok:
            s.ret=re.sub(r'__declspec\(noinline\)|static|inline|extern "C"','',m[1]).strip(); s.name=m[2]; s.par=[pty(x) for x in split_args(m[3])]
        elif not p and f in DECL and '::' not in DECL[f][1]:
            r_,a_=DECL[f]; s.ret=re.sub(r'__declspec\([^)]*\)|\b(static|inline|extern|struct|class)\b','',r_).strip(); s.par=[pty(x) for x in split_args(a_)]; s.name='sub_0000000'+f; s.ok=True
        else:
            s.ret,s.par=default; s.name='sub_0000000'+f
    def decl(s):
        ty={w for x in s.par+[s.ret] for w in re.findall(r'\b(?:[A-Z]\w*|sub_\w+)\b',x)}
        return ''.join(f'struct {w};\n' for w in sorted(ty))+f'{s.ret} {s.name}({", ".join(s.par)});   // 0x0000000{s.f}\n'
    def call(s,*a): return f'{s.name}({", ".join("nullptr" if x=="nullptr" else (f"*({p.replace("&","").strip()}*)({x})" if p.endswith("&") else f"({p})({x})") for p,x in zip(s.par,a))})'
def lib(E,copyr=None,umove=None,change=None,drange=None,construct=None,P='nnn'):
    """forwarders from the library's own steps to the recorded helpers"""
    t=VEC; D0=''
    def add(h):
        nonlocal D0
        for l in h.decl().split('\n'):
            if l and l not in D0: D0+=l+'\n'
    V=f'std::vector<{E}>'
    if drange:
        h=Fn(drange,('void',[E+'*',E+'*'])); add(h)
        t+=f'template<> __forceinline void std::_Destroy_range<std::allocator<{E}>>({E}* pFirst, {E}* const pLast, std::allocator<{E}>&) {{ {h.call("pFirst","pLast")}; }}\n'
    NU=lambda i,s: s if P[i]=='t' else 'pFirst' if P[i]=='f' else 'pTo' if P[i]=='d' else '&tAllocator + 1' if P[i]=='e' and i==0 else 'pLast' if P[i]=='l' else 'nullptr'
    if construct:
        f,ref=construct[:2]; h=Fn(f,('void',['void*'][len(construct)-2:]+[E+'*',f'const {E}*'])); C=h.member and h.member[1].split('::')[0]
        if C: D0+=f'struct {C}\n{{\n    void* aData[sizeof({E}) / 8];\n\n    {C}({h.member[2][0].split(')')[0]});   // 0x0000000{f}\n}};\n'
        else: add(h)
        ty=f'const {E}&' if ref=='c' else f'{E}&&'; tt=f'const {E}&' if ref=='c' else E
        for ty,tt in ([(ty,tt),(E+'&',E+'&')] if ref=='c' else [(ty,tt)]):
            t+=f'template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<{E}>>::construct<{E}, {tt}>(std::allocator<{E}>& tAllocator, {E}* const pWhere, {ty} tValue) {{ {(f"::new (static_cast<void*>(pWhere)) {C}(reinterpret_cast<{'const '+C+'&' if ref=='c' else C+'&&'}>(tValue))" if C else h.call(*([NU(0,"&tAllocator")] if len(h.par)==3 else []),"pWhere","&tValue"))}; }}\n'
    if umove=='inline': t+=f'template<> __forceinline {E}* {V}::_Umove({E}* pFirst, {E}* pLast, {E}* pTo) {{ return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal()); }}\n'
    elif umove:
        um3=isinstance(umove,tuple); h=Fn(umove[0] if um3 else umove,(E+'*',['void*'][um3:]+[E+'*',E+'*',E+'*'])); h.member or add(h); c=h.member or h.call(*([NU(1,'this')] if len(h.par)==4 else []),'pFirst','pLast','pTo')
        if h.member:
            r_,n_,ps_=h.member; C_,m_=n_.split('::'); ps_=[pty(x) for x in ps_]; T_=sorted({w for x in ps_+[r_] for w in re.findall(r'\b[A-Z]\w*\b',x)})
            D0+=''.join(f'struct {w};\n' for w in T_ if w!=C_)+f'struct {C_}\n{{\n    {r_} {m_}({", ".join(ps_)});   // 0x0000000{h.f}\n}};\n'
            t+=f'template<> __forceinline {E}* {V}::_Umove({E}* pFirst, {E}* pLast, {E}* pTo) {{ return ({E}*)static_cast<{C_}*>(nullptr)->{m_}(({ps_[0]})(pFirst), ({ps_[1]})(pLast), ({ps_[2]})(pTo)); }}\n'
        else:
            t+=f'template<> __forceinline {E}* {V}::_Umove({E}* pFirst, {E}* pLast, {E}* pTo) {{ '+(f'return ({E}*){c}' if h.ret!='void' else f'{c}; return nullptr')+'; }\n'
    if copyr=='move': t+=f'template<> __forceinline void {V}::_Umove_if_noexcept({E}* pFirst, {E}* pLast, {E}* pTo) {{ _Umove(pFirst, pLast, pTo); }}\n'
    elif copyr=='inline': t+=f'template<> __forceinline void {V}::_Umove_if_noexcept({E}* pFirst, {E}* pLast, {E}* pTo) {{ std::_Uninitialized_copy(pFirst, pLast, pTo, _Getal()); }}\n'
    elif copyr=='loop': t+=f'template<> __forceinline void {V}::_Umove_if_noexcept({E}* pFirst, {E}* pLast, {E}* pTo) \n{{\n    std::_Uninitialized_backout_al<std::allocator<{E}>> tBackout{{pTo, _Getal()}};\n    for (; pFirst != pLast; ++pFirst)\n        tBackout._Emplace_back(*pFirst);\n    tBackout._Release();\n}}\n'
    elif copyr:
        h=Fn(copyr,('void',['void*',f'const {E}*',f'const {E}*',E+'*'])); add(h); c=h.call(*([NU(2,'this')] if len(h.par)==4 else []),'pFirst','pLast','pTo')
        t+=f'template<> __forceinline void {V}::_Umove_if_noexcept({E}* pFirst, {E}* pLast, {E}* pTo) {{ {c}; }}\n'
    if change=='inline': t+=vec(E,umove=None,change='inline').split('};\n',1)[1].split('template<> [[noreturn]]')[0]
    elif change:
        h=Fn(change,('void',['void*',E+'*','unsigned long long','unsigned long long']))
        if h.member:
            r,n,ps=h.member; C,m=n.split('::'); ps=[re.sub(r'\b\w+$','',x).strip() for x in ps]; T=[w for x in ps for w in re.findall(r'\b[A-Z]\w*_\w+\b',x)]
            D0+=''.join(f'struct {w};\n' for w in T)+f'struct {C}\n{{\n    {r} {m}({", ".join(ps)});   // 0x0000000{change}\n}};\n'
            c=f'(({C}*)this)->{m}(({ps[0]})pNew, nSize, nCapacity)'
        else: add(h); c=h.call('this','pNew','nSize','nCapacity')
        t+=f'template<> __forceinline void {V}::_Change_array({E}* const pNew, const size_t nSize, const size_t nCapacity) {{ {c}; }}\n'
    t+=f'template<> [[noreturn]] void {V}::_Xlength();   // 0x00000001401B4B70\n'+globals()['D']
    return D0,t.replace('{E}',E)
def opaque(E,size,copy=None,move=None,cref=False,al=8,dtor=True,extra=''):
    """a record of size bytes whose copy/move are recorded helpers. copy/move: Fn address with (unused, to, from) or (to, from)"""
    d='';b=''
    for k,f in (('const {E}&',copy),('{E}&&',move)):
        k=k.replace('{E}',E)
        if f in('decl',None):
            b+=f'    {E}({k} tOther);\n' if f=='decl' else ''; continue
        h=Fn(f,('void',['void*',E+'*',f'const {E}*'])); 
        C=h.member[1].split('::')[0] if h.member else ''
        if h.member and C!=E and move and copy and f==copy:
            d+=f'struct {C}\n{{\n    {"void*" if al==8 else "int"} aData[{size//al}];\n\n    {C}(const {C}& tOther);   // 0x0000000{f}\n}};\n'
            b+=f'    {E}({k} tOther) {{ new ((void*)this) {C}(reinterpret_cast<const {C}&>(tOther)); }}\n'; continue
        if h.member or not h.ok: b+=f'    {E}({k} tOther);   // 0x0000000{f}\n'; continue
        d+=h.decl(); b+=f'    {E}({k} tOther) {{ {h.call(*(["nullptr"] if len(h.par)==3 else []),"this","&tOther")}; }}\n'
    b+=f'    {E}& operator=({E}&& tOther);\n'
    if isinstance(dtor,str):
        h=Fn(dtor,('void',[E+'*']))
        if h.member or not h.ok: b+=f'    ~{E}();   // 0x0000000{dtor}\n'
        else: d+=h.decl(); b+=f'    ~{E}() {{ {h.call("this")}; }}\n'
    elif dtor: b+=f'    ~{E}();\n'
    return d+f'struct {E}\n{{\n    {"void*" if al==8 else "int"} aData[{size//al}];\n{extra}\n{b}}};\n'
def grow(v,E,src,arg='c',entt_=None,**k):
    d,l=lib(E,**k)
    inst=(RC if arg=='c' else RM if arg=='m' else 'template {E}* std::vector<{E}>::_Emplace_reallocate<>({E}* const pWhere);').replace('{E}',E)
    t=f'// {DR}\n// iblis: std:c++17\n#define _HAS_EXCEPTIONS 0\n#include <vector>\n\n'+ALLOC+src+'\n'+d+l+f'\n// {a16(v)}\n{inst}\n'
    # one forward declaration each, before use
    seen=set(); out=[]
    for x in t.split('\n'):
        if re.match(r'struct \w+;$',x):
            if x in seen: continue
            seen.add(x)
        out.append(x)
    return put(v,'\n'.join(out))

def eback(v,E,src,arg='m',void=False,**k):
    """emplace_back with the growth inlined"""
    d,l=lib(E,**k); A,P=(E,E+'&&') if arg=='m' else (f'const {E}&',f'const {E}&') if arg=='c' else ('','')
    g=GR.replace('{V}',a16(v))
    g=(g.replace('{A}',A).replace('{P}',P) if arg!='n' else g.replace('{A}','').replace(', {P} tValue)',')').replace('({P} tValue)','()').replace(', std::forward<>(tValue)','')).replace('{E}',E)
    t=f'// {DB}\n// iblis: std:c++17\n#define _HAS_EXCEPTIONS 0\n#include <vector>\n\n'+ALLOC+src+'\n'+d+l+'\n'+g+'\n'
    seen=set(); out=[]
    for x in t.split('\n'):
        if re.match(r'struct \w+;$',x):
            if x in seen: continue
            seen.add(x)
        out.append(x)
    return put(v,'\n'.join(out))
def pool(v,E,src,sigh=False,args='',params='',mode='push',**k):
    """EnTT storage emplace"""
    d,l=lib(E,**k); g=GR.split('\ntemplate decltype(auto)')[0]
    if mode=='push': g=g.replace('{A}','{E}').replace('{P}','{E}&&')
    elif mode=='none': g=g.replace('{A}','').replace(', {P} tValue','').replace(', std::forward<>(tValue)','')
    else: g=g.replace('{A}',args).replace('{P}',mode)
    st='entt::storage_adapter_mixin<entt::basic_storage<entt::entity, {E}>>' if sigh else 'entt::basic_storage<entt::entity, {E}>'
    i=g+'''

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

template '''+('decltype(auto)' if sigh else '{E}&')+'\n// '+a16(v)+'\n'+(('entt::sigh_storage_mixin<'+st+'>') if sigh else st)+'::emplace<'+args+'>('+('entt::registry& tOwner, ' if sigh else '')+'const entt::entity nEntity'+(', '+params if params else '')+');'
    t='// '+(DS if sigh else DE)+'\n// iblis: std:c++17\n#define _HAS_EXCEPTIONS 0\n#include <vector>\n#define ENTT_PAGE_SIZE 1024\n#include "entt/entt.hpp"\n\n'+ALLOC+src+'\n'+d+l+'\n'+i.replace('{E}',E)+'\n'
    seen=set(); out=[]
    for x in t.split('\n'):
        if re.match(r'struct \w+;$',x):
            if x in seen: continue
            seen.add(x)
        out.append(x)
    return put(v,'\n'.join(out))
def tryp(v,*a,**k):
    """grow with every choice of null or the real first argument for the helpers that ignore it"""
    F=pool if k.pop('entt',0) else eback if k.pop('eb',0) else grow
    ps=['nnn','tnn','ntn','ttn','nnt','tnt','ntt','ttt','nnf','nfn','nft','ntf','nnd','ndn','nnl','nln']; import io,contextlib
    for P in ps:
        if P[0]=='t' and not k.get('construct') or P[2]!='n' and k.get('copyr') in(None,'inline','loop') or P[1]!='n' and k.get('umove') in(None,'inline','loop'): continue
        f=io.StringIO()
        with contextlib.redirect_stdout(f): o=F(v,*a,P=P,**k)
        r=next((x for x in o if x.startswith(v+':') and 'scratch' not in x),''); 
        if 'EQUAL' in r or 'INCONS' in r: print(v,P,r.split(':')[1], '' if 'EQUAL' in r else f.getvalue()[:500]); return True
        if P=='nnn' or 'COMPILE' in r: first=f.getvalue()
        if 'COMPILE' in r: break
    print(first[:700]); return False

def spell(v):
    """replace the explicit instantiation by the library's body written out, for const-reference searches"""
    f='/home/claude/iblis-2r/work/'+v+'/candidate.cpp'; t=open(f).read()
    m=re.search(r'template (\w+)\* std::vector<\w+>::_Emplace_reallocate<([^>]*)>\(\w+\* const pWhere(?:, ([^)]*?) tValue)?\);',t); E,A,P=m.groups()
    b=GR.split('template<> template<> __forceinline ',1)[1].split('\n\ntemplate decltype',1)[0].replace('{E}',E)
    b=b.replace('{A}',A).replace('{P}',P) if P else b.replace('{A}','').replace(', {P} tValue','').replace(', std::forward<>(tValue)','')
    t=t.replace(m[0],'template<> template<> '+b); open(f,'w').write(t); return t
