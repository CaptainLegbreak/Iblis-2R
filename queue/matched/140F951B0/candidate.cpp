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

    __forceinline void SetFunction(void* pNewFunction)
    {
        pFunction = pNewFunction;
        nIndex = g_0000000141C48F60;
    }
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

struct D2Args1405ADFD0Strc;
void sub_00000001405ADFD0(D2Args1405ADFD0Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x00000001405ADFD0
void sub_00000001405ADFD0(void*);   // 0x00000001405ADFD0
// iblis: differs the original has two script functions here, as two folded instances of a template would be; with one name the compiler merges the two addresses
struct List_140F95A80;
struct Stream_140F95A80;
void sub_0000000140F95A80(const List_140F95A80* pList, const Stream_140F95A80* pSecond, const Stream_140F95A80* pThird, void* pOut);   // 0x0000000140F95A80
void sub_0000000140F95B00();   // 0x0000000140F95B00
struct List_140F95C90;
struct Stream_140F95C90;
void sub_0000000140F95C90(const List_140F95C90* pList, const Stream_140F95C90* pSecond, const Stream_140F95C90* pThird, void* pOut);   // 0x0000000140F95C90
void sub_0000000140F95D10();   // 0x0000000140F95D10
struct sub_0000000140845720_Object;
void sub_0000000140845720(sub_0000000140845720_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x0000000140845720
void sub_0000000140F94AB0();   // 0x0000000140F94AB0
void sub_0000000140F941F0();   // 0x0000000140F941F0
struct Args_1405ADFF0;
typedef void (*Callback_1405ADFF0)(void* a, void* b, void* c, void* d, void* e);
void sub_00000001405ADFF0(Args_1405ADFF0* pArgs, void* pUnused, Callback_1405ADFF0 pfnCallback);   // 0x00000001405ADFF0
void sub_0000000140F941C0(void* a, void* b, void* c, void* d, void* e);   // 0x0000000140F941C0
struct Call_140845750;
typedef void (*Handler_140845750)(void* pContext, void* pCode, void* pData, void* pSize, void* pUser, void* pResult);
void sub_0000000140845750(Call_140845750* pCall, void* pUnused, Handler_140845750 pHandler);   // 0x0000000140845750
void sub_0000000140F93760(void*, void*, void*, void*, void*, void*);   // 0x0000000140F93760

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 8 built-in functions. False when any could not be added.
// 0x0000000140F951B0
bool sub_0000000140F951B0()
{
    Definition_140FFEEA0 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(D2Args1405ADFD0Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_00000001405ADFD0, (void*)&sub_0000000140F95A80);
    const bool bFirst = Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "rand_float_float_RandCtx", 24 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F95B00);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "rand_float2_float2_RandCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F95C90);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "rand_float3_float3_RandCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F95D10);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "rand_float4_float4_RandCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140845720, (void*)&sub_0000000140F94AB0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "vrand_RandCtx", 13 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F941F0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "vrand_float_float_RandCtx", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_00000001405ADFF0, (void*)&sub_0000000140F941C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "vrand_float_float_samplerCurve1_RandCtx", 39 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140845750, (void*)&sub_0000000140F93760);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "vrand_float_float_samplerCurve1_RandCtx_pCtxI", 45 }, tDefinition.tBinding);
    return bLinked;
}
