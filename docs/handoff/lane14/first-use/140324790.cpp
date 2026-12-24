#include <new>
#include <initializer_list>
struct IAllocator_415AEB00;
struct AllocatorVtbl_140324790
{
    void* pSlot0;                           // 0x00
    void* (*pfnAllocate)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_140324790* pVtbl;         // 0x00
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
#pragma function(memcpy)
__forceinline void* Allocate_140324790(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, 16);
}
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// What a name in one script has to look like.
struct Rules_140324790
{
    const char* szScript;                   // 0x00
    const char* szLetters;                  // 0x08
    unsigned long long nMinimum;            // 0x10
    unsigned long long nMaximum;            // 0x18
    bool bUnk20;                            // 0x20
};

struct RefCount_140324790
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

// A shared pointer to the matcher made from a rule.
struct Matcher_140324790
{
    void* pObject;                          // 0x00
    RefCount_140324790* pRefCount;          // 0x08

    Matcher_140324790() : pObject(nullptr), pRefCount(nullptr) {}
    __forceinline Matcher_140324790(Matcher_140324790&& t) : pObject(t.pObject), pRefCount(t.pRefCount) { t.pObject = nullptr; t.pRefCount = nullptr; }
    static __forceinline void Release(RefCount_140324790* pCount)
    {
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
    __forceinline Matcher_140324790& operator=(Matcher_140324790&& t)
    {
        void* pNewObject = t.pObject;
        RefCount_140324790* pNewCount = t.pRefCount;
        t.pObject = nullptr;
        t.pRefCount = nullptr;
        pObject = pNewObject;
        RefCount_140324790* pOld = pRefCount;
        pRefCount = pNewCount;
        Release(pOld);
        return *this;
    }
};
Matcher_140324790 sub_00000001403235E0(const Rules_140324790* pRules);   // 0x00000001403235E0

// The rules of all scripts, copied from a list.
struct RulesArray_140324790
{
    Rules_140324790* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline RulesArray_140324790(std::initializer_list<Rules_140324790> tList) : pData(nullptr), nCount(0), nCapacity(0)
    {
        const unsigned long long nNew = tList.size();
        pData = static_cast<Rules_140324790*>(Allocate_140324790(nNew * sizeof(Rules_140324790)));
        nCapacity = nNew;
        memcpy(pData, tList.begin(), nNew * sizeof(Rules_140324790));
        nCount = nNew;
    }
};

struct SharedVector_1402A3A60;
void sub_00000001402A3A60(SharedVector_1402A3A60* pVector);   // 0x00000001402A3A60
void Array_140326280(void* pTo, const void* pFrom);   // 0x0000000140326280
void sub_0000000140327030(void* pTo, void* pFrom);   // 0x0000000140327030

struct MatcherArray_140324790
{
    Matcher_140324790* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline explicit MatcherArray_140324790(unsigned long long nNew)
    {
        Matcher_140324790* pNew = static_cast<Matcher_140324790*>(Allocate_140324790(nNew * sizeof(Matcher_140324790)));
        for (Matcher_140324790* p = pNew, *pEnd = pNew + nNew; p != pEnd; ++p)
            new (p) Matcher_140324790();
        pData = pNew;
        nCount = nNew;
        nCapacity = nNew & 0x7FFFFFFFFFFFFFFF;
    }
    __forceinline MatcherArray_140324790(const MatcherArray_140324790& t) { Array_140326280(this, &t); }
    __forceinline ~MatcherArray_140324790() { sub_00000001402A3A60(reinterpret_cast<SharedVector_1402A3A60*>(this)); }
};

extern const void* const g_0000000141717548;   // 0x0000000141717548
extern const void* const g_0000000141732038;   // 0x0000000141732038
struct NameCheck_140324790
{
    const void* pVtbl;                      // 0x00
    MatcherArray_140324790 aMatchers;       // 0x08
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B3580();   // 0x00000001415B3580
extern int g_0000000141F8D8D8;   // 0x0000000141F8D8D8
extern RulesArray_140324790 g_0000000141F8D9D8;   // 0x0000000141F8D9D8
extern NameCheck_140324790 g_0000000141F8D868;   // 0x0000000141F8D868

// 0x0000000140324790
NameCheck_140324790* sub_0000000140324790()
{
    if (g_0000000141F8D8D8 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F8D8D8);
        if (g_0000000141F8D8D8 == -1)
        {
            new (&g_0000000141F8D9D8) RulesArray_140324790({
                { "Latin", "\\u0041-\\u005a\\u0061-\\u007a\\u00c0-\\u00d6\\u00d8-\\u00f6\\u00f8-\\u017e\\u0180-\\u0188\\u0190-\\u0198\\u01c0-\\u0217", 0, 15, false },
                { "Cyrillic", "\\u0400-\\u04ff\\u0500-\\u052f", 0, 15, false },
                { "Korean", "\\uAC00-\\uD7AF", 0, 15, false },
                { "CJK", "\\u3400-\\u4DBF\\u4E00-\\u9FFF\\uF900-\\uFAFF", 0, 15, false },
                { "Thai", "\\u0E00-\\u0E7F", 0, 15, false },
                { "Japanese", "\\u3041-\\u3096\\u30A0-\\u30FF\\u3400-\\u4DB5\\u4E00-\\u9FCB\\uF900-\\uFA6A", 0, 15, false },
            });
            atexit(sub_00000001415B3580);
            crt::_Init_thread_footer(&g_0000000141F8D8D8);
        }
    }
    MatcherArray_140324790 aMatchers(g_0000000141F8D9D8.nCount);
    Matcher_140324790* pOut = aMatchers.pData;
    for (const Rules_140324790* pRules = g_0000000141F8D9D8.pData, *pEnd = g_0000000141F8D9D8.pData + g_0000000141F8D9D8.nCount; pRules != pEnd; ++pOut, ++pRules)
    {
        Matcher_140324790 tNew = sub_00000001403235E0(pRules);
        *pOut = static_cast<Matcher_140324790&&>(tNew);
    }
    {
        MatcherArray_140324790 aCopy(aMatchers);
        g_0000000141F8D868.pVtbl = &g_0000000141717548;
        sub_0000000140327030(&g_0000000141F8D868.aMatchers, &aCopy);
        g_0000000141F8D868.pVtbl = &g_0000000141732038;
    }
    return &g_0000000141F8D868;
}
