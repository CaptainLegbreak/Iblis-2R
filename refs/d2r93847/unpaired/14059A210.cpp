// 0x000000014059A210  D2Game\src\Ai\AiColossal.cpp (an instance of blz\vector.h's reserve)
// D2R-only (Colossal AI), an instance of a bc vector<int>'s reserve (the id list 0x14059C890 pushes to): grows to
// at least the asked count, by half again of the current capacity, moving the ints to a new block from the global
// allocator and freeing the old one unless it was inline storage (the capacity's top bit). The over-size check
// is vector.h line 421's message assert; its lambda is shared with other instances at 0x1402FD9F0.

typedef unsigned long long size_t;

#include "D2Assert.h"

struct ColossalAllocator;

struct ColossalAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(ColossalAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(ColossalAllocator* pAllocator, void* pBlock);                    // +0x20
};

struct ColossalAllocator
{
    const ColossalAllocatorVTable* pVTable;
};

struct ColossalIdList
{
    int* pData;                                        // +0x00
    size_t nSize;                                      // +0x08
    size_t nCapacity : 63;                             // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x1FFFFFFFFFFFFFFF;
    }

    void Reserve(size_t n);
};

ColossalAllocator* FOG_GetAllocator();   // 0x00000001412063C0
// blz's message assert passes its values by reference to the reporter.
bool D2_ReportSizeComparison(D2AssertSite* pSite, const size_t& nValue, const size_t& nMax);   // 0x0000000140075BF0

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

// 0x000000014059A210
void ColossalIdList::Reserve(size_t n)
{
    if (n > MaxSize())
    {
        if ([&n, this](...) -> bool
            {
#line 421 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2AssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed" };
                const size_t nMax = MaxSize();
                return D2_ReportSizeComparison(&site, n, nMax);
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
    ColossalAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(ColossalAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
    int* pData = static_cast<int*>(pfAlloc(pAllocator, nNewCapacity * sizeof(int), 0x10));

    int* pDest = pData;
    int* pEnd = this->pData + this->nSize;
    for (int* pSource = this->pData; pSource != pEnd; ++pSource, ++pDest)
    {
        *pDest = *pSource;
    }

    if (!this->bInline)
    {
        int* pOld = this->pData;
        ColossalAllocator* pFreeAllocator = FOG_GetAllocator();
        pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
    }

    this->pData = pData;
    this->bInline = 0;
}
