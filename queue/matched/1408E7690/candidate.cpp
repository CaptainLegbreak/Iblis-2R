struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1408E7690
{
    char aData[0x1928];
};

void sub_00000001408DF620(Element_1408E7690* pElement);   // 0x00000001408DF620

struct Array_1408E7690
{
    Element_1408E7690* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x00000001408E7690
void sub_00000001408E7690(Array_1408E7690* pArray)
{
    Element_1408E7690* pEnd = pArray->pData + pArray->nCount;
    for (Element_1408E7690* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001408DF620(pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
