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

struct Obj1408B6BB0;
void sub_00000001408B6BB0(Obj1408B6BB0* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x00000001408B6BB0
void sub_00000001408B6BB0(void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BB0(const void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BB0(void*, void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BB0(const void*, void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BB0(void*, const void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141034E10();   // 0x0000000141034E10
struct D2Args14061D930Strc;
void sub_000000014061D930(D2Args14061D930Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x000000014061D930
void sub_000000014061D930(void*);   // 0x000000014061D930
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014061D930(const void*);   // 0x000000014061D930
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141034E70();   // 0x0000000141034E70
void sub_0000000141034E20();   // 0x0000000141034E20
struct D2Args14100CEF0Strc;
typedef void (*PFN14100CEF0)(void* p1, void* p2, int n3, void* p4);
void sub_000000014100CEF0(D2Args14100CEF0Strc* pArgs, void* pUnused, PFN14100CEF0 pfn);   // 0x000000014100CEF0
void sub_0000000141034E30();   // 0x0000000141034E30
void sub_0000000141038850(void** ppObj, void* unused, int (*pfn)(void*), int* pOut);   // 0x0000000141038850
struct D2Local_141035860;
int sub_0000000141035860(D2Local_141035860* pThis);   // 0x0000000141035860
void sub_00000001410352F0(void* pFirst, void* pSecond, void* pThird);   // 0x00000001410352F0
void sub_0000000141035320(void* pFirst, void* pSecond, void* pThird);   // 0x0000000141035320
void sub_0000000141035350();   // 0x0000000141035350
void sub_00000001410353C0();   // 0x00000001410353C0
void sub_0000000141035430();   // 0x0000000141035430
void sub_0000000141038530(void* pFirst, void* pSecond, void* pThird);   // 0x0000000141038530
void sub_00000001410385B0(void* pFirst, void* pSecond, void* pThird);   // 0x00000001410385B0
void sub_0000000141038630(void* pFirst, void* pSecond, void* pThird);   // 0x0000000141038630
void sub_00000001410386C0(void* pFirst, void* pSecond, void* pThird);   // 0x00000001410386C0
void sub_0000000141038750(void* pFirst, void* pSecond, void* pThird);   // 0x0000000141038750
void sub_00000001410387D0(void* pFirst, void* pSecond, void* pThird);   // 0x00000001410387D0
void sub_00000001410354A0();   // 0x00000001410354A0
struct Out_1410355B0;
struct Index_1410355B0;
struct Handle_1410355B0;
void sub_00000001410355B0(Out_1410355B0* pOut, Index_1410355B0* pIndex, Handle_1410355B0* pHandle);   // 0x00000001410355B0
void sub_0000000141035690();   // 0x0000000141035690
void sub_0000000141034E40();   // 0x0000000141034E40
void sub_0000000141034E50();   // 0x0000000141034E50
void sub_0000000141034E60();   // 0x0000000141034E60
struct Out_141035880;
struct Index_141035880;
struct Handle_141035880;
void sub_0000000141035880(Out_141035880* pOut, Index_141035880* pIndex, Handle_141035880* pHandle);   // 0x0000000141035880
struct Out_141035920;
struct Index_141035920;
struct Handle_141035920;
void sub_0000000141035920(Out_141035920* pOut, Index_141035920* pIndex, Handle_141035920* pHandle);   // 0x0000000141035920
struct Out_141035B00;
struct Index_141035B00;
struct Handle_141035B00;
void sub_0000000141035B00(Out_141035B00* pOut, Index_141035B00* pIndex, Handle_141035B00* pHandle);   // 0x0000000141035B00
struct Out_141035CA0;
struct Index_141035CA0;
struct Handle_141035CA0;
void sub_0000000141035CA0(Out_141035CA0* pOut, Index_141035CA0* pIndex, Handle_141035CA0* pHandle);   // 0x0000000141035CA0
struct Out_141035E10;
struct Index_141035E10;
struct Handle_141035E10;
void sub_0000000141035E10(Out_141035E10* pOut, Index_141035E10* pIndex, Handle_141035E10* pHandle);   // 0x0000000141035E10

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 27 built-in functions. False when any could not be added.
// 0x0000000141035F80
bool sub_0000000141035F80()
{
    Definition_141083170 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(Obj1408B6BB0*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_00000001408B6BB0, (void*)&sub_0000000141034E10);
    const bool bFirst = Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.distance_float3_SceneCtx", 29 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.Set((void*)(void (*)(D2Args14061D930Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_000000014061D930, (void*)&sub_0000000141034E70);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.distance_float3_int_SceneCtx", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001408B6BB0, (void*)&sub_0000000141034E20);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.closest_float3_SceneCtx", 28 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_000000014100CEF0, (void*)&sub_0000000141034E30);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.closest_float3_int_SceneCtx", 32 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000141038850, (void*)&sub_0000000141035860);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.count_SceneCtx", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_00000001408B6BB0, (void*)&sub_00000001410352F0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.position_int_SceneCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141035320);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.velocity_int_SceneCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141035350);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.axisSide_int_SceneCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410353C0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.axisVertical_int_SceneCtx", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141035430);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.axisDepth_int_SceneCtx", 27 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141038530);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.axisLeft_int_SceneCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410385B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.axisRight_int_SceneCtx", 27 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141038630);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.axisDown_int_SceneCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410386C0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.axisUp_int_SceneCtx", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141038750);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.axisBackward_int_SceneCtx", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410387D0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.axisForward_int_SceneCtx", 29 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410354A0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.direction_int_SceneCtx", 27 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001408B6BB0, (void*)&sub_00000001410355B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.orientation_int_SceneCtx", 29 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001408B6BB0, (void*)&sub_0000000141035690);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.lodBias_int_SceneCtx", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_000000014061D930, (void*)&sub_0000000141034E40);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.unproject_float3_int_SceneCtx", 34 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_000000014061D930, (void*)&sub_0000000141034E50);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.unprojectedAxis_float2_int_SceneCtx", 40 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_000000014061D930, (void*)&sub_0000000141034E60);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.project_float3_int_SceneCtx", 32 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001408B6BB0, (void*)&sub_0000000141035880);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.resolution_int_SceneCtx", 28 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001408B6BB0, (void*)&sub_0000000141035920);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.aspect_int_SceneCtx", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141035B00);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.fov_int_SceneCtx", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141035CA0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.fovHorizontal_int_SceneCtx", 31 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141035E10);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "view.fovVertical_int_SceneCtx", 29 }, tDefinition.tBinding);
    return bLinked;
}
