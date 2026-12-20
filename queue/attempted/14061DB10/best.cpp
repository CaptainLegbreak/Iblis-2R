// iblis: std:c++17
// Move constructor of a growable array of 16-byte elements. The capacity's top bit marks storage the array does not
// own: owned storage is taken over (the source keeps only that bit), borrowed storage is copied into a new block.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14061DB10
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

struct Array_14061DB10
{
    Element_14061DB10* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (bit 63: storage not owned)
};

inline void CopyFrom_14061DB10(Array_14061DB10* pThis, const Element_14061DB10* pFirst, const Element_14061DB10* pLast)
{
    unsigned long long nCount = pLast - pFirst;
    Element_14061DB10* pOut = (Element_14061DB10*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Element_14061DB10), 16);
    pThis->pData = pOut;
    pThis->nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    while (pFirst != pLast)
    {
        pOut->p00 = pFirst->p00;
        ++pOut;
        pOut[-1].p08 = pFirst->p08;
        ++pFirst;
    }
    pThis->nSize = nCount;
}

// 0x000000014061DB10
Array_14061DB10* sub_000000014061DB10(Array_14061DB10* pThis, Array_14061DB10* pOther)
{
    pThis->pData = 0;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    Element_14061DB10* pBegin = pOther->pData;
    if ((long long)pOther->nCapacity >= 0)
    {
        pThis->pData = pBegin;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity & 0x7FFFFFFFFFFFFFFF;
        pOther->nCapacity &= 0x8000000000000000;
        pOther->pData = 0;
        pOther->nSize = 0;
    }
    else
    {
        CopyFrom_14061DB10(pThis, pBegin, pBegin + pOther->nSize);
    }
    return pThis;
}
