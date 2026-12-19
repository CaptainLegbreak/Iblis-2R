struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014024FAF0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014024FAF0 { void* pSlot0; AllocFn_000000014024FAF0 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_14024CB10;
struct Element_14024CB10;
void sub_000000014024CB10(Array_14024CB10* pThis, Element_14024CB10* pDest);   // 0x000000014024CB10

struct Grow_000000014024FAF0
{
    Element_14024CB10* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014024FAF0
void sub_000000014024FAF0(Grow_000000014024FAF0* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_000000014024FAF0 pfnAlloc = (*(AllocatorVtbl_000000014024FAF0**)pAllocator)->pfnAlloc;
        Element_14024CB10* pData = (Element_14024CB10*)pfnAlloc(pAllocator, nNew * 0x2ec, 0x10);
        sub_000000014024CB10((Array_14024CB10*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
