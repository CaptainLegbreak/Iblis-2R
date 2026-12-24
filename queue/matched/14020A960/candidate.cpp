struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014020A960)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014020A960 { void* pSlot0; AllocFn_000000014020A960 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Vector_140208380;
struct Element_140208380;
void sub_0000000140208380(Vector_140208380* pThis, Element_140208380* pDest);   // 0x0000000140208380

struct Grow_000000014020A960
{
    Element_140208380* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014020A960
void sub_000000014020A960(Grow_000000014020A960* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_000000014020A960 pfnAlloc = (*(AllocatorVtbl_000000014020A960**)pAllocator)->pfnAlloc;
        Element_140208380* pData = (Element_140208380*)pfnAlloc(pAllocator, nNew * 0x34, 0x10);
        sub_0000000140208380((Vector_140208380*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
