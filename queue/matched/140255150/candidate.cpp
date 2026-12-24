struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140255150)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140255150 { void* pSlot0; AllocFn_0000000140255150 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_140254D70;
struct Element_140254D70;
void sub_0000000140254D70(Array_140254D70* pThis, Element_140254D70* pDest);   // 0x0000000140254D70

struct Grow_0000000140255150
{
    Element_140254D70* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140255150
void sub_0000000140255150(Grow_0000000140255150* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_0000000140255150 pfnAlloc = (*(AllocatorVtbl_0000000140255150**)pAllocator)->pfnAlloc;
        Element_140254D70* pData = (Element_140254D70*)pfnAlloc(pAllocator, nNew * 0x168, 0x10);
        sub_0000000140254D70((Array_140254D70*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
