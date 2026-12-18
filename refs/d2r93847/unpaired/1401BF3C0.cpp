// 0x00000001401BF3C0  D2Client\src\UI\LootFilter.cpp (an instance of blz\vector.h's push_back)
// D2R-only (loot filter). Adds a profile (0x108 bytes) to the profile list, at most 32: the push of the vector of
// 0x1405D2E00 with its reserve inlined; the profiles are moved by 0x1401C1870 and copied by 0x1401BE990. The value
// may lie inside the list, so it is copied from its index there when it does.

typedef unsigned long long size_t;

struct LootFilterProfile
{
    unsigned char aData[0x108];
};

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

struct LootFilterProfileList
{
    LootFilterProfile* pData;                          // +0x00
    size_t nSize;                                      // +0x08
    size_t nCapacity : 63;                             // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x7C1F07C1F07C1F;
    }

    __forceinline void Reserve(size_t n);
    bool Add(const LootFilterProfile* pProfile);
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
void sub_00000001401C1870_MoveProfiles(LootFilterProfileList* pList, LootFilterProfile* pData);   // 0x00000001401C1870
void sub_00000001401BE990_CopyProfile(LootFilterProfile* pDest, const LootFilterProfile* pSource);   // 0x00000001401BE990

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

__forceinline void LootFilterProfileList::Reserve(size_t n)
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
    LootFilterProfile* pData = static_cast<LootFilterProfile*>(pfAlloc(pAllocator, nNewCapacity * sizeof(LootFilterProfile), 0x10));
    sub_00000001401C1870_MoveProfiles(this, pData);
    this->bInline = 0;
    this->pData = pData;

}

// 0x00000001401BF3C0
bool LootFilterProfileList::Add(const LootFilterProfile* pProfile)
{
    if (nSize < 32)
    {
        const size_t nIndex = pProfile - pData;
        if (nSize == nCapacity)
        {
            Reserve(nCapacity + 1);
        }

        LootFilterProfile* pEnd = &pData[nSize];
        if (nIndex < nSize)
        {
            sub_00000001401BE990_CopyProfile(pEnd, &pData[nIndex]);
        }
        else
        {
            sub_00000001401BE990_CopyProfile(pEnd, pProfile);
        }
        ++nSize;
        return true;
    }

    return false;
}
