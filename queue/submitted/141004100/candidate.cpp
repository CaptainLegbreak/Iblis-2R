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

    __forceinline void SetFunction(void* pNewFunction)
    {
        pFunction = pNewFunction;
        nIndex = g_0000000141D38140;
    }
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

struct sub_00000001408B6BA0_Object;
void sub_00000001408B6BA0(sub_00000001408B6BA0_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x00000001408B6BA0
void sub_00000001408B6BA0(void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BA0(const void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BA0(void*, void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BA0(const void*, void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Span_141003470;
struct Arg_141003470;
void sub_0000000141003470(Span_141003470* pDst, Arg_141003470* pArg);   // 0x0000000141003470
struct Output_1410033F0;
struct Source_1410033F0;
void sub_00000001410033F0(Output_1410033F0* pOut, Source_1410033F0* pSource);   // 0x00000001410033F0
struct Arg_141003240;
void sub_0000000141003240(void* pThis, Arg_141003240* pArg);   // 0x0000000141003240
struct Target_141003260;
struct Context_141003260;
void sub_0000000141003260(const Target_141003260* pThis, const Context_141003260* pContext);   // 0x0000000141003260
void sub_0000000141003AD0(void* pFirst, void* pSecond);   // 0x0000000141003AD0
void sub_0000000141003AF0(void* p1, void* p2);   // 0x0000000141003AF0
void sub_0000000141003B10(void* pArg1, void* pArg2);   // 0x0000000141003B10
void sub_0000000141003B50(void* pArg1, void* pArg2);   // 0x0000000141003B50
void sub_0000000141003B90(void* pArg1, void* pArg2);   // 0x0000000141003B90
void sub_00000001410058E0(void* pArg1, void* pArg2);   // 0x00000001410058E0
void sub_0000000141005940(void* pArg1, void* pArg2);   // 0x0000000141005940
void sub_00000001410059A0(void* pArg1, void* pArg2);   // 0x00000001410059A0
void sub_0000000141005A00(void* pArg1, void* pArg2);   // 0x0000000141005A00
void sub_0000000141005A60(void* pArg1, void* pArg2);   // 0x0000000141005A60
void sub_0000000141005AB0(void* pArg1, void* pArg2);   // 0x0000000141005AB0
void sub_0000000141003BD0();   // 0x0000000141003BD0
void sub_0000000141003EA0();   // 0x0000000141003EA0
struct Output_1410032E0;
struct Source_1410032E0;
void sub_00000001410032E0(Output_1410032E0* pOutput, const Source_1410032E0* pSource);   // 0x00000001410032E0
typedef float (*GetValueFn)(void* pContext);
void sub_0000000141005B00(void** ppContext, void* pUnused, GetValueFn pfnGetValue, float* pResult);   // 0x0000000141005B00
void sub_00000001410033B0();   // 0x00000001410033B0
void sub_00000001410033E0();   // 0x00000001410033E0
struct Span_141004060;
struct Arg_141004060;
void sub_0000000141004060(Span_141004060* pDst, Arg_141004060* pArg);   // 0x0000000141004060

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 21 built-in functions. False when any could not be added.
// 0x0000000141004100
bool sub_0000000141004100()
{
    Definition_141083170 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(sub_00000001408B6BA0_Object*, void*, void (*)(void*, void*)))&sub_00000001408B6BA0, (void*)&sub_0000000141003470);
    const bool bFirst = Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.isRenderingEnabled_pCtxI", 31 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410033F0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.isRunning_pCtxI", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001408B6BA0, (void*)&sub_0000000141003240);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.age_pCtxI", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141003260);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.timeScale_pCtxI", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_00000001408B6BA0, (void*)&sub_0000000141003AD0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.position_pCtxI", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141003AF0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.velocity_pCtxI", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141003B10);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.axisSide_pCtxI", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141003B50);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.axisVertical_pCtxI", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141003B90);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.axisDepth_pCtxI", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410058E0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.axisLeft_pCtxI", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141005940);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.axisRight_pCtxI", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410059A0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.axisDown_pCtxI", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141005A00);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.axisUp_pCtxI", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141005A60);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.axisBackward_pCtxI", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141005AB0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.axisForward_pCtxI", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001408B6BA0, (void*)&sub_0000000141003BD0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.orientation_pCtxI", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_00000001408B6BA0, (void*)&sub_0000000141003EA0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.scale_pCtxI", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001408B6BA0, (void*)&sub_00000001410032E0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.lodBias_pCtxI", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000141005B00, (void*)&sub_00000001410033B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.lodBiasMin_pCtxI", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410033E0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.lodBiasMax_pCtxI", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001408B6BA0, (void*)&sub_0000000141004060);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "effect.isTeleporting_pCtxI", 26 }, tDefinition.tBinding);
    return bLinked;
}
