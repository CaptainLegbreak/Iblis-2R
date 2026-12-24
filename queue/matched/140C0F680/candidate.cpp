struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140C0F680
{
    char aData[0x68];
};

void sub_0000000140CE3E90(Element_140C0F680* pElement);   // 0x0000000140CE3E90

struct Array_140C0F680
{
    Element_140C0F680* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

// Destroys every 0x68-byte element, then frees the storage when the array owns it (capacity not negative).
// 0x0000000140C0F680
void sub_0000000140C0F680(Array_140C0F680* pArray)
{
    Element_140C0F680* pEnd = pArray->pData + pArray->nCount;
    for (Element_140C0F680* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140CE3E90(pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = nullptr;
    }
}
