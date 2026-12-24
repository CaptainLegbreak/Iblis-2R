struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
typedef void* (*AllocFn_140B44750)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140B44750 { void* pSlot0; AllocFn_140B44750 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140B44750
{
    unsigned long long a[0x80];
};

struct Vector_140B44750
{
    Element_140B44750* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired 1 KB elements, by at least half again, copying the old ones over.
// 0x0000000140B44750
void Vector_140B44750::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_140B44750 pfnAlloc = (*(AllocatorVtbl_140B44750**)pAllocator)->pfnAlloc;
        Element_140B44750* pNew = (Element_140B44750*)pfnAlloc(pAllocator, nNew * sizeof(Element_140B44750), 0x10);
        Element_140B44750* pDest = pNew;
        for (Element_140B44750* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            *pDest = *p;
        if (!bNotOwned)
        {
            Element_140B44750* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
