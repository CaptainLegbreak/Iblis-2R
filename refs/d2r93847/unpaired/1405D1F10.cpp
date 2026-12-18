// 0x00000001405D1F10  Source/D2Game/Ai/AiPet.cpp (an instance of blz\vector.h's emplace_back)
// D2R-only (pet AI). Appends an entry for a unit to the pet AI's entry list (0x50-byte entries: the unit, a small
// int vector with 10 inline slots, an int and a short). The growth is blz vector's reserve inlined (the shape of the
// verified 0x14059A210): the max_size check through vector.h line 421's message assert (lambda 0x1405D2500), grow
// by half again, and the entries relocated into the new block by 0x1405D2A20.

typedef unsigned long long size_t;

#include "D2Assert.h"

struct D2UnitStrc;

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

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const size_t* pValue, const size_t* pMax);   // 0x0000000140075BF0

void* operator new(size_t nSize, void* pWhere) noexcept;
inline void* operator new(size_t, void* pWhere) noexcept
{
    return pWhere;
}

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

struct AiPetIntVector
{
    int* pData;                                      // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;
    int aInline[10];                                 // +0x18

    AiPetIntVector() : pData(aInline), nSize(0), nCapacity(10), bInline(1)
    {
    }
};

struct AiPetEntry
{
    D2UnitStrc* pUnit;                               // +0x00
    AiPetIntVector tValues;                          // +0x08
    int n48;                                         // +0x48
    short n4C;                                       // +0x4C

    AiPetEntry(D2UnitStrc* pEntryUnit) : pUnit(pEntryUnit), n48(0), n4C(0)
    {
    }
};

struct AiPetEntryList;

void sub_00000001405D2A20(AiPetEntryList* pList, AiPetEntry* pNewData);   // 0x00000001405D2A20

struct AiPetEntryList
{
    AiPetEntry* pData;                               // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x0199999999999999;
    }

    void Reserve(size_t n)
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
        AiPetEntry* pNewData = static_cast<AiPetEntry*>(pfAlloc(pAllocator, nNewCapacity * sizeof(AiPetEntry), 0x10));
        sub_00000001405D2A20(this, pNewData);
        this->bInline = 0;
        this->pData = pNewData;
    }

    AiPetEntry& EmplaceBack(D2UnitStrc* pUnit);
};

// 0x00000001405D1F10
AiPetEntry& AiPetEntryList::EmplaceBack(D2UnitStrc* pUnit)
{
    if (this->nSize == this->nCapacity)
    {
        Reserve(this->nCapacity + 1);
    }

    AiPetEntry* pEntry = new (&this->pData[this->nSize]) AiPetEntry(pUnit);
    ++this->nSize;
    return *pEntry;
}
