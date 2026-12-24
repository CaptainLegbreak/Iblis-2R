struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140220890)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140220890 { void* pSlot0; AllocFn_0000000140220890 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_14021FEF0;
struct Element_14021FEF0;
void sub_000000014021FEF0(Array_14021FEF0* pThis, Element_14021FEF0* pDest);   // 0x000000014021FEF0

struct Grow_0000000140220890
{
    Element_14021FEF0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140220890
void sub_0000000140220890(Grow_0000000140220890* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_0000000140220890 pfnAlloc = (*(AllocatorVtbl_0000000140220890**)pAllocator)->pfnAlloc;
        Element_14021FEF0* pData = (Element_14021FEF0*)pfnAlloc(pAllocator, nNew * 0xe8, 0x10);
        sub_000000014021FEF0((Array_14021FEF0*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
