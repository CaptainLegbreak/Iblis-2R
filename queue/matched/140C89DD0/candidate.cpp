struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140C89DD0 { char aData[0x68]; };

struct Message_140D798E0;
void sub_0000000140D798E0(Message_140D798E0* pMessage);   // 0x0000000140D798E0

struct Array_140C89DD0
{
    Element_140C89DD0* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000140C89DD0
void sub_0000000140C89DD0(Array_140C89DD0* pArray)
{
    Element_140C89DD0* pEnd = pArray->pData + pArray->nCount;
    for (Element_140C89DD0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140D798E0((Message_140D798E0*)pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
