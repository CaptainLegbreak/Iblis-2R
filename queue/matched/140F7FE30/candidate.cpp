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

struct sub_0000000140845720_Object;
void sub_0000000140845720(sub_0000000140845720_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x0000000140845720
void sub_0000000140845720(void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845720(const void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845720(void*, void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845720(const void*, void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Span_140F7F1A0;
struct Arg_140F7F1A0;
void sub_0000000140F7F1A0(Span_140F7F1A0* pDst, Arg_140F7F1A0* pArg);   // 0x0000000140F7F1A0
struct Output_140F7F120;
struct Source_140F7F120;
void sub_0000000140F7F120(Output_140F7F120* pOut, Source_140F7F120* pSource);   // 0x0000000140F7F120
struct Arg_140F7EF70;
void sub_0000000140F7EF70(void* pThis, Arg_140F7EF70* pArg);   // 0x0000000140F7EF70
struct Target_140F7EF90;
struct Context_140F7EF90;
void sub_0000000140F7EF90(const Target_140F7EF90* pThis, const Context_140F7EF90* pContext);   // 0x0000000140F7EF90
void sub_0000000140F7F800(void* pFirst, void* pSecond);   // 0x0000000140F7F800
void sub_0000000140F7F820(void* p1, void* p2);   // 0x0000000140F7F820
void sub_0000000140F7F840(void* pArg1, void* pArg2);   // 0x0000000140F7F840
void sub_0000000140F7F880(void* pArg1, void* pArg2);   // 0x0000000140F7F880
void sub_0000000140F7F8C0(void* pArg1, void* pArg2);   // 0x0000000140F7F8C0
void sub_0000000140F81610(void* pArg1, void* pArg2);   // 0x0000000140F81610
void sub_0000000140F81670(void* pArg1, void* pArg2);   // 0x0000000140F81670
void sub_0000000140F816D0(void* pArg1, void* pArg2);   // 0x0000000140F816D0
void sub_0000000140F81730(void* pArg1, void* pArg2);   // 0x0000000140F81730
void sub_0000000140F81790(void* pArg1, void* pArg2);   // 0x0000000140F81790
void sub_0000000140F817E0(void* pArg1, void* pArg2);   // 0x0000000140F817E0
void sub_0000000140F7F900();   // 0x0000000140F7F900
void sub_0000000140F7FBD0();   // 0x0000000140F7FBD0
struct Output_140F7F010;
struct Source_140F7F010;
void sub_0000000140F7F010(Output_140F7F010* pOutput, const Source_140F7F010* pSource);   // 0x0000000140F7F010
typedef float (*GetValueFn)(void* pContext);
void sub_0000000140F81830(void** ppContext, void* pUnused, GetValueFn pfnGetValue, float* pResult);   // 0x0000000140F81830
void sub_0000000140F7F0E0();   // 0x0000000140F7F0E0
void sub_0000000140F7F110();   // 0x0000000140F7F110
struct Span_140F7FD90;
struct Arg_140F7FD90;
void sub_0000000140F7FD90(Span_140F7FD90* pDst, Arg_140F7FD90* pArg);   // 0x0000000140F7FD90

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 21 built-in functions. False when any could not be added.
// 0x0000000140F7FE30
bool sub_0000000140F7FE30()
{
    Definition_140FFEEA0 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(sub_0000000140845720_Object*, void*, void (*)(void*, void*)))&sub_0000000140845720, (void*)&sub_0000000140F7F1A0);
    const bool bFirst = Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.isRenderingEnabled_pCtxI", 31 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F7F120);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.isRunning_pCtxI", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140845720, (void*)&sub_0000000140F7EF70);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.age_pCtxI", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F7EF90);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.timeScale_pCtxI", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140845720, (void*)&sub_0000000140F7F800);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.position_pCtxI", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F7F820);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.velocity_pCtxI", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F7F840);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.axisSide_pCtxI", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F7F880);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.axisVertical_pCtxI", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F7F8C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.axisDepth_pCtxI", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F81610);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.axisLeft_pCtxI", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F81670);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.axisRight_pCtxI", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F816D0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.axisDown_pCtxI", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F81730);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.axisUp_pCtxI", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F81790);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.axisBackward_pCtxI", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F817E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.axisForward_pCtxI", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140845720, (void*)&sub_0000000140F7F900);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.orientation_pCtxI", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140845720, (void*)&sub_0000000140F7FBD0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.scale_pCtxI", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140845720, (void*)&sub_0000000140F7F010);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.lodBias_pCtxI", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140F81830, (void*)&sub_0000000140F7F0E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.lodBiasMin_pCtxI", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F7F110);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.lodBiasMax_pCtxI", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140845720, (void*)&sub_0000000140F7FD90);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "effect.isTeleporting_pCtxI", 26 }, tDefinition.tBinding);
    return bLinked;
}
