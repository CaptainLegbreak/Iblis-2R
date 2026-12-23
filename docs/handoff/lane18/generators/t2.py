from atom import w,W
s=open(f'{W}14010CF60/fin.cpp').read()
AL=s[:s.index('extern char g_0000000141A87F18')]+s[s.index('// The default allocator, which'):s.index('inline void* operator new')]
import sys
AL=AL.replace("// The inlined operator delete: installs","// Installs")
def mk(v,size,rest,vt,extra,mode):
    return AL+f'''inline void* operator new(unsigned long long nSize, int nAlignment) noexcept {{ return GetAllocator()->Alloc(nSize, nAlignment); }}

extern const char g_00000001417BFE40[];   // 0x00000001417BFE40
{extra}

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct Source_141125650;
struct Element_1410F41A0;
struct Vector_1410F4210
{{
    Element_1410F41A0* pFirst;              // 0x00
    Element_1410F41A0* pLast;               // 0x08
    Element_1410F41A0* pEnd;                // 0x10

    Vector_1410F4210() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {{}}
}};
// The base: subscribes to the events of its owner when it is made.
struct Session_141125650
{{
    const void* p00;                        // 0x00
    Source_141125650* pOwner;               // 0x08
    Vector_1410F4210 tRemovers;             // 0x10

    __forceinline Session_141125650(Source_141125650* owner) : p00(g_00000001417BFE40), pOwner(owner) {{ Subscribe(); }}
    void Subscribe();   // 0x0000000141125650
}};
struct Mutex_{v}
{{
    char aSection[0x28];                    // 0x00
    unsigned int nCount;                    // 0x28

    Mutex_{v}() {{ InitializeCriticalSection((_RTL_CRITICAL_SECTION*)aSection); nCount = 0; }}
}};
struct Map_{v}
{{
    unsigned long long nBucketCount;        // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Map_{v}() : nBucketCount(8), ppBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f) {{}}
}};
{rest}
struct Holder_{v}
{{
    Object_{v}* p;

    explicit Holder_{v}(Object_{v}* pObject) : p(pObject) {{}}
}};
'''
v='140C39440'
for n,(pay,ctor) in enumerate((("Payload_X() : nValue(1) { p08 = p10 = p18 = p20 = nullptr; }",0),("Payload_X() { p08 = nullptr; p10 = nullptr; p18 = nullptr; p20 = nullptr; nValue = 1; }",0),("Payload_X() { memset(&p08, 0, 0x20); nValue = 1; }",0))):
    rest=f'''struct Maps_{v}
{{
    Map_{v} tFirst;                         // 0x00
    Map_{v} tSecond;                        // 0x20
}};
extern "C" void* memset(void*, int, unsigned long long);
struct Payload_{v}
{{
    unsigned long long nValue;              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20

    {pay.replace("X",v)}
}};
struct Object_{v} : Session_141125650   // 0x148
{{
    Maps_{v}* pMaps;                        // 0x28
    Mutex_{v} tMutexA;                      // 0x30
    Map_{v} tMapA;                          // 0x60
    Mutex_{v} tMutexB;                      // 0x80
    Map_{v} tMapB;                          // 0xB0
    char aSection[0x28];                    // 0xD0
    Payload_{v} tFirst;                     // 0xF8
    Payload_{v} tSecond;                    // 0x120

    __forceinline Object_{v}(Source_141125650* pOwner) : Session_141125650(pOwner), INIT
}};'''
    a=mk(v,0x148,rest,0,"extern const char g_00000001417BD570[];   // 0x00000001417BD570\n",0)
    a+=f'''
// Makes the object for the owner and hands it over.
// 0x000000014{v[2:]}
Holder_{v}* sub_000000014{v[2:]}(Holder_{v}* pResult, Source_141125650* pOwner)
{{
    BODY
    return pResult;
}}
'''
    B=[f"pResult->p = new (16) Object_{v}(pOwner);",f"new (pResult) Holder_{v}(new (16) Object_{v}(pOwner));"]
    I=[("aSectionInit","")]
    t=a.replace("char aSection[0x28];                    // 0xD0","struct Section { char a[0x28]; Section() { InitializeCriticalSection((_RTL_CRITICAL_SECTION*)a); } } tSection;   // 0xD0")
    t=t.replace("INIT",f"pMaps((p00 = g_00000001417BD570, new (16) Maps_{v}())) {{}}")
    w(v,f'a{n}',t.replace("BODY",B[0]))
