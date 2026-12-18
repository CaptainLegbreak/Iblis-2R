// 0x00000001413B3300  blz::vector reserve
// D2R-only: blz::vector<T>::reserve for the 32-byte tree node of 0x1413AE800. Asserts n <= max_size() (blz's
// message assert, vector.h line 421), grows to at least half again the current capacity, allocates from the engine
// allocator (0x1412063C0, its +8 entry read into a local first, as the original does), moves the elements over
// (0x1413B3150) and clears the capacity word's top bit (the not-owned flag of a bitfield).
#include "D2Assert.h"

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
    void* (*pfAlloc)(DamageAllocator* pAllocator, Size nSize, Size nAlignment);
};

struct DamageAllocator
{
    DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2TreeNodeStrc
{
    char _unk0x00[0x20];
};

struct D2TreeNodeVectorStrc
{
    D2TreeNodeStrc* pData;                           // +0x00
    Size nSize;                                      // +0x08
    Size nCapacity : 63;                             // +0x10
    Size bNotOwned : 1;

    static Size max_size()
    {
        return 0x3FFFFFFFFFFFFFF;
    }

    void reserve(Size n);
};

void sub_00000001413B3150(D2TreeNodeVectorStrc* pVector, D2TreeNodeStrc* pNewData);   // 0x00000001413B3150

// 0x00000001413B3300
void D2TreeNodeVectorStrc::reserve(Size n)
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
        D2TreeNodeStrc* pNewData = static_cast<D2TreeNodeStrc*>(pfnAlloc(pAllocator, nNewCapacity * sizeof(D2TreeNodeStrc), 16));
        sub_00000001413B3150(this, pNewData);
        bNotOwned = 0;
        pData = pNewData;
    }
}
