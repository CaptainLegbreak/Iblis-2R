struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014024F9B0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014024F9B0 { void* pSlot0; AllocFn_000000014024F9B0 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_14024C5B0;
struct Element_14024C5B0;
void sub_000000014024C5B0(Array_14024C5B0* pThis, Element_14024C5B0* pDest);   // 0x000000014024C5B0

struct Grow_000000014024F9B0
{
    Element_14024C5B0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014024F9B0
void sub_000000014024F9B0(Grow_000000014024F9B0* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_000000014024F9B0 pfnAlloc = (*(AllocatorVtbl_000000014024F9B0**)pAllocator)->pfnAlloc;
        Element_14024C5B0* pData = (Element_14024C5B0*)pfnAlloc(pAllocator, nNew * 0xc8, 0x10);
        sub_000000014024C5B0((Array_14024C5B0*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
