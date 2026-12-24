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

struct Obj140845730;
void sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x0000000140845730
void sub_0000000140845730(void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845730(const void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845730(void*, void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845730(const void*, void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845730(void*, const void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FB0B40();   // 0x0000000140FB0B40
struct D2Args1405ADFD0Strc;
void sub_00000001405ADFD0(D2Args1405ADFD0Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x00000001405ADFD0
void sub_00000001405ADFD0(void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001405ADFD0(const void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FB0BA0();   // 0x0000000140FB0BA0
void sub_0000000140FB0B50();   // 0x0000000140FB0B50
struct D2Args140F88C20Strc;
typedef void (*PFN140F88C20)(void* p1, void* p2, int n3, void* p4);
void sub_0000000140F88C20(D2Args140F88C20Strc* pArgs, void* pUnused, PFN140F88C20 pfn);   // 0x0000000140F88C20
void sub_0000000140FB0B60();   // 0x0000000140FB0B60
void sub_0000000140FB4580(void** ppObj, void* unused, int (*pfn)(void*), int* pOut);   // 0x0000000140FB4580
struct D2Local_140FB1590;
int sub_0000000140FB1590(D2Local_140FB1590* pThis);   // 0x0000000140FB1590
void sub_0000000140FB1020(void* pFirst, void* pSecond, void* pThird);   // 0x0000000140FB1020
void sub_0000000140FB1050(void* pFirst, void* pSecond, void* pThird);   // 0x0000000140FB1050
void sub_0000000140FB1080();   // 0x0000000140FB1080
void sub_0000000140FB10F0();   // 0x0000000140FB10F0
void sub_0000000140FB1160();   // 0x0000000140FB1160
void sub_0000000140FB4260(void* pFirst, void* pSecond, void* pThird);   // 0x0000000140FB4260
void sub_0000000140FB42E0(void* pFirst, void* pSecond, void* pThird);   // 0x0000000140FB42E0
void sub_0000000140FB4360(void* pFirst, void* pSecond, void* pThird);   // 0x0000000140FB4360
void sub_0000000140FB43F0(void* pFirst, void* pSecond, void* pThird);   // 0x0000000140FB43F0
void sub_0000000140FB4480(void* pFirst, void* pSecond, void* pThird);   // 0x0000000140FB4480
void sub_0000000140FB4500(void* pFirst, void* pSecond, void* pThird);   // 0x0000000140FB4500
void sub_0000000140FB11D0();   // 0x0000000140FB11D0
struct Out_140FB12E0;
struct Index_140FB12E0;
struct Handle_140FB12E0;
void sub_0000000140FB12E0(Out_140FB12E0* pOut, Index_140FB12E0* pIndex, Handle_140FB12E0* pHandle);   // 0x0000000140FB12E0
void sub_0000000140FB13C0();   // 0x0000000140FB13C0
void sub_0000000140FB0B70();   // 0x0000000140FB0B70
void sub_0000000140FB0B80();   // 0x0000000140FB0B80
void sub_0000000140FB0B90();   // 0x0000000140FB0B90
struct Out_140FB15B0;
struct Index_140FB15B0;
struct Handle_140FB15B0;
void sub_0000000140FB15B0(Out_140FB15B0* pOut, Index_140FB15B0* pIndex, Handle_140FB15B0* pHandle);   // 0x0000000140FB15B0
struct Out_140FB1650;
struct Index_140FB1650;
struct Handle_140FB1650;
void sub_0000000140FB1650(Out_140FB1650* pOut, Index_140FB1650* pIndex, Handle_140FB1650* pHandle);   // 0x0000000140FB1650
struct Out_140FB1830;
struct Index_140FB1830;
struct Handle_140FB1830;
void sub_0000000140FB1830(Out_140FB1830* pOut, Index_140FB1830* pIndex, Handle_140FB1830* pHandle);   // 0x0000000140FB1830
struct Out_140FB19D0;
struct Index_140FB19D0;
struct Handle_140FB19D0;
void sub_0000000140FB19D0(Out_140FB19D0* pOut, Index_140FB19D0* pIndex, Handle_140FB19D0* pHandle);   // 0x0000000140FB19D0
struct Out_140FB1B40;
struct Index_140FB1B40;
struct Handle_140FB1B40;
void sub_0000000140FB1B40(Out_140FB1B40* pOut, Index_140FB1B40* pIndex, Handle_140FB1B40* pHandle);   // 0x0000000140FB1B40

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 27 built-in functions. False when any could not be added.
// 0x0000000140FB1CB0
bool sub_0000000140FB1CB0()
{
    Definition_140FFEEA0 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(Obj140845730*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_0000000140845730, (void*)&sub_0000000140FB0B40);
    const bool bFirst = Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.distance_float3_SceneCtx", 29 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.Set((void*)(void (*)(D2Args1405ADFD0Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_00000001405ADFD0, (void*)&sub_0000000140FB0BA0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.distance_float3_int_SceneCtx", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140845730, (void*)&sub_0000000140FB0B50);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.closest_float3_SceneCtx", 28 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140F88C20, (void*)&sub_0000000140FB0B60);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.closest_float3_int_SceneCtx", 32 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140FB4580, (void*)&sub_0000000140FB1590);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.count_SceneCtx", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140845730, (void*)&sub_0000000140FB1020);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.position_int_SceneCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB1050);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.velocity_int_SceneCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB1080);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.axisSide_int_SceneCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB10F0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.axisVertical_int_SceneCtx", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB1160);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.axisDepth_int_SceneCtx", 27 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB4260);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.axisLeft_int_SceneCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB42E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.axisRight_int_SceneCtx", 27 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB4360);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.axisDown_int_SceneCtx", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB43F0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.axisUp_int_SceneCtx", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB4480);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.axisBackward_int_SceneCtx", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB4500);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.axisForward_int_SceneCtx", 29 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB11D0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.direction_int_SceneCtx", 27 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140845730, (void*)&sub_0000000140FB12E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.orientation_int_SceneCtx", 29 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140845730, (void*)&sub_0000000140FB13C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.lodBias_int_SceneCtx", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001405ADFD0, (void*)&sub_0000000140FB0B70);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.unproject_float3_int_SceneCtx", 34 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_00000001405ADFD0, (void*)&sub_0000000140FB0B80);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.unprojectedAxis_float2_int_SceneCtx", 40 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001405ADFD0, (void*)&sub_0000000140FB0B90);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.project_float3_int_SceneCtx", 32 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140845730, (void*)&sub_0000000140FB15B0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.resolution_int_SceneCtx", 28 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140845730, (void*)&sub_0000000140FB1650);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.aspect_int_SceneCtx", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB1830);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.fov_int_SceneCtx", 21 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB19D0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.fovHorizontal_int_SceneCtx", 31 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB1B40);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "view.fovVertical_int_SceneCtx", 29 }, tDefinition.tBinding);
    return bLinked;
}
