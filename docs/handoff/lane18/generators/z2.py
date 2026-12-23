from atom import w,W
import itertools
def rep(s,a,b,k=1):
    assert a in s,a[:80]
    return s.replace(a,b)
v='140979FE0'; s=open(f'{W}{v}/a0.cpp').read()
t=rep(s,f"extern IMemory_{v} g_0000000141D0CEA0;","extern char g_0000000141D0CEA0[];"); t=rep(t,"g_0000000141D0CEA0.Free(pMemory)",f"reinterpret_cast<IMemory_{v}*>(g_0000000141D0CEA0)->Free(pMemory)")
w(v,'b0',t)
v='14053D810'; s=open(f'{W}{v}/a0.cpp').read(); I=f"Item_{v}"
A=f"p00(tOther.p00), t08(static_cast<Body_{v}&&>(tOther.t08)) {{}}"; assert A in s
CR=f"new (pTo) {I}(static_cast<{I}&&>(*p));"; assert CR in s
H=f"{I}({I}&& tOther) : {A}"
CT=[H,f"{I}({I}&& tFrom) : p00(tFrom.p00), t08(static_cast<Body_{v}&&>(tFrom.t08)) {{}}",
 f"struct Key {{ void* p; Key(Key&& t) : p(t.p) {{}} }};\n    {I}({I}&& tOther) : p00(static_cast<Key&&>(tOther.p00)), t08(static_cast<Body_{v}&&>(tOther.t08)) {{}}",
 f"{I}({I}&& tOther) = default;"]
CV=[CR,f"{I}& tFrom = *p;\n            new (pTo) {I}(static_cast<{I}&&>(tFrom));",f"Construct(pTo, *p);",f"Construct2(*p, pTo);"]
HH=f"    static __forceinline void Construct({I}* const& pTo, {I}& tFrom) {{ new (pTo) {I}(static_cast<{I}&&>(tFrom)); }}\n    static __forceinline void Construct2({I}& tFrom, {I}* pTo) {{ new (pTo) {I}(static_cast<{I}&&>(tFrom)); }}\n"
L=f"        CopyRange(l_pWhere, pData + nOld, pAfter);"; assert L in s
LV=[L,f"        {I}* const pAfter1 = pAfter;\n        CopyRange(l_pWhere, pData + nOld, pAfter1);",f"        CopyRange(l_pWhere, pData + nOld, pFirst + nCount);",f"        for ({I} *p = l_pWhere, *pEnd = pData + nOld, *pTo = pAfter; p != pEnd; ++p, ++pTo)\n            new (pTo) {I}(static_cast<{I}&&>(*p));",
f"        for ({I} *pTo = pAfter, *p = l_pWhere, *pEnd = pData + nOld; p != pEnd; ++pTo, ++p)\n            new (pTo) {I}(static_cast<{I}&&>(*p));"]
n=0
for c,x,l in itertools.product(CT,CV,LV):
    t=rep(rep(s,H,c),L,l)
    if x!=CR:
        t=t.replace("            "+CR,"        {\n            "+x+"\n        }",1) if x==CV[1] else t.replace(CR,x,1)
        t=t.replace("    static __forceinline void DestroyRange",HH+"    static __forceinline void DestroyRange",1)
    if c==CT[2]: t=t.replace("    void* p00;                              // 0x00\n    Body","    struct Key { void* p; Key(Key&& t) : p(t.p) {} };\n    Key p00;                                // 0x00\n    Body").replace("struct Key { void* p; Key(Key&& t) : p(t.p) {} };\n    Item","Item")
    w(v,f'c{n:02d}',t); n+=1
