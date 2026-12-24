// iblis: std:c++17
#include <atomic>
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

    __forceinline TextView_140FFEEA0() : pText(nullptr), nLength(0) {}
    __forceinline TextView_140FFEEA0(const char* p, unsigned int n) : pText(p), nLength(n) {}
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
struct Definition_140FFEEA0
{
    void* p00;                              // 0x00: not used here
    Binding_140FFEEA0 tBinding;                     // 0x08
};
struct Table_140776500;
extern Table_140776500* g_0000000141CF8038;   // 0x0000000141CF8038
char sub_0000000140772A00(Table_140776500* pTable, const Symbol_140FFEEA0* pSymbol, const Binding_140FFEEA0* pBinding);   // 0x0000000140772A00

struct D2Args1405ADFD0Strc;
void sub_00000001405ADFD0(D2Args1405ADFD0Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x00000001405ADFD0
void sub_00000001405ADFD0(void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001405ADFD0(const void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001405ADFD0(void*, void*);   // 0x00000001405ADFD0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Args_1405ADFF0;
typedef void (*Callback_1405ADFF0)(void* a, void* b, void* c, void* d, void* e);
void sub_00000001405ADFF0(Args_1405ADFF0* pArgs, void* pUnused, Callback_1405ADFF0 pfnCallback);   // 0x00000001405ADFF0
struct Obj140845730;
void sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x0000000140845730
void sub_0000000140845730(void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845730(const void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
// One entry of the value type table, indexed by type + 1.
struct FormatInfo_140EE7300;
extern const FormatInfo_140EE7300 g_0000000141579390[];   // 0x0000000141579390
struct TypeInfo_140F56A10
{
    int nBase;                              // 0x00
    char pad04[0xC];
    unsigned int nNumbers;                  // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern TextView_140FFEEA0 g_0000000141C379C0[4];   // 0x0000000141C379C0
extern void* const g_00000001415E9710[4];   // 0x00000001415E9710
extern void* const g_00000001415E9690[4];   // 0x00000001415E9690
extern void* const g_00000001415E96F0[4];   // 0x00000001415E96F0
extern void* const g_00000001415E9750[4];   // 0x00000001415E9750
extern void* const g_00000001415E9730[4];   // 0x00000001415E9730
extern void* const g_00000001415E96B0[4];   // 0x00000001415E96B0
extern void* const g_00000001415E7388[4];   // 0x00000001415E7388
extern void* const g_00000001415E71C8[4];   // 0x00000001415E71C8
__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of the functions that read a curve of one to four numbers. False when any could not be added.
// 0x0000000140F56A10
bool sub_0000000140F56A10()
{
    bool bLinked = true;
    for (unsigned int nCurve = 0; nCurve < 4; ++nCurve)
    {
        const TypeInfo_140F56A10* pTypes = (const TypeInfo_140F56A10*)g_0000000141579390;
        const TextView_140FFEEA0 tScope = g_0000000141C379C0[pTypes[pTypes[nCurve + 0x1F + 1].nBase + 1].nNumbers - 1];
        for (unsigned int nWay = 0; nWay < 2; ++nWay)
        {
            const bool bIndexed = (nWay & 1) != 0;
            Binding_140FFEEA0 tBinding;
            if (bIndexed)
                tBinding.Set((void*)(void (*)(D2Args1405ADFD0Strc* , void* , void (*)(void*, void*, void*, void*)))&sub_00000001405ADFD0, g_00000001415E9710[nCurve]);
            else
                tBinding.Set((void*)(void (*)(Obj140845730* , void* , void (*)(void* , void* , void* p3)))&sub_0000000140845730, g_00000001415E9690[nCurve]);
            bLinked &= Link(tScope, bIndexed ? TextView_140FFEEA0("sample_float_pCtxI", 18) : TextView_140FFEEA0("sample_float", 12), tBinding);
            if (bIndexed)
                tBinding.Set((void*)(void (*)(void*))&sub_00000001405ADFD0, g_00000001415E96F0[nCurve]);
            else
                tBinding.Set((void*)(void (*)(void*))&sub_0000000140845730, g_00000001415E9750[nCurve]);
            bLinked = Link(tScope, bIndexed ? TextView_140FFEEA0("derive_float_pCtxI", 18) : TextView_140FFEEA0("derive_float", 12), tBinding) & bLinked;
            if (bIndexed)
                tBinding.Set((void*)&sub_00000001405ADFF0, g_00000001415E9730[nCurve]);
            else
                tBinding.Set((void*)(void (*)(const void*))&sub_00000001405ADFD0, g_00000001415E96B0[nCurve]);
            bLinked &= Link(tScope, bIndexed ? TextView_140FFEEA0("integrate_float_float_pCtxI", 27) : TextView_140FFEEA0("integrate_float_float", 21), tBinding);
            if (nCurve == 0)
            {
                if (bIndexed)
                    tBinding.Set((void*)(void (*)(D2Args1405ADFD0Strc* , void* , void (*)(void*, void*, void*, void*)))&sub_00000001405ADFD0, g_00000001415E7388[nCurve]);
                else
                    tBinding.Set((void*)(void (*)(Obj140845730* , void* , void (*)(void* , void* , void* p3)))&sub_0000000140845730, g_00000001415E71C8[nCurve]);
                bLinked &= Link(tScope, bIndexed ? TextView_140FFEEA0("sampleCDF_float_pCtxI", 21) : TextView_140FFEEA0("sampleCDF_float", 15), tBinding);
            }
        }
    }
    return bLinked;
}
