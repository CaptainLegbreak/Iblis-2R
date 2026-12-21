struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1402C7730
{
    int n00;
    int n04;
    int n08;
};

struct Vector_1402C7730
{
    Element_1402C7730* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
                (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
            Element_1402C7730* pNew = (Element_1402C7730*)pfnAlloc(pAllocator, nNew * sizeof(Element_1402C7730), 0x10);
            Element_1402C7730* pDest = pNew;
            for (Element_1402C7730* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                *pDest = *p;
            if (!bNotOwned)
            {
                Element_1402C7730* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    Element_1402C7730& AddZeroed();
};

// Appends a zeroed element and returns it; grows by half again when full.
// 0x00000001402C7730
Element_1402C7730& Vector_1402C7730::AddZeroed()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_1402C7730* pSlot = pData + nSize;
    pSlot->n00 = 0;
    pSlot->n04 = 0;
    pSlot->n08 = 0;
    ++nSize;
    return *pSlot;
}
