struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014024D530)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014024D530 { void* pSlot0; AllocFn_000000014024D530 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_14024D2F0;
struct Element_14024D2F0;
void sub_000000014024D2F0(Array_14024D2F0* pThis, Element_14024D2F0* pDest);   // 0x000000014024D2F0

struct Grow_000000014024D530
{
    Element_14024D2F0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014024D530
void sub_000000014024D530(Grow_000000014024D530* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_000000014024D530 pfnAlloc = (*(AllocatorVtbl_000000014024D530**)pAllocator)->pfnAlloc;
        Element_14024D2F0* pData = (Element_14024D2F0*)pfnAlloc(pAllocator, nNew * 0x8c, 0x10);
        sub_000000014024D2F0((Array_14024D2F0*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
