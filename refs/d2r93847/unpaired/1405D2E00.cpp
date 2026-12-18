// 0x00000001405D2E00  D2Game\src\Ai\AiPet.cpp (an instance of blz\vector.h's push_back)
// D2R-only (pet AI). blz vector<int>::push_back out of line, with the reserve of the verified 0x14059A210 inlined
// (growing by one): the value may lie inside the vector, so it is copied from its index there when it does. The
// reserve check's lambda for this file is 0x14051DB20.

typedef unsigned long long size_t;

#include "D2Assert.h"

struct BlzAllocator;

struct BlzAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(BlzAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(BlzAllocator* pAllocator, void* pBlock);                    // +0x20
};

struct BlzAllocator
{
    const BlzAllocatorVTable* pVTable;
};

struct AiPetIntVector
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
    void PushBack(const int& nValue);
};

BlzAllocator* FOG_GetAllocator();   // 0x00000001412063C0
// blz's message assert passes its values by reference to the reporter.
bool D2_ReportSizeComparison(D2AssertSite* pSite, const size_t& nValue, const size_t& nMax);   // 0x0000000140075BF0

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

__forceinline void AiPetIntVector::Reserve(size_t n)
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
    BlzAllocator* pAllocator = FOG_GetAllocator();
    void* (*pfAlloc)(BlzAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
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
        BlzAllocator* pFreeAllocator = FOG_GetAllocator();
        pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
    }

    this->pData = pData;
    this->bInline = 0;
}

// 0x00000001405D2E00
void AiPetIntVector::PushBack(const int& nValue)
{
    const size_t nIndex = &nValue - pData;
    if (nSize == nCapacity)
    {
        Reserve(nCapacity + 1);
    }

    int* pDest = &pData[nSize];
    const int* pSource = nIndex < nSize ? &pData[nIndex] : &nValue;
    *pDest = *pSource;
    ++nSize;
}
