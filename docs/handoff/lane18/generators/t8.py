from atom import w,W
import itertools
v='140C39250'; o='140C39440'
s=open(f'{W}{o}/e0.cpp').read().replace(o,v)
a=s.index(f"struct Maps_{v}"); b=s.index(f"struct Holder_{v}")
def body(sec,strg,tail,vec):
    return f'''{strg}
struct Entry_{v}
{{
    char a[0x20];
}};
struct EntryArray_{v}
{{
    Entry_{v}* pData;                       // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    Entry_{v} aBuffer[20];                  // 0x18

    EntryArray_{v}() {{ nSize = 0; pData = aBuffer; nCapacity = 0x8000000000000014; }}
}};
{sec}
struct Object_{v} : Session_141125650   // 0x458
{{
    virtual void Slot0() override;   // 0x0000000141123050
    Settings_{v} tSettings;                 // 0x28
    bool b70;                               // 0x70
    {vec[0]}
    EntryArray_{v} tEntries;                // 0x90
    Mutex_{v} tMutexA;                      // 0x328
    Guarded_{v} tMapA;                      // 0x350
    Mutex_{v} tMutexB;                      // 0x378
    Guarded_{v} tMapB;                      // 0x3A0
    Mutex_{v} tMutexC;                      // 0x3C8
    Guarded_{v} tMapC;                      // 0x3F0
    Mutex_{v} tMutexD;                      // 0x418
    Vector_1410F4210 tLast;                 // 0x440

    __forceinline Object_{v}(Source_141125650* pOwner) : Session_141125650(pOwner), b70(false){vec[1]} {{{tail}}}
}};
'''
ST=[f'''struct String_{v}
{{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_{v}() {{ {x} }}
}};''' for x in ("pData = aBuffer; nSize = 0; nCapacity = 0x800000000000000F; aBuffer[0] = 0;","pData = aBuffer; nCapacity = 0x800000000000000F; nSize = 0; aBuffer[0] = 0;","nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0;")]
SE=[f'''struct Settings_{v}
{{
    virtual void Slot0();   // 0x0000000141175440
    void* p08;                              // 0x08
    {f}
    String_{v} tName;                       // 0x20

    __forceinline Settings_{v}() {{ {g} }}
}};''' for f,g in (("unsigned int n10; unsigned int n14; unsigned int n18;","p08 = nullptr; n10 = 0; n14 = 0; n18 = 0;"),("unsigned int n10;\n    unsigned int a14[2];","p08 = nullptr; n10 = 0; a14[0] = 0; a14[1] = 0;"),("unsigned int n10;\n    unsigned int a14[2];","memset(&n10, 0, sizeof(n10)); memset(a14, 0, sizeof(a14));"))]
SE[2]=SE[2].replace("Settings_%s() {"%v,"Settings_%s() : p08(nullptr) {"%v)
SE.append(SE[1].replace(" { p08 = nullptr; n10 = 0; a14[0] = 0; a14[1] = 0; }"," : p08(nullptr), n10(0), a14() {}"))
VE=[("Vector_1410F4210 tValues;               // 0x78","")]
for (i,x),(j,y) in itertools.product(enumerate(ST),enumerate(SE)):
    t=s[:a]+body(y,x,"",VE[0])+s[b:]
    t=t.replace('struct Session_141125650\n','extern "C" void* memset(void*, int, unsigned long long);\nstruct Session_141125650\n',1); c=t.index(f"struct Map_{v}\n"); d=t.index("};",c); t=t[:c]+t[d+3:]
    w(v,f'a{i}{j}',t)
