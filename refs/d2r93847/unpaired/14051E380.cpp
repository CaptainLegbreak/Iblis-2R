// 0x000000014051E380  Source/D2Game/Skills/SkillWar.cpp (an instance of blz\vector.h's reserve)
// D2R-only (Warlock skills), a bc vector of 8-byte entries' reserve; the same template instance as the verified
// 0x14059A210 (vector<int>): grows to at least the asked count, by half again of the current capacity, moves the
// entries to a new block from the global allocator and frees the old one unless it was inline storage (the
// capacity's top bit). The over-size check is vector.h line 421's message assert (lambda shared at 0x1400F11E0).

typedef unsigned long long size_t;

#include "D2Assert.h"

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);                    // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct SkillWarEntryList
{
    unsigned long long* pData;                         // +0x00
    size_t nSize;                                      // +0x08
    size_t nCapacity : 63;                             // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x0FFFFFFFFFFFFFFF;
    }

    void Reserve(size_t n);
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const size_t* pValue, const size_t* pMax);   // 0x0000000140075BF0

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

// 0x000000014051E380
void SkillWarEntryList::Reserve(size_t n)
{
    if (n > MaxSize())
    {
        if ([&n, this](...) -> bool
            {
#line 421 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n <= max_size()" };
                const size_t nMax = MaxSize();
                return D2_ReportSizeComparison(&site, &n, &nMax);
            }())
            __debugbreak();
    }

    size_t nNewCapacity = n;
    if (nNewCapacity <= this->nCapacity)
    {
        return;
    }

    const size_t nGrown = this->nCapacity + this->nCapacity / 2;
    nNewCapacity = BlzMax(nNewCapacity, nGrown);

    this->nCapacity = nNewCapacity;
    DamageAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(DamageAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
    unsigned long long* pData = static_cast<unsigned long long*>(pfAlloc(pAllocator, nNewCapacity * sizeof(unsigned long long), 0x10));

    unsigned long long* pDest = pData;
    unsigned long long* pEnd = this->pData + this->nSize;
    for (unsigned long long* pSource = this->pData; pSource != pEnd; ++pSource, ++pDest)
    {
        *pDest = *pSource;
    }

    if (!this->bInline)
    {
        unsigned long long* pOld = this->pData;
        DamageAllocator* pFreeAllocator = FOG_GetAllocator();
        pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
    }

    this->pData = pData;
    this->bInline = 0;
}
