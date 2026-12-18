// 0x00000001413AE440  blz::vector push_back
// D2R-only: blz::vector<T*>::push_back (8-byte elements), with reserve(size + 1) inlined: asserts n <= max_size()
// (vector.h line 421; the lambda is 0x140661D20, shared with the other 8-byte instantiations), grows to at least
// half again the capacity, copies the elements over, frees the old buffer unless it is not owned (the capacity
// word's top bit), and clears that bit.
#include "D2Assert.h"

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

using Size = unsigned long long;

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void* pFn00;
    void* (*pfAlloc)(DamageAllocator* pAllocator, Size nSize, Size nAlignment);   // +0x08
    void* pFn10;
    void* pFn18;
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);                     // +0x20
};

struct DamageAllocator
{
    DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2PointerVectorStrc
{
    void** pData;                                    // +0x00
    Size nSize;                                      // +0x08
    Size nCapacity : 63;                             // +0x10
    Size bNotOwned : 1;

    static Size max_size()
    {
        return 0xFFFFFFFFFFFFFFF;
    }

    void reserve(Size n)
    {
        if (n > max_size())
        {
            if ([&n, this](...) -> bool
            {
#line 421 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n <= max_size()" };
                const Size nMax = max_size();
                return D2_ReportSizeComparison(&site, &n, &nMax);
            }())
                __debugbreak();
        }

        Size nNewCapacity = n;
        if (nNewCapacity > nCapacity)
        {
            const Size nGrowth = nCapacity + nCapacity / 2;
            nNewCapacity = BlzMax(nNewCapacity, nGrowth);
            nCapacity = nNewCapacity;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            auto pfnAlloc = pAllocator->pVTable->pfAlloc;
            void** pNewData = static_cast<void**>(pfnAlloc(pAllocator, nNewCapacity * sizeof(void*), 16));
            void** pDest = pNewData;
            void** pEnd = pData + nSize;
            for (void** pIt = pData; pIt != pEnd; ++pIt, ++pDest)
            {
                *pDest = *pIt;
            }

            if (!bNotOwned)
            {
                void* pOldData = pData;
                DamageAllocator* pFreeAllocator = FOG_GetAllocator();
                pFreeAllocator->pVTable->pfFree(pFreeAllocator, pOldData);
            }

            bNotOwned = 0;
            pData = pNewData;
        }
    }

    void*& push_back(void* const& pValue);
};

// 0x00000001413AE440
void*& D2PointerVectorStrc::push_back(void* const& pValue)
{
    if (nSize == nCapacity)
    {
        reserve(nCapacity + 1);
    }

    void** pSlot = new (pData + nSize) void*(pValue);
    ++nSize;
    return *pSlot;
}
