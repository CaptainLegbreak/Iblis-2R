struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Allocator_00000001401F0BC0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct AllocatorObject_00000001401F0BC0;
typedef void* (*AllocateFn_00000001401F0BC0)(AllocatorObject_00000001401F0BC0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorTable_00000001401F0BC0
{
    void* pSlot0;
    AllocateFn_00000001401F0BC0 pfnAllocate;   // 0x08
};
struct AllocatorObject_00000001401F0BC0
{
    AllocatorTable_00000001401F0BC0* pTable;
};

struct Element_00000001401F0BC0
{
    char aData[0x1C0];
};

struct Array_00000001401F0BC0
{
    Element_00000001401F0BC0* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the array does not own
};

// Grows the array's storage to hold at least nCount elements (by half again, or to nCount if that is more), copies the
// elements over and frees the old block when the array owned it.
// 0x00000001401F0BC0
void sub_00000001401F0BC0(Array_00000001401F0BC0* pThis, unsigned long long nCount)
{
    if (nCount <= pThis->nCapacity)
        return;
    unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
    if (nNew < nCount)
        nNew = nCount;
    pThis->nCapacity = nNew;
    AllocatorObject_00000001401F0BC0* pAllocator = (AllocatorObject_00000001401F0BC0*)sub_0000000140B3AC60();
    AllocateFn_00000001401F0BC0 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_00000001401F0BC0* pNew = (Element_00000001401F0BC0*)pfnAllocate(pAllocator, nNew * sizeof(Element_00000001401F0BC0), 16);
    Element_00000001401F0BC0* pOut = pNew;
    Element_00000001401F0BC0* pEnd = pThis->pData + pThis->nSize;
    for (Element_00000001401F0BC0* pIn = pThis->pData; pIn != pEnd; ++pOut, ++pIn)
        *pOut = *pIn;
    if (!pThis->bFixed)
    {
        Element_00000001401F0BC0* pOld = pThis->pData;
        ((Allocator_00000001401F0BC0*)sub_0000000140B3AC60())->Free(pOld);
    }
    pThis->bFixed = 0;
    pThis->pData = pNew;
}
