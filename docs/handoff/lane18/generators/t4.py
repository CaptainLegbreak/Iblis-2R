from atom import w,W
import itertools
v='140C39440'
s=open(f'{W}{v}/b01.cpp').read()
def rep(s,a,b):
    assert a in s,a
    return s.replace(a,b)
s=rep(s,"    unsigned int nCount;                    // 0x28\n",""); s=rep(s," nCount = 0; }"," }")
a=s.index(f"struct Map_{v}\n"); b=s.index("};",a)
G=s[a:b+3].replace(f"Map_{v}",f"Guarded_{v}").replace("    unsigned long long nBucketCount;        // 0x00","    unsigned int nCount;                    // 0x00\n    unsigned long long nBucketCount;        // 0x08").replace("ppBuckets;                        // 0x08","ppBuckets;                        // 0x10").replace("nSize;               // 0x10","nSize;               // 0x18").replace("// 0x18\n\n","// 0x20\n\n")
i=s.index("struct Maps_",b)
s=s[:i]+G+s[i:]
s=s.replace(f"    Map_{v} tMapA;                          // 0x60",f"    Guarded_{v} tMapA;                      // 0x58").replace(f"    Map_{v} tMapB;                          // 0xB0",f"    Guarded_{v} tMapB;                      // 0xA8")
C="{ nBucketCount = 8;"
j=s.index(C,s.index("struct Guarded_"))
VAR=[s[:j]+"{ nCount = 0; nBucketCount = 8;"+s[j+len(C):], s[:j]+": nCount(0) { nBucketCount = 8;"+s[j+len(C):]]
P=f"pMaps((p00 = g_00000001417BD570, new (16) Maps_{v}())) {{}}"
P=P if P in s else P.replace("()))","))")
assert P in s
TB=[P,f"pMaps((SetTable(), new (16) Maps_{v})) {{}}"]
for (i,m),(j,b) in itertools.product(enumerate(VAR),enumerate(TB)):
    t=m.replace(P,b)
    if j: t=t.replace("    void Subscribe();","    __forceinline void SetTable() { p00 = g_00000001417BD570; }\n    void Subscribe();").replace("extern const char g_00000001417BD570[];   // 0x00000001417BD570\n","").replace("extern const char g_00000001417BFE40[]","extern const char g_00000001417BD570[];   // 0x00000001417BD570\nextern const char g_00000001417BFE40[]")
    w(v,f'c{i}{j}',t)
# derived vtable via an intermediate class
t=VAR[0].replace(P,f"pMaps(new (16) Maps_{v}) {{}}")
t=t.replace(f"struct Object_{v} : Session_141125650   // 0x148",f"struct Table_{v} : Session_141125650\n{{\n    __forceinline Table_{v}(Source_141125650* pOwner) : Session_141125650(pOwner) {{ p00 = g_00000001417BD570; }}\n}};\nstruct Object_{v} : Table_{v}   // 0x148").replace(f"Object_{v}(Source_141125650* pOwner) : Session_141125650(pOwner)",f"Object_{v}(Source_141125650* pOwner) : Table_{v}(pOwner)")
w(v,'c20',t)
# real virtual
