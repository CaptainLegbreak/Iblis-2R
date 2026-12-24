// iblis: std:c++17
#include <atomic>
#include <emmintrin.h>
#include <intrin.h>
extern int g_0000000141C48F60;   // 0x0000000141C48F60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The count is a std::atomic: its post-decrement leaves an empty place on the stack that the plain intrinsic does not.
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
};
struct Table_140776500;
extern Table_140776500* g_0000000141CF8038;   // 0x0000000141CF8038
char sub_0000000140772A00(Table_140776500* pTable, const Symbol_140FFEEA0* pSymbol, const Binding_140FFEEA0* pBinding);   // 0x0000000140772A00

struct D2Args140FFE2A0Strc;
void sub_0000000140FFE2A0(D2Args140FFE2A0Strc* pArguments, void* pUnused, void (*pFunction)(int, void*, void*, void*));   // 0x0000000140FFE2A0
void sub_0000000140FFD240();   // 0x0000000140FFD240

bool sub_0000000140F8CC10();   // 0x0000000140F8CC10
bool sub_0000000140F8EE50();   // 0x0000000140F8EE50
bool sub_0000000140F90F10();   // 0x0000000140F90F10
bool sub_0000000140F7FE30();   // 0x0000000140F7FE30
bool sub_0000000140F93520();   // 0x0000000140F93520
bool sub_0000000140FB4C60();   // 0x0000000140FB4C60
bool sub_0000000140F858F0();   // 0x0000000140F858F0
bool sub_0000000140FB1CB0();   // 0x0000000140FB1CB0
bool sub_0000000140F5E460();   // 0x0000000140F5E460
bool sub_0000000140F56A10();   // 0x0000000140F56A10
bool sub_0000000140F5B780();   // 0x0000000140F5B780
bool sub_0000000140F433A0();   // 0x0000000140F433A0
bool sub_0000000140F4FCB0();   // 0x0000000140F4FCB0
bool sub_0000000140F52DA0();   // 0x0000000140F52DA0
bool sub_0000000140F3A7E0();   // 0x0000000140F3A7E0
bool sub_0000000140F6C000();   // 0x0000000140F6C000
bool sub_0000000140F69790();   // 0x0000000140F69790
bool sub_0000000140F97430();   // 0x0000000140F97430
bool sub_0000000140FFEEA0();   // 0x0000000140FFEEA0
bool sub_0000000140FFF9A0();   // 0x0000000140FFF9A0
bool sub_0000000140F951B0();   // 0x0000000140F951B0

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of all built-in functions, group by group. Stops at the first that fails.
// 0x0000000140EE82D0
bool sub_0000000140EE82D0()
{
    if (!sub_0000000140F8CC10())
        return false;
    if (!sub_0000000140F8EE50())
        return false;
    if (!sub_0000000140F90F10())
        return false;
    if (!sub_0000000140F7FE30())
        return false;
    if (!sub_0000000140F93520())
        return false;
    if (!sub_0000000140FB4C60())
        return false;
    if (!sub_0000000140F858F0())
        return false;
    if (!sub_0000000140FB1CB0())
        return false;
    if (!sub_0000000140F5E460())
        return false;
    if (!sub_0000000140F56A10())
        return false;
    if (!sub_0000000140F5B780())
        return false;
    if (!sub_0000000140F433A0())
        return false;
    if (!sub_0000000140F4FCB0())
        return false;
    if (!sub_0000000140F52DA0())
        return false;
    if (!sub_0000000140F3A7E0())
        return false;
    if (!sub_0000000140F6C000())
        return false;
    if (!sub_0000000140F69790())
        return false;
    if (!sub_0000000140F97430())
        return false;
    if (!sub_0000000140FFEEA0())
        return false;
    if (!sub_0000000140FFF9A0())
        return false;
    if (!Link(TextView_140FFEEA0{ "particleEvent", 13 }, TextView_140FFEEA0{ "kick_int_RandCtx_pCtxS", 22 }, Binding_140FFEEA0{ (void*)&sub_0000000140FFE2A0, (void*)&sub_0000000140FFD240, g_0000000141C48F60 }))
        return false;
    if (!sub_0000000140F951B0())
        return false;
    return true;
}
