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

    __forceinline Binding_141083170() : pUnpack(nullptr), nIndex(-1) { pFunction = nullptr; }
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
void sub_0000000140FC2270();   // 0x0000000140FC2270
struct sub_00000001408B6BA0_Object;
void sub_00000001408B6BA0(sub_00000001408B6BA0_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x00000001408B6BA0
void sub_00000001408B6BA0(void*);   // 0x00000001408B6BA0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FC2800();   // 0x0000000140FC2800
void sub_0000000140FC2560();   // 0x0000000140FC2560
void sub_0000000140FC28B0();   // 0x0000000140FC28B0
struct sub_0000000140FC6F10_Args;
typedef long long (*sub_0000000140FC6F10_Callback)(void* pArg0, void* pArg1, void* pArg2, void* pArg3, int nArg4, int nArg5, void* pArg6);
long long sub_0000000140FC6F10(sub_0000000140FC6F10_Args* pArgs, void* pUnused, sub_0000000140FC6F10_Callback pfnCallback);   // 0x0000000140FC6F10
long long sub_0000000140FC6F10(void*);   // 0x0000000140FC6F10
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
long long sub_0000000140FC6F10(const void*);   // 0x0000000140FC6F10
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FC4180();   // 0x0000000140FC4180
struct Args_140FC6EE0;
typedef void (*Callback_140FC6EE0)(void* a, void* b, void* c, void* d, int e, int f);
void sub_0000000140FC6EE0(Args_140FC6EE0* pArgs, void* pUnused, Callback_140FC6EE0 pfnCallback);   // 0x0000000140FC6EE0
void sub_0000000140FC6EE0(void*);   // 0x0000000140FC6EE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FC6EE0(const void*);   // 0x0000000140FC6EE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FC45D0();   // 0x0000000140FC45D0
void sub_0000000140FC3B90();   // 0x0000000140FC3B90
void sub_0000000140FC3FE0();   // 0x0000000140FC3FE0
void sub_0000000140FC4770();   // 0x0000000140FC4770
void sub_0000000140FC4C80();   // 0x0000000140FC4C80
struct Args_FC6EA0;
typedef void* (*Call_FC6EA0)(void*, void*, void*, int, int, void*, void*);
void* sub_0000000140FC6EA0(Args_FC6EA0* pArgs, void* pUnused, Call_FC6EA0 pfnCall);   // 0x0000000140FC6EA0
void sub_0000000140FC4E20();   // 0x0000000140FC4E20
struct sub_0000000140FC6E70_Args;
typedef void (*sub_0000000140FC6E70_Fn)(void*, void*, void*, int, int, void*);
void sub_0000000140FC6E70(sub_0000000140FC6E70_Args* pArgs, void* pUnused, sub_0000000140FC6E70_Fn pfnCall);   // 0x0000000140FC6E70
void sub_0000000140FC6E70(void*);   // 0x0000000140FC6E70
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FC6E70(const void*);   // 0x0000000140FC6E70
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FC6E70(void*, void*);   // 0x0000000140FC6E70
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FC5230();   // 0x0000000140FC5230
struct Record_0000000140FC2A40;
void* sub_0000000140FC2A40(const Record_0000000140FC2A40* pThis, void* pContext, void* pName, int nA, int nB, void* pOut);   // 0x0000000140FC2A40
struct Ctx;
typedef void (*Fn_140FC6E40)(void* a, void* b, void* c, int d, int e);
void sub_0000000140FC6E40(Ctx* c, void* unused, Fn_140FC6E40 fn);   // 0x0000000140FC6E40
void sub_0000000140FC6E40(void*);   // 0x0000000140FC6E40
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FC6E40(const void*);   // 0x0000000140FC6E40
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Record_0000000140FC2AA0;
void* sub_0000000140FC2AA0(const Record_0000000140FC2AA0* pThis, void* pContext, void* pName, int nA, int nB);   // 0x0000000140FC2AA0
struct Record_0000000140FC2980;
void* sub_0000000140FC2980(const Record_0000000140FC2980* pThis, void* pContext, void* pName, int nA, int nB, void* pOut);   // 0x0000000140FC2980
struct Record_0000000140FC29E0;
void* sub_0000000140FC29E0(const Record_0000000140FC29E0* pThis, void* pContext, void* pName, int nA, int nB);   // 0x0000000140FC29E0
void sub_0000000140FC2B00();   // 0x0000000140FC2B00
void sub_0000000140FC2FC0();   // 0x0000000140FC2FC0
struct sub_0000000140FC6E10_Args;
typedef void (*sub_0000000140FC6E10_Fn)(void*, void*, int, int, void*, void*);
void sub_0000000140FC6E10(sub_0000000140FC6E10_Args* pArgs, void* pUnused, sub_0000000140FC6E10_Fn pfnCall);   // 0x0000000140FC6E10
void sub_0000000140FC3160();   // 0x0000000140FC3160
typedef void (*Fn_140FC6DE0)(void* a, void* b, int c, int d, void* e);
void sub_0000000140FC6DE0(Ctx* c, void* unused, Fn_140FC6DE0 fn);   // 0x0000000140FC6DE0
void sub_0000000140FC3560();   // 0x0000000140FC3560


__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

__forceinline TextView_141083170 GetScope(unsigned int nTexture)
{
    if (nTexture == 0)
        return TextView_141083170("samplerTexture1", 15);
    return TextView_141083170("samplerTexture3", 15);
}

// Gives the compiler of the scripts the code of the functions that read a texture of one or four numbers. False when any could not be added.
// 0x0000000140FBEAB0
bool sub_0000000140FBEAB0()
{
    Binding_141083170 tBinding;
    bool bLinked = true;
    for (unsigned int nTexture = 0; nTexture < 4; ++nTexture)
    {
        if (nTexture != 0 && nTexture != 3)
            continue;
        const TextView_141083170 tScope = GetScope(nTexture);
        for (unsigned int nWay = 0; nWay < 2; ++nWay)
        {
            if (nWay)
                tBinding.Set((void*)&sub_00000001408B6BB0, (void*)&sub_0000000140FC2270);
            else
                tBinding.Set((void*)(void (*)(sub_00000001408B6BA0_Object*, void*, void (*)(void*, void*)))&sub_00000001408B6BA0, (void*)&sub_0000000140FC2800);
            bLinked &= Link(tScope, nWay ? TextView_141083170("dimensions_pCtxI", 16) : TextView_141083170("dimensions", 10), tBinding);
            if (nWay)
                tBinding.Set((void*)&sub_00000001408B6BB0, (void*)&sub_0000000140FC2560);
            else
                tBinding.Set((void*)(void (*)(sub_00000001408B6BA0_Object*, void*, void (*)(void*, void*)))&sub_00000001408B6BA0, (void*)&sub_0000000140FC28B0);
            bLinked &= Link(tScope, nWay ? TextView_141083170("atlasRectCount_pCtxI", 20) : TextView_141083170("atlasRectCount", 14), tBinding);
            for (unsigned int nKind = 0; nKind < 2; ++nKind)
            {
                if (nKind)
                {
                    if (nTexture == 3 && nWay)
                        tBinding.Set((void*)(long long (*)(sub_0000000140FC6F10_Args*, void*, sub_0000000140FC6F10_Callback))&sub_0000000140FC6F10, (void*)&sub_0000000140FC4180);
                    else
                    {
                        void* pFunction;
                        if (nTexture == 3)
                        {
                            tBinding.pUnpack = (void*)(void (*)(Args_140FC6EE0*, void*, Callback_140FC6EE0))&sub_0000000140FC6EE0;
                            pFunction = (void*)&sub_0000000140FC45D0;
                        }
                        else if (nWay)
                        {
                            tBinding.pUnpack = (void*)(long long (*)(void*))&sub_0000000140FC6F10;
                            pFunction = (void*)&sub_0000000140FC3B90;
                        }
                        else
                        {
                            tBinding.pUnpack = (void*)(void (*)(void*))&sub_0000000140FC6EE0;
                            pFunction = (void*)&sub_0000000140FC3FE0;
                        }
                        tBinding.pFunction = pFunction;
                        tBinding.nIndex = g_0000000141D38140;
                    }
                    bLinked &= Link(tScope, nWay ? TextView_141083170("sample_float_float2_int_int_pCtxI", 33) : TextView_141083170("sample_float_float2_int_int", 27), tBinding);
                    if (nWay)
                        tBinding.Set((void*)(long long (*)(const void*))&sub_0000000140FC6F10, (void*)&sub_0000000140FC4770);
                    else
                        tBinding.Set((void*)(void (*)(const void*))&sub_0000000140FC6EE0, (void*)&sub_0000000140FC4C80);
                    { const bool bNew = Link(tScope, nWay ? TextView_141083170("remapDensity_float_float2_int_int_pCtxI", 39) : TextView_141083170("remapDensity_float_float2_int_int", 33), tBinding); bLinked &= bNew; }
                    if (nWay)
                        tBinding.Set((void*)&sub_0000000140FC6EA0, (void*)&sub_0000000140FC4E20);
                    else
                        tBinding.Set((void*)(void (*)(sub_0000000140FC6E70_Args*, void*, sub_0000000140FC6E70_Fn))&sub_0000000140FC6E70, (void*)&sub_0000000140FC5230);
                    { const bool bOld = bLinked; bLinked = Link(tScope, nWay ? TextView_141083170("sampleDensity_float_int_int_RandCtx_pCtxI", 41) : TextView_141083170("sampleDensity_float_int_int_RandCtx", 35), tBinding); bLinked &= bOld; }
                }
                else
                {
                    if (nTexture == 3 && nWay)
                        tBinding.Set((void*)(void (*)(void*))&sub_0000000140FC6E70, (void*)&sub_0000000140FC2A40);
                    else
                    {
                        void* pFunction;
                        if (nTexture == 3)
                        {
                            tBinding.pUnpack = (void*)(void (*)(Ctx*, void*, Fn_140FC6E40))&sub_0000000140FC6E40;
                            pFunction = (void*)&sub_0000000140FC2AA0;
                        }
                        else if (nWay)
                        {
                            tBinding.pUnpack = (void*)(void (*)(const void*))&sub_0000000140FC6E70;
                            pFunction = (void*)&sub_0000000140FC2980;
                        }
                        else
                        {
                            tBinding.pUnpack = (void*)(void (*)(void*))&sub_0000000140FC6E40;
                            pFunction = (void*)&sub_0000000140FC29E0;
                        }
                        tBinding.pFunction = pFunction;
                        tBinding.nIndex = g_0000000141D38140;
                    }
                    bLinked &= Link(tScope, nWay ? TextView_141083170("sample_float2_int_int_pCtxI", 27) : TextView_141083170("sample_float2_int_int", 21), tBinding);
                    if (nWay)
                        tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140FC6E70, (void*)&sub_0000000140FC2B00);
                    else
                        tBinding.Set((void*)(void (*)(const void*))&sub_0000000140FC6E40, (void*)&sub_0000000140FC2FC0);
                    { const bool bNew = Link(tScope, nWay ? TextView_141083170("remapDensity_float2_int_int_pCtxI", 33) : TextView_141083170("remapDensity_float2_int_int", 27), tBinding); bLinked &= bNew; }
                    if (nWay)
                        tBinding.Set((void*)&sub_0000000140FC6E10, (void*)&sub_0000000140FC3160);
                    else
                        tBinding.Set((void*)&sub_0000000140FC6DE0, (void*)&sub_0000000140FC3560);
                    { const bool bOld = bLinked; bLinked = Link(tScope, nWay ? TextView_141083170("sampleDensity_int_int_RandCtx_pCtxI", 35) : TextView_141083170("sampleDensity_int_int_RandCtx", 29), tBinding); bLinked &= bOld; }
                }
            }
        }
    }
    return bLinked;
}
