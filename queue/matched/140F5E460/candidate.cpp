// iblis: std:c++17
#include <atomic>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern int g_0000000141C48F60;   // 0x0000000141C48F60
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
struct Ref_140F5E460
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_140F5E460() {}
    __forceinline Ref_140F5E460(const Ref_140F5E460& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140F5E460()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_140F5E460
{
    Ref_140F5E460 tRef;                     // 0x00

    __forceinline Text_140F5E460() {}
    __forceinline Text_140F5E460(const Text_140F5E460& t) : tRef(t.tRef) {}
    __forceinline Text_140F5E460(Text_140F5E460&& t)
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
    __forceinline Text_140F5E460& operator=(Text_140F5E460 t)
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
    __forceinline TextView_140FFEEA0(const Text_140F5E460& t)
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

// What a function of the scripts is called, and its code with and without the index of the particle.
struct Row_140F5E460
{
    TextView_140FFEEA0 tName;               // 0x00
    void* pIndexed;                         // 0x10
    void* pPlain;                           // 0x18
    void* pIntIndexed;                      // 0x20
    void* pIntPlain;                        // 0x28
};
extern const Row_140F5E460 g_00000001415E9790[3];   // 0x00000001415E9790
extern Row_140F5E460 g_0000000141C37BC0[4];   // 0x0000000141C37BC0
extern Row_140F5E460 g_0000000141C37A10[9];   // 0x0000000141C37A10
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
void sub_00000001405ADFD0(void*, const void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001405ADFD0(const void*, const void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Obj140845730;
void sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x0000000140845730
void sub_0000000140845730(void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845730(const void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Args_1405ADFF0;
typedef void (*Callback_1405ADFF0)(void* a, void* b, void* c, void* d, void* e);
void sub_00000001405ADFF0(Args_1405ADFF0* pArgs, void* pUnused, Callback_1405ADFF0 pfnCallback);   // 0x00000001405ADFF0
void sub_00000001405ADFF0(void*);   // 0x00000001405ADFF0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001405ADFF0(const void*);   // 0x00000001405ADFF0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001405ADFF0(void*, void*);   // 0x00000001405ADFF0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001405ADFF0(const void*, void*);   // 0x00000001405ADFF0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F5FA20(void*, void*, void*, int);   // 0x0000000140F5FA20
void sub_0000000140F5FE80(void* p0, void* p1, void* p2);   // 0x0000000140F5FE80
void* sub_0000000140F60530(void*, void*, void*, void*, void*);   // 0x0000000140F60530
void* sub_0000000140F609A0(void* a1, void* a2, void* a3, void* a4);   // 0x0000000140F609A0
struct Call_140845750;
typedef void (*Handler_140845750)(void* pContext, void* pCode, void* pData, void* pSize, void* pUser, void* pResult);
void sub_0000000140845750(Call_140845750* pCall, void* pUnused, Handler_140845750 pHandler);   // 0x0000000140845750

// Links the script functions that read an animation path at a time, for one particle and for many, to their code.
// 0x0000000140F5E460
bool sub_0000000140F5E460()
{
    bool bLinked = true;
    const TextView_140FFEEA0 tScope("samplerAnimPath", 15);
    for (unsigned int nWay = 0; nWay < 2; ++nWay)
    {
        const char* szEnd = nWay ? "_pCtxI" : "";
        Binding_140FFEEA0 tBinding;
        for (unsigned int i = 0; i < 2; ++i)
        {
            if (nWay)
                tBinding.Set((void*)(void (*)(D2Args1405ADFD0Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_00000001405ADFD0, g_00000001415E9790[i].pIndexed);
            else
                tBinding.Set((void*)(void (*)(Obj140845730*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_0000000140845730, g_00000001415E9790[i].pPlain);
            {
                Text_140F5E460 tText;
                bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F5E460*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s_float%s", g_00000001415E9790[i].tName.pText, szEnd)), tBinding);
            }
            if (nWay)
                tBinding.Set((void*)(void (*)(Args_1405ADFF0*, void*, Callback_1405ADFF0))&sub_00000001405ADFF0, g_00000001415E9790[i].pIntIndexed);
            else
                tBinding.Set((void*)(void (*)(void*))&sub_00000001405ADFD0, g_00000001415E9790[i].pIntPlain);
            {
                Text_140F5E460 tText;
                bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F5E460*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s_float_int%s", g_00000001415E9790[i].tName.pText, szEnd)), tBinding);
            }
        }
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F5FA20);
        else
            tBinding.Set((void*)(void (*)(void*))&sub_0000000140845730, (void*)&sub_0000000140F5FE80);
        {
            Text_140F5E460 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F5E460*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s_float%s", g_00000001415E9790[2].tName.pText, szEnd)), tBinding);
        }
        if (nWay)
            tBinding.Set((void*)(void (*)(void*))&sub_00000001405ADFF0, (void*)&sub_0000000140F60530);
        else
            tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F609A0);
        {
            Text_140F5E460 tText;
            bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F5E460*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s_float_int%s", g_00000001415E9790[2].tName.pText, szEnd)), tBinding);
        }
        for (unsigned int i = 0; i < 4; ++i)
        {
            if (nWay)
                tBinding.Set((void*)(void (*)(const void*))&sub_00000001405ADFF0, g_0000000141C37BC0[i].pIndexed);
            else
                tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001405ADFD0, g_0000000141C37BC0[i].pPlain);
            {
                Text_140F5E460 tText;
                bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F5E460*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s_float3_float%s", g_0000000141C37BC0[i].tName.pText, szEnd)), tBinding);
            }
            if (nWay)
                tBinding.Set((void*)&sub_0000000140845750, g_0000000141C37BC0[i].pIntIndexed);
            else
                tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001405ADFF0, g_0000000141C37BC0[i].pIntPlain);
            {
                Text_140F5E460 tText;
                bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F5E460*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s_float3_float_int%s", g_0000000141C37BC0[i].tName.pText, szEnd)), tBinding);
            }
        }
        for (unsigned int i = 0; i < 9; ++i)
        {
            if (nWay)
                tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001405ADFD0, g_0000000141C37A10[i].pIndexed);
            else
                tBinding.Set((void*)(void (*)(const void*))&sub_0000000140845730, g_0000000141C37A10[i].pPlain);
            {
                Text_140F5E460 tText;
                bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F5E460*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s_float%s", g_0000000141C37A10[i].tName.pText, szEnd)), tBinding);
            }
            if (nWay)
                tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001405ADFF0, g_0000000141C37A10[i].pIntIndexed);
            else
                tBinding.Set((void*)(void (*)(const void*, const void*))&sub_00000001405ADFD0, g_0000000141C37A10[i].pIntPlain);
            {
                Text_140F5E460 tText;
                bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_140F5E460*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s_float_int%s", g_0000000141C37A10[i].tName.pText, szEnd)), tBinding);
            }
        }
    }
    return bLinked;
}
