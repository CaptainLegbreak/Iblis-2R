// iblis: std:c++17
#include <atomic>
extern int g_0000000141C48F60;   // 0x0000000141C48F60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140FFEEA0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08

    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct SharedPtr_140FFEEA0
{
    Shared_140FFEEA0* p;

    __forceinline SharedPtr_140FFEEA0() : p(nullptr) {}
    __forceinline ~SharedPtr_140FFEEA0()
    {
        if (p)
            p->Release();
    }
};

// Characters that need not end in a zero.
struct TextView_140FFEEA0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline TextView_140FFEEA0() : pText(nullptr), nLength(0) {}
    __forceinline TextView_140FFEEA0(const char* p, unsigned int n) : pText(p), nLength(n) {}
};

struct Symbol_140FFEEA0
{
    void* p00;                              // 0x00
    int n08;                                // 0x08

    __forceinline Symbol_140FFEEA0() : p00(nullptr), n08(0) {}
};

// A function's name as the linker of the scripts writes it, and the symbol that belongs to it.
struct Mangled_140FFEEA0
{
    char szText[0x100];                     // 0x000
    SharedPtr_140FFEEA0 pLong;                      // 0x100: instead of the array when that is too small
    Symbol_140FFEEA0 tSymbol;                       // 0x108

    __forceinline Mangled_140FFEEA0() {}
};
bool sub_0000000140772C10(Mangled_140FFEEA0* pOut, const TextView_140FFEEA0* pScope, const TextView_140FFEEA0* pName);   // 0x0000000140772C10

// The two pieces of code of a built-in function: one that takes its arguments from the script's streams and calls the other.
struct Binding_140FFEEA0
{
    void* pUnpack;                          // 0x00
    void* pFunction;                        // 0x08
    int nIndex;                             // 0x10

    __forceinline Binding_140FFEEA0() : pUnpack(nullptr), nIndex(-1) { pFunction = nullptr; }
    __forceinline void Set(void* pNewUnpack, void* pNewFunction)
    {
        pUnpack = pNewUnpack;
        pFunction = pNewFunction;
        nIndex = g_0000000141C48F60;
    }
};
struct Definition_140FFEEA0
{
    void* p00;                              // 0x00: not used here
    Binding_140FFEEA0 tBinding;                     // 0x08
};
struct Table_140776500;
extern Table_140776500* g_0000000141CF8038;   // 0x0000000141CF8038
char sub_0000000140772A00(Table_140776500* pTable, const Symbol_140FFEEA0* pSymbol, const Binding_140FFEEA0* pBinding);   // 0x0000000140772A00

struct Obj140845730;
void sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x0000000140845730
void sub_0000000140F3DFA0();   // 0x0000000140F3DFA0
struct sub_0000000140845720_Object;
void sub_0000000140845720(sub_0000000140845720_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x0000000140845720
void sub_0000000140845720(void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F3E530();   // 0x0000000140F3E530
void sub_0000000140F3E290();   // 0x0000000140F3E290
void sub_0000000140F3E5E0();   // 0x0000000140F3E5E0
struct sub_0000000140F42C40_Args;
typedef long long (*sub_0000000140F42C40_Callback)(void* pArg0, void* pArg1, void* pArg2, void* pArg3, int nArg4, int nArg5, void* pArg6);
long long sub_0000000140F42C40(sub_0000000140F42C40_Args* pArgs, void* pUnused, sub_0000000140F42C40_Callback pfnCallback);   // 0x0000000140F42C40
long long sub_0000000140F42C40(void*);   // 0x0000000140F42C40
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
long long sub_0000000140F42C40(const void*);   // 0x0000000140F42C40
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F3FEB0();   // 0x0000000140F3FEB0
struct Args_140F42C10;
typedef void (*Callback_140F42C10)(void* a, void* b, void* c, void* d, int e, int f);
void sub_0000000140F42C10(Args_140F42C10* pArgs, void* pUnused, Callback_140F42C10 pfnCallback);   // 0x0000000140F42C10
void sub_0000000140F42C10(void*);   // 0x0000000140F42C10
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F42C10(const void*);   // 0x0000000140F42C10
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F40300();   // 0x0000000140F40300
void sub_0000000140F3F8C0();   // 0x0000000140F3F8C0
void sub_0000000140F3FD10();   // 0x0000000140F3FD10
void sub_0000000140F404A0();   // 0x0000000140F404A0
void sub_0000000140F409B0();   // 0x0000000140F409B0
struct Args_FC6EA0;
typedef void* (*Call_FC6EA0)(void*, void*, void*, int, int, void*, void*);
void* sub_0000000140F42BD0(Args_FC6EA0* pArgs, void* pUnused, Call_FC6EA0 pfnCall);   // 0x0000000140F42BD0
void sub_0000000140F40B50();   // 0x0000000140F40B50
struct sub_0000000140F42BA0_Args;
typedef void (*sub_0000000140F42BA0_Fn)(void*, void*, void*, int, int, void*);
void sub_0000000140F42BA0(sub_0000000140F42BA0_Args* pArgs, void* pUnused, sub_0000000140F42BA0_Fn pfnCall);   // 0x0000000140F42BA0
void sub_0000000140F42BA0(void*);   // 0x0000000140F42BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F42BA0(const void*);   // 0x0000000140F42BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F42BA0(void*, void*);   // 0x0000000140F42BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F40F60();   // 0x0000000140F40F60
struct Record_0000000140F3E770;
void* sub_0000000140F3E770(const Record_0000000140F3E770* pThis, void* pContext, void* pName, int nA, int nB, void* pOut);   // 0x0000000140F3E770
struct Ctx;
typedef void (*Fn_140F42B70)(void* a, void* b, void* c, int d, int e);
void sub_0000000140F42B70(Ctx* c, void* unused, Fn_140F42B70 fn);   // 0x0000000140F42B70
void sub_0000000140F42B70(void*);   // 0x0000000140F42B70
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F42B70(const void*);   // 0x0000000140F42B70
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Record_0000000140F3E7D0;
void* sub_0000000140F3E7D0(const Record_0000000140F3E7D0* pThis, void* pContext, void* pName, int nA, int nB);   // 0x0000000140F3E7D0
struct Record_0000000140F3E6B0;
void* sub_0000000140F3E6B0(const Record_0000000140F3E6B0* pThis, void* pContext, void* pName, int nA, int nB, void* pOut);   // 0x0000000140F3E6B0
struct Record_0000000140F3E710;
void* sub_0000000140F3E710(const Record_0000000140F3E710* pThis, void* pContext, void* pName, int nA, int nB);   // 0x0000000140F3E710
void sub_0000000140F3E830();   // 0x0000000140F3E830
void sub_0000000140F3ECF0();   // 0x0000000140F3ECF0
struct sub_0000000140F42B40_Args;
typedef void (*sub_0000000140F42B40_Fn)(void*, void*, int, int, void*, void*);
void sub_0000000140F42B40(sub_0000000140F42B40_Args* pArgs, void* pUnused, sub_0000000140F42B40_Fn pfnCall);   // 0x0000000140F42B40
void sub_0000000140F3EE90();   // 0x0000000140F3EE90
typedef void (*Fn_140F42B10)(void* a, void* b, int c, int d, void* e);
void sub_0000000140F42B10(Ctx* c, void* unused, Fn_140F42B10 fn);   // 0x0000000140F42B10
void sub_0000000140F3F290();   // 0x0000000140F3F290


__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

__forceinline TextView_140FFEEA0 GetScope(unsigned int nTexture)
{
    if (nTexture == 0)
        return TextView_140FFEEA0("samplerTexture1", 15);
    return TextView_140FFEEA0("samplerTexture3", 15);
}

// Gives the compiler of the scripts the code of the functions that read a texture of one or four numbers. False when any could not be added.
// 0x0000000140F3A7E0
bool sub_0000000140F3A7E0()
{
    Binding_140FFEEA0 tBinding;
    bool bLinked = true;
    for (unsigned int nTexture = 0; nTexture < 4; ++nTexture)
    {
        if (nTexture != 0 && nTexture != 3)
            continue;
        const TextView_140FFEEA0 tScope = GetScope(nTexture);
        for (unsigned int nWay = 0; nWay < 2; ++nWay)
        {
            if (nWay)
                tBinding.Set((void*)&sub_0000000140845730, (void*)&sub_0000000140F3DFA0);
            else
                tBinding.Set((void*)(void (*)(sub_0000000140845720_Object*, void*, void (*)(void*, void*)))&sub_0000000140845720, (void*)&sub_0000000140F3E530);
            bLinked &= Link(tScope, nWay ? TextView_140FFEEA0("dimensions_pCtxI", 16) : TextView_140FFEEA0("dimensions", 10), tBinding);
            if (nWay)
                tBinding.Set((void*)&sub_0000000140845730, (void*)&sub_0000000140F3E290);
            else
                tBinding.Set((void*)(void (*)(sub_0000000140845720_Object*, void*, void (*)(void*, void*)))&sub_0000000140845720, (void*)&sub_0000000140F3E5E0);
            bLinked &= Link(tScope, nWay ? TextView_140FFEEA0("atlasRectCount_pCtxI", 20) : TextView_140FFEEA0("atlasRectCount", 14), tBinding);
            for (unsigned int nKind = 0; nKind < 2; ++nKind)
            {
                if (nKind)
                {
                    if (nTexture == 3 && nWay)
                        tBinding.Set((void*)(long long (*)(sub_0000000140F42C40_Args*, void*, sub_0000000140F42C40_Callback))&sub_0000000140F42C40, (void*)&sub_0000000140F3FEB0);
                    else
                    {
                        void* pFunction;
                        if (nTexture == 3)
                        {
                            tBinding.pUnpack = (void*)(void (*)(Args_140F42C10*, void*, Callback_140F42C10))&sub_0000000140F42C10;
                            pFunction = (void*)&sub_0000000140F40300;
                        }
                        else if (nWay)
                        {
                            tBinding.pUnpack = (void*)(long long (*)(void*))&sub_0000000140F42C40;
                            pFunction = (void*)&sub_0000000140F3F8C0;
                        }
                        else
                        {
                            tBinding.pUnpack = (void*)(void (*)(void*))&sub_0000000140F42C10;
                            pFunction = (void*)&sub_0000000140F3FD10;
                        }
                        tBinding.pFunction = pFunction;
                        tBinding.nIndex = g_0000000141C48F60;
                    }
                    bLinked &= Link(tScope, nWay ? TextView_140FFEEA0("sample_float_float2_int_int_pCtxI", 33) : TextView_140FFEEA0("sample_float_float2_int_int", 27), tBinding);
                    if (nWay)
                        tBinding.Set((void*)(long long (*)(const void*))&sub_0000000140F42C40, (void*)&sub_0000000140F404A0);
                    else
                        tBinding.Set((void*)(void (*)(const void*))&sub_0000000140F42C10, (void*)&sub_0000000140F409B0);
                    { const bool bNew = Link(tScope, nWay ? TextView_140FFEEA0("remapDensity_float_float2_int_int_pCtxI", 39) : TextView_140FFEEA0("remapDensity_float_float2_int_int", 33), tBinding); bLinked &= bNew; }
                    if (nWay)
                        tBinding.Set((void*)&sub_0000000140F42BD0, (void*)&sub_0000000140F40B50);
                    else
                        tBinding.Set((void*)(void (*)(sub_0000000140F42BA0_Args*, void*, sub_0000000140F42BA0_Fn))&sub_0000000140F42BA0, (void*)&sub_0000000140F40F60);
                    { const bool bOld = bLinked; bLinked = Link(tScope, nWay ? TextView_140FFEEA0("sampleDensity_float_int_int_RandCtx_pCtxI", 41) : TextView_140FFEEA0("sampleDensity_float_int_int_RandCtx", 35), tBinding); bLinked &= bOld; }
                }
                else
                {
                    if (nTexture == 3 && nWay)
                        tBinding.Set((void*)(void (*)(void*))&sub_0000000140F42BA0, (void*)&sub_0000000140F3E770);
                    else
                    {
                        void* pFunction;
                        if (nTexture == 3)
                        {
                            tBinding.pUnpack = (void*)(void (*)(Ctx*, void*, Fn_140F42B70))&sub_0000000140F42B70;
                            pFunction = (void*)&sub_0000000140F3E7D0;
                        }
                        else if (nWay)
                        {
                            tBinding.pUnpack = (void*)(void (*)(const void*))&sub_0000000140F42BA0;
                            pFunction = (void*)&sub_0000000140F3E6B0;
                        }
                        else
                        {
                            tBinding.pUnpack = (void*)(void (*)(void*))&sub_0000000140F42B70;
                            pFunction = (void*)&sub_0000000140F3E710;
                        }
                        tBinding.pFunction = pFunction;
                        tBinding.nIndex = g_0000000141C48F60;
                    }
                    bLinked &= Link(tScope, nWay ? TextView_140FFEEA0("sample_float2_int_int_pCtxI", 27) : TextView_140FFEEA0("sample_float2_int_int", 21), tBinding);
                    if (nWay)
                        tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140F42BA0, (void*)&sub_0000000140F3E830);
                    else
                        tBinding.Set((void*)(void (*)(const void*))&sub_0000000140F42B70, (void*)&sub_0000000140F3ECF0);
                    { const bool bNew = Link(tScope, nWay ? TextView_140FFEEA0("remapDensity_float2_int_int_pCtxI", 33) : TextView_140FFEEA0("remapDensity_float2_int_int", 27), tBinding); bLinked &= bNew; }
                    if (nWay)
                        tBinding.Set((void*)&sub_0000000140F42B40, (void*)&sub_0000000140F3EE90);
                    else
                        tBinding.Set((void*)&sub_0000000140F42B10, (void*)&sub_0000000140F3F290);
                    { const bool bOld = bLinked; bLinked = Link(tScope, nWay ? TextView_140FFEEA0("sampleDensity_int_int_RandCtx_pCtxI", 35) : TextView_140FFEEA0("sampleDensity_int_int_RandCtx", 29), tBinding); bLinked &= bOld; }
                }
            }
        }
    }
    return bLinked;
}
