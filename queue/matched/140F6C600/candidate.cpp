// iblis: std:c++17
#include <atomic>
#include <emmintrin.h>
#include <intrin.h>
extern int g_0000000141D38140;   // 0x0000000141D38140

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The count is a std::atomic: its post-decrement leaves an empty place on the stack that the plain intrinsic does not.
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
};
struct Table_1407E7620;
extern Table_1407E7620* g_0000000141DE7250;   // 0x0000000141DE7250
char sub_00000001407E3B20(Table_1407E7620* pTable, const Symbol_141083170* pSymbol, const Binding_141083170* pBinding);   // 0x00000001407E3B20

struct D2Args141082570Strc;
void sub_0000000141082570(D2Args141082570Strc* pArguments, void* pUnused, void (*pFunction)(int, void*, void*, void*));   // 0x0000000141082570
void sub_0000000141081510();   // 0x0000000141081510

bool sub_0000000141010EE0();   // 0x0000000141010EE0
bool sub_0000000141013120();   // 0x0000000141013120
bool sub_00000001410151E0();   // 0x00000001410151E0
bool sub_0000000141004100();   // 0x0000000141004100
bool sub_00000001410177F0();   // 0x00000001410177F0
bool sub_0000000141038F30();   // 0x0000000141038F30
bool sub_0000000141009BC0();   // 0x0000000141009BC0
bool sub_0000000141035F80();   // 0x0000000141035F80
bool sub_0000000140FE2730();   // 0x0000000140FE2730
bool sub_0000000140FDACE0();   // 0x0000000140FDACE0
bool sub_0000000140FDFA50();   // 0x0000000140FDFA50
bool sub_0000000140FC7670();   // 0x0000000140FC7670
bool sub_0000000140FD3F80();   // 0x0000000140FD3F80
bool sub_0000000140FD7070();   // 0x0000000140FD7070
bool sub_0000000140FBEAB0();   // 0x0000000140FBEAB0
bool sub_0000000140FF02D0();   // 0x0000000140FF02D0
bool sub_0000000140FEDA60();   // 0x0000000140FEDA60
bool sub_000000014101B700();   // 0x000000014101B700
bool sub_0000000141083170();   // 0x0000000141083170
bool sub_0000000141083C70();   // 0x0000000141083C70
bool sub_0000000141019480();   // 0x0000000141019480

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of all built-in functions, group by group. Stops at the first that fails.
// 0x0000000140F6C600
bool sub_0000000140F6C600()
{
    if (!sub_0000000141010EE0())
        return false;
    if (!sub_0000000141013120())
        return false;
    if (!sub_00000001410151E0())
        return false;
    if (!sub_0000000141004100())
        return false;
    if (!sub_00000001410177F0())
        return false;
    if (!sub_0000000141038F30())
        return false;
    if (!sub_0000000141009BC0())
        return false;
    if (!sub_0000000141035F80())
        return false;
    if (!sub_0000000140FE2730())
        return false;
    if (!sub_0000000140FDACE0())
        return false;
    if (!sub_0000000140FDFA50())
        return false;
    if (!sub_0000000140FC7670())
        return false;
    if (!sub_0000000140FD3F80())
        return false;
    if (!sub_0000000140FD7070())
        return false;
    if (!sub_0000000140FBEAB0())
        return false;
    if (!sub_0000000140FF02D0())
        return false;
    if (!sub_0000000140FEDA60())
        return false;
    if (!sub_000000014101B700())
        return false;
    if (!sub_0000000141083170())
        return false;
    if (!sub_0000000141083C70())
        return false;
    if (!Link(TextView_141083170{ "particleEvent", 13 }, TextView_141083170{ "kick_int_RandCtx_pCtxS", 22 }, Binding_141083170{ (void*)&sub_0000000141082570, (void*)&sub_0000000141081510, g_0000000141D38140 }))
        return false;
    if (!sub_0000000141019480())
        return false;
    return true;
}
