struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140CF2DF0
{
    virtual ~Element_140CF2DF0();
    char aData[0x50];
};

struct Array_140CF2DF0
{
    Element_140CF2DF0* pData;               // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

// Destroys every element, then frees owned storage.
// 0x0000000140CF2DF0
void sub_0000000140CF2DF0(Array_140CF2DF0* pArray)
{
    Element_140CF2DF0* pEnd = pArray->pData + pArray->nCount;
    for (Element_140CF2DF0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        pElement->~Element_140CF2DF0();
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}
