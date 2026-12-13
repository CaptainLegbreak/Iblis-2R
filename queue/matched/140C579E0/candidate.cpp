struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140C579E0
{
    virtual void Destroy(int nFlags);
    char aData[0x50];
};

struct Array_140C579E0
{
    Element_140C579E0* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element through its virtual destructor, then frees the storage when the array owns it.
// 0x0000000140C579E0
void sub_0000000140C579E0(Array_140C579E0* pArray)
{
    Element_140C579E0* pEnd = pArray->pData + pArray->nCount;
    for (Element_140C579E0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        pElement->Destroy(0);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
