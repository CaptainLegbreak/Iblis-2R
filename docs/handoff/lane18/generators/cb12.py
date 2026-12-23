import re
from atom import w,W
v='141104CE0'; C=v+'C'
raw=open('/tmp/k_'+v).read()
VT=dict((a,re.findall(r'\b14[0-9A-F]{7}\b',l)[1:] if 0 else b.split()) for a,b in re.findall(r'^- (1417B\w+) data extern void\* \w+\[\]; ([0-9A-F ]+)$',raw,re.M) for l in [''])
L=[x.strip() for l in raw.split('\n') if not l.startswith('- ') for x in l.split('|')]
L=[re.sub(r'^[0-9a-f]{3,4} ','',x) for x in L]
subs=[];cur={}
for x in L:
    m=re.match(r'lea rax, \[(1417B\w+)\]',x)
    if m: cur['vt']=m[1]
    m=re.match(r'lea rax, \[(1417E\w+)\]',x)
    if m: cur['h']=m[1]
    m=re.match(r'mov d\[rdi \+ 8\], (\w+)',x)
    if m: cur['s']=int(m[1],0)
    m=re.match(r'mov d\[rdi \+ 0xc\], (\w+)',x)
    if m: cur['m']=int(m[1],0); subs.append(cur); cur={}
print(len(subs),subs[:2])
s=open(W+'141120780/c_q2.cpp').read().replace('141120780',v)
s=re.sub(r'// iblis: std:c\+\+17\n// .*\n','// iblis: std:c++17\n// Registers a callback for every message of the channel and channel membership listeners on the channel with this id.\n',s,1)
i=s.index('struct Owner_%s;'%v); j=s.index('// blz::function')
im=f'''struct Owner_{v};

// The part of a held callable that doesn't depend on the message: the owner it was made for.
struct Holder_{v} : FunctionImplBase
{{
    Owner_{v}* pOwner;                // 0x08

    Holder_{v}(Owner_{v}* p) : pOwner(p) {{}}
}};

'''
for n,q in enumerate(subs,1):
    m=VT[q['vt']]
    im+=f'''// The callable for message 0x{q['s']:08X}, {q['m']}.   0x0000000{q['vt']}
struct Impl{n}_{v} : Holder_{v}
{{
    Impl{n}_{v}(Owner_{v}* p) : Holder_{v}(p) {{}}
    virtual void Destroy(int nFlags);   // 0x0000000{m[0]}
    virtual void Invoke();   // 0x0000000{m[1]}
    virtual void GetInfo(void* pInfo) const;   // 0x0000000{m[2]}
    virtual void MoveTo(void* pWhere);   // 0x0000000{m[3]}
    virtual void CopyTo(void* pWhere) const;   // 0x0000000{m[4]}
}};

'''
s=s[:i]+im+s[j:]
i=s.index('    template <class Impl>\n'); j=s.index('    __forceinline ~Function_')
s=s[:i]+f'''    Function_{v}() {{ tSlot.nValue = 1; }}
    template <class Impl>
    Function_{v}(Impl*, Owner_{v}* pOwner)
    {{
        ::new (this) Impl(pOwner);
    }}
'''+s[j:]
s=s[:s.index('extern const char g_00000001417E')]
s+=''.join(f"extern const char g_0000000{q['h']}[];   // 0x0000000{q['h']}\n" for q in subs)
F=f'Function_{v}'
s+=f'''union SmallObjectHolder;
struct Callable;
void sub_00000001407C0770(SmallObjectHolder* pHolder);   // 0x00000001407C0770
Callable* sub_000000014110C9E0(SmallObjectHolder* pHolder, void* const* ppCapture);   // 0x000000014110C9E0
struct Function_1412352B0;
void sub_00000001412352B0(unsigned int nSession, const Function_1412352B0& tHandler);   // 0x00000001412352B0

// A callable whose destructor the original calls instead of inlining it.
struct Function2_{v}
{{
    Slot_{v} tSlot;                   // 0x00

    Function2_{v}() {{ tSlot.nValue = 1; }}
    template <class Impl>
    Function2_{v}(Impl*, Owner_{v}* pOwner)
    {{
        ::new (this) Impl(pOwner);
    }}
    __forceinline ~Function2_{v}() {{ sub_00000001407C0770((SmallObjectHolder*)this); }}
}};

struct Owner_{v}
{{
    void sub_0000000{v}(unsigned int nChannel);
}};

// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(unsigned int nChannel)
{{
'''
for n,q in enumerate(subs,1):
    f='Function_' if n<len(subs) else 'Function2_'
    e=f"{f}{v}((Impl{n}_{v}*)nullptr, this)"
    if n==len(subs): e=f'(const Function_{v}&)(const Function2_{v}&)'+e
    s+=f"    Subscribe_{v}<0x{q['s']:08X}, {q['m']}>(nChannel, g_0000000{q['h']}, {e});\n"
s+=f'''    {{
        Function2_{v} tCallback;
        void* const pCapture = this;
        sub_000000014110C9E0((SmallObjectHolder*)&tCallback, &pCapture);
        sub_00000001412352B0(nChannel, (const Function_1412352B0&)tCallback);
    }}
}}
'''
w(v,'a0',s)
O=f'''        void* const pCapture = this;
        sub_000000014110C9E0((SmallObjectHolder*)&tCallback, &pCapture);
'''
assert O in s
K=f'''// What the last callable keeps: the owner.
struct Capture_{v}
{{
    void* pOwner;                           // 0x00

    Capture_{v}(void* p) : pOwner(p) {{}}
}};

struct Owner_{v}
'''
s1=s.replace(f'struct Owner_{v}\n',K,1)
w(v,'b0',s1.replace(O,f'''        sub_000000014110C9E0((SmallObjectHolder*)&tCallback, &((const Capture_{v}&)Capture_{v}(this)).pOwner);
'''))
w(v,'b1',s1.replace(O,f'''        const Capture_{v} tCapture(this);
        sub_000000014110C9E0((SmallObjectHolder*)&tCallback, &tCapture.pOwner);
'''))
FN=f'''
    template <class T>
    __forceinline Function2_{v}(const T& tCapture)
    {{
        tSlot.nValue = 1;
        sub_000000014110C9E0((SmallObjectHolder*)this, &tCapture.pOwner);
    }}
    __forceinline ~Function2_{v}()'''
s2=s1.replace(f'\n    __forceinline ~Function2_{v}()',FN,1)
# capture type must precede
k=s2.index('// What the last callable keeps'); k2=s2.index(f'struct Owner_{v}\n{{',k); cap=s2[k:k2]; s2=s2[:k]+s2[k2:]
k=s2.index('// A callable whose destructor the original'); s2=s2[:k]+cap+s2[k:]
i=s2.index('    {\n        Function2_'); 
w(v,'b2',s2[:i]+f"    sub_00000001412352B0(nChannel, (const Function_1412352B0&)(const Function2_{v}&)Function2_{v}(Capture_{v}(this)));\n}}\n")
w(v,'b3',s2[:i]+f"    {{\n        Function2_{v} tCallback(Capture_{v}(this));\n        sub_00000001412352B0(nChannel, (const Function_1412352B0&)tCallback);\n    }}\n}}\n".replace(f'tCallback(Capture_{v}(this))',f'tCallback{{Capture_{v}(this)}}'))
t=open(f'{W}{v}/b2.cpp').read()
I=f"    CallableInfo_{C}() {{}}\n"
assert I in t
CC=f"    Capture_{v}(void* p) : pOwner(p) {{}}\n"
agg=lambda x: x.replace('\n'+CC,'').replace(f'Capture_{v}(this)',f'Capture_{v}{{this}}')
w(v,'c0',t.replace(I,'')); w(v,'c1',agg(t)); w(v,'c2',agg(t.replace(I,'')))
r=t.replace(f'&tCapture.pOwner);',f'(void* const*)&tCapture);').replace(CC,CC+f"    Capture_{v}(const Capture_{v}& t) : pOwner(t.pOwner) {{}}\n")
w(v,'c3',r); w(v,'c4',r.replace('const T& tCapture','T tCapture')); w(v,'c5',t.replace('const T& tCapture','T tCapture'));w(v,'c6',agg(t).replace('const T& tCapture','T tCapture'))
w(v,'c7',t.replace(f'(Capture_{v}(this))','((void*)this)').replace('&tCapture.pOwner','&tCapture'))
w(v,'c8',t.replace(f'(Capture_{v}(this))','(this)').replace('&tCapture.pOwner','(void* const*)&tCapture'))
import itertools
IS=f"struct CallableInfo_{C}\n{{\n"
assert IS in t
q=lambda a,b,x=t:(x.replace(a,b))
L1=f"    sub_00000001412352B0(nChannel, (const Function_1412352B0&)(const Function2_{v}&)Function2_{v}(Capture_{v}(this)));\n"
assert L1 in t
G={
'0':q(L1,f"    const Capture_{v} tCapture(this);\n    sub_00000001412352B0(nChannel, (const Function_1412352B0&)(const Function2_{v}&)Function2_{v}(tCapture));\n"),
'1':q(L1,f"    {{\n        Capture_{v} tCapture(this);\n        Function2_{v} tCallback(tCapture);\n        sub_00000001412352B0(nChannel, (const Function_1412352B0&)tCallback);\n    }}\n"),
'2':q(L1,f"    Callbacks_{v}(nChannel, this);\n").replace('// 0x0000000%s\nvoid Owner'%v,f'''__forceinline void Callbacks_{v}(int nChannel, void* pOwner)
{{
    sub_00000001412352B0(nChannel, (const Function_1412352B0&)(const Function2_{v}&)Function2_{v}(Capture_{v}(pOwner)));
}}

// 0x0000000{v}
void Owner'''),
'3':q(I,f"    CallableInfo_{C}() : bInline(false) {{}}\n"),
'4':q(I,'').replace(f"CallableInfo_{C} tInfo;\n            pHeld->GetInfo(&tInfo);","char aInfo[sizeof(CallableInfo_%s)];\n            CallableInfo_%s& tInfo = *(CallableInfo_%s*)aInfo;\n            pHeld->GetInfo(&tInfo);"%(C,C,C)),
'5':q(I,'').replace(f"            CallableInfo_{C} tInfo;\n",f"            union {{ CallableInfo_{C} tInfo; }};\n"),
}
# capture by a member that sets it
G['6']=t.replace(f'Capture_{v}(void* p) : pOwner(p) {{}}',f'Capture_{v}(void* p) {{ pOwner = p; }}')
G['7']=t.replace(f"    void* pOwner;                           // 0x00\n\n    Capture_{v}(void* p) : pOwner(p) {{}}",f"    Owner_{v}* pOwner;                // 0x00\n\n    Capture_{v}(Owner_{v}* p) : pOwner(p) {{}}\n    ~Capture_{v}() {{}}").replace('&tCapture.pOwner','(void* const*)&tCapture.pOwner')
for k_,x in G.items(): w(v,'g'+k_,x)
CB="        sub_000000014110C9E0((SmallObjectHolder*)this, &tCapture.pOwner);\n"
assert CB in t
MK=f"    template <class T>\n    __forceinline Function2_{v}(const T& tCapture)\n"
assert MK in t
def deep(n,byval):
    a='T tCapture' if byval else 'const T& tCapture'
    out=''
    for d in range(n):
        nx=CB if d==0 else f"        Set{d-1}(tCapture);\n" if byval==1 else f"        Set{d-1}(T(tCapture));\n"
        out+=f"    template <class T>\n    __forceinline void Set{d}({a})\n    {{\n{nx}    }}\n"
    return t.replace(CB,f"        Set{n-1}(tCapture);\n").replace(MK,out+MK)
for n in (1,2,3,4):
    w(v,f'h{n}0',deep(n,0)); w(v,f'h{n}1',deep(n,1))
def loc(n):
    x=deep(n,0); return x.replace(CB,"        const T tKept(tCapture);\n        sub_000000014110C9E0((SmallObjectHolder*)this, &tKept.pOwner);\n")
for n in (1,2,3,4): w(v,f'h{n}2',loc(n))
# all as a real Subscribe step, outer inline
k=t.index('// What the last callable keeps'); k2=t.index('// A callable whose destructor',k); cap=t[k:k2].replace('What the last callable keeps','What each callable keeps')
y=t[:k]+t[k2:]
y=y.replace('// The part of a held callable that',cap+'// The part of a held callable that',1)
def allc(arg,use,call):
    z=y.replace(f'''    Function_{v}(Impl*, Owner_{v}* pOwner)
    {{
        ::new (this) Impl(pOwner);''',f'''    __forceinline Function_{v}(Impl*, {arg})
    {{
        ::new (this) Impl({use});''').replace(f'''    Function2_{v}(Impl*, Owner_{v}* pOwner)
    {{
        ::new (this) Impl(pOwner);''',f'''    __forceinline Function2_{v}(Impl*, {arg})
    {{
        ::new (this) Impl({use});''')
    return z.replace('nullptr, this)',f'nullptr, {call})')
u=f'(Owner_{v}*)tCapture.pOwner'
w(v,'i0',allc(f'const Capture_{v}& tCapture',u,f'Capture_{v}(this)'))
w(v,'i1',allc(f'Capture_{v} tCapture',u,f'Capture_{v}(this)'))
z=allc(f'const Capture_{v}& tCapture','tCapture',f'Capture_{v}(this)').replace(f'(Owner_{v}* p) : Holder_{v}(p)',f'(const Capture_{v}& t) : Holder_{v}(t)').replace(f'    Holder_{v}(Owner_{v}* p) : pOwner(p) {{}}',f'    Holder_{v}(const Capture_{v}& t) : tCapture(t) {{}}').replace(f'    Owner_{v}* pOwner;                // 0x08',f'    Capture_{v} tCapture;                // 0x08')
w(v,'i2',z)
w(v,'i3',z.replace(f'const Capture_{v}& tCapture)',f'Capture_{v} tCapture)'))
GI=f"    virtual void GetInfo(CallableInfo_{C}* pInfo) const;"
OG=f"            CallableInfo_{C} tInfo;\n            pHeld->GetInfo(&tInfo);\n"
for nm,b in (('b2',t),('i2',z.replace(f'    {{}}','    {}')),('b0',open(f'{W}{v}/b0.cpp').read())):
    assert GI in b and OG in b
    r=b.replace(GI,f"    virtual CallableInfo_{C} GetInfo() const;")
    w(v,f'j{nm}0',r.replace(OG,f"            const CallableInfo_{C} tInfo = pHeld->GetInfo();\n"))
    w(v,f'j{nm}1',r.replace(OG,f"            const CallableInfo_{C}& tInfo = pHeld->GetInfo();\n"))
    w(v,f'j{nm}2',r.replace(OG,f"            const CallableInfo_{C} tInfo = pHeld->GetInfo();\n").replace(I,I+f"    CallableInfo_{C}(const CallableInfo_{C}& t) : nSize(t.nSize), nAlign(t.nAlign), bInline(t.bInline) {{}}\n"))
    w(v,f'j{nm}3',b.replace(I,I+f"    ~CallableInfo_{C}() {{}}\n"))
    w(v,f'j{nm}4',b.replace(IS,f"struct SizeAlign_{C}\n{{\n    unsigned long long nSize;               // 0x00\n    unsigned long long nAlign;              // 0x08\n\n    SizeAlign_{C}() {{}}\n}};\nstruct CallableInfo_{C} : SizeAlign_{C}\n{{\n").replace(I,'').replace(b[b.index('    unsigned long long nSize;               // 0x00',b.index(IS)):b.index('    bool bInline;  ')],'',1) if 0 else b)
CD=cap[cap.index('struct Capture_'):]
def capv(body,use): return t.replace(CD,body+'\n').replace('&tCapture.pOwner',use)
w(v,'k0',capv(f"struct Capture_{v}\n{{\n    void* apOwner[1];                       // 0x00\n\n    Capture_{v}(void* p) {{ apOwner[0] = p; }}\n}};\n",'tCapture.apOwner'))
w(v,'k1',capv(f"struct Capture_{v}\n{{\n    unsigned long long nOwner;                       // 0x00\n\n    Capture_{v}(void* p) : nOwner((unsigned long long)p) {{}}\n}};\n",'(void* const*)&tCapture.nOwner'))
w(v,'k2',capv(f"struct Capture_{v}\n{{\n    union {{ void* pOwner; char aData[8]; }};\n\n    Capture_{v}(void* p) : pOwner(p) {{}}\n}};\n",'&tCapture.pOwner'))
w(v,'k3',t.replace(f"    Function2_{v}() {{ tSlot.nValue = 1; }}\n",'').replace(f"        tSlot.nValue = 1;\n        sub_000000014110C9E0",f"        sub_000000014110C9E0").replace(f"    __forceinline Function2_{v}(const T& tCapture)\n",f"    __forceinline Function2_{v}(const T& tCapture) : tSlot()\n") if 0 else t)
# info first member order / as class with base
N0=t[t.index(IS):t.index('};\n',t.index(IS))+3]
w(v,'k4',t.replace(N0,f"struct CallableSize_{C}\n{{\n    unsigned long long nSize;               // 0x00\n    unsigned long long nAlign;              // 0x08\n}};\nstruct CallableInfo_{C} : CallableSize_{C}\n{{\n    bool bInline;                           // 0x10\n\n    CallableInfo_{C}() {{}}\n}};\n"))
w(v,'k5',t.replace(N0,f"struct CallableSize_{C}\n{{\n    unsigned long long nSize;               // 0x00\n    unsigned long long nAlign;              // 0x08\n\n    CallableSize_{C}() {{}}\n}};\nstruct CallableInfo_{C}\n{{\n    CallableSize_{C} tSize;\n    bool bInline;                           // 0x10\n}};\n").replace('tInfo.nSize','tInfo.tSize.nSize').replace('tInfo.nAlign','tInfo.tSize.nAlign'))
# function objects declared outside: all temps as one scope each through a lambda-like inline function
w(v,'k6',t.replace(f"const Function_{v}& tCallback)",f"Function_{v}&& tCallback)"))
