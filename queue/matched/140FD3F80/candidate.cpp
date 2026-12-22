#include <emmintrin.h>
#include <intrin.h>
extern int g_0000000141D38140;   // 0x0000000141D38140

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_141083170
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
struct SharedPtr_141083170
{
    Shared_141083170* p;

    __forceinline SharedPtr_141083170() : p(nullptr) {}
    __forceinline ~SharedPtr_141083170()
    {
        if (p)
            p->Release();
    }
};

// Characters that need not end in a zero.
struct TextView_141083170
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};

struct Symbol_141083170
{
    void* p00;                              // 0x00
    int n08;                                // 0x08

    __forceinline Symbol_141083170() : p00(nullptr), n08(0) {}
};

// A function's name as the linker of the scripts writes it, and the symbol that belongs to it.
struct Mangled_141083170
{
    char szText[0x100];                     // 0x000
    SharedPtr_141083170 pLong;                      // 0x100: instead of the array when that is too small
    Symbol_141083170 tSymbol;                       // 0x108

    __forceinline Mangled_141083170() {}
};
bool sub_00000001407E3D30(Mangled_141083170* pOut, const TextView_141083170* pScope, const TextView_141083170* pName);   // 0x00000001407E3D30

// The two pieces of code of a built-in function: one that takes its arguments from the script's streams and calls the other.
struct Binding_141083170
{
    void* pUnpack;                          // 0x00
    void* pFunction;                        // 0x08
    int nIndex;                             // 0x10

    __forceinline void Set(void* pNewUnpack, void* pNewFunction)
    {
        pUnpack = pNewUnpack;
        pFunction = pNewFunction;
        nIndex = g_0000000141D38140;
    }
};
struct Definition_141083170
{
    void* p00;                              // 0x00: not used here
    Binding_141083170 tBinding;                     // 0x08
};
struct Table_1407E7620;
extern Table_1407E7620* g_0000000141DE7250;   // 0x0000000141DE7250
char sub_00000001407E3B20(Table_1407E7620* pTable, const Symbol_141083170* pSymbol, const Binding_141083170* pBinding);   // 0x00000001407E3B20

struct Ctx;
typedef void (*Fn)(void* a, void* b, void* c, int d, void* e);
void sub_0000000140FD5520(Ctx* c, void* unused, Fn fn);   // 0x0000000140FD5520
struct Target_140FD5360;
void sub_0000000140FD52A0(void* pOwner, Target_140FD5360* pTarget, void* pFirst, int nX, void* pThird);   // 0x0000000140FD52A0
struct sub_0000000140FD54F0_Args;
typedef void (*sub_0000000140FD54F0_Callback)(void* pArg1, void* pArg2, void* pArg3, int nArg4, void* pArg5, void* pArg6);
void sub_0000000140FD54F0(const sub_0000000140FD54F0_Args* pArgs, void* pUnused, sub_0000000140FD54F0_Callback pfnCallback);   // 0x0000000140FD54F0
struct sub_0000000140FD5300_Src;
void* sub_0000000140FD5300(void* pA, sub_0000000140FD5300_Src* pSrc, void* pC, int nValue, void* pE, void* pF);   // 0x0000000140FD5300
struct sub_0000000140FC6F10_Args;
typedef long long (*sub_0000000140FC6F10_Callback)(void* pArg0, void* pArg1, void* pArg2, void* pArg3, int nArg4, int nArg5, void* pArg6);
long long sub_0000000140FC6F10(sub_0000000140FC6F10_Args* pArgs, void* pUnused, sub_0000000140FC6F10_Callback pfnCallback);   // 0x0000000140FC6F10
struct Target_140FD5360;
void sub_0000000140FD5360(void* pOwner, Target_140FD5360* pTarget, void* pFirst, void* pSecond, int nX, int nY, void* pThird);   // 0x0000000140FD5360
struct Args_140FD54B0;
typedef void* (*Handler_140FD54B0)(void*, void*, void*, void*, int, int, void*, void*);
void* sub_0000000140FD54B0(Args_140FD54B0* pArgs, void* pUnused, Handler_140FD54B0 pfnHandler);   // 0x0000000140FD54B0
struct Owner_140FD53B0;
void sub_0000000140FD53B0(void* pContext, Owner_140FD53B0* pOwner, void* pArg1, void* pArg2, int nFirst, int nSecond, void* pArg3, void* pArg4);   // 0x0000000140FD53B0

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 4 built-in functions. False when any could not be added.
// 0x0000000140FD3F80
bool sub_0000000140FD3F80()
{
    Definition_141083170 tDefinition;
    const TextView_141083170 tScope = { "samplerAudio", 12 };
    bool bLinked = true;
    tDefinition.tBinding.Set((void*)&sub_0000000140FD5520, (void*)&sub_0000000140FD52A0);
    bLinked &= Link(tScope, TextView_141083170{ "sample_float_int_SceneCtx", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140FD54F0, (void*)&sub_0000000140FD5300);
    bLinked &= Link(tScope, TextView_141083170{ "sample_float_int_SceneCtx_pCtxI", 31 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140FC6F10, (void*)&sub_0000000140FD5360);
    bLinked &= Link(tScope, TextView_141083170{ "sample_float_float_int_int_SceneCtx", 35 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140FD54B0, (void*)&sub_0000000140FD53B0);
    bLinked &= Link(tScope, TextView_141083170{ "sample_float_float_int_int_SceneCtx_pCtxI", 41 }, tDefinition.tBinding);
    return bLinked;
}
