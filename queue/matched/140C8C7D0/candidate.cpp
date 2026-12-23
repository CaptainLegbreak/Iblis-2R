struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_140C8C7D0
{
    char aData[0x90];
};

struct Message_14071AD10;
void sub_000000014071AD10(Message_14071AD10* pMessage);   // 0x000000014071AD10

struct Array_140C8C7D0
{
    Entry_140C8C7D0* pData;             // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10, negative: storage not owned
};

// Destroys every entry, then frees the storage when the array owns it.
// 0x0000000140C8C7D0
void sub_0000000140C8C7D0(Array_140C8C7D0* pArray)
{
    Entry_140C8C7D0* pEnd = pArray->pData + pArray->nCount;
    for (Entry_140C8C7D0* pEntry = pArray->pData; pEntry != pEnd; ++pEntry)
        sub_000000014071AD10((Message_14071AD10*)pEntry);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = 0;
    }
}
