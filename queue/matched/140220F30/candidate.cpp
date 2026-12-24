struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140220F30)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140220F30 { void* pSlot0; AllocFn_0000000140220F30 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_140220EA0;
struct Element_140220EA0;
void sub_0000000140220EA0(Array_140220EA0* pThis, Element_140220EA0* pDest);   // 0x0000000140220EA0

struct Grow_0000000140220F30
{
    Element_140220EA0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140220F30
void sub_0000000140220F30(Grow_0000000140220F30* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_0000000140220F30 pfnAlloc = (*(AllocatorVtbl_0000000140220F30**)pAllocator)->pfnAlloc;
        Element_140220EA0* pData = (Element_140220EA0*)pfnAlloc(pAllocator, nNew * 0x48, 0x10);
        sub_0000000140220EA0((Array_140220EA0*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
