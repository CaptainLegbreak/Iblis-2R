// iblis: std:c++17
// Move-constructs a vector of 0x78-byte records: takes over the other's heap block when it owns one, otherwise copies its elements into storage of its own.
typedef unsigned long long U64;

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1402BDC80;
struct AllocTable_1402BDC80
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1402BDC80* pThis, U64 nSize, U64 nAlign);
};
struct Allocator_1402BDC80
{
    AllocTable_1402BDC80* pTable;
};

struct Record_1402BDC80
{
    U64 aWords[15];                 // 0x00
};

struct Vector_1402BDC80
{
    Record_1402BDC80* pData;        // 0x00
    U64 nSize;                      // 0x08
    union
    {
        U64 nRaw;                   // 0x10
        struct
        {
            U64 nCapacity : 63;
            U64 bNotOwned : 1;      //      set: pData is storage the vector does not own
        };
    };
};

// 0x00000001402BDC80
void sub_00000001402BDC80(Vector_1402BDC80* pThis, Vector_1402BDC80* pOther)
{
    if (!pOther->bNotOwned)
    {
        Record_1402BDC80* pData = pOther->pData;
        pThis->bNotOwned = 0;
        pThis->pData = pData;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }
    pThis->nSize = 0;
    Record_1402BDC80* pFirst = pOther->pData;
    Record_1402BDC80* pLast = pOther->pData + pOther->nSize;
    const U64 nCount = (U64)(pLast - pFirst);
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        Allocator_1402BDC80* pAllocator = (Allocator_1402BDC80*)sub_0000000140BB4BD0();
        void* (*pfnAllocate)(Allocator_1402BDC80*, U64, U64) = pAllocator->pTable->pfnAllocate;
        pThis->pData = (Record_1402BDC80*)pfnAllocate(pAllocator, nCount * sizeof(Record_1402BDC80), 0x10);
        pThis->nRaw = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    Record_1402BDC80* pOut = pThis->pData;
    for (; pFirst != pLast; ++pFirst, ++pOut)
        *pOut = *pFirst;
    pThis->nSize = nCount;
}
