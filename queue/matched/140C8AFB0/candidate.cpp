struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140C8AFB0
{
    char aData[0x68];
};

void sub_0000000140D680F0(Element_140C8AFB0* pElement);   // 0x0000000140D680F0

struct Array_140C8AFB0
{
    Element_140C8AFB0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

// Destroys every 0x68-byte element, then frees the storage when the array owns it (capacity not negative).
// 0x0000000140C8AFB0
void sub_0000000140C8AFB0(Array_140C8AFB0* pArray)
{
    Element_140C8AFB0* pEnd = pArray->pData + pArray->nCount;
    for (Element_140C8AFB0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140D680F0(pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}
