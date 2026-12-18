// 0x000000014051D630  (D2Game skills, an instance of blz\vector.h's push_back)
// blz vector<int>::push_back out of line: queue/matched/1405D2E00's shape without the value-inside-the-vector check.
// The reserve check's lambda for this file is 0x14051DB20.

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

struct SkillIntVector
{
    int* pData;                                        // +0x00
    size_t nSize;                                      // +0x08
    size_t nCapacity : 63;                             // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x1FFFFFFFFFFFFFFF;
    }

    __forceinline void Reserve(size_t n);
    int& PushBack(const int& nValue);
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
bool D2_ReportSizeComparison(D2AssertSite* pSite, const size_t& nValue, const size_t& nMax);   // 0x0000000140075BF0
// iblis: differs the vector.h:421 record is D2Assert.h's four-field D2AssertSite and the values go by reference, as in the verified 0x1405D2E00

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

__forceinline void SkillIntVector::Reserve(size_t n)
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
        DamageAllocator* pFreeAllocator = FOG_GetAllocator();
        pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
    }

    this->pData = pData;
    this->bInline = 0;
}

// 0x000000014051D630
int& SkillIntVector::PushBack(const int& nValue)
{
    if (nSize == nCapacity)
    {
        Reserve(nCapacity + 1);
    }

    int* pDest = &pData[nSize];
    *pDest = nValue;
    ++nSize;
    return *pDest;
}
