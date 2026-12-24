#include <new>
#include <string.h>
#include <xmmintrin.h>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Allocator_1405AC970;
struct AllocatorTable_1405AC970
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1405AC970* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_1405AC970* pThis, void* pMemory);
};
struct Allocator_1405AC970
{
    AllocatorTable_1405AC970* pTable;
};

struct Record_1405AC970
{
    __m128 aValues[5];                      // 0x00
};

inline Record_1405AC970* Assign_1405AC970(const Record_1405AC970* pFirst, const Record_1405AC970* pLast, Record_1405AC970* pOut)
{
    auto nCount = pLast - pFirst;
    memcpy(pOut, pFirst, nCount * sizeof(Record_1405AC970));
    return pOut + nCount;
}
__forceinline void Construct_1405AC970(const Record_1405AC970* pFirst, const Record_1405AC970* pLast, Record_1405AC970* pOut)
{
    for (; pFirst != pLast; ++pFirst, ++pOut)
        new (pOut) Record_1405AC970(*pFirst);
}

// A growable array of 80-byte records; the top bit of the capacity marks storage the array does not own.
struct Array_1405AC970
{
    Record_1405AC970* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_1405AC970& sub_00000001405AC970(const Array_1405AC970& tOther);
};

// Copy assignment: reuses the storage when it is big enough, otherwise allocates a new block.
// 0x00000001405AC970
Array_1405AC970& Array_1405AC970::sub_00000001405AC970(const Array_1405AC970& tOther)
{
    if (this != &tOther)
    {
        auto nNext = tOther.nSize;
        if (nNext <= nSize)
        {
            Assign_1405AC970(tOther.pData, tOther.pData + nNext, pData);
            nSize = tOther.nSize;
        }
        else if (nNext <= (nCapacity & 0x7FFFFFFFFFFFFFFFull))
        {
            auto pOut = Assign_1405AC970(tOther.pData, tOther.pData + nSize, pData);
            Construct_1405AC970(tOther.pData + nSize, tOther.pData + tOther.nSize, pOut);
            nSize = tOther.nSize;
        }
        else
        {
            if ((long long)nCapacity >= 0)
            {
                auto pOld = pData;
                auto pAllocator = reinterpret_cast<Allocator_1405AC970*>(sub_0000000140B3AC60());
                pAllocator->pTable->pfnFree(pAllocator, pOld);
                pData = nullptr;
                nNext = tOther.nSize;
            }
            auto pAllocator = reinterpret_cast<Allocator_1405AC970*>(sub_0000000140B3AC60());
            auto pfnAllocate = pAllocator->pTable->pfnAllocate;
            auto pNew = static_cast<Record_1405AC970*>(pfnAllocate(pAllocator, nNext * sizeof(Record_1405AC970), 16));
            Construct_1405AC970(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            auto nNewCapacity = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            nCapacity = nNewCapacity;
        }
    }
    return *this;
}
