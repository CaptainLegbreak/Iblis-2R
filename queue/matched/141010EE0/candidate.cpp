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

struct D2Args14061D930Strc;
void sub_000000014061D930(D2Args14061D930Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x000000014061D930
void sub_000000014061D930(void*);   // 0x000000014061D930
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014100DB40();   // 0x000000014100DB40
struct Obj1408B6BB0;
void sub_00000001408B6BB0(Obj1408B6BB0* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x00000001408B6BB0
void sub_00000001408B6BB0(void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014100DFD0();   // 0x000000014100DFD0
void sub_000000014100E440();   // 0x000000014100E440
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
void sub_00000001408B6BA0(void*, const void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BA0(const void*, const void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BA0(void*, void*, void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BA0(void*, void*, const void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BA0(void*, const void*, void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BA0(void*, const void*, const void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BA0(const void*, void*, void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BA0(const void*, void*, const void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014100E820();   // 0x000000014100E820
typedef void (*sub_000000014100EFA0_Handler)(void* pArg1, void* pArg2, bool bNegative);
void sub_000000014100EFA0(void* pArg1, void* pArg2);   // 0x000000014100EFA0
typedef void (*sub_00000014100EFF0_Handler)(void* pArg1, void* pArg2, bool bNegative);
void sub_00000014100EFF0(void* pArg1, void* pArg2);   // 0x000000014100EFF0
typedef void (*sub_00000014100F040_Handler)(void* pArg1, void* pArg2, bool bNegative);
void sub_00000014100F040(void* pArg1, void* pArg2);   // 0x000000014100F040
void sub_000000014100F090();   // 0x000000014100F090
struct D2Rect16Strc;
void sub_000000014100FEB0(void* pObject, const D2Rect16Strc* pValue);   // 0x000000014100FEB0
struct Pair_14100FE70;
void* sub_000000014100FE70(void* p, const Pair_14100FE70* v);   // 0x000000014100FE70
struct Pair_14100FE30;
void* sub_000000014100FE30(void* p, const Pair_14100FE30* v);   // 0x000000014100FE30
struct Pair_14100FDF0;
void* sub_000000014100FDF0(void* p, const Pair_14100FDF0* v);   // 0x000000014100FDF0
void sub_000000014100FED0(void* pObject, const D2Rect16Strc* pValue);   // 0x000000014100FED0
struct Pair_14100FE90;
void* sub_000000014100FE90(void* p, const Pair_14100FE90* v);   // 0x000000014100FE90
struct Pair_14100FE50;
void* sub_000000014100FE50(void* p, const Pair_14100FE50* v);   // 0x000000014100FE50
struct Pair_14100FE10;
void* sub_000000014100FE10(void* p, const Pair_14100FE10* v);   // 0x000000014100FE10
struct Key;
void sub_000000014100FF80(void* p, const Key& k);   // 0x000000014100FF80
void sub_000000014100FF50(void* p, const Key& k);   // 0x000000014100FF50
void sub_000000014100FF20(void* p, const Key& k);   // 0x000000014100FF20
void sub_000000014100FEF0(void* p, const Key& k);   // 0x000000014100FEF0
void sub_000000014100DB00();   // 0x000000014100DB00
void sub_000000014100DB10();   // 0x000000014100DB10
void sub_000000014100DB20();   // 0x000000014100DB20
void sub_000000014100DB30();   // 0x000000014100DB30
void sub_000000014100F720();   // 0x000000014100F720
void sub_000000014100FB30();   // 0x000000014100FB30
void sub_0000000141010380();   // 0x0000000141010380
void sub_000000014100FFB0();   // 0x000000014100FFB0
void sub_0000000141010B20();   // 0x0000000141010B20
void sub_00000001410107C0();   // 0x00000001410107C0

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 32 built-in functions. False when any could not be added.
// 0x0000000141010EE0
bool sub_0000000141010EE0()
{
    Definition_141083170 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(D2Args14061D930Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_000000014061D930, (void*)&sub_000000014100DB40);
    const bool bFirst = Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "radians.rotate_float3_float3_float", 34 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.Set((void*)(void (*)(Obj1408B6BB0*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_00000001408B6BB0, (void*)&sub_000000014100DFD0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "rotate_float3_orientation", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.nIndex = g_0000000141D38140;
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "radians.rotate_float3_orientation", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001408B6BB0, (void*)&sub_000000014100E440);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "orientation_mult_orientation_orientation", 40 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(sub_00000001408B6BA0_Object*, void*, void (*)(void*, void*)))&sub_00000001408B6BA0, (void*)&sub_000000014100E820);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "orientation_invert_orientation", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001408B6BA0, (void*)&sub_000000014100EFA0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "orientation_axisSide_orientation", 32 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000014100EFF0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "orientation_axisUp_orientation", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000014100F040);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "orientation_axisForward_orientation", 35 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_000000014061D930, (void*)&sub_000000014100F090);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "orientation_slerp_orientation_orientation_float", 47 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_00000001408B6BA0, (void*)&sub_000000014100FEB0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "noise_float", 11 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_000000014100FE70);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "noise_float2", 12 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_000000014100FE30);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "noise_float3", 12 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_000000014100FDF0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "noise_float4", 12 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_000000014100FED0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "dnoise_float", 12 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001408B6BA0, (void*)&sub_000000014100FE90);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "dnoise_float2", 13 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001408B6BA0, (void*)&sub_000000014100FE50);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "dnoise_float3", 13 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001408B6BA0, (void*)&sub_000000014100FE10);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "dnoise_float4", 13 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_00000001408B6BA0, (void*)&sub_000000014100FF80);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "fast.noise_float", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_000000014100FF50);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "fast.noise_float2", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_000000014100FF20);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "fast.noise_float3", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_000000014100FEF0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "fast.noise_float4", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_00000001408B6BA0, (void*)&sub_000000014100DB00);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "morton_encode2_int2", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_00000001408B6BA0, (void*)&sub_000000014100DB10);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "morton_encode3_int3", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, const void*))&sub_00000001408B6BA0, (void*)&sub_000000014100DB20);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "morton_decode2_int", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, void*))&sub_00000001408B6BA0, (void*)&sub_000000014100DB30);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "morton_decode3_int", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, const void*))&sub_00000001408B6BA0, (void*)&sub_000000014100F720);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "blackbody_float", 15 }, tDefinition.tBinding);
    tDefinition.tBinding.nIndex = g_0000000141D38140;
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "accurate.blackbody_float", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_000000014100FB30);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "fast.blackbody_float", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*, void*))&sub_00000001408B6BA0, (void*)&sub_0000000141010380);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "rgb2hsv_float3", 14 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*, const void*))&sub_00000001408B6BA0, (void*)&sub_000000014100FFB0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "rgb2hsv_float4", 14 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*, void*))&sub_00000001408B6BA0, (void*)&sub_0000000141010B20);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "hsv2rgb_float3", 14 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*, const void*))&sub_00000001408B6BA0, (void*)&sub_00000001410107C0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "hsv2rgb_float4", 14 }, tDefinition.tBinding);
    return bLinked;
}
