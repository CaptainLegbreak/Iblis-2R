// 0x00000001402EEA50  Source/Fog/fixed_vector.h (an instance of blz\vector.h's reserve)
// Fog's fixed_vector<unsigned char>: blz vector's reserve (the shape of the verified 0x14059A210) with Fog's
// fixed_vector_allocator, which logs "A Fixed sized vector tried to reallocate" (fixed_vector.h line 35) before it
// takes a block from the global allocator; the bytes are copied over and the old block is freed unless it was the
// vector's inline storage (the capacity's top bit).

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

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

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

namespace Fog
{
template <typename T>
struct fixed_vector_allocator
{
    T* allocate(unsigned __int64 nCount)
    {
#line 35 "Fog\\include\\Fog\\fixed_vector.h"
        sub_000000014123B050_Log("FixedVector", 4, __FILE__, __LINE__, "A Fixed sized vector tried to reallocate [%s]", __FUNCSIG__);
        DamageAllocator* pAllocator = FOG_GetAllocator();
        void* (*pfAlloc)(DamageAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
        return static_cast<T*>(pfAlloc(pAllocator, nCount * sizeof(T), alignof(T)));
    }
};
}

struct FogFixedByteVector
{
    unsigned char* pData;                            // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x7FFFFFFFFFFFFFFF;
    }

    void Reserve(size_t n);
};

// 0x00000001402EEA50
void FogFixedByteVector::Reserve(size_t n)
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
    Fog::fixed_vector_allocator<unsigned char> tAllocator;
    unsigned char* pData = tAllocator.allocate(nNewCapacity);

    unsigned char* pDest = pData;
    unsigned char* pEnd = this->pData + this->nSize;
    for (unsigned char* pSource = this->pData; pSource != pEnd; ++pSource, ++pDest)
    {
        *pDest = *pSource;
    }

    if (!this->bInline)
    {
        unsigned char* pOld = this->pData;
        DamageAllocator* pFreeAllocator = FOG_GetAllocator();
        pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOld);
    }

    this->pData = pData;
    this->bInline = 0;
}
