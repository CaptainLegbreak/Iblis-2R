// Builds the description of the built-in function "vvUpdateLight_SI" (its parameters and its result) and gives its code to the
// compiler of the scripts.
#include <intrin.h>
#include <emmintrin.h>
extern int g_0000000141D38140;   // 0x0000000141D38140
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct TextData_140858210 : Shared_0000000140614050
{
    int nLength;                            // 0x10: the length in the low 30 bits; negative when the text is in the object
    union
    {
        const char* pHeap;                  // 0x20
        __declspec(align(16)) char aInline[16];
    };
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
struct String_1407E4900;
// Assigns a new shared object: takes a reference to it and drops the old one, destroying and freeing it on the last.
// 0x000000014061D0E0
static __declspec(noinline) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared)
{
    Shared_0000000140614050* pOld = pRef->pShared;
    if (pShared == pOld)
    {
        return;
    }
    if (pShared)
    {
        _InterlockedIncrement(&pShared->nRefs);
        pOld = pRef->pShared;
    }
    pRef->pShared = pShared;
    if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
    {
        pOld->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOld, 0);
        else
            sub_00000001407E3030(pOld, 0);
    }
}
struct View_1407E3130
{
    const char* pText;                      // 0x00
    int nLength;                            // 0x08
};

struct NoInit
{
};
// A shared string, moved by swapping, released on destruction.
struct Text_1407E82E0
{
    SharedRef_0000000140614050 tRef;        // 0x00

    __forceinline explicit Text_1407E82E0(NoInit) {}
    __forceinline Text_1407E82E0() { tRef.pShared = nullptr; }
    explicit Text_1407E82E0(const char* pText);   // 0x00000001407E4900
    __forceinline Text_1407E82E0(const Text_1407E82E0& tOther)
    {
        tRef.pShared = tOther.tRef.pShared;
        if (tRef.pShared)
            _InterlockedIncrement(&tRef.pShared->nRefs);
    }
    __forceinline Text_1407E82E0(Text_1407E82E0&& tOther)
    {
        tRef.pShared = nullptr;
        *this = static_cast<Text_1407E82E0&&>(tOther);
    }
    __forceinline Text_1407E82E0& operator=(Text_1407E82E0&& tOther)
    {
        Shared_0000000140614050* pMine = tRef.pShared;
        tRef.pShared = tOther.tRef.pShared;
        tOther.tRef.pShared = pMine;
        sub_000000014061D0E0(&tOther.tRef, nullptr);
        return *this;
    }
    __forceinline ~Text_1407E82E0()
    {
        Shared_0000000140614050* pOld = tRef.pShared;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    __forceinline const char* GetText() const
    {
        const TextData_140858210* p = (const TextData_140858210*)tRef.pShared;
        if (!p)
            return nullptr;
        return p->nLength >= 0 ? p->aInline : p->pHeap;
    }
    __forceinline int GetLength() const
    {
        const TextData_140858210* p = (const TextData_140858210*)tRef.pShared;
        return p ? p->nLength & 0x3FFFFFFF : 0;
    }
};
struct Parameter_140858210
{
    Text_1407E82E0 tName;                   // 0x00
    int nType;                              // 0x08
    int nMode;                              // 0x0C
    int n10;                                // 0x10
    int nIndex;                             // 0x14

    __forceinline Parameter_140858210(const Text_1407E82E0& tName_, int nType_) : tName(tName_), nType(nType_), nMode(4), n10(0) {}
    __forceinline Parameter_140858210(const Text_1407E82E0& tName_, int nType_, int nIndex_) : tName(tName_), nType(nType_), nMode(4), n10(0), nIndex(nIndex_) {}
    __forceinline Parameter_140858210(Parameter_140858210&& tOther) : nType(tOther.nType), nMode(tOther.nMode), n10(tOther.n10), nIndex(tOther.nIndex)
    {
        tName.tRef.pShared = tOther.tName.tRef.pShared;
        tOther.tName.tRef.pShared = nullptr;
    }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Parameters_140858210
{
    Parameter_140858210* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Parameters_140858210() : pData(nullptr), nCount(0), nCapacity(0) {}
    static __forceinline void* Reallocate(void* pMemory, unsigned long long nSize)
    {
        if (!nSize)
        {
            if (pMemory)
            {
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pMemory, 0);
                else
                    sub_00000001407E3030(pMemory, 0);
            }
            return nullptr;
        }
        if (g_0000000141DE7260)
            return g_0000000141DE7260(pMemory, nSize, 8, 0);
        return sub_00000001407E2E00(pMemory, nSize, 8, 0);
    }
    __forceinline bool Resize(unsigned int nNew)
    {
        Parameter_140858210* const pNew = (Parameter_140858210*)Reallocate(pData, (unsigned long long)nNew * sizeof(Parameter_140858210));
        if (!pNew)
            return false;
        pData = pNew;
        nCapacity = nNew;
        return true;
    }
    __forceinline bool Grow(unsigned int nNeeded)
    {
        const unsigned int nNew = nNeeded == 0 ? nNeeded + 8 : nNeeded + 8 + (nNeeded >> 1);
        if (nNew < nNeeded)
            return false;
        return Resize(nNew);
    }
    __forceinline void Append(Parameter_140858210&& tParameter)
    {
        const unsigned int nAt = nCount;
        if (nAt >= nCapacity && !Grow(nAt + 1))
            return;
        ++nCount;
        new (&pData[nAt]) Parameter_140858210(static_cast<Parameter_140858210&&>(tParameter));
    }
};
struct String_1407E4900
{
    Shared_0000000140614050* pShared;       // 0x00
};
String_1407E4900* sub_00000001407E4980(String_1407E4900* pString, const char* pText, int nLength);   // 0x00000001407E4980
// iblis: differs the target consumes the returned out-pointer in rax immediately after this constructor-like call.
// 0x00000001407E3130
static __declspec(noinline) String_1407E4900* sub_00000001407E3130(View_1407E3130* pView, String_1407E4900* pOut)
{
    if (!pView->nLength)
    {
        pOut->pShared = nullptr;
        return pOut;
    }
    String_1407E4900 temporary;
    pOut->pShared = sub_00000001407E4980(&temporary, pView->pText, pView->nLength)->pShared;
    if (pOut->pShared)
        _InterlockedIncrement(&pOut->pShared->nRefs);
    Shared_0000000140614050* pShared = temporary.pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    return pOut;
}
struct Description_140858210
{
    Text_1407E82E0 tName;                   // 0x00
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    void* p10;                              // 0x10
    Parameters_140858210 tInputs;           // 0x18
    Parameters_140858210 tOutputs;          // 0x28

    __forceinline explicit Description_140858210(View_1407E3130& tView) : tName(NoInit()), p10(nullptr) { sub_00000001407E3130(&tView, (String_1407E4900*)&tName); }
    ~Description_140858210();   // 0x00000001407E31D0
    __forceinline void SetName(Text_1407E82E0 tNew) { tName = static_cast<Text_1407E82E0&&>(tNew); }
};
void sub_00000001407E3510(const Description_140858210* pDescription, Text_1407E82E0* pOut);   // 0x00000001407E3510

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
struct Mangled_141083170
{
    char szText[0x100];                     // 0x000
    Text_1407E82E0 tLong;                   // 0x100: instead of the array when that is too small
    Symbol_141083170 tSymbol;               // 0x108

    __forceinline Mangled_141083170() {}
};
bool sub_00000001407E3D30(Mangled_141083170* pOut, const TextView_141083170* pScope, const TextView_141083170* pName);   // 0x00000001407E3D30
struct Binding_141083170
{
    void* pUnpack;                          // 0x00
    void* pFunction;                        // 0x08
    int nIndex;                             // 0x10
};
struct Table_1407E7620;
extern Table_1407E7620* g_0000000141DE7250;   // 0x0000000141DE7250
char sub_00000001407E3B20(Table_1407E7620* pTable, const Symbol_141083170* pSymbol, const Binding_141083170* pBinding);   // 0x00000001407E3B20
struct D2Args14061D930Strc;
void sub_000000014061D930(D2Args14061D930Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x000000014061D930
void sub_0000000140983F90();   // 0x0000000140983F90

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Moves a freshly made string into a string of its own.
__forceinline Text_1407E82E0 Held(Text_1407E82E0&& tFrom) { return static_cast<Text_1407E82E0&&>(tFrom); }

// 0x0000000140858210
void sub_0000000140858210()
{
    View_1407E3130 tNone = { nullptr, 0 };
    Description_140858210 tDescription(tNone);
    tDescription.SetName(Text_1407E82E0(Text_1407E82E0("vvUpdateLight_SI")));
    tDescription.n08 = 0xA0;
    tDescription.n0C = 8;
    tDescription.tInputs.Append(Parameter_140858210(Held(Text_1407E82E0("UIDHandle")), 6));
    tDescription.tInputs.Append(Parameter_140858210(Held(Text_1407E82E0("IsDead")), 1));
    tDescription.tOutputs.Append(Parameter_140858210(Held(Text_1407E82E0("Output")), 9, g_0000000141D38140));
    Text_1407E82E0 tSignature;
    sub_00000001407E3510(&tDescription, &tSignature);
    Binding_141083170 tBinding;
    tBinding.pUnpack = (void*)&sub_000000014061D930;
    tBinding.pFunction = (void*)&sub_0000000140983F90;
    tBinding.nIndex = g_0000000141D38140;
    Link(TextView_141083170{ g_00000001415F6C40, 0 }, TextView_141083170{ tSignature.GetText(), (unsigned int)tSignature.GetLength() }, tBinding);
}
