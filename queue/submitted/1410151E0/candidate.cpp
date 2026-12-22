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

typedef float (*GetValueFn)(void* pContext);
void sub_0000000141005B00(void** ppContext, void* pUnused, GetValueFn pfnGetValue, float* pResult);   // 0x0000000141005B00
void sub_0000000141005B00(void*);   // 0x0000000141005B00
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct D2HolderStrc;
float sub_0000000141013680(const D2HolderStrc* pHolder);   // 0x0000000141013680
struct Args_0170F0;
typedef void* (*Call_0170F0)(void*, void*, void*, void*, void*, int, void*);
void* sub_00000001410170F0(Args_0170F0* pArgs, void* pUnused, Call_0170F0 pfnCall);   // 0x00000001410170F0
void* sub_00000001410170F0(void*);   // 0x00000001410170F0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_00000001410138E0(void* pA, void* pB, void* pC, void* pD, void* pE, int nF, void* pG);   // 0x00000001410138E0
void* sub_0000000141013930(void* pA, void* pB, void* pC, void* pD, void* pE, int nF, void* pG);   // 0x0000000141013930
struct sub_00000001410170B0_Args;
typedef void (*sub_00000001410170B0_Function)(void*, void*, void*, void*, void*, void*, int, void*);
void sub_00000001410170B0(sub_00000001410170B0_Args* pArgs, void* pUnused, sub_00000001410170B0_Function pfnCall);   // 0x00000001410170B0
void sub_00000001410170B0(void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Desc_141013980;
void* sub_0000000141013980(void* pA, void* pB, void* pC, void* pD, Desc_141013980* pDesc, void* pE, int nF, void* pG);   // 0x0000000141013980
struct Desc_1410139D0;
void* sub_00000001410139D0(void* pA, void* pB, void* pC, void* pD, Desc_1410139D0* pDesc, void* pE, int nF, void* pG);   // 0x00000001410139D0
struct sub_00000001408B6BA0_Object;
void sub_00000001408B6BA0(sub_00000001408B6BA0_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x00000001408B6BA0
void sub_0000000141014160(void* p0, void* p1);   // 0x0000000141014160
void sub_0000000141014170(void* p0, void* p1);   // 0x0000000141014170
struct Obj1408B6BB0;
void sub_00000001408B6BB0(Obj1408B6BB0* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x00000001408B6BB0
void sub_0000000141014180();   // 0x0000000141014180
struct D2Args141017090Strc;
typedef void (*PFN141017090)(void* p1, void* p2, int n3, int n4);
void sub_0000000141017090(D2Args141017090Strc* pArgs, void* pUnused, PFN141017090 pfn);   // 0x0000000141017090
void sub_0000000141017090(void*);   // 0x0000000141017090
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141017070();   // 0x0000000141017070
void sub_0000000141017070(void*);   // 0x0000000141017070
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141017080();   // 0x0000000141017080
void sub_0000000141017080(void*);   // 0x0000000141017080
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Obj_141015160;
float sub_0000000141015160(const Obj_141015160* pObj);   // 0x0000000141015160
struct sub_0000000141015180_Object;
float sub_0000000141015180(sub_0000000141015180_Object* pObject);   // 0x0000000141015180
struct sub_00000001410151B0_Object;
float sub_00000001410151B0(sub_00000001410151B0_Object* pObject);   // 0x00000001410151B0

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 15 built-in functions. False when any could not be added.
// 0x00000001410151E0
bool sub_00000001410151E0()
{
    Definition_141083170 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, GetValueFn, float*))&sub_0000000141005B00, (void*)&sub_0000000141013680);
    const bool bFirst = Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.timeScale_SceneCtx", 24 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.Set((void*)(void* (*)(Args_0170F0*, void*, Call_0170F0))&sub_00000001410170F0, (void*)&sub_00000001410138E0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.intersect_float3_float3_float_bool_int_SceneCtx", 53 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void* (*)(void*))&sub_00000001410170F0, (void*)&sub_0000000141013930);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.intersectExt_float3_float3_float_bool_int_SceneCtx", 56 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(sub_00000001410170B0_Args*, void*, sub_00000001410170B0_Function))&sub_00000001410170B0, (void*)&sub_0000000141013980);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.sweepSphere_float3_float3_float_float_bool_int_SceneCtx", 61 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001410170B0, (void*)&sub_00000001410139D0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.sweepSphereExt_float3_float3_float_float_bool_int_SceneCtx", 64 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_00000001408B6BA0, (void*)&sub_0000000141014160);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.orientation_f_norm_float3", 31 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141014170);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.orientation_u_norm_float3", 31 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_00000001408B6BB0, (void*)&sub_0000000141014180);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.orientation_fu_norm_float3_float3", 39 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(D2Args141017090Strc*, void*, PFN141017090))&sub_0000000141017090, (void*)(void (*)())&sub_0000000141017070);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.convert_float3_int_int", 28 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000141017090, (void*)(void (*)())&sub_0000000141017080);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.convert_int3_int_int", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(D2Args141017090Strc*, void*, PFN141017090))&sub_0000000141017090, (void*)(void (*)(void*))&sub_0000000141017070);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.convert_u_float3_int_int", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000141017090, (void*)(void (*)(void*))&sub_0000000141017080);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.convert_u_int3_int_int", 28 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000141005B00, (void*)&sub_0000000141015160);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.lodBias_SceneCtx", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141015180);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.lodDistanceMin_SceneCtx", 29 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410151B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "scene.lodDistanceMax_SceneCtx", 29 }, tDefinition.tBinding);
    return bLinked;
}
