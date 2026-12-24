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
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F89870();   // 0x0000000140F89870
struct Obj140845730;
void sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x0000000140845730
void sub_0000000140845730(void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F89D00();   // 0x0000000140F89D00
void sub_0000000140F8A170();   // 0x0000000140F8A170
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
void sub_0000000140845720(void*, const void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845720(const void*, const void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845720(void*, void*, void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845720(void*, void*, const void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845720(void*, const void*, void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845720(void*, const void*, const void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845720(const void*, void*, void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845720(const void*, void*, const void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F8A550();   // 0x0000000140F8A550
typedef void (*sub_0000000140F8ACD0_Handler)(void* pArg1, void* pArg2, bool bNegative);
void sub_0000000140F8ACD0(void* pArg1, void* pArg2);   // 0x0000000140F8ACD0
typedef void (*sub_00000014100EFF0_Handler)(void* pArg1, void* pArg2, bool bNegative);
void sub_00000014100EFF0(void* pArg1, void* pArg2);   // 0x0000000140F8AD20
typedef void (*sub_00000014100F040_Handler)(void* pArg1, void* pArg2, bool bNegative);
void sub_00000014100F040(void* pArg1, void* pArg2);   // 0x0000000140F8AD70
void sub_0000000140F8ADC0();   // 0x0000000140F8ADC0
struct D2Rect16Strc;
void sub_0000000140F8BBE0(void* pObject, const D2Rect16Strc* pValue);   // 0x0000000140F8BBE0
struct Pair_140F8BBA0;
void* sub_0000000140F8BBA0(void* p, const Pair_140F8BBA0* v);   // 0x0000000140F8BBA0
struct Pair_140F8BB60;
void* sub_0000000140F8BB60(void* p, const Pair_140F8BB60* v);   // 0x0000000140F8BB60
struct Pair_140F8BB20;
void* sub_0000000140F8BB20(void* p, const Pair_140F8BB20* v);   // 0x0000000140F8BB20
void sub_0000000140F8BC00(void* pObject, const D2Rect16Strc* pValue);   // 0x0000000140F8BC00
struct Pair_140F8BBC0;
void* sub_0000000140F8BBC0(void* p, const Pair_140F8BBC0* v);   // 0x0000000140F8BBC0
struct Pair_140F8BB80;
void* sub_0000000140F8BB80(void* p, const Pair_140F8BB80* v);   // 0x0000000140F8BB80
struct Pair_140F8BB40;
void* sub_0000000140F8BB40(void* p, const Pair_140F8BB40* v);   // 0x0000000140F8BB40
struct Key;
void sub_0000000140F8BCB0(void* p, const Key& k);   // 0x0000000140F8BCB0
void sub_0000000140F8BC80(void* p, const Key& k);   // 0x0000000140F8BC80
void sub_0000000140F8BC50(void* p, const Key& k);   // 0x0000000140F8BC50
void sub_0000000140F8BC20(void* p, const Key& k);   // 0x0000000140F8BC20
void sub_0000000140F89830();   // 0x0000000140F89830
void sub_0000000140F89840();   // 0x0000000140F89840
void sub_0000000140F89850();   // 0x0000000140F89850
void sub_0000000140F89860();   // 0x0000000140F89860
void sub_0000000140F8B450();   // 0x0000000140F8B450
void sub_0000000140F8B860();   // 0x0000000140F8B860
void sub_0000000140F8C0B0();   // 0x0000000140F8C0B0
void sub_0000000140F8BCE0();   // 0x0000000140F8BCE0
void sub_0000000140F8C850();   // 0x0000000140F8C850
void sub_0000000140F8C4F0();   // 0x0000000140F8C4F0

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 32 built-in functions. False when any could not be added.
// 0x0000000140F8CC10
bool sub_0000000140F8CC10()
{
    Definition_140FFEEA0 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(D2Args1405ADFD0Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_00000001405ADFD0, (void*)&sub_0000000140F89870);
    const bool bFirst = Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "radians.rotate_float3_float3_float", 34 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.Set((void*)(void (*)(Obj140845730*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_0000000140845730, (void*)&sub_0000000140F89D00);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "rotate_float3_orientation", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.nIndex = g_0000000141C48F60;
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "radians.rotate_float3_orientation", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140845730, (void*)&sub_0000000140F8A170);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "orientation_mult_orientation_orientation", 40 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(sub_0000000140845720_Object*, void*, void (*)(void*, void*)))&sub_0000000140845720, (void*)&sub_0000000140F8A550);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "orientation_invert_orientation", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140845720, (void*)&sub_0000000140F8ACD0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "orientation_axisSide_orientation", 32 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000014100EFF0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "orientation_axisUp_orientation", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000014100F040);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "orientation_axisForward_orientation", 35 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F8ADC0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "orientation_slerp_orientation_orientation_float", 47 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140845720, (void*)&sub_0000000140F8BBE0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "noise_float", 11 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F8BBA0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "noise_float2", 12 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F8BB60);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "noise_float3", 12 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F8BB20);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "noise_float4", 12 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F8BC00);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dnoise_float", 12 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140845720, (void*)&sub_0000000140F8BBC0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dnoise_float2", 13 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140845720, (void*)&sub_0000000140F8BB80);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dnoise_float3", 13 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140845720, (void*)&sub_0000000140F8BB40);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "dnoise_float4", 13 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140845720, (void*)&sub_0000000140F8BCB0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "fast.noise_float", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F8BC80);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "fast.noise_float2", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F8BC50);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "fast.noise_float3", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F8BC20);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "fast.noise_float4", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_0000000140845720, (void*)&sub_0000000140F89830);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "morton_encode2_int2", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_0000000140845720, (void*)&sub_0000000140F89840);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "morton_encode3_int3", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, const void*))&sub_0000000140845720, (void*)&sub_0000000140F89850);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "morton_decode2_int", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, void*))&sub_0000000140845720, (void*)&sub_0000000140F89860);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "morton_decode3_int", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, const void*))&sub_0000000140845720, (void*)&sub_0000000140F8B450);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "blackbody_float", 15 }, tDefinition.tBinding);
    tDefinition.tBinding.nIndex = g_0000000141C48F60;
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "accurate.blackbody_float", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F8B860);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "fast.blackbody_float", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*, void*))&sub_0000000140845720, (void*)&sub_0000000140F8C0B0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "rgb2hsv_float3", 14 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*, const void*))&sub_0000000140845720, (void*)&sub_0000000140F8BCE0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "rgb2hsv_float4", 14 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*, void*))&sub_0000000140845720, (void*)&sub_0000000140F8C850);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "hsv2rgb_float3", 14 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*, const void*))&sub_0000000140845720, (void*)&sub_0000000140F8C4F0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "hsv2rgb_float4", 14 }, tDefinition.tBinding);
    return bLinked;
}
