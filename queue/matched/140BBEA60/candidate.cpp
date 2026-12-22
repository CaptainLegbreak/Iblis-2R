struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
typedef void* (*AllocFn_140BBEA60)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140BBEA60 { void* pSlot0; AllocFn_140BBEA60 pfnAlloc; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140BBEA60
{
    unsigned long long a[0x80];
};

struct Vector_140BBEA60
{
    Element_140BBEA60* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired 1 KB elements, by at least half again, copying the old ones over.
// 0x0000000140BBEA60
void Vector_140BBEA60::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        AllocFn_140BBEA60 pfnAlloc = (*(AllocatorVtbl_140BBEA60**)pAllocator)->pfnAlloc;
        Element_140BBEA60* pNew = (Element_140BBEA60*)pfnAlloc(pAllocator, nNew * sizeof(Element_140BBEA60), 0x10);
        Element_140BBEA60* pDest = pNew;
        for (Element_140BBEA60* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            *pDest = *p;
        if (!bNotOwned)
        {
            Element_140BBEA60* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
