struct IAllocator_415AEB00
{
    virtual void Slot0();
};
typedef void* (*AllocFn_0000000140277670)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_0000000140277670 { void* pSlot0; AllocFn_0000000140277670 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_140276410;
struct Element_140276410;
void sub_0000000140276410(Array_140276410* pThis, Element_140276410* pDest);   // 0x0000000140276410

struct Grow_0000000140277670
{
    Element_140276410* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x0000000140277670
void sub_0000000140277670(Grow_0000000140277670* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_0000000140277670 pfnAlloc = (*(AllocatorVtbl_0000000140277670**)pAllocator)->pfnAlloc;
        Element_140276410* pData = (Element_140276410*)pfnAlloc(pAllocator, nNew * 0x94, 0x10);
        sub_0000000140276410((Array_140276410*)pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
