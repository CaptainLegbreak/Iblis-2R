struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_14130D120
{
    char aData[0x68];
};

void sub_0000000141313C50(Entry_14130D120* pElement);   // 0x0000000141313C50

struct Array_14138DF20
{
    Entry_14130D120* pData;               // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
};

// Destroys every element of the array, then frees its buffer when the array owns it.
// 0x000000014138DF20
void sub_000000014138DF20(Array_14138DF20* pArray)
{
    Entry_14130D120* pEnd = pArray->pData + pArray->nSize;
    for (Entry_14130D120* pElement = pArray->pData; pElement != pEnd; ++pElement)
    {
        sub_0000000141313C50(pElement);
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
}
