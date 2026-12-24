from atom import w,W
s=open(f'{W}1400EDBA0/fin.cpp').read()
AL=s[:s.index('extern char g_0000000141998D18')]+s[s.index('// The default allocator, which'):s.index('inline void* operator new')]
import sys
AL=AL.replace("// The inlined operator delete: installs","// Installs")
def mk(v,size,rest,vt,extra,mode):
    return AL+f'''inline void* operator new(unsigned long long nSize, int nAlignment) noexcept {{ return GetAllocator()->Alloc(nSize, nAlignment); }}

extern const char g_00000001416D2860[];   // 0x00000001416D2860
{extra}

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct Source_1410A0F20;
struct Element_14106FEC0;
struct Vector_14106FF30
{{
    Element_14106FEC0* pFirst;              // 0x00
    Element_14106FEC0* pLast;               // 0x08
    Element_14106FEC0* pEnd;                // 0x10

    Vector_14106FF30() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {{}}
}};
// The base: subscribes to the events of its owner when it is made.
struct Session_1410A0F20
{{
    const void* p00;                        // 0x00
    Source_1410A0F20* pOwner;               // 0x08
    Vector_14106FF30 tRemovers;             // 0x10

    __forceinline Session_1410A0F20(Source_1410A0F20* owner) : p00(g_00000001416D2860), pOwner(owner) {{ Subscribe(); }}
    void Subscribe();   // 0x00000001410A0F20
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
v='140BBE410'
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
struct Object_{v} : Session_1410A0F20   // 0x148
{{
    Maps_{v}* pMaps;                        // 0x28
    Mutex_{v} tMutexA;                      // 0x30
    Map_{v} tMapA;                          // 0x60
    Mutex_{v} tMutexB;                      // 0x80
    Map_{v} tMapB;                          // 0xB0
    char aSection[0x28];                    // 0xD0
    Payload_{v} tFirst;                     // 0xF8
    Payload_{v} tSecond;                    // 0x120

    __forceinline Object_{v}(Source_1410A0F20* pOwner) : Session_1410A0F20(pOwner), INIT
}};'''
    a=mk(v,0x148,rest,0,"extern const char g_00000001416CFF90[];   // 0x00000001416CFF90\n",0)
    a+=f'''
// Makes the object for the owner and hands it over.
// 0x000000014{v[2:]}
Holder_{v}* sub_000000014{v[2:]}(Holder_{v}* pResult, Source_1410A0F20* pOwner)
{{
    BODY
    return pResult;
}}
'''
    B=[f"pResult->p = new (16) Object_{v}(pOwner);",f"new (pResult) Holder_{v}(new (16) Object_{v}(pOwner));"]
    I=[("aSectionInit","")]
    t=a.replace("char aSection[0x28];                    // 0xD0","struct Section { char a[0x28]; Section() { InitializeCriticalSection((_RTL_CRITICAL_SECTION*)a); } } tSection;   // 0xD0")
    t=t.replace("INIT",f"pMaps((p00 = g_00000001416CFF90, new (16) Maps_{v}())) {{}}")
    w(v,f'a{n}',t.replace("BODY",B[0]))
