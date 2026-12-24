#include <new>
#include <initializer_list>
struct IAllocator_415AEB00;
struct AllocatorVtbl_1402DB2A0
{
    void* pSlot0;                           // 0x00
    void* (*pfnAllocate)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_1402DB2A0* pVtbl;         // 0x00
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
#pragma function(memcpy)
__forceinline void* Allocate_1402DB2A0(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nSize, 16);
}
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// What a name in one script has to look like.
struct Rules_1402DB2A0
{
    const char* szScript;                   // 0x00
    const char* szLetters;                  // 0x08
    unsigned long long nMinimum;            // 0x10
    unsigned long long nMaximum;            // 0x18
    bool bUnk20;                            // 0x20
};

struct RefCount_1402DB2A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

// A shared pointer to the matcher made from a rule.
struct Matcher_1402DB2A0
{
    void* pObject;                          // 0x00
    RefCount_1402DB2A0* pRefCount;          // 0x08

    Matcher_1402DB2A0() : pObject(nullptr), pRefCount(nullptr) {}
    __forceinline Matcher_1402DB2A0(Matcher_1402DB2A0&& t) : pObject(t.pObject), pRefCount(t.pRefCount) { t.pObject = nullptr; t.pRefCount = nullptr; }
    static __forceinline void Release(RefCount_1402DB2A0* pCount)
    {
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
    __forceinline Matcher_1402DB2A0& operator=(Matcher_1402DB2A0&& t)
    {
        void* pNewObject = t.pObject;
        RefCount_1402DB2A0* pNewCount = t.pRefCount;
        t.pObject = nullptr;
        t.pRefCount = nullptr;
        pObject = pNewObject;
        RefCount_1402DB2A0* pOld = pRefCount;
        pRefCount = pNewCount;
        Release(pOld);
        return *this;
    }
};
Matcher_1402DB2A0 sub_00000001402DA0F0(const Rules_1402DB2A0* pRules);   // 0x00000001402DA0F0

// The rules of all scripts, copied from a list.
struct RulesArray_1402DB2A0
{
    Rules_1402DB2A0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline RulesArray_1402DB2A0(std::initializer_list<Rules_1402DB2A0> tList) : pData(nullptr), nCount(0), nCapacity(0)
    {
        const unsigned long long nNew = tList.size();
        pData = static_cast<Rules_1402DB2A0*>(Allocate_1402DB2A0(nNew * sizeof(Rules_1402DB2A0)));
        nCapacity = nNew;
        memcpy(pData, tList.begin(), nNew * sizeof(Rules_1402DB2A0));
        nCount = nNew;
    }
};

struct SharedVector_14025BD10;
void sub_000000014025BD10(SharedVector_14025BD10* pVector);   // 0x000000014025BD10
void Array_1402DCD90(void* pTo, const void* pFrom);   // 0x00000001402DCD90
void sub_00000001402DDB40(void* pTo, void* pFrom);   // 0x00000001402DDB40

struct MatcherArray_1402DB2A0
{
    Matcher_1402DB2A0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline explicit MatcherArray_1402DB2A0(unsigned long long nNew)
    {
        Matcher_1402DB2A0* pNew = static_cast<Matcher_1402DB2A0*>(Allocate_1402DB2A0(nNew * sizeof(Matcher_1402DB2A0)));
        for (Matcher_1402DB2A0* p = pNew, *pEnd = pNew + nNew; p != pEnd; ++p)
            new (p) Matcher_1402DB2A0();
        pData = pNew;
        nCount = nNew;
        nCapacity = nNew & 0x7FFFFFFFFFFFFFFF;
    }
    __forceinline MatcherArray_1402DB2A0(const MatcherArray_1402DB2A0& t) { Array_1402DCD90(this, &t); }
    __forceinline ~MatcherArray_1402DB2A0() { sub_000000014025BD10(reinterpret_cast<SharedVector_14025BD10*>(this)); }
};

extern const void* const g_000000014162B7F8;   // 0x000000014162B7F8
extern const void* const g_00000001416459D0;   // 0x00000001416459D0
struct NameCheck_1402DB2A0
{
    const void* pVtbl;                      // 0x00
    MatcherArray_1402DB2A0 aMatchers;       // 0x08
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141524E00();   // 0x0000000141524E00
extern int g_0000000141E9E4C8;   // 0x0000000141E9E4C8
extern RulesArray_1402DB2A0 g_0000000141E9E5C8;   // 0x0000000141E9E5C8
extern NameCheck_1402DB2A0 g_0000000141E9E458;   // 0x0000000141E9E458

// 0x00000001402DB2A0
NameCheck_1402DB2A0* sub_00000001402DB2A0()
{
    if (g_0000000141E9E4C8 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141E9E4C8);
        if (g_0000000141E9E4C8 == -1)
        {
            new (&g_0000000141E9E5C8) RulesArray_1402DB2A0({
                { "Latin", "\\u0041-\\u005a\\u0061-\\u007a\\u00c0-\\u00d6\\u00d8-\\u00f6\\u00f8-\\u017e\\u0180-\\u0188\\u0190-\\u0198\\u01c0-\\u0217", 0, 15, false },
                { "Cyrillic", "\\u0400-\\u04ff\\u0500-\\u052f", 0, 15, false },
                { "Korean", "\\uAC00-\\uD7AF", 0, 15, false },
                { "CJK", "\\u3400-\\u4DBF\\u4E00-\\u9FFF\\uF900-\\uFAFF", 0, 15, false },
                { "Thai", "\\u0E00-\\u0E7F", 0, 15, false },
                { "Japanese", "\\u3041-\\u3096\\u30A0-\\u30FF\\u3400-\\u4DB5\\u4E00-\\u9FCB\\uF900-\\uFA6A", 0, 15, false },
            });
            atexit(sub_0000000141524E00);
            crt::_Init_thread_footer(&g_0000000141E9E4C8);
        }
    }
    MatcherArray_1402DB2A0 aMatchers(g_0000000141E9E5C8.nCount);
    Matcher_1402DB2A0* pOut = aMatchers.pData;
    for (const Rules_1402DB2A0* pRules = g_0000000141E9E5C8.pData, *pEnd = g_0000000141E9E5C8.pData + g_0000000141E9E5C8.nCount; pRules != pEnd; ++pOut, ++pRules)
    {
        Matcher_1402DB2A0 tNew = sub_00000001402DA0F0(pRules);
        *pOut = static_cast<Matcher_1402DB2A0&&>(tNew);
    }
    {
        MatcherArray_1402DB2A0 aCopy(aMatchers);
        g_0000000141E9E458.pVtbl = &g_000000014162B7F8;
        sub_00000001402DDB40(&g_0000000141E9E458.aMatchers, &aCopy);
        g_0000000141E9E458.pVtbl = &g_00000001416459D0;
    }
    return &g_0000000141E9E458;
}
