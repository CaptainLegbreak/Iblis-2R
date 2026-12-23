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
struct Ref_140FE2730
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_140FE2730() {}
    __forceinline Ref_140FE2730(const Ref_140FE2730& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140FE2730()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_0000000140614050* operator->() const { return pShared; }
};

// A shared text.
struct Text_140FE2730
{
    Ref_140FE2730 tRef;                     // 0x00

    __forceinline Text_140FE2730() {}
    __forceinline Text_140FE2730(const Text_140FE2730& t) : tRef(t.tRef) {}
    __forceinline Text_140FE2730(Text_140FE2730&& t)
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
    __forceinline Text_140FE2730& operator=(Text_140FE2730 t)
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
    __forceinline TextView_141083170(const Text_140FE2730& t)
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

// What a function of the scripts is called, and its code with and without the index of the particle.
struct Row_140FE2730
{
    TextView_141083170 tName;               // 0x00
    void* pIndexed;                         // 0x10
    void* pPlain;                           // 0x18
    void* pIntIndexed;                      // 0x20
    void* pIntPlain;                        // 0x28
};
extern const Row_140FE2730 g_00000001416D18E0[3];   // 0x00000001416D18E0
extern Row_140FE2730 g_0000000141D26DE0[4];   // 0x0000000141D26DE0
extern Row_140FE2730 g_0000000141D26C30[9];   // 0x0000000141D26C30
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
void sub_000000014061D930(void*, const void*);   // 0x000000014061D930
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014061D930(const void*, const void*);   // 0x000000014061D930
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Obj1408B6BB0;
void sub_00000001408B6BB0(Obj1408B6BB0* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x00000001408B6BB0
void sub_00000001408B6BB0(void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BB0(const void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Args_14061D950;
typedef void (*Callback_14061D950)(void* a, void* b, void* c, void* d, void* e);
void sub_000000014061D950(Args_14061D950* pArgs, void* pUnused, Callback_14061D950 pfnCallback);   // 0x000000014061D950
void sub_000000014061D950(void*);   // 0x000000014061D950
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014061D950(const void*);   // 0x000000014061D950
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014061D950(void*, void*);   // 0x000000014061D950
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014061D950(const void*, void*);   // 0x000000014061D950
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FE3CF0(void*, void*, void*, int);   // 0x0000000140FE3CF0
void sub_0000000140FE4150(void* p0, void* p1, void* p2);   // 0x0000000140FE4150
void* sub_0000000140FE4800(void*, void*, void*, void*, void*);   // 0x0000000140FE4800
void* sub_0000000140FE4C70(void* a1, void* a2, void* a3, void* a4);   // 0x0000000140FE4C70
struct Call_1408B6BD0;
typedef void (*Handler_1408B6BD0)(void* pContext, void* pCode, void* pData, void* pSize, void* pUser, void* pResult);
void sub_00000001408B6BD0(Call_1408B6BD0* pCall, void* pUnused, Handler_1408B6BD0 pHandler);   // 0x00000001408B6BD0


// Links the script functions that read an animation path at a time, for one particle and for many, to their code.
// 0x0000000140FE2730
bool sub_0000000140FE2730()
{
    bool bLinked = true;
    const TextView_141083170 tScope("samplerAnimPath", 15);
    for (unsigned int nWay = 0; nWay < 2; ++nWay)
    {
        const char* szEnd = nWay ? "_pCtxI" : g_00000001415F6C40;
        Binding_141083170 tBinding;
        for (unsigned int i = 0; i < 2; ++i)
        {
            if (nWay)
                tBinding.Set((void*)(void (*)(D2Args14061D930Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_000000014061D930, g_00000001416D18E0[i].pIndexed);
            else
                tBinding.Set((void*)(void (*)(Obj1408B6BB0*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_00000001408B6BB0, g_00000001416D18E0[i].pPlain);
            {
                Text_140FE2730 tText;
                bLinked &= Link(tScope, TextView_141083170(*(const Text_140FE2730*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s_float%s", g_00000001416D18E0[i].tName.pText, szEnd)), tBinding);
            }
            if (nWay)
                tBinding.Set((void*)(void (*)(Args_14061D950*, void*, Callback_14061D950))&sub_000000014061D950, g_00000001416D18E0[i].pIntIndexed);
            else
                tBinding.Set((void*)(void (*)(void*))&sub_000000014061D930, g_00000001416D18E0[i].pIntPlain);
            {
                Text_140FE2730 tText;
                bLinked &= Link(tScope, TextView_141083170(*(const Text_140FE2730*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s_float_int%s", g_00000001416D18E0[i].tName.pText, szEnd)), tBinding);
            }
        }
        if (nWay)
            tBinding.Set((void*)(void (*)(const void*))&sub_000000014061D930, (void*)&sub_0000000140FE3CF0);
        else
            tBinding.Set((void*)(void (*)(void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FE4150);
        {
            Text_140FE2730 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_140FE2730*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s_float%s", g_00000001416D18E0[2].tName.pText, szEnd)), tBinding);
        }
        if (nWay)
            tBinding.Set((void*)(void (*)(void*))&sub_000000014061D950, (void*)&sub_0000000140FE4800);
        else
            tBinding.Set((void*)(void (*)(void*, void*))&sub_000000014061D930, (void*)&sub_0000000140FE4C70);
        {
            Text_140FE2730 tText;
            bLinked &= Link(tScope, TextView_141083170(*(const Text_140FE2730*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s_float_int%s", g_00000001416D18E0[2].tName.pText, szEnd)), tBinding);
        }
        for (unsigned int i = 0; i < 4; ++i)
        {
            if (nWay)
                tBinding.Set((void*)(void (*)(const void*))&sub_000000014061D950, g_0000000141D26DE0[i].pIndexed);
            else
                tBinding.Set((void*)(void (*)(const void*, void*))&sub_000000014061D930, g_0000000141D26DE0[i].pPlain);
            {
                Text_140FE2730 tText;
                bLinked &= Link(tScope, TextView_141083170(*(const Text_140FE2730*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s_float3_float%s", g_0000000141D26DE0[i].tName.pText, szEnd)), tBinding);
            }
            if (nWay)
                tBinding.Set((void*)&sub_00000001408B6BD0, g_0000000141D26DE0[i].pIntIndexed);
            else
                tBinding.Set((void*)(void (*)(void*, void*))&sub_000000014061D950, g_0000000141D26DE0[i].pIntPlain);
            {
                Text_140FE2730 tText;
                bLinked &= Link(tScope, TextView_141083170(*(const Text_140FE2730*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s_float3_float_int%s", g_0000000141D26DE0[i].tName.pText, szEnd)), tBinding);
            }
        }
        for (unsigned int i = 0; i < 9; ++i)
        {
            if (nWay)
                tBinding.Set((void*)(void (*)(void*, const void*))&sub_000000014061D930, g_0000000141D26C30[i].pIndexed);
            else
                tBinding.Set((void*)(void (*)(const void*))&sub_00000001408B6BB0, g_0000000141D26C30[i].pPlain);
            {
                Text_140FE2730 tText;
                bLinked &= Link(tScope, TextView_141083170(*(const Text_140FE2730*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s_float%s", g_0000000141D26C30[i].tName.pText, szEnd)), tBinding);
            }
            if (nWay)
                tBinding.Set((void*)(void (*)(const void*, void*))&sub_000000014061D950, g_0000000141D26C30[i].pIntIndexed);
            else
                tBinding.Set((void*)(void (*)(const void*, const void*))&sub_000000014061D930, g_0000000141D26C30[i].pIntPlain);
            {
                Text_140FE2730 tText;
                bLinked &= Link(tScope, TextView_141083170(*(const Text_140FE2730*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s_float_int%s", g_0000000141D26C30[i].tName.pText, szEnd)), tBinding);
            }
        }
    }
    return bLinked;
}
