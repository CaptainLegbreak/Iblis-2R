#include <emmintrin.h>
#include <intrin.h>
extern int g_0000000141D38140;   // 0x0000000141D38140

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_1410177F0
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
struct SharedPtr_1410177F0
{
    Shared_1410177F0* p;

    __forceinline SharedPtr_1410177F0() : p(nullptr) {}
    __forceinline ~SharedPtr_1410177F0()
    {
        if (p)
            p->Release();
    }
};

// Characters that need not end in a zero.
struct TextView_1410177F0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};

struct Symbol_1410177F0
{
    void* p00;                              // 0x00
    int n08;                                // 0x08

    __forceinline Symbol_1410177F0() : p00(nullptr), n08(0) {}
};

// A function's name as the linker of the scripts writes it, and the symbol that belongs to it.
struct Mangled_1410177F0
{
    char szText[0x100];                     // 0x000
    SharedPtr_1410177F0 pLong;                      // 0x100: instead of the array when that is too small
    Symbol_1410177F0 tSymbol;                       // 0x108

    __forceinline Mangled_1410177F0() {}
};
bool sub_00000001407E3D30(Mangled_1410177F0* pOut, const TextView_1410177F0* pScope, const TextView_1410177F0* pName);   // 0x00000001407E3D30

// The two pieces of code of a built-in function: one that takes its arguments from the script's streams and calls the other.
struct Binding_1410177F0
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
struct Definition_1410177F0
{
    void* p00;                              // 0x00: not used here
    Binding_1410177F0 tBinding;                     // 0x08
};
struct Table_1407E7620;
extern Table_1407E7620* g_0000000141DE7250;   // 0x0000000141DE7250
char sub_00000001407E3B20(Table_1407E7620* pTable, const Symbol_1410177F0* pSymbol, const Binding_1410177F0* pBinding);   // 0x00000001407E3B20

struct sub_00000001408B6BA0_Object;
void sub_00000001408B6BA0(sub_00000001408B6BA0_Object* pArguments, void* pUnused, void (*pFunction)(void*, void*));   // 0x00000001408B6BA0
void sub_00000001410172A0();   // 0x00000001410172A0
void sub_00000001410175B0();   // 0x00000001410175B0
void sub_00000001408B6BA0_2(sub_00000001408B6BA0_Object* pArguments, void* pUnused, void (*pFunction)(void*, void*));   // 0x00000001408B6BA0
// iblis: differs a second name for the same code: each function has its own unpacking code, and the linker kept one copy of the two

__forceinline bool Link(const TextView_1410177F0& tScope, const TextView_1410177F0& tName, const Binding_1410177F0& tBinding)
{
    Mangled_1410177F0 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of two built-in functions. False when either could not be added.
// 0x00000001410177F0
bool sub_00000001410177F0()
{
    Definition_1410177F0 tDefinition;
    tDefinition.tBinding.Set((void*)&sub_00000001408B6BA0, (void*)&sub_00000001410172A0);
    bool bLinked = Link(TextView_1410177F0{ nullptr, 0 }, TextView_1410177F0{ "self.kill_bool_pCtxS", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_00000001408B6BA0_2, (void*)&sub_00000001410175B0);
    bLinked &= Link(TextView_1410177F0{ nullptr, 0 }, TextView_1410177F0{ "self.readKillBit_pCtxS", 22 }, tDefinition.tBinding);
    return bLinked;
}
