struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_000000014020A610)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_000000014020A610 { void* pSlot0; AllocFn_000000014020A610 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_140207260;
struct Element_140207260;
void sub_0000000140207260(Array_140207260* pThis, Element_140207260* pDest);   // 0x0000000140207260

struct Grow_000000014020A610
{
    Element_140207260* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x000000014020A610
void sub_000000014020A610(Grow_000000014020A610* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_000000014020A610 pfnAlloc = (*(AllocatorVtbl_000000014020A610**)pAllocator)->pfnAlloc;
        Element_140207260* pData = (Element_140207260*)pfnAlloc(pAllocator, nNew * 0xc8, 0x10);
        sub_0000000140207260((Array_140207260*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
