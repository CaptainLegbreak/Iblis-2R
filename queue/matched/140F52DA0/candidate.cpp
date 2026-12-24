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

struct Obj140845730;
void sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x0000000140845730
void sub_0000000140845730(void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845730(const void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845730(void*, void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845730(const void*, void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140845730(void*, const void*);   // 0x0000000140845730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Span_140F54160;
struct Format_140F54160;
void sub_0000000140F54160(Span_140F54160* pDst, Format_140F54160* pFormat, const Span_140F54160* pSrc);   // 0x0000000140F54160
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
void sub_0000000140F53EF0();   // 0x0000000140F53EF0
struct Span_140F54470;
struct Format_140F54470;
void sub_0000000140F54470(Span_140F54470* pDst, Format_140F54470* pFormat, const Span_140F54470* pSrc);   // 0x0000000140F54470
void sub_0000000140F54200();   // 0x0000000140F54200
struct Span_140F54780;
struct Format_140F54780;
void sub_0000000140F54780(Span_140F54780* pDst, Format_140F54780* pFormat, const Span_140F54780* pSrc);   // 0x0000000140F54780
void sub_0000000140F54510();   // 0x0000000140F54510
struct Desc_140F54B00;
struct Factory_140F54B00;
void sub_0000000140F54B00(Desc_140F54B00* pOut, Factory_140F54B00* pFactory, Desc_140F54B00* pFirst, Desc_140F54B00* pSecond);   // 0x0000000140F54B00
struct Args_1405ADFF0;
typedef void (*Callback_1405ADFF0)(void* a, void* b, void* c, void* d, void* e);
void sub_00000001405ADFF0(Args_1405ADFF0* pArgs, void* pUnused, Callback_1405ADFF0 pfnCallback);   // 0x00000001405ADFF0
void sub_0000000140F54820();   // 0x0000000140F54820
struct Span_140F54E30;
struct Format_140F54E30;
void sub_0000000140F54E30(Span_140F54E30* pDst, Format_140F54E30* pFormat, const Span_140F54E30* pSrc);   // 0x0000000140F54E30
void sub_0000000140F54BC0();   // 0x0000000140F54BC0
struct sub_0000000140845720_Object;
void sub_0000000140845720(sub_0000000140845720_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x0000000140845720
struct Span_140F55110;
struct Format_140F55110;
void sub_0000000140F55110(Span_140F55110* pSpan, Format_140F55110* pFormat);   // 0x0000000140F55110
void sub_0000000140F54ED0();   // 0x0000000140F54ED0
struct Span_140F553F0;
struct Format_140F553F0;
void sub_0000000140F553F0(Span_140F553F0* pDst, Format_140F553F0* pFormat, const Span_140F553F0* pSrc);   // 0x0000000140F553F0
void sub_0000000140F55180();   // 0x0000000140F55180
struct Span_140F556D0;
struct Format_140F556D0;
void sub_0000000140F556D0(Span_140F556D0* pSpan, Format_140F556D0* pFormat);   // 0x0000000140F556D0
void sub_0000000140F55490();   // 0x0000000140F55490

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 16 built-in functions. False when any could not be added.
// 0x0000000140F52DA0
bool sub_0000000140F52DA0()
{
    Binding_140FFEEA0 tBinding;
    const TextView_140FFEEA0 tScope = { "samplerText", 11 };
    tBinding.Set((void*)(void (*)(Obj140845730*, void*, void (*)(void* p1, void* p2, void* p3)))&sub_0000000140845730, (void*)&sub_0000000140F54160);
    const bool bFirst = Link(tScope, TextView_140FFEEA0{ "charCode_int", 12 }, tBinding);
    bool bLinked = bFirst;
    tBinding.Set((void*)(void (*)(D2Args1405ADFD0Strc*, void*, void (*)(void*, void*, void*, void*)))&sub_00000001405ADFD0, (void*)&sub_0000000140F53EF0);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charCode_int_pCtxI", 18 }, tBinding);
    tBinding.Set((void*)(void (*)(void*))&sub_0000000140845730, (void*)&sub_0000000140F54470);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charCode_int2", 13 }, tBinding);
    tBinding.Set((void*)(void (*)(void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F54200);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charCode_int2_pCtxI", 19 }, tBinding);
    tBinding.Set((void*)(void (*)(const void*))&sub_0000000140845730, (void*)&sub_0000000140F54780);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charLineId_int", 14 }, tBinding);
    tBinding.Set((void*)(void (*)(const void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F54510);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charLineId_int_pCtxI", 20 }, tBinding);
    tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F54B00);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charOffset_int_int", 18 }, tBinding);
    tBinding.Set((void*)&sub_00000001405ADFF0, (void*)&sub_0000000140F54820);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charOffset_int_int_pCtxI", 24 }, tBinding);
    tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140845730, (void*)&sub_0000000140F54E30);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "lineOffset_int", 14 }, tBinding);
    tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F54BC0);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "lineOffset_int_pCtxI", 20 }, tBinding);
    tBinding.Set((void*)&sub_0000000140845720, (void*)&sub_0000000140F55110);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charCount", 9 }, tBinding);
    tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140845730, (void*)&sub_0000000140F54ED0);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charCount_pCtxI", 15 }, tBinding);
    tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140845730, (void*)&sub_0000000140F553F0);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charCount_int", 13 }, tBinding);
    tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001405ADFD0, (void*)&sub_0000000140F55180);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "charCount_int_pCtxI", 19 }, tBinding);
    tBinding.Set((void*)&sub_0000000140845720, (void*)&sub_0000000140F556D0);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "lineCount", 9 }, tBinding);
    tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140845730, (void*)&sub_0000000140F55490);
    bLinked &= Link(tScope, TextView_140FFEEA0{ "lineCount_pCtxI", 15 }, tBinding);
    return bLinked;
}
