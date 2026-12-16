struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140267D80
{
    long long aData[9];
};

struct Array_140267D80
{
    Element_140267D80* pData;       // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
};

// Copies the array's elements to pDest, then frees the array's own storage.
// 0x0000000140267D80
void sub_0000000140267D80(Array_140267D80* pThis, Element_140267D80* pDest)
{
    Element_140267D80* pEnd = pThis->pData + pThis->nSize;
    for (Element_140267D80* pElement = pThis->pData; pElement != pEnd; ++pElement, ++pDest)
        *pDest = *pElement;
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pThis->pData = 0;
    }
}
