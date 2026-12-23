struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1408DF620
{
    char aData[0x1928];
};

void sub_00000001408DF620(Object_1408DF620* pObject);   // 0x00000001408DF620

struct Array_1408E7690
{
    Object_1408DF620* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x00000001408E7690
void sub_00000001408E7690(Array_1408E7690* pArray)
{
    Object_1408DF620* pEnd = pArray->pData + pArray->nCount;
    for (Object_1408DF620* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_00000001408DF620(pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
