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
struct Ref_140FC7670
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_140FC7670() {}
    __forceinline Ref_140FC7670(const Ref_140FC7670& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140FC7670()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_0000000140614050* operator->() const { return pShared; }
};

// A shared text.
struct Text_140FC7670
{
    Ref_140FC7670 tRef;                     // 0x00

    __forceinline Text_140FC7670() {}
    __forceinline Text_140FC7670(const Text_140FC7670& t) : tRef(t.tRef) {}
    __forceinline Text_140FC7670(Text_140FC7670&& t)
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
    __forceinline Text_140FC7670& operator=(Text_140FC7670 t)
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
    __forceinline TextView_141083170(const Text_140FC7670& t)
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

// What a function of the scripts is called, and its code with and without the index of the particle.
struct Row_140FC7670
{
    TextView_141083170 tName;               // 0x00
    void* pInt3Indexed;                     // 0x10
    void* pInt3Plain;                       // 0x18
    void* pIndexed;                         // 0x20
    void* pPlain;                           // 0x28
};
struct ShortRow_140FC7670
{
    TextView_141083170 tName;               // 0x00
    void* pIndexed;                         // 0x10
    void* pPlain;                           // 0x18
};
extern const Row_140FC7670 g_00000001416D1080[26];   // 0x00000001416D1080
extern const ShortRow_140FC7670 g_00000001416D1560[21];   // 0x00000001416D1560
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
void sub_0000000140FCF7A0();   // 0x0000000140FCF7A0
struct Descriptor_0000000140FCF980;
struct Value_0000000140FCF980;
void sub_0000000140FCF980(const Descriptor_0000000140FCF980* pSource, const Value_0000000140FCF980* pFirst, const Value_0000000140FCF980* pSecond);   // 0x0000000140FCF980
struct Descriptor_0000000140FCF9E0;
struct Value_0000000140FCF9E0;
void sub_0000000140FCF9E0(const Descriptor_0000000140FCF9E0* pSource, const Value_0000000140FCF9E0* pFirst, const Value_0000000140FCF9E0* pSecond);   // 0x0000000140FCF9E0
struct Descriptor_0000000140FCFA40;
struct Value_0000000140FCFA40;
void sub_0000000140FCFA40(const Descriptor_0000000140FCFA40* pSource, const Value_0000000140FCFA40* pFirst, const Value_0000000140FCFA40* pSecond);   // 0x0000000140FCFA40
void sub_0000000140FCFA40(void*);   // 0x0000000140FCFA40
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct D2Args14061D930Strc;
void sub_000000014061D930(D2Args14061D930Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x000000014061D930
void sub_000000014061D930(void*);   // 0x000000014061D930
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014061D930(const void*);   // 0x000000014061D930
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014061D930(void*, void*);   // 0x000000014061D930
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014061D930(const void*, void*);   // 0x000000014061D930
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Descriptor_140FCFCB0;
struct Value_140FCFCB0;
void sub_000000140FCFCB0(const Descriptor_140FCFCB0* pSource, const Value_140FCFCB0* pFirst, const Value_140FCFCB0* pSecond, const Value_140FCFCB0* pThird);   // 0x0000000140FCFCB0
void sub_0000000140FCFBC0();   // 0x0000000140FCFBC0
struct Descriptor_0000000140FCFAA0;
struct Value_0000000140FCFAA0;
void sub_0000000140FCFAA0(const Descriptor_0000000140FCFAA0* pSource, const Value_0000000140FCFAA0* pFirst, const Value_0000000140FCFAA0* pSecond);   // 0x0000000140FCFAA0
struct Descriptor_140FCFB00;
struct Value_140FCFB00;
void sub_000000140FCFB00(const Descriptor_140FCFB00* pSource, const Value_140FCFB00* pFirst, const Value_140FCFB00* pSecond, const Value_140FCFB00* pThird);   // 0x0000000140FCFB00
struct Descriptor_0000000140FCFB60;
struct Value_0000000140FCFB60;
void sub_0000000140FCFB60(const Descriptor_0000000140FCFB60* pSource, const Value_0000000140FCFB60* pFirst, const Value_0000000140FCFB60* pSecond);   // 0x0000000140FCFB60
void sub_0000000140FCF6D0();   // 0x0000000140FCF6D0
struct sub_00000001408B6BA0_Object;
void sub_00000001408B6BA0(sub_00000001408B6BA0_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x00000001408B6BA0
void sub_00000001408B6BA0(void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct sub_0000000140FCFD10_Key;
struct sub_0000000140FCFD10_Value;
void sub_0000000140FCFD10(const sub_0000000140FCFD10_Key* pKey, const sub_0000000140FCFD10_Value* pValue);   // 0x0000000140FCFD10
struct sub_0000000140FCFD60_Key;
struct sub_0000000140FCFD60_Value;
void sub_0000000140FCFD60(const sub_0000000140FCFD60_Key* pKey, const sub_0000000140FCFD60_Value* pValue);   // 0x0000000140FCFD60
struct sub_0000000140FCFDB0_Key;
struct sub_0000000140FCFDB0_Value;
void sub_0000000140FCFDB0(const sub_0000000140FCFDB0_Key* pKey, const sub_0000000140FCFDB0_Value* pValue);   // 0x0000000140FCFDB0
struct sub_0000000140FCFE00_Key;
struct sub_0000000140FCFE00_Value;
void sub_0000000140FCFE00(const sub_0000000140FCFE00_Key* pKey, const sub_0000000140FCFE00_Value* pValue);   // 0x0000000140FCFE00
struct Layout_140FCFE50;
struct Value_140FCFE50;
void sub_0000000140FCFE50(const Layout_140FCFE50* pLayout, const Value_140FCFE50* pValue);   // 0x0000000140FCFE50
struct Surface_140FCE8E0;
void sub_0000000140FCE8E0(Surface_140FCE8E0* pThis, void* pSource, void* pContext, long long nFlags);   // 0x0000000140FCE8E0
struct Surface_140FCE960;
void sub_0000000140FCE960(Surface_140FCE960* pThis, void* pSource, void* pContext);   // 0x0000000140FCE960
struct Descriptor_140FD0430;
void sub_0000000140FD03C0(const Descriptor_140FD0430* pFirst, void* pContext, const Descriptor_140FD0430* pSecond, long long nFlags);   // 0x0000000140FD03C0
void sub_0000000140FD0430(const Descriptor_140FD0430* pFirst, void* pContext, const Descriptor_140FD0430* pSecond);   // 0x0000000140FD0430
struct Descriptor_140FCFF10;
void sub_0000000140FCFEA0(const Descriptor_140FCFF10* pFirst, void* pContext, const Descriptor_140FCFF10* pSecond, long long nFlags);   // 0x0000000140FCFEA0
void sub_0000000140FCFF10(const Descriptor_140FCFF10* pFirst, void* pContext, const Descriptor_140FCFF10* pSecond);   // 0x0000000140FCFF10
struct Descriptor_140FCFFE0;
void sub_0000000140FCFF70(const Descriptor_140FCFFE0* pFirst, void* pContext, const Descriptor_140FCFFE0* pSecond, long long nFlags);   // 0x0000000140FCFF70
void sub_0000000140FCFFE0(const Descriptor_140FCFFE0* pFirst, void* pContext, const Descriptor_140FCFFE0* pSecond);   // 0x0000000140FCFFE0
struct Arguments_0000000140FD3CB0;
typedef void (*Function_0000000140FD3CB0)(void*, void*, void*, void*, void*, void*, void*);
void sub_0000000140FD3CB0(const Arguments_0000000140FD3CB0* pArguments, void* pUnused, Function_0000000140FD3CB0 pfnCall);   // 0x0000000140FD3CB0
void sub_0000000140FD3CB0(void*);   // 0x0000000140FD3CB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140FD0040;
void sub_0000000140FD0040(const Value_140FD0040& t1, void* pContext, const Value_140FD0040& t2, const Value_140FD0040& t3, const Value_140FD0040& t4, const Value_140FD0040& t5, void* pExtra);   // 0x0000000140FD0040
struct Call_1408B6BD0;
typedef void (*Handler_1408B6BD0)(void* pContext, void* pCode, void* pData, void* pSize, void* pUser, void* pResult);
void sub_00000001408B6BD0(Call_1408B6BD0* pCall, void* pUnused, Handler_1408B6BD0 pHandler);   // 0x00000001408B6BD0
void sub_00000001408B6BD0(void*);   // 0x00000001408B6BD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140FD0200;
void sub_0000000140FD0120(const Value_140FD0200& t1, void* pContext, const Value_140FD0200& t2, const Value_140FD0200& t3, const Value_140FD0200& t4, const Value_140FD0200& t5);   // 0x0000000140FD0120
void sub_0000000140FD0200(const Value_140FD0200& t1, void* pContext, const Value_140FD0200& t2, const Value_140FD0200& t3, const Value_140FD0200& t4, const Value_140FD0200& t5, void* pExtra);   // 0x0000000140FD0200
void sub_0000000140FD02E0(const Value_140FD0200& t1, void* pContext, const Value_140FD0200& t2, const Value_140FD0200& t3, const Value_140FD0200& t4, const Value_140FD0200& t5);   // 0x0000000140FD02E0
struct Descriptor_140FD0500;
void sub_0000000140FD0490(const Descriptor_140FD0500* pFirst, void* pContext, const Descriptor_140FD0500* pSecond, long long nFlags);   // 0x0000000140FD0490
void sub_0000000140FD0500(const Descriptor_140FD0500* pFirst, void* pContext, const Descriptor_140FD0500* pSecond);   // 0x0000000140FD0500
struct Descriptor_140FD05D0;
void sub_0000000140FD0560(const Descriptor_140FD05D0* pFirst, void* pContext, const Descriptor_140FD05D0* pSecond, long long nFlags);   // 0x0000000140FD0560
void sub_0000000140FD05D0(const Descriptor_140FD05D0* pFirst, void* pContext, const Descriptor_140FD05D0* pSecond);   // 0x0000000140FD05D0


// Links the script functions of a shape, and those of a sampler of shapes for one particle and for many, to their code.
// 0x0000000140FC7670
bool sub_0000000140FC7670()
{
    Binding_141083170 tBinding;
    tBinding.Set((void*)(void (*)(Obj1408B6BB0*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_00000001408B6BB0, (void*)&sub_0000000140FCF7A0);
    const bool bFirst = Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsBox_int_float2", 32), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140FCF980);
    bool bLinked = Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsBoxRegular_int_int", 36), tBinding);
    bLinked &= bFirst;
    tBinding.SetFunction((void*)&sub_0000000140FCF9E0);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsSphere_float2_float", 37), tBinding);
    tBinding.SetFunction((void*)(void (*)(const Descriptor_0000000140FCFA40*, const Value_0000000140FCFA40*, const Value_0000000140FCFA40*))&sub_0000000140FCFA40);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsSphereRegular_int_int", 39), tBinding);
    tBinding.Set((void*)(void (*)(D2Args14061D930Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_000000014061D930, (void*)&sub_000000140FCFCB0);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsCylinder_float_float_float", 44), tBinding);
    tBinding.Set((void*)(void (*)(Obj1408B6BB0*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_00000001408B6BB0, (void*)(void (*)(void*))&sub_0000000140FCFA40);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsCylinderRegular_int_int", 41), tBinding);
    tBinding.Set((void*)(void (*)(D2Args14061D930Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_000000014061D930, (void*)&sub_0000000140FCFBC0);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsCapsule_float_float_float", 43), tBinding);
    tBinding.Set((void*)(void (*)(Obj1408B6BB0*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_00000001408B6BB0, (void*)&sub_0000000140FCFAA0);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsCone_float_float", 34), tBinding);
    tBinding.Set((void*)(void (*)(D2Args14061D930Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_000000014061D930, (void*)&sub_000000140FCFB00);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsCone_float_float_float", 40), tBinding);
    tBinding.Set((void*)(void (*)(Obj1408B6BB0*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_00000001408B6BB0, (void*)&sub_0000000140FCFB60);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsConeRegular_int_int", 37), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140FCF6D0);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.buildPCoordsMesh_int_float3", 33), tBinding);
    tBinding.Set((void*)(void (*)(sub_00000001408B6BA0_Object*, void*, void (*)(void*, void*)))&sub_00000001408B6BA0, (void*)&sub_0000000140FCFD10);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.disassemblePCoordsBoxSurface_int3", 39), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140FCFD60);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.disassemblePCoordsSphere_int3", 35), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140FCFDB0);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.disassemblePCoordsCylinder_int3", 37), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140FCFE00);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.disassemblePCoordsCapsule_int3", 36), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140FCFE50);
    bLinked &= Link(TextView_141083170(), TextView_141083170("shape.disassemblePCoordsCone_int3", 33), tBinding);
    const TextView_141083170 tScope("samplerShape", 12);
    for (unsigned int nWay = 0; nWay < 2; ++nWay)
    {
        const char* szEnd = nWay == 0 ? g_00000001415F6C40 : "_pCtxI";
        for (unsigned int i = 0; i < 26; ++i)
        {
            if (nWay)
                tBinding.Set((void*)(void (*)(void*))&sub_000000014061D930, g_00000001416D1080[i].pIndexed);
            else
                tBinding.Set((void*)(void (*)(void*))&sub_00000001408B6BB0, g_00000001416D1080[i].pPlain);
            {
                Text_140FC7670 tText;
                { const bool bOld = bLinked; bLinked = Link(tScope, TextView_141083170(*(const Text_140FC7670*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s_RandCtx%s", g_00000001416D1080[i].tName.pText, szEnd)), tBinding); bLinked &= bOld; }
            }
            if (nWay)
                tBinding.Set((void*)(void (*)(const void*))&sub_000000014061D930, g_00000001416D1080[i].pInt3Indexed);
            else
                tBinding.Set((void*)(void (*)(const void*))&sub_00000001408B6BB0, g_00000001416D1080[i].pInt3Plain);
            {
                Text_140FC7670 tText;
                { const bool bOld = bLinked; bLinked = Link(tScope, TextView_141083170(*(const Text_140FC7670*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s_%s%s", g_00000001416D1080[i].tName.pText, "int3", szEnd)), tBinding); bLinked &= bOld; }
            }
        }
        for (unsigned int i = 0; i < 21; ++i)
        {
            if (nWay)
                tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001408B6BB0, g_00000001416D1560[i].pIndexed);
            else
                tBinding.Set((void*)(void (*)(void*))&sub_00000001408B6BA0, g_00000001416D1560[i].pPlain);
            {
                Text_140FC7670 tText;
                bLinked &= Link(tScope, TextView_141083170(*(const Text_140FC7670*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s%s", g_00000001416D1560[i].tName.pText, szEnd)), tBinding);
            }
        }
        if (nWay)
            tBinding.Set((void*)(void (*)(void*, void*))&sub_000000014061D930, (void*)&sub_0000000140FCE8E0);
        else
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FCE960);
        bLinked = Link(tScope, nWay ? TextView_141083170("samplePCoords_RandCtx_pCtxI", 27) : TextView_141083170("samplePCoords_RandCtx", 21), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_000000014061D930, (void*)&sub_0000000140FD03C0);
        else
            tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FD0430);
        bLinked = Link(tScope, nWay ? TextView_141083170("sampleSurfacePCoordsFromUV_float2_pCtxI", 39) : TextView_141083170("sampleSurfacePCoordsFromUV_float2", 33), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_000000014061D930, (void*)&sub_0000000140FCFEA0);
        else
            tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FCFF10);
        bLinked = Link(tScope, nWay ? TextView_141083170("sampleDistanceField_float3_pCtxI", 32) : TextView_141083170("sampleDistanceField_float3", 26), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_000000014061D930, (void*)&sub_0000000140FCFF70);
        else
            tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FCFFE0);
        bLinked = Link(tScope, nWay ? TextView_141083170("contains_float3_pCtxI", 21) : TextView_141083170("contains_float3", 15), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const Arguments_0000000140FD3CB0*, void*, Function_0000000140FD3CB0))&sub_0000000140FD3CB0, (void*)&sub_0000000140FD0040);
        else
            tBinding.Set((void*)(void (*)(Call_1408B6BD0*, void*, Handler_1408B6BD0))&sub_00000001408B6BD0, (void*)&sub_0000000140FD0120);
        bLinked = Link(tScope, nWay ? TextView_141083170("intersect_float3_float3_float_bool_pCtxI", 40) : TextView_141083170("intersect_float3_float3_float_bool", 34), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(void*))&sub_0000000140FD3CB0, (void*)&sub_0000000140FD0200);
        else
            tBinding.Set((void*)(void (*)(void*))&sub_00000001408B6BD0, (void*)&sub_0000000140FD02E0);
        bLinked = Link(tScope, nWay ? TextView_141083170("intersectPCoords_float3_float3_float_bool_pCtxI", 47) : TextView_141083170("intersectPCoords_float3_float3_float_bool", 41), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_000000014061D930, (void*)&sub_0000000140FD0490);
        else
            tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FD0500);
        bLinked = Link(tScope, nWay ? TextView_141083170("project_float3_pCtxI", 20) : TextView_141083170("project_float3", 14), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_000000014061D930, (void*)&sub_0000000140FD0560);
        else
            tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FD05D0);
        bLinked = Link(tScope, nWay ? TextView_141083170("projectPCoords_float3_pCtxI", 27) : TextView_141083170("projectPCoords_float3", 21), tBinding) & bLinked;
    }
    return bLinked;
}
