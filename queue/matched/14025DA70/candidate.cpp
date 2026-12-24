struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014025DA70)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014025DA70 { void* pSlot0; AllocFn_000000014025DA70 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Buffer_000000014025C760;
struct Record_000000014025C760;
void sub_000000014025C760(Buffer_000000014025C760* pThis, Record_000000014025C760* pDest);   // 0x000000014025C760

struct Grow_000000014025DA70
{
    Record_000000014025C760* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014025DA70
void sub_000000014025DA70(Grow_000000014025DA70* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_000000014025DA70 pfnAlloc = (*(AllocatorVtbl_000000014025DA70**)pAllocator)->pfnAlloc;
        Record_000000014025C760* pData = (Record_000000014025C760*)pfnAlloc(pAllocator, nNew * 0x781, 0x10);
        sub_000000014025C760((Buffer_000000014025C760*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
