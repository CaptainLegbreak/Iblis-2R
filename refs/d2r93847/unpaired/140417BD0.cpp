// 0x0000000140417BD0  Source/D2Game/Player/PlrMsgCheats.cpp (an instance of blz\vector.h's reserve)
// D2R-only (cheats): a blz vector of 16-byte entries' reserve, the same instance shape as 0x14059A210: grows to at
// least the asked count, by half again of the current capacity, moving the entries to a new block from the global
// allocator and freeing the old one unless it was inline storage (the capacity's top bit). The over-size check is
// vector.h line 421's message assert (lambda 0x140417500).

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

struct CheatEntry16
{
    long long nFirst;                                  // +0x00
    long long nSecond;                                 // +0x08
};

struct CheatEntryList
{
    CheatEntry16* pData;                                        // +0x00
    size_t nSize;                                      // +0x08
    size_t nCapacity : 63;                             // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x07FFFFFFFFFFFFFF;
    }

    void Reserve(size_t n);
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
// blz's message assert passes its values by reference to the reporter.
bool D2_ReportSizeComparison(D2AssertSite* pSite, const size_t& nValue, const size_t& nMax);   // 0x0000000140075BF0
// iblis: differs line 421's site is the four-field record (no BC_ASSERT details), as in the verified 0x14059A210; the values go by reference

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

// 0x0000000140417BD0
void CheatEntryList::Reserve(size_t n)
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
    DamageAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(DamageAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
    CheatEntry16* pData = static_cast<CheatEntry16*>(pfAlloc(pAllocator, nNewCapacity * sizeof(CheatEntry16), 0x10));

    CheatEntry16* pDest = pData;
    CheatEntry16* pEnd = this->pData + this->nSize;
    for (CheatEntry16* pSource = this->pData; pSource != pEnd; ++pSource, ++pDest)
    {
        *pDest = *pSource;
    }

    if (!this->bInline)
    {
        CheatEntry16* pOld = this->pData;
        DamageAllocator* pFreeAllocator = FOG_GetAllocator();
        pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
    }

    this->pData = pData;
    this->bInline = 0;
}
