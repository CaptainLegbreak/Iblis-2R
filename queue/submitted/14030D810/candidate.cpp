#include <new>
#include <string.h>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_14030D810;
struct AllocatorTable_14030D810
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_14030D810* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_14030D810* pThis, void* pMemory);
};
struct Allocator_14030D810
{
    AllocatorTable_14030D810* pTable;
};

struct Record_14030D810
{
    int nValue;                             // 0x00
};

inline Record_14030D810* Assign_14030D810(const Record_14030D810* pFirst, const Record_14030D810* pLast, Record_14030D810* pOut)
{
    auto nCount = pLast - pFirst;
    memcpy(pOut, pFirst, nCount * sizeof(Record_14030D810));
    return pOut + nCount;
}
__forceinline void Construct_14030D810(const Record_14030D810* pFirst, const Record_14030D810* pLast, Record_14030D810* pOut)
{
    for (; pFirst != pLast; ++pFirst, ++pOut)
        new (pOut) Record_14030D810(*pFirst);
}

// A growable array of numbers; the top bit of the capacity marks storage the array does not own.
struct Array_14030D810
{
    Record_14030D810* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_14030D810& sub_000000014030D810(const Array_14030D810& tOther);
};

// Copy assignment: reuses the storage when it is big enough, otherwise allocates a new block.
// 0x000000014030D810
Array_14030D810& Array_14030D810::sub_000000014030D810(const Array_14030D810& tOther)
{
    if (this != &tOther)
    {
        auto nNext = tOther.nSize;
        if (nNext <= nSize)
        {
            Assign_14030D810(tOther.pData, tOther.pData + nNext, pData);
            nSize = tOther.nSize;
        }
        else if (nNext <= (nCapacity & 0x7FFFFFFFFFFFFFFFull))
        {
            auto pOut = Assign_14030D810(tOther.pData, tOther.pData + nSize, pData);
            Construct_14030D810(tOther.pData + nSize, tOther.pData + tOther.nSize, pOut);
            nSize = tOther.nSize;
        }
        else
        {
            if ((long long)nCapacity >= 0)
            {
                auto pOld = pData;
                auto pAllocator = reinterpret_cast<Allocator_14030D810*>(sub_0000000140BB4BD0());
                pAllocator->pTable->pfnFree(pAllocator, pOld);
                pData = nullptr;
                nNext = tOther.nSize;
            }
            auto pAllocator = reinterpret_cast<Allocator_14030D810*>(sub_0000000140BB4BD0());
            auto pfnAllocate = pAllocator->pTable->pfnAllocate;
            auto pNew = static_cast<Record_14030D810*>(pfnAllocate(pAllocator, nNext * sizeof(Record_14030D810), 16));
            Construct_14030D810(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            auto nNewCapacity = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            nCapacity = nNewCapacity;
        }
    }
    return *this;
}
