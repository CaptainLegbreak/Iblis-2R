struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140C98340)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140C98340 { void* pSlot0; AllocFn_0000000140C98340 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Record_140C98800;

struct Array_140C98800
{
    Record_140C98800* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};
void sub_0000000140C98800(Array_140C98800* pArray, Record_140C98800* pDest);   // 0x0000000140C98800

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140C98340
void sub_0000000140C98340(Array_140C98800* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_0000000140C98340 pfnAlloc = (*(AllocatorVtbl_0000000140C98340**)pAllocator)->pfnAlloc;
        Record_140C98800* pData = (Record_140C98800*)pfnAlloc(pAllocator, nNew * 0x38, 0x10);
        sub_0000000140C98800(pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
