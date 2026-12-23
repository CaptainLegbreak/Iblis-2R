#include <new>
#include <string.h>
#include <xmmintrin.h>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_14061C150;
struct AllocatorTable_14061C150
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_14061C150* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_14061C150* pThis, void* pMemory);
};
struct Allocator_14061C150
{
    AllocatorTable_14061C150* pTable;
};

struct Record_14061C150
{
    __m128 aValues[5];                      // 0x00
};

inline Record_14061C150* Assign_14061C150(const Record_14061C150* pFirst, const Record_14061C150* pLast, Record_14061C150* pOut)
{
    auto nCount = pLast - pFirst;
    memcpy(pOut, pFirst, nCount * sizeof(Record_14061C150));
    return pOut + nCount;
}
__forceinline void Construct_14061C150(const Record_14061C150* pFirst, const Record_14061C150* pLast, Record_14061C150* pOut)
{
    for (; pFirst != pLast; ++pFirst, ++pOut)
        new (pOut) Record_14061C150(*pFirst);
}

// A growable array of 80-byte records; the top bit of the capacity marks storage the array does not own.
struct Array_14061C150
{
    Record_14061C150* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_14061C150& sub_000000014061C150(const Array_14061C150& tOther);
};

// Copy assignment: reuses the storage when it is big enough, otherwise allocates a new block.
// 0x000000014061C150
Array_14061C150& Array_14061C150::sub_000000014061C150(const Array_14061C150& tOther)
{
    if (this != &tOther)
    {
        auto nNext = tOther.nSize;
        if (nNext <= nSize)
        {
            Assign_14061C150(tOther.pData, tOther.pData + nNext, pData);
            nSize = tOther.nSize;
        }
        else if (nNext <= (nCapacity & 0x7FFFFFFFFFFFFFFFull))
        {
            auto pOut = Assign_14061C150(tOther.pData, tOther.pData + nSize, pData);
            Construct_14061C150(tOther.pData + nSize, tOther.pData + tOther.nSize, pOut);
            nSize = tOther.nSize;
        }
        else
        {
            if ((long long)nCapacity >= 0)
            {
                auto pOld = pData;
                auto pAllocator = reinterpret_cast<Allocator_14061C150*>(sub_0000000140BB4BD0());
                pAllocator->pTable->pfnFree(pAllocator, pOld);
                pData = nullptr;
                nNext = tOther.nSize;
            }
            auto pAllocator = reinterpret_cast<Allocator_14061C150*>(sub_0000000140BB4BD0());
            auto pfnAllocate = pAllocator->pTable->pfnAllocate;
            auto pNew = static_cast<Record_14061C150*>(pfnAllocate(pAllocator, nNext * sizeof(Record_14061C150), 16));
            Construct_14061C150(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            auto nNewCapacity = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            nCapacity = nNewCapacity;
        }
    }
    return *this;
}
