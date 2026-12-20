struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

// A 0x28-byte element copied by 0x14006B8F0.
struct Element_140064AB0
{
    unsigned long long a[5];
};

// A vector whose storage is not its own while bit 63 of the capacity is set.
struct Vector_140064AB0
{
    Element_140064AB0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

};

// Move constructor: takes over owned storage, or copies the elements into new storage when the other vector does
// not own its storage.
// 0x0000000140064AB0
Vector_140064AB0* sub_0000000140064AB0(Vector_140064AB0* pThis, Vector_140064AB0& other)
{
    pThis->pData = 0;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    pThis->bNotOwned = 0;
    Element_140064AB0* pOther = other.pData;
    if (!other.bNotOwned)
    {
        pThis->pData = pOther;
        pThis->nSize = other.nSize;
        pThis->nCapacity = other.nCapacity;
        other.nCapacity = 0;
        other.pData = 0;
        other.nSize = 0;
    }
    else
    {
        Element_140064AB0* pEnd = pOther + other.nSize;
        unsigned long long nCount = pEnd - pOther;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Element_140064AB0* pDest = (Element_140064AB0*)pfnAllocate(pAllocator, nCount * sizeof(Element_140064AB0), 16);
        pThis->pData = pDest;
        pThis->nCapacity = nCount;
        for (; pOther != pEnd; ++pOther, ++pDest)
            sub_000000014006B8F0(pDest->a, pOther->a);
        pThis->nSize = nCount;
    }
    return pThis;
}
