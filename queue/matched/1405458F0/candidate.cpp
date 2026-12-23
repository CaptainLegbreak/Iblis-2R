struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_140548210
{
    char aData[0xE8];
};

Object_140548210* sub_0000000140548210(Object_140548210* pThis);   // 0x0000000140548210

struct Array_1405458F0
{
    Object_140548210* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x00000001405458F0
void sub_00000001405458F0(Array_1405458F0* pArray)
{
    Object_140548210* pEnd = pArray->pData + pArray->nCount;
    for (Object_140548210* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_0000000140548210(pElement);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
