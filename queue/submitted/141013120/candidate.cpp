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

struct sub_00000001408B6BA0_Object;
void sub_00000001408B6BA0(sub_00000001408B6BA0_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x00000001408B6BA0
struct sub_0000000141013590_Item;
void sub_0000000141013590(void* pOwner, sub_0000000141013590_Item* pItem);   // 0x0000000141013590
struct Unit_1410135C0;
void sub_00000001410135C0(void* pContext, Unit_1410135C0* pUnit);   // 0x00000001410135C0
struct sub_00000001410135F0Unit;
void sub_00000001410135F0(void* pThis, sub_00000001410135F0Unit* pUnit);   // 0x00000001410135F0
struct sub_0000000141013620Unit;
void sub_0000000141013620(void* pThis, sub_0000000141013620Unit* pUnit);   // 0x0000000141013620

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 4 built-in functions. False when any could not be added.
// 0x0000000141013120
bool sub_0000000141013120()
{
    Definition_141083170 tDefinition;
    tDefinition.tBinding.Set((void*)&sub_00000001408B6BA0, (void*)&sub_0000000141013590);
    const bool bFirst = Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "debug.info_bool_pCtxS", 21 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410135C0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "debug.warning_bool_pCtxS", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_00000001410135F0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "debug.error_bool_pCtxS", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141013620);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "debug.assert_bool_pCtxS", 23 }, tDefinition.tBinding);
    return bLinked;
}
