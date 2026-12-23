from cb6 import *
G=s[s.index('// Installs the default allocator on first use.'):s.index('struct UIntHashNode')]
D="static void* operator new(unsigned long long nSize) noexcept { "+al+" }"
GV=[G,
'''inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}
''','''inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
        g_pAllocator = reinterpret_cast<IAllocator*>(::new (&g_DefaultAllocator) DefaultAllocator);
    return g_pAllocator;
}
''']
P="__forceinline void* AllocFrom(IAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign)\n{\n    %s\n}\n"
F=[None,"return pAllocator->Allocate(nSize, nAlign);",
"auto* pVtbl = *(void* (***)(IAllocator*, unsigned long long, unsigned long long))pAllocator; auto pfnAlloc = pVtbl[1]; return pfnAlloc(pAllocator, nSize, nAlign);",
"auto pfnAlloc = (*(void* (***)(IAllocator*, unsigned long long, unsigned long long))pAllocator)[1]; void* p = pfnAlloc(pAllocator, nSize, nAlign); return p;"]
C=["return AllocFrom(GetAllocator(), nSize, 0x10);","IAllocator* pAllocator = GetAllocator(); void* pMemory = AllocFrom(pAllocator, nSize, 0x10); return pMemory;"]
n=0
for g in GV:
    for f in F:
        for c in ([None] if f is None else C):
            t=s
            g2=g
            if 'DefaultAllocator);\n' in g and '::new' in g: t=t.replace("    const void* pVtbl;\n};\nextern const char g_0000000141788AB8[];   // 0x0000000141788AB8\n","    const void* pVtbl;\n\n    DefaultAllocator() : pVtbl(g_0000000141788AB8) {}\n};\n").replace("struct DefaultAllocator\n","extern const char g_0000000141788AB8[];   // 0x0000000141788AB8\nstruct DefaultAllocator\n")
            t=t.replace(G,g2+("" if f is None else P%f)+"\n")
            if c: t=rep(t,al,c)
            w(v,f'd{n:02d}',t); n+=1
            # no operator new: explicit
            if f is not None:
                t2=rep(t,"static void* operator new(unsigned long long nSize) noexcept { "+c+" }","")
                t2=rep(t2,B,f'''        if (Target_1410F8740* pTarget = pChannel->GetTarget())
        {{
            Handler_{v}* pHandler = (Handler_{v}*)AllocFrom(GetAllocator(), sizeof(Handler_{v}), 0x10);
            if (pHandler)
                ::new (pHandler) Handler_{v}(pVtbl, nService, nMethod, tCallback);
            sub_000000014114D8B0(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, pTarget, pHandler);
        }}
''')
                w(v,f'd{n:02d}',t2); n+=1
