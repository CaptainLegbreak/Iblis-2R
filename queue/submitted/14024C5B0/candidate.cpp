struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0


// A 0xC8-byte element.
struct Element_14024C5B0
{
    unsigned int aWords[50];
};

// The array's storage, count and capacity.
struct Array_14024C5B0
{
    Element_14024C5B0* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Copies every element out to pDest, then frees the storage and forgets it.
// 0x000000014024C5B0
void sub_000000014024C5B0(Array_14024C5B0* pArray, Element_14024C5B0* pDest)
{
    for (Element_14024C5B0* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        *pDest++ = *pElement;
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}
