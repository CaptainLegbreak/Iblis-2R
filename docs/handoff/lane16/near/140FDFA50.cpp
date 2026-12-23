// iblis: std:c++17
#include <atomic>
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

    __forceinline TextView_141083170() : pText(nullptr), nLength(0) {}
    __forceinline TextView_141083170(const char* p, unsigned int n) : pText(p), nLength(n) {}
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
struct Definition_141083170
{
    void* p00;                              // 0x00: not used here
    Binding_141083170 tBinding;                     // 0x08
};
struct Table_1407E7620;
extern Table_1407E7620* g_0000000141DE7250;   // 0x0000000141DE7250
char sub_00000001407E3B20(Table_1407E7620* pTable, const Symbol_141083170* pSymbol, const Binding_141083170* pBinding);   // 0x00000001407E3B20

struct D2Args14061D930Strc;
void sub_000000014061D930(D2Args14061D930Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x000000014061D930
struct Args_14061D950;
typedef void (*Callback_14061D950)(void* a, void* b, void* c, void* d, void* e);
void sub_000000014061D950(Args_14061D950* pArgs, void* pUnused, Callback_14061D950 pfnCallback);   // 0x000000014061D950
// How a value type of the effects is stored and shown; only the first member is used here.
struct Type_140FDFA50
{
    int nType;                              // 0x00
    char aPad04[0x1C];
};
extern const Type_140FDFA50 g_000000014165B530[4];   // 0x000000014165B530
extern void* const g_00000001416D18A0[4];   // 0x00000001416D18A0
extern void* const g_00000001416D1800[4];   // 0x00000001416D1800

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

__forceinline TextView_141083170 GetScope(int nType)
{
    switch (nType)
    {
    case 0x1F: return TextView_141083170("samplerDoubleCurve1", 19);
    case 0x20: return TextView_141083170("samplerDoubleCurve2", 19);
    case 0x21: return TextView_141083170("samplerDoubleCurve3", 19);
    case 0x22: return TextView_141083170("samplerDoubleCurve4", 19);
    }
    return TextView_141083170();
}

// Gives the compiler of the scripts the code of the functions that read a double curve of one to four numbers. False when any could not be
// added.
// 0x0000000140FDFA50
bool sub_0000000140FDFA50()
{
    Binding_141083170 tBinding;
    bool bLinked = true;
    for (unsigned int nCurve = 0; nCurve < 4; ++nCurve)
    {
        const TextView_141083170 tScope = GetScope(g_000000014165B530[nCurve].nType);
        for (unsigned int nWay = 0; nWay < 2; ++nWay)
        {
            tBinding.Set((void*)&sub_000000014061D930, g_00000001416D18A0[nCurve]);
            bLinked &= Link(tScope, nWay ? TextView_141083170("sample_float_pCtxI", 18) : TextView_141083170("sample_float_pCtxN", 18), tBinding);
            tBinding.Set((void*)&sub_000000014061D950, g_00000001416D1800[nCurve]);
            bLinked &= Link(tScope, nWay ? TextView_141083170("sample_float_float_pCtxI", 24) : TextView_141083170("sample_float_float_pCtxN", 24), tBinding);
        }
    }
    return bLinked;
}
