// Grows an array of 64-byte elements to hold at least nRequired (by half again, at least to nRequired): copies the
// elements into a new block from the process allocator, frees the old block when the array owned it and marks the
// new block owned.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_1408517B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct AllocatorObject_1408517B0;
typedef void* (*AllocateFn_1408517B0)(AllocatorObject_1408517B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorTable_1408517B0
{
    void* pSlot0;
    AllocateFn_1408517B0 pfnAllocate;   // 0x08
};
struct AllocatorObject_1408517B0
{
    AllocatorTable_1408517B0* pTable;
};

struct Element_1408517B0
{
    long long aValues[8];
};

struct Array_1408517B0
{
    Element_1408517B0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x00000001408517B0
void sub_00000001408517B0(Array_1408517B0* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    AllocatorObject_1408517B0* pAllocator = (AllocatorObject_1408517B0*)sub_0000000140BB4BD0();
    AllocateFn_1408517B0 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_1408517B0* pNew = (Element_1408517B0*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_1408517B0), 16);
    Element_1408517B0* pOut = pNew;
    for (Element_1408517B0* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        *pOut = *pIt;
    if (!pThis->bNotOwned)
    {
        Element_1408517B0* pOld = pThis->pData;
        ((Allocator_1408517B0*)sub_0000000140BB4BD0())->Free(pOld);
    }
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
