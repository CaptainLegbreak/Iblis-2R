from atom import w,W
import itertools
v='140C39440'
s=open(f'{W}{v}/c20.cpp').read()
def rep(s,a,b):
    assert a in s,a
    return s.replace(a,b)
G=s[s.index("inline IAllocator* GetAllocator()"):s.index("inline void* operator new")]
GV=[G,'''inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}
''']
SV=[s,rep(s,"    void Subscribe();","    __declspec(noalias) void Subscribe();"),
 rep(s,"{ p00 = g_00000001417BD570; }","{ *(const char**)this = g_00000001417BD570; }"),
 rep(rep(s,"const void* p00;","const char* p00;"),"p00(g_0","p00(g_0"),
 rep(rep(s,"const void* p00; ","void* const* p00; "),"extern const char g_00000001417B","extern void* const g_00000001417B"),
 rep(s,f"pMaps(new (16) Maps_{v}) {{}}",f"pMaps(MakeMaps()) {{}}\n    static Maps_{v}* MakeMaps() {{ return new (16) Maps_{v}; }}"),
 rep(s,f"pMaps(new (16) Maps_{v}) {{}}","{ pMaps = new (16) Maps_%s; }"%v),
 rep(s,f": Table_{v}(pOwner), pMaps(new (16) Maps_{v}) {{}}",f": Table_{v}(pOwner), pMaps(new (16) Maps_{v}) {{}}").replace("{ p00 = g_00000001417BD570; }","{ SetTable(g_00000001417BD570); }").replace("    void Subscribe();","    void SetTable(const void* p) { p00 = p; }\n    void Subscribe();")]
for (i,g),(j,t) in itertools.product(enumerate(GV),enumerate(SV)):
    w(v,f'd{i}{j}',t.replace(G,g))
