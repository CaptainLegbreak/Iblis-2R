struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0


// A 0x100-byte element.
struct Element_1402A3F30
{
    unsigned long long aWords[32];
};

// The array's storage, count and capacity.
struct Array_1402A3F30
{
    Element_1402A3F30* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Copies every element out to pDest, then frees the storage and forgets it.
// 0x00000001402A3F30
void sub_00000001402A3F30(Array_1402A3F30* pArray, Element_1402A3F30* pDest)
{
    for (Element_1402A3F30* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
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
