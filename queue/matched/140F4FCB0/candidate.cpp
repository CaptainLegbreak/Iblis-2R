#include <emmintrin.h>
#include <intrin.h>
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
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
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

struct Ctx;
typedef void (*Fn)(void* a, void* b, void* c, int d, void* e);
void sub_0000000140F51250(Ctx* c, void* unused, Fn fn);   // 0x0000000140F51250
struct Target_140F51090;
void sub_0000000140F50FD0(void* pOwner, Target_140F51090* pTarget, void* pFirst, int nX, void* pThird);   // 0x0000000140F50FD0
struct sub_0000000140F51220_Args;
typedef void (*sub_0000000140F51220_Callback)(void* pArg1, void* pArg2, void* pArg3, int nArg4, void* pArg5, void* pArg6);
void sub_0000000140F51220(const sub_0000000140F51220_Args* pArgs, void* pUnused, sub_0000000140F51220_Callback pfnCallback);   // 0x0000000140F51220
struct sub_0000000140F51030_Src;
void* sub_0000000140F51030(void* pA, sub_0000000140F51030_Src* pSrc, void* pC, int nValue, void* pE, void* pF);   // 0x0000000140F51030
struct sub_0000000140F42C40_Args;
typedef long long (*sub_0000000140F42C40_Callback)(void* pArg0, void* pArg1, void* pArg2, void* pArg3, int nArg4, int nArg5, void* pArg6);
long long sub_0000000140F42C40(sub_0000000140F42C40_Args* pArgs, void* pUnused, sub_0000000140F42C40_Callback pfnCallback);   // 0x0000000140F42C40
struct Target_140F51090;
void sub_0000000140F51090(void* pOwner, Target_140F51090* pTarget, void* pFirst, void* pSecond, int nX, int nY, void* pThird);   // 0x0000000140F51090
struct Args_140F511E0;
typedef void* (*Handler_140F511E0)(void*, void*, void*, void*, int, int, void*, void*);
void* sub_0000000140F511E0(Args_140F511E0* pArgs, void* pUnused, Handler_140F511E0 pfnHandler);   // 0x0000000140F511E0
struct Owner_140F510E0;
void sub_0000000140F510E0(void* pContext, Owner_140F510E0* pOwner, void* pArg1, void* pArg2, int nFirst, int nSecond, void* pArg3, void* pArg4);   // 0x0000000140F510E0

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 4 built-in functions. False when any could not be added.
// 0x0000000140F4FCB0
bool sub_0000000140F4FCB0()
{
    Definition_140FFEEA0 tDefinition;
    const TextView_140FFEEA0 tScope = { "samplerAudio", 12 };
    bool bLinked = true;
    tDefinition.tBinding.Set((void*)&sub_0000000140F51250, (void*)&sub_0000000140F50FD0);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "sample_float_int_SceneCtx", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140F51220, (void*)&sub_0000000140F51030);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "sample_float_int_SceneCtx_pCtxI", 31 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140F42C40, (void*)&sub_0000000140F51090);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "sample_float_float_int_int_SceneCtx", 35 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140F511E0, (void*)&sub_0000000140F510E0);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "sample_float_float_int_int_SceneCtx_pCtxI", 41 }, tDefinition.tBinding);
    return bLinked;
}
