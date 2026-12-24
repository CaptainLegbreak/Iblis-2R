struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_140C10EA0
{
    char aData[0x90];
};

struct Message_1406AB010;
void sub_00000001406AB010(Message_1406AB010* pMessage);   // 0x00000001406AB010

struct Array_140C10EA0
{
    Entry_140C10EA0* pData;             // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10, negative: storage not owned
};

// Destroys every entry, then frees the storage when the array owns it.
// 0x0000000140C10EA0
void sub_0000000140C10EA0(Array_140C10EA0* pArray)
{
    Entry_140C10EA0* pEnd = pArray->pData + pArray->nCount;
    for (Entry_140C10EA0* pEntry = pArray->pData; pEntry != pEnd; ++pEntry)
        sub_00000001406AB010((Message_1406AB010*)pEntry);
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = 0;
    }
}
