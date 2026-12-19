struct IAllocator_14053D7B0
{
    virtual void Slot0();
};
typedef void* (*AllocFn_00000001406DBDF0)(IAllocator_14053D7B0* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_00000001406DBDF0 { void* pSlot0; AllocFn_00000001406DBDF0 pfnAlloc; };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Element_1406DBDF0;

struct Grow_00000001406DBDF0
{
    Element_1406DBDF0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;
};
void sub_00000001406DBF20(Grow_00000001406DBDF0* pThis, Element_1406DBDF0* pDest);   // 0x00000001406DBF20

// Grows the storage to hold at least nCount elements, by at least half again, moving the old elements over.
// 0x00000001406DBDF0
void sub_00000001406DBDF0(Grow_00000001406DBDF0* pThis, unsigned long long nCount)
{
    unsigned long long nCap = pThis->nCapacity;
    if (nCount > nCap)
    {
        unsigned long long nNew = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nNew < nCount)
            nNew = nCount;
        pThis->nCapacity = nNew;
        IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
        AllocFn_00000001406DBDF0 pfnAlloc = (*(AllocatorVtbl_00000001406DBDF0**)pAllocator)->pfnAlloc;
        Element_1406DBDF0* pData = (Element_1406DBDF0*)pfnAlloc(pAllocator, nNew * 0x50, 8);
        sub_00000001406DBF20(pThis, pData);
        pThis->bExternal = 0;
        pThis->pData = pData;
    }
}
