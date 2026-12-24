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

struct D2Args140F88C20Strc;
typedef void (*PFN140F88C20)(void* p1, void* p2, int n3, void* p4);
void sub_0000000140F88C20(D2Args140F88C20Strc* pArgs, void* pUnused, PFN140F88C20 pfn);   // 0x0000000140F88C20
void sub_0000000140F88C20(void*);   // 0x0000000140F88C20
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F84810(void*, void*, unsigned int);   // 0x0000000140F84810
void sub_0000000140F852A0();   // 0x0000000140F852A0
void sub_0000000140F855D0(void* p1, void* p2, unsigned int nFlags);   // 0x0000000140F855D0
void sub_0000000140F855E0();   // 0x0000000140F855E0

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 28 built-in functions. False when any could not be added.
// 0x0000000140F858F0
bool sub_0000000140F858F0()
{
    Definition_140FFEEA0 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(D2Args140F88C20Strc*, void*, PFN140F88C20))&sub_0000000140F88C20, (void*)&sub_0000000140F84810);
    const bool bFirst = Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_l2l_f_masked_float3_int_pCtxS", 35 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_l2w_f_masked_float3_int_pCtxS", 35 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_w2l_f_masked_float3_int_pCtxS", 35 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_w2w_f_masked_float3_int_pCtxS", 35 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_l2l_d_masked_float3_int_pCtxS", 35 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_l2w_d_masked_float3_int_pCtxS", 35 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_w2l_d_masked_float3_int_pCtxS", 35 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_w2w_d_masked_float3_int_pCtxS", 35 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F852A0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdt_l2l_f_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdt_l2w_f_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdt_w2l_f_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdt_w2w_f_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdt_l2l_d_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdt_l2w_d_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdt_w2l_d_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdt_w2w_d_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F855D0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdx_l2l_f_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdx_l2w_f_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdx_w2l_f_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdx_w2w_f_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdx_l2l_d_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdx_l2w_d_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdx_w2l_d_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dxformdx_w2w_d_masked_float3_int_pCtxS", 38 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140F88C20, (void*)&sub_0000000140F855E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_l2l_d_masked_orientation_int_pCtxS", 40 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_l2w_d_masked_orientation_int_pCtxS", 40 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_w2l_d_masked_orientation_int_pCtxS", 40 }, tDefinition.tBinding);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "xform_w2w_d_masked_orientation_int_pCtxS", 40 }, tDefinition.tBinding);
    return bLinked;
}
