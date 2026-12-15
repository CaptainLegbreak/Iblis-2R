struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1408E7440
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer_1408E7440& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Entry_1408E7440
{
    Buffer_1408E7440 tBuffer;          // 0x00
    char aPad18[0x98 - 0x18];
};

struct Array_1408E7440
{
    Entry_1408E7440* pData;            // 0x00
    unsigned long long nCount;         // 0x08
    long long nCapacity;               // 0x10 negative: storage not owned
};

// Destroys an array of 0x98-byte entries: frees each entry's buffer, then the array's storage, and clears the data.
// 0x00000001408E7440
void sub_00000001408E7440(Array_1408E7440* pArray)
{
    for (Entry_1408E7440* pEntry = pArray->pData, *pEnd = pArray->pData + pArray->nCount; pEntry != pEnd; ++pEntry)
    {
        FreeBuffer(pEntry->tBuffer);
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
