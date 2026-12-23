struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner_14052A370;
void sub_000000014052A370(Owner_14052A370* pOwner);   // 0x000000014052A370

struct Element_1405459D0
{
    void* p00;          // 0x00
    char aData[0x40];   // 0x08
};

struct Array_1405459D0
{
    Element_1405459D0* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Destroys every element's body (at +8), then frees the storage when the array owns it.
// 0x00000001405459D0
void sub_00000001405459D0(Array_1405459D0* pArray)
{
    Element_1405459D0* pEnd = pArray->pData + pArray->nCount;
    for (Element_1405459D0* pElement = pArray->pData; pElement != pEnd; ++pElement)
        sub_000000014052A370((Owner_14052A370*)pElement->aData);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
