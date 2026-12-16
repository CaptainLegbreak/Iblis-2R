struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140267BC0
{
    int aValues[11];                    // 0x00
};
struct Array_140267BC0
{
    Element_140267BC0* pData;           // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
};

// Copies every element out to the destination, then frees the array's own storage when it owns it.
// 0x0000000140267BC0
void sub_0000000140267BC0(Array_140267BC0* pArray, Element_140267BC0* pDest)
{
    Element_140267BC0* pEnd = pArray->pData + pArray->nSize;
    for (Element_140267BC0* pElement = pArray->pData; pElement != pEnd; ++pElement, ++pDest)
        *pDest = *pElement;
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = 0;
    }
}
