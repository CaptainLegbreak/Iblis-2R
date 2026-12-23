import sys,re
_a=sys.argv; sys.argv=['x']
sys.path.insert(0,'/home/claude/v'); import famgen as G
from capstone import x86 as X
def S(a):
    o=G.off(a); b=G.img[o:o+400]; return b[:b.find(b'\0')].decode('latin1').replace('\\','\\\\')
def info(v):
    va=int(v,16); s=G.img[G.off(va):G.off(va)+G.F[va]]; reg={'rsi':0,'sil':0,'esi':0}; st={}; calls=[]; rips=[]; frame=0x100
    for i in G.md.disasm(s,va):
        op=i.operands
        if len(op)==2 and op[1].type==X.X86_OP_MEM and op[1].mem.base==X.X86_REG_RIP and i.mnemonic=='lea': reg[i.reg_name(op[0].reg)]=i.address+i.size+op[1].mem.disp
        if 'rip' in i.op_str:
            d=i.address+i.size+[p for p in op if p.type==3][0].mem.disp
            if d not in rips: rips.append(d)
        if i.mnemonic=='mov' and op[0].type==X.X86_OP_MEM and op[0].mem.base in (X.X86_REG_RSP,X.X86_REG_RBP) and not any(c==0x14156e12c for c in calls):
            off=op[0].mem.disp+(0x100 if op[0].mem.base==X.X86_REG_RBP else 0)
            if 0x60<=off<0x150: st[off]=op[1].imm if op[1].type==X.X86_OP_IMM else reg.get(i.reg_name(op[1].reg))
        if i.mnemonic=='call' and op[0].type==X.X86_OP_IMM: calls.append(op[0].imm)
    rows=[[st.get(0x60+0x28*k+o) for o in (0,8,0x10,0x18,0x20)] for k in range(6)]
    big=[r for r in rips if r>0x141E00000]
    ax=[r for r in rips if 0x1415A0000<r<0x1415F0000][0]
    return rows,big,ax,calls[6]
MAKERS={}
def gen(v,mode='spell'):
    rows,big,ax,mk=info(v); g,arr,obj=big[0],big[1],big[4]
    h='%016X'
    body=''.join('                { "%s", "%s", %d, %d, %s },\n'%(S(r[0]),S(r[1]),r[2] or 0,r[3] or 0,'true' if r[4] else 'false') for r in rows)
    M=h%mk
    t=f'''#include <new>
#include <initializer_list>
struct IAllocator_415AEB00;
struct AllocatorVtbl_{v}
{{
    void* pSlot0;                           // 0x00
    void* (*pfnAllocate)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // 0x08
}};
struct IAllocator_415AEB00
{{
    AllocatorVtbl_{v}* pVtbl;         // 0x00
}};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
#pragma function(memcpy)
__forceinline void* Allocate_{v}(unsigned long long nSize)
{{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, 16);
}}
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// What a name in one script has to look like.
struct Rules_{v}
{{
    const char* szScript;                   // 0x00
    const char* szLetters;                  // 0x08
    unsigned long long nMinimum;            // 0x10
    unsigned long long nMaximum;            // 0x18
    bool bUnk20;                            // 0x20
}};

struct RefCount_{v}
{{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
}};

// A shared pointer to the matcher made from a rule.
struct Matcher_{v}
{{
    void* pObject;                          // 0x00
    RefCount_{v}* pRefCount;          // 0x08

    Matcher_{v}() : pObject(nullptr), pRefCount(nullptr) {{}}
    Matcher_{v}(Matcher_{v}&& t);
    __forceinline ~Matcher_{v}() {{ Release(pRefCount); }}
    static __forceinline void Release(RefCount_{v}* pCount)
    {{
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {{
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }}
    }}
    __forceinline Matcher_{v}& operator=(Matcher_{v}&& t)
    {{
        pObject = t.pObject;
        RefCount_{v}* pOld = pRefCount;
        pRefCount = t.pRefCount;
        t.pObject = nullptr;
        t.pRefCount = nullptr;
        Release(pOld);
        return *this;
    }}
}};
Matcher_{v} sub_{M}(const Rules_{v}* pRules);   // 0x{M}

// The rules of all scripts, copied from a list.
struct RulesArray_{v}
{{
    Rules_{v}* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline RulesArray_{v}(std::initializer_list<Rules_{v}> tList) : pData(nullptr), nCount(0), nCapacity(0)
    {{
        const unsigned long long nNew = tList.size();
        pData = static_cast<Rules_{v}*>(Allocate_{v}(nNew * sizeof(Rules_{v})));
        nCapacity = nNew;
        memcpy(pData, tList.begin(), nNew * sizeof(Rules_{v}));
        nCount = nNew;
    }}
}};

struct SharedVector_1402A3A60;
void sub_00000001402A3A60(SharedVector_1402A3A60* pVector);   // 0x00000001402A3A60
void Array_140326280(void* pTo, const void* pFrom);   // 0x0000000140326280
void sub_0000000140327030(void* pTo, void* pFrom);   // 0x0000000140327030

struct MatcherArray_{v}
{{
    Matcher_{v}* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline explicit MatcherArray_{v}(unsigned long long nNew)
    {{
        Matcher_{v}* pNew = static_cast<Matcher_{v}*>(Allocate_{v}(nNew * sizeof(Matcher_{v})));
        for (Matcher_{v}* p = pNew, *pEnd = pNew + nNew; p != pEnd; ++p)
            new (p) Matcher_{v}();
        pData = pNew;
        nCount = nNew;
        nCapacity = nNew & 0x7FFFFFFFFFFFFFFF;
    }}
    __forceinline MatcherArray_{v}(const MatcherArray_{v}& t) {{ Array_140326280(this, &t); }}
    __forceinline ~MatcherArray_{v}() {{ sub_00000001402A3A60(reinterpret_cast<SharedVector_1402A3A60*>(this)); }}
}};

extern const void* const g_0000000141717548;   // 0x0000000141717548
extern const void* const g_0000000141732038;   // 0x0000000141732038
struct NameCheck_{v}
{{
    const void* pVtbl;                      // 0x00
    MatcherArray_{v} aMatchers;       // 0x08
}};
'''
    call=f'''    MatcherArray_{v} aMatchers(s_aRules.nCount);
    Matcher_{v}* pOut = aMatchers.pData;
    for (const Rules_{v}* pRules = s_aRules.pData, *pEnd = s_aRules.pData + s_aRules.nCount; pRules != pEnd; ++pRules, ++pOut)
    {{
        Matcher_{v} tNew = sub_{M}(pRules);
        *pOut = static_cast<Matcher_{v}&&>(tNew);
    }}
    {{
        MatcherArray_{v} aCopy(aMatchers);
        g_{h%obj}.pVtbl = &g_0000000141717548;
        sub_0000000140327030(&g_{h%obj}.aMatchers, &aCopy);
        g_{h%obj}.pVtbl = &g_0000000141732038;
    }}
    return &g_{h%obj};
'''
    pl=f'''extern NameCheck_{v} g_{h%obj};   // 0x{h%obj}

// 0x{h%int(v,16)}
NameCheck_{v}* sub_{h%int(v,16)}()
{{
'''
    if mode=='plain':
        t=t.replace(f'        nCount = nNew;\n    }}\n}};\n\nstruct SharedV',f'        nCount = nNew;\n    }}\n    ~RulesArray_{v}();\n}};\n\nstruct SharedV')
        return t+pl+f'    static RulesArray_{v} s_aRules = {{\n'+body.replace('                {','        {')+'    };\n'+call+'}\n'
    a='g_'+h%arr
    d=f'''
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC
namespace crt
{{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_{h%ax}();   // 0x{h%ax}
extern int g_{h%g};   // 0x{h%g}
extern RulesArray_{v} {a};   // 0x{h%arr}
'''
    gd=f'''    if (g_{h%g} > _Init_thread_epoch)
    {{
        _Init_thread_header(&g_{h%g});
        if (g_{h%g} == -1)
        {{
            new (&{a}) RulesArray_{v}({{
{body}            }});
            atexit(sub_{h%ax});
            crt::_Init_thread_footer(&g_{h%g});
        }}
    }}
'''
    return t+d+pl+gd+call.replace('s_aRules',a)+'}\n'
if __name__=='__main__':
    print(gen(_a[1],*_a[2:]))
