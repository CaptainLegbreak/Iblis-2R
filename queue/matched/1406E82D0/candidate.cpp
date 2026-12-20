#include <new>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A pair of ids copied member by member.
struct Pair_1406E82D0
{
    unsigned int nFirst;                    // 0x00
    unsigned int nSecond;                   // 0x04

    Pair_1406E82D0(const Pair_1406E82D0& tOther) : nFirst(tOther.nFirst), nSecond(tOther.nSecond) {}
};

struct Array_1406E82D0
{
    Pair_1406E82D0* pData;                      // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the array's storage by half (at least to the requested capacity), copies the pairs over, and frees the old
// storage when the array owned it.
// 0x00000001406E82D0
void sub_00000001406E82D0(Array_1406E82D0* pArray, unsigned long long nRequired)
{
    if (nRequired > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pArray->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        Pair_1406E82D0* pData = (Pair_1406E82D0*)pfnAlloc(pAllocator, nCapacity * sizeof(Pair_1406E82D0), 0x10);
        Pair_1406E82D0* pDest = pData;
        for (Pair_1406E82D0* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p, ++pDest)
            new (pDest) Pair_1406E82D0(*p);
        if (!pArray->bNotOwned)
        {
            Pair_1406E82D0* pOld = pArray->pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pArray->pData = pData;
        pArray->bNotOwned = 0;
    }
}
