struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60


// A 0x2EC-byte element.
struct Element_1402077C0
{
    unsigned int aWords[187];
};

// The array's storage, count and capacity.
struct Array_1402077C0
{
    Element_1402077C0* pData;   // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Copies every element out to pDest, then frees the storage and forgets it.
// 0x00000001402077C0
void sub_00000001402077C0(Array_1402077C0* pArray, Element_1402077C0* pDest)
{
    for (Element_1402077C0* pElement = pArray->pData, *pEnd = pArray->pData + pArray->nSize; pElement != pEnd; ++pElement)
    {
        *pDest++ = *pElement;
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}
