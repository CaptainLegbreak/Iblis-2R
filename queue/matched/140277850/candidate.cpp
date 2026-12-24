struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140277850)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140277850 { void* pSlot0; AllocFn_0000000140277850 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_140276D60;
struct Element_140276D60;
void sub_0000000140276D60(Array_140276D60* pThis, Element_140276D60* pDest);   // 0x0000000140276D60

struct Grow_0000000140277850
{
    Element_140276D60* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140277850
void sub_0000000140277850(Grow_0000000140277850* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_0000000140277850 pfnAlloc = (*(AllocatorVtbl_0000000140277850**)pAllocator)->pfnAlloc;
        Element_140276D60* pData = (Element_140276D60*)pfnAlloc(pAllocator, nNew * 0x150, 0x10);
        sub_0000000140276D60((Array_140276D60*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
