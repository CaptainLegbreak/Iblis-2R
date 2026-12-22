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

struct Obj1408B6BB0;
void sub_00000001408B6BB0(Obj1408B6BB0* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x00000001408B6BB0
void sub_00000001408B6BB0(void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BB0(const void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BB0(void*, void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BB0(const void*, void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001408B6BB0(void*, const void*);   // 0x00000001408B6BB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Span_140FD8430;
struct Format_140FD8430;
void sub_0000000140FD8430(Span_140FD8430* pDst, Format_140FD8430* pFormat, const Span_140FD8430* pSrc);   // 0x0000000140FD8430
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
void sub_0000000140FD81C0();   // 0x0000000140FD81C0
struct Span_140FD8740;
struct Format_140FD8740;
void sub_0000000140FD8740(Span_140FD8740* pDst, Format_140FD8740* pFormat, const Span_140FD8740* pSrc);   // 0x0000000140FD8740
void sub_0000000140FD84D0();   // 0x0000000140FD84D0
struct Span_140FD8A50;
struct Format_140FD8A50;
void sub_0000000140FD8A50(Span_140FD8A50* pDst, Format_140FD8A50* pFormat, const Span_140FD8A50* pSrc);   // 0x0000000140FD8A50
void sub_0000000140FD87E0();   // 0x0000000140FD87E0
struct Desc_140FD8DD0;
struct Factory_140FD8DD0;
void sub_0000000140FD8DD0(Desc_140FD8DD0* pOut, Factory_140FD8DD0* pFactory, Desc_140FD8DD0* pFirst, Desc_140FD8DD0* pSecond);   // 0x0000000140FD8DD0
struct Args_14061D950;
typedef void (*Callback_14061D950)(void* a, void* b, void* c, void* d, void* e);
void sub_000000014061D950(Args_14061D950* pArgs, void* pUnused, Callback_14061D950 pfnCallback);   // 0x000000014061D950
void sub_0000000140FD8AF0();   // 0x0000000140FD8AF0
struct Span_140FD9100;
struct Format_140FD9100;
void sub_0000000140FD9100(Span_140FD9100* pDst, Format_140FD9100* pFormat, const Span_140FD9100* pSrc);   // 0x0000000140FD9100
void sub_0000000140FD8E90();   // 0x0000000140FD8E90
struct sub_00000001408B6BA0_Object;
void sub_00000001408B6BA0(sub_00000001408B6BA0_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x00000001408B6BA0
struct Span_140FD93E0;
struct Format_140FD93E0;
void sub_0000000140FD93E0(Span_140FD93E0* pSpan, Format_140FD93E0* pFormat);   // 0x0000000140FD93E0
void sub_0000000140FD91A0();   // 0x0000000140FD91A0
struct Span_140FD96C0;
struct Format_140FD96C0;
void sub_0000000140FD96C0(Span_140FD96C0* pDst, Format_140FD96C0* pFormat, const Span_140FD96C0* pSrc);   // 0x0000000140FD96C0
void sub_0000000140FD9450();   // 0x0000000140FD9450
struct Span_140FD99A0;
struct Format_140FD99A0;
void sub_0000000140FD99A0(Span_140FD99A0* pSpan, Format_140FD99A0* pFormat);   // 0x0000000140FD99A0
void sub_0000000140FD9760();   // 0x0000000140FD9760

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 16 built-in functions. False when any could not be added.
// 0x0000000140FD7070
bool sub_0000000140FD7070()
{
    Binding_141083170 tBinding;
    const TextView_141083170 tScope = { "samplerText", 11 };
    tBinding.Set((void*)(void (*)(Obj1408B6BB0*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_00000001408B6BB0, (void*)&sub_0000000140FD8430);
    const bool bFirst = Link(tScope, TextView_141083170{ "charCode_int", 12 }, tBinding);
    bool bLinked = bFirst;
    tBinding.Set((void*)(void (*)(D2Args14061D930Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_000000014061D930, (void*)&sub_0000000140FD81C0);
    bLinked &= Link(tScope, TextView_141083170{ "charCode_int_pCtxI", 18 }, tBinding);
    tBinding.Set((void*)(void (*)(void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FD8740);
    bLinked &= Link(tScope, TextView_141083170{ "charCode_int2", 13 }, tBinding);
    tBinding.Set((void*)(void (*)(void*))&sub_000000014061D930, (void*)&sub_0000000140FD84D0);
    bLinked &= Link(tScope, TextView_141083170{ "charCode_int2_pCtxI", 19 }, tBinding);
    tBinding.Set((void*)(void (*)(const void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FD8A50);
    bLinked &= Link(tScope, TextView_141083170{ "charLineId_int", 14 }, tBinding);
    tBinding.Set((void*)(void (*)(const void*))&sub_000000014061D930, (void*)&sub_0000000140FD87E0);
    bLinked &= Link(tScope, TextView_141083170{ "charLineId_int_pCtxI", 20 }, tBinding);
    tBinding.Set((void*)(void (*)(void*, void*))&sub_000000014061D930, (void*)&sub_0000000140FD8DD0);
    bLinked &= Link(tScope, TextView_141083170{ "charOffset_int_int", 18 }, tBinding);
    tBinding.Set((void*)&sub_000000014061D950, (void*)&sub_0000000140FD8AF0);
    bLinked &= Link(tScope, TextView_141083170{ "charOffset_int_int_pCtxI", 24 }, tBinding);
    tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FD9100);
    bLinked &= Link(tScope, TextView_141083170{ "lineOffset_int", 14 }, tBinding);
    tBinding.Set((void*)(void (*)(const void*, void*))&sub_000000014061D930, (void*)&sub_0000000140FD8E90);
    bLinked &= Link(tScope, TextView_141083170{ "lineOffset_int_pCtxI", 20 }, tBinding);
    tBinding.Set((void*)&sub_00000001408B6BA0, (void*)&sub_0000000140FD93E0);
    bLinked &= Link(tScope, TextView_141083170{ "charCount", 9 }, tBinding);
    tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FD91A0);
    bLinked &= Link(tScope, TextView_141083170{ "charCount_pCtxI", 15 }, tBinding);
    tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FD96C0);
    bLinked &= Link(tScope, TextView_141083170{ "charCount_int", 13 }, tBinding);
    tBinding.Set((void*)(void (*)(void*, const void*))&sub_000000014061D930, (void*)&sub_0000000140FD9450);
    bLinked &= Link(tScope, TextView_141083170{ "charCount_int_pCtxI", 19 }, tBinding);
    tBinding.Set((void*)&sub_00000001408B6BA0, (void*)&sub_0000000140FD99A0);
    bLinked &= Link(tScope, TextView_141083170{ "lineCount", 9 }, tBinding);
    tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001408B6BB0, (void*)&sub_0000000140FD9760);
    bLinked &= Link(tScope, TextView_141083170{ "lineCount_pCtxI", 15 }, tBinding);
    return bLinked;
}
