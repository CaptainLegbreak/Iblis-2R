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
struct Ref_140F433A0
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_140F433A0() {}
    __forceinline Ref_140F433A0(const Ref_140F433A0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140F433A0()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_140F433A0
{
    Ref_140F433A0 tRef;                     // 0x00

    __forceinline Text_140F433A0() {}
    __forceinline Text_140F433A0(const Text_140F433A0& t) : tRef(t.tRef) {}
    __forceinline Text_140F433A0(Text_140F433A0&& t)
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
    __forceinline Text_140F433A0& operator=(Text_140F433A0 t)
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
    __forceinline TextView_140FFEEA0(const Text_140F433A0& t)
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

// What a function of the scripts is called, and its code with and without the index of the particle.
struct Row_140F433A0
{
    TextView_140FFEEA0 tName;               // 0x00
    void* pInt3Indexed;                     // 0x10
    void* pInt3Plain;                       // 0x18
    void* pIndexed;                         // 0x20
    void* pPlain;                           // 0x28
};
struct ShortRow_140F433A0
{
    TextView_140FFEEA0 tName;               // 0x00
    void* pIndexed;                         // 0x10
    void* pPlain;                           // 0x18
};
extern const Row_140F433A0 g_00000001416D1080[26];   // 0x00000001416D1080
extern const ShortRow_140F433A0 g_00000001416D1560[21];   // 0x00000001416D1560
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
void sub_0000000140F4B4D0();   // 0x0000000140F4B4D0
struct Descriptor_0000000140F4B6B0;
struct Value_0000000140F4B6B0;
void sub_0000000140F4B6B0(const Descriptor_0000000140F4B6B0* pSource, const Value_0000000140F4B6B0* pFirst, const Value_0000000140F4B6B0* pSecond);   // 0x0000000140F4B6B0
struct Descriptor_0000000140F4B710;
struct Value_0000000140F4B710;
void sub_0000000140F4B710(const Descriptor_0000000140F4B710* pSource, const Value_0000000140F4B710* pFirst, const Value_0000000140F4B710* pSecond);   // 0x0000000140F4B710
struct Descriptor_0000000140F4B770;
struct Value_0000000140F4B770;
void sub_0000000140F4B770(const Descriptor_0000000140F4B770* pSource, const Value_0000000140F4B770* pFirst, const Value_0000000140F4B770* pSecond);   // 0x0000000140F4B770
void sub_0000000140F4B770(void*);   // 0x0000000140F4B770
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct D2Args1405ADFD0Strc;
void sub_00000001405ADFD0(D2Args1405ADFD0Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x00000001405ADFD0
void sub_00000001405ADFD0(void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001405ADFD0(const void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001405ADFD0(void*, void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001405ADFD0(const void*, void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Descriptor_140F4B9E0;
struct Value_140F4B9E0;
void sub_000000140FCFCB0(const Descriptor_140F4B9E0* pSource, const Value_140F4B9E0* pFirst, const Value_140F4B9E0* pSecond, const Value_140F4B9E0* pThird);   // 0x0000000140F4B9E0
void sub_0000000140F4B8F0();   // 0x0000000140F4B8F0
struct Descriptor_0000000140F4B7D0;
struct Value_0000000140F4B7D0;
void sub_0000000140F4B7D0(const Descriptor_0000000140F4B7D0* pSource, const Value_0000000140F4B7D0* pFirst, const Value_0000000140F4B7D0* pSecond);   // 0x0000000140F4B7D0
struct Descriptor_140F4B830;
struct Value_140F4B830;
void sub_000000140FCFB00(const Descriptor_140F4B830* pSource, const Value_140F4B830* pFirst, const Value_140F4B830* pSecond, const Value_140F4B830* pThird);   // 0x0000000140F4B830
struct Descriptor_0000000140F4B890;
struct Value_0000000140F4B890;
void sub_0000000140F4B890(const Descriptor_0000000140F4B890* pSource, const Value_0000000140F4B890* pFirst, const Value_0000000140F4B890* pSecond);   // 0x0000000140F4B890
void sub_0000000140F4B400();   // 0x0000000140F4B400
struct sub_0000000140845720_Object;
void sub_0000000140845720(sub_0000000140845720_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x0000000140845720
void sub_0000000140845720(void*);   // 0x0000000140845720
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct sub_0000000140F4BA40_Key;
struct sub_0000000140F4BA40_Value;
void sub_0000000140F4BA40(const sub_0000000140F4BA40_Key* pKey, const sub_0000000140F4BA40_Value* pValue);   // 0x0000000140F4BA40
struct sub_0000000140F4BA90_Key;
struct sub_0000000140F4BA90_Value;
void sub_0000000140F4BA90(const sub_0000000140F4BA90_Key* pKey, const sub_0000000140F4BA90_Value* pValue);   // 0x0000000140F4BA90
struct sub_0000000140F4BAE0_Key;
struct sub_0000000140F4BAE0_Value;
void sub_0000000140F4BAE0(const sub_0000000140F4BAE0_Key* pKey, const sub_0000000140F4BAE0_Value* pValue);   // 0x0000000140F4BAE0
struct sub_0000000140F4BB30_Key;
struct sub_0000000140F4BB30_Value;
void sub_0000000140F4BB30(const sub_0000000140F4BB30_Key* pKey, const sub_0000000140F4BB30_Value* pValue);   // 0x0000000140F4BB30
struct Layout_140F4BB80;
struct Value_140F4BB80;
void sub_0000000140F4BB80(const Layout_140F4BB80* pLayout, const Value_140F4BB80* pValue);   // 0x0000000140F4BB80
struct Surface_140F4A610;
void sub_0000000140F4A610(Surface_140F4A610* pThis, void* pSource, void* pContext, long long nFlags);   // 0x0000000140F4A610
struct Surface_140F4A690;
void sub_0000000140F4A690(Surface_140F4A690* pThis, void* pSource, void* pContext);   // 0x0000000140F4A690
struct Descriptor_140F4C160;
void sub_0000000140F4C0F0(const Descriptor_140F4C160* pFirst, void* pContext, const Descriptor_140F4C160* pSecond, long long nFlags);   // 0x0000000140F4C0F0
void sub_0000000140F4C160(const Descriptor_140F4C160* pFirst, void* pContext, const Descriptor_140F4C160* pSecond);   // 0x0000000140F4C160
struct Descriptor_140F4BC40;
void sub_0000000140F4BBD0(const Descriptor_140F4BC40* pFirst, void* pContext, const Descriptor_140F4BC40* pSecond, long long nFlags);   // 0x0000000140F4BBD0
void sub_0000000140F4BC40(const Descriptor_140F4BC40* pFirst, void* pContext, const Descriptor_140F4BC40* pSecond);   // 0x0000000140F4BC40
struct Descriptor_140F4BD10;
void sub_0000000140F4BCA0(const Descriptor_140F4BD10* pFirst, void* pContext, const Descriptor_140F4BD10* pSecond, long long nFlags);   // 0x0000000140F4BCA0
void sub_0000000140F4BD10(const Descriptor_140F4BD10* pFirst, void* pContext, const Descriptor_140F4BD10* pSecond);   // 0x0000000140F4BD10
struct Arguments_0000000140F4F9E0;
typedef void (*Function_0000000140F4F9E0)(void*, void*, void*, void*, void*, void*, void*);
void sub_0000000140F4F9E0(const Arguments_0000000140F4F9E0* pArguments, void* pUnused, Function_0000000140F4F9E0 pfnCall);   // 0x0000000140F4F9E0
void sub_0000000140F4F9E0(void*);   // 0x0000000140F4F9E0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140F4BD70;
void sub_0000000140F4BD70(const Value_140F4BD70& t1, void* pContext, const Value_140F4BD70& t2, const Value_140F4BD70& t3, const Value_140F4BD70& t4, const Value_140F4BD70& t5, void* pExtra);   // 0x0000000140F4BD70
struct Call_140845750;
typedef void (*Handler_140845750)(void* pContext, void* pCode, void* pData, void* pSize, void* pUser, void* pResult);
void sub_0000000140845750(Call_140845750* pCall, void* pUnused, Handler_140845750 pHandler);   // 0x0000000140845750
void sub_0000000140845750(void*);   // 0x0000000140845750
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140F4BF30;
void sub_0000000140F4BE50(const Value_140F4BF30& t1, void* pContext, const Value_140F4BF30& t2, const Value_140F4BF30& t3, const Value_140F4BF30& t4, const Value_140F4BF30& t5);   // 0x0000000140F4BE50
void sub_0000000140F4BF30(const Value_140F4BF30& t1, void* pContext, const Value_140F4BF30& t2, const Value_140F4BF30& t3, const Value_140F4BF30& t4, const Value_140F4BF30& t5, void* pExtra);   // 0x0000000140F4BF30
void sub_0000000140F4C010(const Value_140F4BF30& t1, void* pContext, const Value_140F4BF30& t2, const Value_140F4BF30& t3, const Value_140F4BF30& t4, const Value_140F4BF30& t5);   // 0x0000000140F4C010
struct Descriptor_140F4C230;
void sub_0000000140F4C1C0(const Descriptor_140F4C230* pFirst, void* pContext, const Descriptor_140F4C230* pSecond, long long nFlags);   // 0x0000000140F4C1C0
void sub_0000000140F4C230(const Descriptor_140F4C230* pFirst, void* pContext, const Descriptor_140F4C230* pSecond);   // 0x0000000140F4C230
struct Descriptor_140F4C300;
void sub_0000000140F4C290(const Descriptor_140F4C300* pFirst, void* pContext, const Descriptor_140F4C300* pSecond, long long nFlags);   // 0x0000000140F4C290
void sub_0000000140F4C300(const Descriptor_140F4C300* pFirst, void* pContext, const Descriptor_140F4C300* pSecond);   // 0x0000000140F4C300


// Links the script functions of a shape, and those of a sampler of shapes for one particle and for many, to their code.
// 0x0000000140F433A0
bool sub_0000000140F433A0()
{
    Binding_140FFEEA0 tBinding;
    tBinding.Set((void*)(void (*)(Obj140845730*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_0000000140845730, (void*)&sub_0000000140F4B4D0);
    const bool bFirst = Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsBox_int_float2", 32), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140F4B6B0);
    bool bLinked = Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsBoxRegular_int_int", 36), tBinding);
    bLinked &= bFirst;
    tBinding.SetFunction((void*)&sub_0000000140F4B710);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsSphere_float2_float", 37), tBinding);
    tBinding.SetFunction((void*)(void (*)(const Descriptor_0000000140F4B770*, const Value_0000000140F4B770*, const Value_0000000140F4B770*))&sub_0000000140F4B770);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsSphereRegular_int_int", 39), tBinding);
    tBinding.Set((void*)(void (*)(D2Args1405ADFD0Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_00000001405ADFD0, (void*)&sub_000000140FCFCB0);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsCylinder_float_float_float", 44), tBinding);
    tBinding.Set((void*)(void (*)(Obj140845730*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_0000000140845730, (void*)(void (*)(void*))&sub_0000000140F4B770);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsCylinderRegular_int_int", 41), tBinding);
    tBinding.Set((void*)(void (*)(D2Args1405ADFD0Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_00000001405ADFD0, (void*)&sub_0000000140F4B8F0);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsCapsule_float_float_float", 43), tBinding);
    tBinding.Set((void*)(void (*)(Obj140845730*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_0000000140845730, (void*)&sub_0000000140F4B7D0);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsCone_float_float", 34), tBinding);
    tBinding.Set((void*)(void (*)(D2Args1405ADFD0Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_00000001405ADFD0, (void*)&sub_000000140FCFB00);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsCone_float_float_float", 40), tBinding);
    tBinding.Set((void*)(void (*)(Obj140845730*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_0000000140845730, (void*)&sub_0000000140F4B890);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsConeRegular_int_int", 37), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140F4B400);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.buildPCoordsMesh_int_float3", 33), tBinding);
    tBinding.Set((void*)(void (*)(sub_0000000140845720_Object*, void*, void (*)(void*, void*)))&sub_0000000140845720, (void*)&sub_0000000140F4BA40);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.disassemblePCoordsBoxSurface_int3", 39), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140F4BA90);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.disassemblePCoordsSphere_int3", 35), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140F4BAE0);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.disassemblePCoordsCylinder_int3", 37), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140F4BB30);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.disassemblePCoordsCapsule_int3", 36), tBinding);
    tBinding.SetFunction((void*)&sub_0000000140F4BB80);
    bLinked &= Link(TextView_140FFEEA0(), TextView_140FFEEA0("shape.disassemblePCoordsCone_int3", 33), tBinding);
    const TextView_140FFEEA0 tScope("samplerShape", 12);
    for (unsigned int nWay = 0; nWay < 2; ++nWay)
    {
        const char* szEnd = nWay == 0 ? g_0000000141568C30 : "_pCtxI";
        for (unsigned int i = 0; i < 26; ++i)
        {
            if (nWay)
                tBinding.Set((void*)(void (*)(void*))&sub_00000001405ADFD0, g_00000001416D1080[i].pIndexed);
            else
                tBinding.Set((void*)(void (*)(void*))&sub_0000000140845730, g_00000001416D1080[i].pPlain);
            {
                Text_140F433A0 tText;
                { const bool bOld = bLinked; bLinked = Link(tScope, TextView_140FFEEA0(*(const Text_140F433A0*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s_RandCtx%s", g_00000001416D1080[i].tName.pText, szEnd)), tBinding); bLinked &= bOld; }
            }
            if (nWay)
                tBinding.Set((void*)(void (*)(const void*))&sub_00000001405ADFD0, g_00000001416D1080[i].pInt3Indexed);
            else
                tBinding.Set((void*)(void (*)(const void*))&sub_0000000140845730, g_00000001416D1080[i].pInt3Plain);
            {
                Text_140F433A0 tText;
                { const bool bOld = bLinked; bLinked = Link(tScope, TextView_140FFEEA0(*(const Text_140F433A0*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s_%s%s", g_00000001416D1080[i].tName.pText, "int3", szEnd)), tBinding); bLinked &= bOld; }
            }
        }
        for (unsigned int i = 0; i < 21; ++i)
        {
            if (nWay)
                tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140845730, g_00000001416D1560[i].pIndexed);
            else
                tBinding.Set((void*)(void (*)(void*))&sub_0000000140845720, g_00000001416D1560[i].pPlain);
            {
                Text_140F433A0 tText;
                bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F433A0*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s%s", g_00000001416D1560[i].tName.pText, szEnd)), tBinding);
            }
        }
        if (nWay)
            tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F4A610);
        else
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140845730, (void*)&sub_0000000140F4A690);
        bLinked = Link(tScope, nWay ? TextView_140FFEEA0("samplePCoords_RandCtx_pCtxI", 27) : TextView_140FFEEA0("samplePCoords_RandCtx", 21), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F4C0F0);
        else
            tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140845730, (void*)&sub_0000000140F4C160);
        bLinked = Link(tScope, nWay ? TextView_140FFEEA0("sampleSurfacePCoordsFromUV_float2_pCtxI", 39) : TextView_140FFEEA0("sampleSurfacePCoordsFromUV_float2", 33), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F4BBD0);
        else
            tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140845730, (void*)&sub_0000000140F4BC40);
        bLinked = Link(tScope, nWay ? TextView_140FFEEA0("sampleDistanceField_float3_pCtxI", 32) : TextView_140FFEEA0("sampleDistanceField_float3", 26), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F4BCA0);
        else
            tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140845730, (void*)&sub_0000000140F4BD10);
        bLinked = Link(tScope, nWay ? TextView_140FFEEA0("contains_float3_pCtxI", 21) : TextView_140FFEEA0("contains_float3", 15), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const Arguments_0000000140F4F9E0*, void*, Function_0000000140F4F9E0))&sub_0000000140F4F9E0, (void*)&sub_0000000140F4BD70);
        else
            tBinding.Set((void*)(void (*)(Call_140845750*, void*, Handler_140845750))&sub_0000000140845750, (void*)&sub_0000000140F4BE50);
        bLinked = Link(tScope, nWay ? TextView_140FFEEA0("intersect_float3_float3_float_bool_pCtxI", 40) : TextView_140FFEEA0("intersect_float3_float3_float_bool", 34), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(void*))&sub_0000000140F4F9E0, (void*)&sub_0000000140F4BF30);
        else
            tBinding.Set((void*)(void (*)(void*))&sub_0000000140845750, (void*)&sub_0000000140F4C010);
        bLinked = Link(tScope, nWay ? TextView_140FFEEA0("intersectPCoords_float3_float3_float_bool_pCtxI", 47) : TextView_140FFEEA0("intersectPCoords_float3_float3_float_bool", 41), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F4C1C0);
        else
            tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140845730, (void*)&sub_0000000140F4C230);
        bLinked = Link(tScope, nWay ? TextView_140FFEEA0("project_float3_pCtxI", 20) : TextView_140FFEEA0("project_float3", 14), tBinding) & bLinked;
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F4C290);
        else
            tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140845730, (void*)&sub_0000000140F4C300);
        bLinked = Link(tScope, nWay ? TextView_140FFEEA0("projectPCoords_float3_pCtxI", 27) : TextView_140FFEEA0("projectPCoords_float3", 21), tBinding) & bLinked;
    }
    return bLinked;
}
