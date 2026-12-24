struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140B8F730
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer_140B8F730& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Entry_140B8F730
{
    Buffer_140B8F730 tBuffer;          // 0x00
    char aPad18[0x118 - 0x18];
};

struct Array_140B8F730
{
    Entry_140B8F730* pData;            // 0x00
    unsigned long long nCount;         // 0x08
    long long nCapacity;               // 0x10 negative: storage not owned
};

// Destroys an array of 0x118-byte entries: frees each entry's buffer, then the array's storage, and clears the data.
// 0x0000000140B8F730
void sub_0000000140B8F730(Array_140B8F730* pArray)
{
    for (Entry_140B8F730* pEntry = pArray->pData, *pEnd = pArray->pData + pArray->nCount; pEntry != pEnd; ++pEntry)
    {
        FreeBuffer(pEntry->tBuffer);
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
