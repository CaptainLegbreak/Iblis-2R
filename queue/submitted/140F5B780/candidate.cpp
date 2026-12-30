// iblis: std:c++17
extern "C" long _InterlockedDecrement(long volatile* p);
extern int g_0000000141C48F60;   // 0x0000000141C48F60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140FFEEA0
{
    virtual void Destroy(int nFlags);
    long nRefs;                    // 0x08

    __forceinline void Release()
    {
        unsigned long nBefore = _InterlockedDecrement(&nRefs);
        ++nBefore;
        if (static_cast<int>(nBefore) == 1)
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
struct Args_1405ADFF0;
typedef void (*Callback_1405ADFF0)(void* a, void* b, void* c, void* d, void* e);
void sub_00000001405ADFF0(Args_1405ADFF0* pArgs, void* pUnused, Callback_1405ADFF0 pfnCallback);   // 0x00000001405ADFF0
// How a value type of the effects is stored and shown; only the first member is used here.
struct Type_140F5B780
{
    int nType;                              // 0x00
    char aPad04[0x1C];
};
extern const Type_140F5B780 g_0000000141579790[4];   // 0x0000000141579790
extern void* const g_00000001415E96D0[4];   // 0x00000001415E96D0
extern void* const g_00000001415E9770[4];   // 0x00000001415E9770

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

__forceinline TextView_140FFEEA0 GetScope(int nType)
{
    switch (nType)
    {
    case 0x1F: return TextView_140FFEEA0("samplerDoubleCurve1", 19);
    case 0x20: return TextView_140FFEEA0("samplerDoubleCurve2", 19);
    case 0x21: return TextView_140FFEEA0("samplerDoubleCurve3", 19);
    case 0x22: return TextView_140FFEEA0("samplerDoubleCurve4", 19);
    }
    // non-original, no code: an empty loop; it keeps the last name out of the jump table's cases
    for (int nTwice = 0; nTwice < 2; ++nTwice) { }
    return TextView_140FFEEA0();
}

// Gives the compiler of the scripts the code of the functions that read a double curve of one to four numbers. False when any could not be
// added.
// 0x0000000140F5B780
bool sub_0000000140F5B780()
{
    Binding_140FFEEA0 tBinding;
    bool bLinked = true;
    unsigned int nCurve = 0;
    do
    {
        const TextView_140FFEEA0 tScope = GetScope(g_0000000141579790[nCurve].nType);
        for (unsigned int nWay = 0; nWay < 2; ++nWay)
        {
            tBinding.Set((void*)&sub_00000001405ADFD0, g_00000001415E96D0[nCurve]);
            bLinked &= Link(tScope, nWay ? TextView_140FFEEA0("sample_float_pCtxI", 18) : TextView_140FFEEA0("sample_float_pCtxN", 18), tBinding);
            tBinding.Set((void*)&sub_00000001405ADFF0, g_00000001415E9770[nCurve]);
            bLinked &= Link(tScope, nWay ? TextView_140FFEEA0("sample_float_float_pCtxI", 24) : TextView_140FFEEA0("sample_float_float_pCtxN", 24), tBinding);
        }
        ++nCurve;
    } while (4 > nCurve);
    return bLinked;
}
