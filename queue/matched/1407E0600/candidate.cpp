// Grows an array of 64-byte elements to hold at least nRequired (by half again, at least to nRequired): copies the
// elements into a new block from the process allocator, frees the old block when the array owned it and marks the
// new block owned.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Allocator_1407E0600
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct AllocatorObject_1407E0600;
typedef void* (*AllocateFn_1407E0600)(AllocatorObject_1407E0600* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorTable_1407E0600
{
    void* pSlot0;
    AllocateFn_1407E0600 pfnAllocate;   // 0x08
};
struct AllocatorObject_1407E0600
{
    AllocatorTable_1407E0600* pTable;
};

struct Element_1407E0600
{
    long long aValues[8];
};

struct Array_1407E0600
{
    Element_1407E0600* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x00000001407E0600
void sub_00000001407E0600(Array_1407E0600* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    AllocatorObject_1407E0600* pAllocator = (AllocatorObject_1407E0600*)sub_0000000140B3AC60();
    AllocateFn_1407E0600 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_1407E0600* pNew = (Element_1407E0600*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_1407E0600), 16);
    Element_1407E0600* pOut = pNew;
    for (Element_1407E0600* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        *pOut = *pIt;
    if (!pThis->bNotOwned)
    {
        Element_1407E0600* pOld = pThis->pData;
        ((Allocator_1407E0600*)sub_0000000140B3AC60())->Free(pOld);
    }
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
