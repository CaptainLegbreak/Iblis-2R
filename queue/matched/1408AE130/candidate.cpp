struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_00000001408AE130)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_00000001408AE130 { void* pSlot0; AllocFn_00000001408AE130 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Element_1408AE130;

struct Grow_00000001408AE130
{
    Element_1408AE130* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};
void sub_00000001408AE600(Grow_00000001408AE130* pThis, Element_1408AE130* pDest);   // 0x00000001408AE600

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x00000001408AE130
void sub_00000001408AE130(Grow_00000001408AE130* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_00000001408AE130 pfnAlloc = (*(AllocatorVtbl_00000001408AE130**)pAllocator)->pfnAlloc;
        Element_1408AE130* pData = (Element_1408AE130*)pfnAlloc(pAllocator, nNew * 0x40, 0x10);
        sub_00000001408AE600(pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
