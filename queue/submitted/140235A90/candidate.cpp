struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140235A90
{
    virtual ~Element_140235A90();
    char aUnk08[0x138];
};

struct Array_140235A90
{
    Element_140235A90* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};

// Destroys every 0x140-byte element of the array, then frees its storage when the array owns it.
// 0x0000000140235A90
void sub_0000000140235A90(Array_140235A90* pArray)
{
    Element_140235A90* pElement = pArray->pData;
    Element_140235A90* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
        pElement->~Element_140235A90();
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
