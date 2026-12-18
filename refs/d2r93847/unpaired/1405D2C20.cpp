// 0x00000001405D2C20  D2Game\src\Ai\AiPet.cpp (an instance of blz\vector.h's push_back)
// D2R-only (pet AI). blz vector<T>::push_back out of line for a 0x28-byte pet AI record: 0x1405D2E00's shape
// (vector<int>), with the reserve inlined and the value copied from its index when it lies inside the vector.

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

struct AiPetRecord
{
    unsigned char aData[0x28];
};

struct AiPetRecordVector
{
    AiPetRecord* pData;                                        // +0x00
    size_t nSize;                                      // +0x08
    size_t nCapacity : 63;                             // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x333333333333333;
    }

    __forceinline void Reserve(size_t n);
    void PushBack(const AiPetRecord& tValue);
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
// blz's message assert passes its values by reference to the reporter.
bool D2_ReportSizeComparison(D2AssertSite* pSite, const size_t& nValue, const size_t& nMax);   // 0x0000000140075BF0
// iblis: differs the vector.h:421 record is D2Assert.h's four-field D2AssertSite and the values go by reference, as in the verified 0x1405D2E00

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

__forceinline void AiPetRecordVector::Reserve(size_t n)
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
    AiPetRecord* pData = static_cast<AiPetRecord*>(pfAlloc(pAllocator, nNewCapacity * sizeof(AiPetRecord), 0x10));

    AiPetRecord* pDest = pData;
    AiPetRecord* pEnd = this->pData + this->nSize;
    for (AiPetRecord* pSource = this->pData; pSource != pEnd; ++pSource, ++pDest)
    {
        *pDest = *pSource;
    }

    if (!this->bInline)
    {
        AiPetRecord* pOld = this->pData;
        DamageAllocator* pFreeAllocator = FOG_GetAllocator();
        pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
    }

    this->pData = pData;
    this->bInline = 0;
}

// 0x00000001405D2C20
void AiPetRecordVector::PushBack(const AiPetRecord& tValue)
{
    const size_t nIndex = &tValue - pData;
    if (nSize == nCapacity)
    {
        Reserve(nCapacity + 1);
    }

    AiPetRecord* pDest = &pData[nSize];
    if (nIndex < nSize)
    {
        *pDest = pData[nIndex];
    }
    else
    {
        *pDest = tValue;
    }
    ++nSize;
}
