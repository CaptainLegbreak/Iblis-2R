struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014020A7F0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014020A7F0 { void* pSlot0; AllocFn_000000014020A7F0 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_140207AA0;
struct Element_140207AA0;
void sub_0000000140207AA0(Array_140207AA0* pThis, Element_140207AA0* pDest);   // 0x0000000140207AA0

struct Grow_000000014020A7F0
{
    Element_140207AA0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014020A7F0
void sub_000000014020A7F0(Grow_000000014020A7F0* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_000000014020A7F0 pfnAlloc = (*(AllocatorVtbl_000000014020A7F0**)pAllocator)->pfnAlloc;
        Element_140207AA0* pData = (Element_140207AA0*)pfnAlloc(pAllocator, nNew * 0x12c, 0x10);
        sub_0000000140207AA0((Array_140207AA0*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
