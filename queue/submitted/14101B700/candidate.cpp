// iblis: std:c++17
#include <atomic>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern int g_0000000141D38140;   // 0x0000000141D38140
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_0000000140614050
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
        if (g_0000000141DE7278)
            g_0000000141DE7278(this, 0);
        else
            sub_00000001407E3030(this, 0);
    }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0


// Holds a counted object.
struct Ref_14101B700
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_14101B700() {}
    __forceinline Ref_14101B700(const Ref_14101B700& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_14101B700()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_0000000140614050* operator->() const { return pShared; }
};

// A shared text.
struct Text_14101B700
{
    Ref_14101B700 tRef;                     // 0x00

    __forceinline Text_14101B700() {}
    __forceinline Text_14101B700(const Text_14101B700& t) : tRef(t.tRef) {}
    __forceinline Text_14101B700(Text_14101B700&& t)
    {
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = nullptr;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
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
    __forceinline Text_14101B700& operator=(Text_14101B700 t)
    {
        Shared_0000000140614050* pOld = tRef.pShared;
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = pOld;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
        return *this;
    }
};

// Characters that need not end in a zero.
struct TextView_141083170
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline TextView_141083170() : pText(nullptr), nLength(0) {}
    __forceinline TextView_141083170(const char* p, unsigned int n) : pText(p), nLength(n) {}
    __forceinline TextView_141083170(const Text_14101B700& t)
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
SharedRef_0000000140614050* sub_00000001407E4DB0(SharedRef_0000000140614050* pOut, const char* pFormat, ...);   // 0x00000001407E4DB0

struct SharedPtr_141083170
{
    Shared_0000000140614050* p;

    __forceinline SharedPtr_141083170() : p(nullptr) {}
    __forceinline ~SharedPtr_141083170()
    {
        Shared_0000000140614050* pOld = p;
        if (pOld)
            pOld->Release();
    }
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

    __forceinline void Set(void* pNewUnpack, void* pNewFunction)
    {
        pUnpack = pNewUnpack;
        pFunction = pNewFunction;
        nIndex = g_0000000141D38140;
    }
};
struct Table_1407E7620;
extern Table_1407E7620* g_0000000141DE7250;   // 0x0000000141DE7250
char sub_00000001407E3B20(Table_1407E7620* pTable, const Symbol_141083170* pSymbol, const Binding_141083170* pBinding);   // 0x00000001407E3B20

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// One entry of the pixel format table, indexed by format + 1.
struct FormatInfo_140F6B630
{
    unsigned int nKind;                     // 0x00
    bool bFloat;                            // 0x04
    char pad05[0xB];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140F6B630 g_000000014165B130[];   // 0x000000014165B130
// A type of the scripts.
struct TypeInfo_14101B700
{
    const char* szName;                     // 0x00
    int aKind[4];                           // 0x08
};
extern const TypeInfo_14101B700 g_000000014165AE30[];   // 0x000000014165AE30
// The script type of a kind, by kind + 1.
extern const int g_000000014165B090[];   // 0x000000014165B090
// The first kind of the vectors that a kind belongs to, by kind + 1. 0 for none.
extern const unsigned char g_000000014165ADF8[];   // 0x000000014165ADF8
extern void* const g_00000001416D1BB0[8];   // 0x00000001416D1BB0
extern void* const g_00000001416D1B70[8];   // 0x00000001416D1B70
extern void* const g_00000001416D1CB0[8];   // 0x00000001416D1CB0
extern void* const g_00000001416D1B30[8];   // 0x00000001416D1B30
extern void* const g_00000001416D1AF0[8];   // 0x00000001416D1AF0
extern void* const g_00000001416D1AB0[8];   // 0x00000001416D1AB0
extern void* const g_00000001416D1C70[8];   // 0x00000001416D1C70
extern void* const g_00000001416D1C30[8];   // 0x00000001416D1C30
extern void* const g_00000001416D1BF0[8];   // 0x00000001416D1BF0

struct Args_14061D950;
typedef void (*Callback_14061D950)(void* a, void* b, void* c, void* d, void* e);
void sub_000000014061D950(Args_14061D950* pArgs, void* pUnused, Callback_14061D950 pfnCallback);   // 0x000000014061D950
void sub_000000014101A420();   // 0x000000014101A420
struct Call_1408B6BD0;
typedef void (*Handler_1408B6BD0)(void* pContext, void* pCode, void* pData, void* pSize, void* pUser, void* pResult);
void sub_00000001408B6BD0(Call_1408B6BD0* pCall, void* pUnused, Handler_1408B6BD0 pHandler);   // 0x00000001408B6BD0
struct Strided_14101A640;
void sub_000000014101A640(Strided_14101A640* pArray, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x000000014101A640
struct Obj1408B6BB0;
void sub_00000001408B6BB0(Obj1408B6BB0* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x00000001408B6BB0
void sub_000000014101ADD0();   // 0x000000014101ADD0
struct D2Args14061D930Strc;
void sub_000000014061D930(D2Args14061D930Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x000000014061D930
void sub_000000014101B380();   // 0x000000014101B380
struct sub_0000000141022650_Args;
typedef void (*sub_0000000141022650_Fn)(void*, void*, void*, void*, int, void*);
void sub_0000000141022650(sub_0000000141022650_Args* pArgs, void* pUnused, sub_0000000141022650_Fn pfnCall);   // 0x0000000141022650
void sub_0000000141022650(void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(const void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(void*, void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(const void*, void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(void*, const void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(const void*, const void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014101B120();   // 0x000000014101B120
struct Arguments_0000000141022600;
typedef void (*Function_0000000141022600)(void*, void*, void*, void*, int, int, int, int, void*);
void sub_0000000141022600(Arguments_0000000141022600* pArgs, void* pUnused, Function_0000000141022600 pfnCall);   // 0x0000000141022600
struct Args_0170F0;
typedef void* (*Call_0170F0)(void*, void*, void*, void*, void*, int, void*);
void* sub_00000001410170F0(Args_0170F0* pArgs, void* pUnused, Call_0170F0 pfnCall);   // 0x00000001410170F0
struct sub_00000001410225C0_Args;
typedef void (*sub_00000001410225C0_Function)(void*, void*, void*, void*, void*, int, void*, void*);
void sub_00000001410225C0(sub_00000001410225C0_Args* pArgs, void* pUnused, sub_00000001410225C0_Function pfnCall);   // 0x00000001410225C0
void sub_00000001410225C0(void*);   // 0x00000001410225C0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410225C0(const void*);   // 0x00000001410225C0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014101AAC0();   // 0x000000014101AAC0
struct Target_14101AC90;
struct Indices_14101AC90;
void sub_000000014101AC90(Target_14101AC90* pTarget, Indices_14101AC90* pIndices, void* pArg3, void* pArg4, void* pArg5, unsigned int nEntry, void* pArg7, void* pArg8);   // 0x000000014101AC90


// Links the script functions that look things up in a spatial layer to their code.
// 0x000000014101B700
bool sub_000000014101B700()
{
    Binding_141083170 tBinding;
    const TextView_141083170 tScope("SpatialLayerType", 16);
    tBinding.Set((void*)&sub_000000014061D950, (void*)&sub_000000014101A420);
    const bool bFirst = Link(tScope, TextView_141083170("neighborCount_float3_float_SceneCtx", 35), tBinding);
    tBinding.Set((void*)&sub_00000001408B6BD0, (void*)&sub_000000014101A640);
    bool bLinked = Link(tScope, TextView_141083170("neighborCount2_float3_float_float_SceneCtx", 42), tBinding);
    bLinked &= bFirst;
    tBinding.Set((void*)&sub_00000001408B6BB0, (void*)&sub_000000014101ADD0);
    bLinked &= Link(tScope, TextView_141083170("allocatePayload_pCtxS", 21), tBinding);
    tBinding.Set((void*)&sub_000000014061D930, (void*)&sub_000000014101B380);
    bLinked &= Link(tScope, TextView_141083170("insert_int_float3_pCtxS", 23), tBinding);
    for (unsigned int i = 0; i < 8; ++i)
    {
        // The number of the kind, float or int with 1 to 4 components, plus 1.
        const unsigned int nFirst = g_000000014165ADF8[(i < 4 ? 0x1F : 0x19) + 1];
        const unsigned int nKind = nFirst ? nFirst + 1 + (i & 3) : (i < 4 ? 0x1F : 0x19) + 1;
        const FormatInfo_140F6B630& tInfo = g_000000014165B130[nKind];
        tBinding.Set((void*)(void (*)(sub_0000000141022650_Args*, void*, sub_0000000141022650_Fn))&sub_0000000141022650, (void*)&sub_000000014101B120);
        {
            Text_14101B700 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "appendPayloadSL_int_%s_int_pCtxS", g_000000014165AE30[g_000000014165B090[tInfo.nKind + 1]].szName)), tBinding);
        }
        tBinding.Set((void*)(void (*)(void*))&sub_0000000141022650, g_00000001416D1BB0[i]);
        {
            Text_14101B700 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "closest%c%d_float3_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)&sub_0000000141022600, g_00000001416D1B70[i]);
        {
            Text_14101B700 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "closest%c%d_float3_float_int_int_int_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)&sub_00000001410170F0, g_00000001416D1CB0[i]);
        {
            Text_14101B700 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "closest2%c%d_float3_float_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(const void*))&sub_0000000141022650, g_00000001416D1B30[i]);
        {
            Text_14101B700 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "sum%c%d_float3_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000141022650, g_00000001416D1AF0[i]);
        {
            Text_14101B700 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "average%c%d_float3_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000141022650, g_00000001416D1AB0[i]);
        {
            Text_14101B700 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "min%c%d_float3_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000141022650, g_00000001416D1C70[i]);
        {
            Text_14101B700 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "max%c%d_float3_float_int_SceneCtx", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(sub_00000001410225C0_Args*, void*, sub_00000001410225C0_Function))&sub_00000001410225C0, g_00000001416D1C30[i]);
        {
            Text_14101B700 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "sumKernel%c%d_float3_float_samplerCurve1_int_SceneCtx_pCtxI", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
        tBinding.Set((void*)(void (*)(void*))&sub_00000001410225C0, g_00000001416D1BF0[i]);
        {
            Text_14101B700 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "averageKernel%c%d_float3_float_samplerCurve1_int_SceneCtx_pCtxI", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords)), tBinding);
        }
    }
    tBinding.Set((void*)(void (*)(const void*, const void*))&sub_0000000141022650, (void*)&sub_000000014101AAC0);
    {
        Text_14101B700 tText;
        bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "sumDirectionalF3_float3_float_int_SceneCtx")), tBinding);
    }
    tBinding.Set((void*)(void (*)(const void*))&sub_00000001410225C0, (void*)&sub_000000014101AC90);
    {
        Text_14101B700 tText;
        bLinked &= Link(tScope, TextView_141083170(*(const Text_14101B700*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "sumDirectionalKernelF3_float3_float_samplerCurve1_int_SceneCtx_pCtxI")), tBinding);
    }
    return bLinked;
}
