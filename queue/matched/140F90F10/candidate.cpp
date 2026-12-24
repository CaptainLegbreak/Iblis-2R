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

typedef float (*GetValueFn)(void* pContext);
void sub_0000000140F81830(void** ppContext, void* pUnused, GetValueFn pfnGetValue, float* pResult);   // 0x0000000140F81830
void sub_0000000140F81830(void*);   // 0x0000000140F81830
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct D2HolderStrc;
float sub_0000000140F8F3B0(const D2HolderStrc* pHolder);   // 0x0000000140F8F3B0
struct Args_0170F0;
typedef void* (*Call_0170F0)(void*, void*, void*, void*, void*, int, void*);
void* sub_0000000140F92E20(Args_0170F0* pArgs, void* pUnused, Call_0170F0 pfnCall);   // 0x0000000140F92E20
void* sub_0000000140F92E20(void*);   // 0x0000000140F92E20
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000140F8F610(void* pA, void* pB, void* pC, void* pD, void* pE, int nF, void* pG);   // 0x0000000140F8F610
void* sub_0000000140F8F660(void* pA, void* pB, void* pC, void* pD, void* pE, int nF, void* pG);   // 0x0000000140F8F660
struct sub_0000000140F92DE0_Args;
typedef void (*sub_0000000140F92DE0_Function)(void*, void*, void*, void*, void*, void*, int, void*);
void sub_0000000140F92DE0(sub_0000000140F92DE0_Args* pArgs, void* pUnused, sub_0000000140F92DE0_Function pfnCall);   // 0x0000000140F92DE0
void sub_0000000140F92DE0(void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Desc_140F8F6B0;
void* sub_0000000140F8F6B0(void* pA, void* pB, void* pC, void* pD, Desc_140F8F6B0* pDesc, void* pE, int nF, void* pG);   // 0x0000000140F8F6B0
struct Desc_140F8F700;
void* sub_0000000140F8F700(void* pA, void* pB, void* pC, void* pD, Desc_140F8F700* pDesc, void* pE, int nF, void* pG);   // 0x0000000140F8F700
struct sub_0000000140845720_Object;
void sub_0000000140845720(sub_0000000140845720_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x0000000140845720
void sub_0000000140F8FE90(void* p0, void* p1);   // 0x0000000140F8FE90
void sub_0000000140F8FEA0(void* p0, void* p1);   // 0x0000000140F8FEA0
struct Obj140845730;
void sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x0000000140845730
void sub_0000000140F8FEB0();   // 0x0000000140F8FEB0
struct D2Args140F92DC0Strc;
typedef void (*PFN140F92DC0)(void* p1, void* p2, int n3, int n4);
void sub_0000000140F92DC0(D2Args140F92DC0Strc* pArgs, void* pUnused, PFN140F92DC0 pfn);   // 0x0000000140F92DC0
void sub_0000000140F92DC0(void*);   // 0x0000000140F92DC0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DA0();   // 0x0000000140F92DA0
void sub_0000000140F92DA0(void*);   // 0x0000000140F92DA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DB0();   // 0x0000000140F92DB0
void sub_0000000140F92DB0(void*);   // 0x0000000140F92DB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Obj_140F90E90;
float sub_0000000140F90E90(const Obj_140F90E90* pObj);   // 0x0000000140F90E90
struct sub_0000000140F90EB0_Object;
float sub_0000000140F90EB0(sub_0000000140F90EB0_Object* pObject);   // 0x0000000140F90EB0
struct sub_0000000140F90EE0_Object;
float sub_0000000140F90EE0(sub_0000000140F90EE0_Object* pObject);   // 0x0000000140F90EE0

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 15 built-in functions. False when any could not be added.
// 0x0000000140F90F10
bool sub_0000000140F90F10()
{
    Definition_140FFEEA0 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, GetValueFn, float*))&sub_0000000140F81830, (void*)&sub_0000000140F8F3B0);
    const bool bFirst = Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.timeScale_SceneCtx", 24 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.Set((void*)(void* (*)(Args_0170F0*, void*, Call_0170F0))&sub_0000000140F92E20, (void*)&sub_0000000140F8F610);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.intersect_float3_float3_float_bool_int_SceneCtx", 53 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void* (*)(void*))&sub_0000000140F92E20, (void*)&sub_0000000140F8F660);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.intersectExt_float3_float3_float_bool_int_SceneCtx", 56 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(sub_0000000140F92DE0_Args*, void*, sub_0000000140F92DE0_Function))&sub_0000000140F92DE0, (void*)&sub_0000000140F8F6B0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.sweepSphere_float3_float3_float_float_bool_int_SceneCtx", 61 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140F92DE0, (void*)&sub_0000000140F8F700);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.sweepSphereExt_float3_float3_float_float_bool_int_SceneCtx", 64 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140845720, (void*)&sub_0000000140F8FE90);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.orientation_f_norm_float3", 31 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F8FEA0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.orientation_u_norm_float3", 31 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140845730, (void*)&sub_0000000140F8FEB0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.orientation_fu_norm_float3_float3", 39 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(D2Args140F92DC0Strc*, void*, PFN140F92DC0))&sub_0000000140F92DC0, (void*)(void (*)())&sub_0000000140F92DA0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.convert_float3_int_int", 28 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140F92DC0, (void*)(void (*)())&sub_0000000140F92DB0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.convert_int3_int_int", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(D2Args140F92DC0Strc*, void*, PFN140F92DC0))&sub_0000000140F92DC0, (void*)(void (*)(void*))&sub_0000000140F92DA0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.convert_u_float3_int_int", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140F92DC0, (void*)(void (*)(void*))&sub_0000000140F92DB0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.convert_u_int3_int_int", 28 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140F81830, (void*)&sub_0000000140F90E90);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.lodBias_SceneCtx", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F90EB0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.lodDistanceMin_SceneCtx", 29 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140F90EE0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "scene.lodDistanceMax_SceneCtx", 29 }, tDefinition.tBinding);
    return bLinked;
}
