struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owned_1400DB4E0
{
    virtual ~Owned_1400DB4E0();
};

struct Array_1400DB4E0
{
    Owned_1400DB4E0** pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

// Deletes every owned element, then frees the storage when the array owns it.
// 0x00000001400DB4E0
void sub_00000001400DB4E0(Array_1400DB4E0* pArray)
{
    Owned_1400DB4E0** pEnd = pArray->pData + pArray->nCount;
    for (Owned_1400DB4E0** pElement = pArray->pData; pElement != pEnd; ++pElement)
        delete *pElement;
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
