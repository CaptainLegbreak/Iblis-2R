// iblis: std:c++17
#include <atomic>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern const char g_0000000141568C30[];   // 0x0000000141568C30
// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        const char* sz = aText;
        if (!(nLength >= 0))
            sz = *(const char* const*)sz;
        return sz;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Free()
    {
        Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(this, 0);
        else
            sub_0000000140771F10(this, 0);
    }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780


// Holds a counted object.
struct Ref_140F97430
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_140F97430() {}
    __forceinline Ref_140F97430(const Ref_140F97430& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140F97430()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_140F97430
{
    Ref_140F97430 tRef;                     // 0x00

    __forceinline Text_140F97430() {}
    __forceinline Text_140F97430(const Text_140F97430& t) : tRef(t.tRef) {}
    __forceinline Text_140F97430(Text_140F97430&& t)
    {
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = nullptr;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
    }

    __forceinline const char* Data() const
    {
        const char* x = nullptr;
        if (tRef.pShared)
            x = tRef->Data();
        return x;
    }
    __forceinline unsigned int Length() const
    {
        return tRef.pShared ? tRef->Length() : 0;
    }
    __forceinline Text_140F97430& operator=(Text_140F97430 t)
    {
        Shared_00000001405A5060* pOld = tRef.pShared;
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = pOld;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
        return *this;
    }
};

// Characters that need not end in a zero.
struct TextView_140FFEEA0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline TextView_140FFEEA0() : pText(nullptr), nLength(0) {}
    __forceinline TextView_140FFEEA0(const char* p, unsigned int n) : pText(p), nLength(n) {}
    __forceinline TextView_140FFEEA0(const Text_140F97430& t)
    {
        const unsigned int n = t.Length();
        const char* p = t.Data();
        if (n)
            pText = p;
        else
            pText = nullptr;
        nLength = n;
    }
};
SharedRef_00000001405A5060* sub_0000000140773C90(SharedRef_00000001405A5060* pOut, const char* pFormat, ...);   // 0x0000000140773C90

struct SharedPtr_140FFEEA0
{
    Shared_00000001405A5060* p;

    __forceinline SharedPtr_140FFEEA0() : p(nullptr) {}
    __forceinline ~SharedPtr_140FFEEA0()
    {
        Shared_00000001405A5060* pOld = p;
        if (pOld)
            pOld->Release();
    }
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

    __forceinline void Set(void* pNewUnpack, void* pNewFunction)
    {
        pUnpack = pNewUnpack;
        pFunction = pNewFunction;
        nIndex = g_0000000141C48F60;
    }
};
struct Table_140776500;
extern Table_140776500* g_0000000141CF8038;   // 0x0000000141CF8038
char sub_0000000140772A00(Table_140776500* pTable, const Symbol_140FFEEA0* pSymbol, const Binding_140FFEEA0* pBinding);   // 0x0000000140772A00

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// One entry of the pixel format table, indexed by format + 1.
struct FormatInfo_140EE7300
{
    unsigned int nKind;                     // 0x00
    bool bFloat;                            // 0x04
    char pad05[0xB];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140EE7300 g_0000000141579390[];   // 0x0000000141579390
// A type of the scripts.
struct TypeInfo_140F97430
{
    const char* szName;                     // 0x00
    int aKind[4];                           // 0x08
};
extern const TypeInfo_140F97430 g_0000000141579090[];   // 0x0000000141579090
// The script type of a kind, by kind + 1.
extern const int g_00000001415792F0[];   // 0x00000001415792F0
// The first kind of the vectors that a kind belongs to, by kind + 1. 0 for none.
extern const unsigned char g_0000000141579058[];   // 0x0000000141579058
extern void* const g_00000001415E9960[8];   // 0x00000001415E9960
extern void* const g_00000001415E99A0[8];   // 0x00000001415E99A0
extern void* const g_00000001415E9A60[8];   // 0x00000001415E9A60
extern void* const g_00000001415E9B60[8];   // 0x00000001415E9B60
extern void* const g_00000001415E9AE0[8];   // 0x00000001415E9AE0
extern void* const g_00000001415E9B20[8];   // 0x00000001415E9B20
extern void* const g_00000001415E9AA0[8];   // 0x00000001415E9AA0
extern void* const g_00000001415E99E0[8];   // 0x00000001415E99E0
extern void* const g_00000001415E9A20[8];   // 0x00000001415E9A20

struct Args_1405ADFF0;
typedef void (*Callback_1405ADFF0)(void* a, void* b, void* c, void* d, void* e);
void sub_00000001405ADFF0(Args_1405ADFF0* pArgs, void* pUnused, Callback_1405ADFF0 pfnCallback);   // 0x00000001405ADFF0
void sub_0000000140F96150();   // 0x0000000140F96150
struct Call_140845750;
typedef void (*Handler_140845750)(void* pContext, void* pCode, void* pData, void* pSize, void* pUser, void* pResult);
void sub_0000000140845750(Call_140845750* pCall, void* pUnused, Handler_140845750 pHandler);   // 0x0000000140845750
struct Strided_140F96370;
void sub_0000000140F96370(Strided_140F96370* pArray, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x0000000140F96370
struct Obj140845730;
void sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x0000000140845730
void sub_0000000140F96B00();   // 0x0000000140F96B00
struct D2Args1405ADFD0Strc;
void sub_00000001405ADFD0(D2Args1405ADFD0Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x00000001405ADFD0
void sub_0000000140F970B0();   // 0x0000000140F970B0
struct sub_0000000140F9E380_Args;
typedef void (*sub_0000000140F9E380_Fn)(void*, void*, void*, void*, int, void*);
void sub_0000000140F9E380(sub_0000000140F9E380_Args* pArgs, void* pUnused, sub_0000000140F9E380_Fn pfnCall);   // 0x0000000140F9E380
void sub_0000000140F9E380(void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(const void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(void*, void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(const void*, void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(void*, const void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(const void*, const void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F96E50();   // 0x0000000140F96E50
struct Arguments_0000000140F9E330;
typedef void (*Function_0000000140F9E330)(void*, void*, void*, void*, int, int, int, int, void*);
void sub_0000000140F9E330(Arguments_0000000140F9E330* pArgs, void* pUnused, Function_0000000140F9E330 pfnCall);   // 0x0000000140F9E330
struct Args_0170F0;
typedef void* (*Call_0170F0)(void*, void*, void*, void*, void*, int, void*);
void* sub_0000000140F92E20(Args_0170F0* pArgs, void* pUnused, Call_0170F0 pfnCall);   // 0x0000000140F92E20
struct sub_0000000140F9E2F0_Args;
typedef void (*sub_0000000140F9E2F0_Function)(void*, void*, void*, void*, void*, int, void*, void*);
void sub_0000000140F9E2F0(sub_0000000140F9E2F0_Args* pArgs, void* pUnused, sub_0000000140F9E2F0_Function pfnCall);   // 0x0000000140F9E2F0
void sub_0000000140F9E2F0(void*);   // 0x0000000140F9E2F0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E2F0(const void*);   // 0x0000000140F9E2F0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F967F0();   // 0x0000000140F967F0
struct Target_140F969C0;
struct Indices_140F969C0;
void sub_0000000140F969C0(Target_140F969C0* pTarget, Indices_140F969C0* pIndices, void* pArg3, void* pArg4, void* pArg5, unsigned int nEntry, void* pArg7, void* pArg8);   // 0x0000000140F969C0


// Links the script functions that look things up in a spatial layer to their code.
// 0x0000000140F97430
bool sub_0000000140F97430()
{
    Binding_140FFEEA0 tBinding;
    const TextView_140FFEEA0 tScope("SpatialLayerType", 16);
    tBinding.Set((void*)&sub_00000001405ADFF0, (void*)&sub_0000000140F96150);
    const bool bFirst = Link(tScope, TextView_140FFEEA0("neighborCount_float3_float_SceneCtx", 35), tBinding);
    tBinding.Set((void*)&sub_0000000140845750, (void*)&sub_0000000140F96370);
    bool bLinked = Link(tScope, TextView_140FFEEA0("neighborCount2_float3_float_float_SceneCtx", 42), tBinding);
    bLinked &= bFirst;
    tBinding.Set((void*)&sub_0000000140845730, (void*)&sub_0000000140F96B00);
    bLinked &= Link(tScope, TextView_140FFEEA0("allocatePayload_pCtxS", 21), tBinding);
    tBinding.Set((void*)&sub_00000001405ADFD0, (void*)&sub_0000000140F970B0);
    bLinked &= Link(tScope, TextView_140FFEEA0("insert_int_float3_pCtxS", 23), tBinding);
    for (unsigned int i = 0; i < 8; ++i)
    {
        // The number of the kind, float or int with 1 to 4 components, plus 1.
        const unsigned int nFirst = g_0000000141579058[(i < 4 ? 0x1F : 0x19) + 1];
        const unsigned int nKind = nFirst ? nFirst + 1 + (i & 3) : (i < 4 ? 0x1F : 0x19) + 1;
        const FormatInfo_140EE7300& tInfo = g_0000000141579390[nKind];
        tBinding.Set((void*)(void (*)(sub_0000000140F9E380_Args*, void*, sub_0000000140F9E380_Fn))&sub_0000000140F9E380, (void*)&sub_0000000140F96E50);
        {
            Text_140F97430 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "appendPayloadSL_int_%s_int_pCtxS", g_0000000141579090[g_00000001415792F0[tInfo.nKind + 1]].szName)), tBinding);
        }
        tBinding.Set((void*)(void (*)(void*))&sub_0000000140F9E380, g_00000001415E9960[i]);
        {
            Text_140F97430 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "closest%c%d_float3_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)&sub_0000000140F9E330, g_00000001415E99A0[i]);
        {
            Text_140F97430 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "closest%c%d_float3_float_int_int_int_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)&sub_0000000140F92E20, g_00000001415E9A60[i]);
        {
            Text_140F97430 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "closest2%c%d_float3_float_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(const void*))&sub_0000000140F9E380, g_00000001415E9B60[i]);
        {
            Text_140F97430 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "sum%c%d_float3_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140F9E380, g_00000001415E9AE0[i]);
        {
            Text_140F97430 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "average%c%d_float3_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140F9E380, g_00000001415E9B20[i]);
        {
            Text_140F97430 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "min%c%d_float3_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140F9E380, g_00000001415E9AA0[i]);
        {
            Text_140F97430 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "max%c%d_float3_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(sub_0000000140F9E2F0_Args*, void*, sub_0000000140F9E2F0_Function))&sub_0000000140F9E2F0, g_00000001415E99E0[i]);
        {
            Text_140F97430 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "sumKernel%c%d_float3_float_samplerCurve1_int_SceneCtx_pCtxI", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(void*))&sub_0000000140F9E2F0, g_00000001415E9A20[i]);
        {
            Text_140F97430 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "averageKernel%c%d_float3_float_samplerCurve1_int_SceneCtx_pCtxI", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
    }
    tBinding.Set((void*)(void (*)(const void*, const void*))&sub_0000000140F9E380, (void*)&sub_0000000140F967F0);
    {
        Text_140F97430 tText;
        bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "sumDirectionalF3_float3_float_int_SceneCtx")), tBinding);
    }
    tBinding.Set((void*)(void (*)(const void*))&sub_0000000140F9E2F0, (void*)&sub_0000000140F969C0);
    {
        Text_140F97430 tText;
        bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F97430*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "sumDirectionalKernelF3_float3_float_samplerCurve1_int_SceneCtx_pCtxI")), tBinding);
    }
    return bLinked;
}
