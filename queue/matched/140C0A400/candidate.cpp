struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140C0A400
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer_140C0A400& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Entry_140C0A400
{
    Buffer_140C0A400 tBuffer;          // 0x00
    char aPad18[0x118 - 0x18];
};

struct Array_140C0A400
{
    Entry_140C0A400* pData;            // 0x00
    unsigned long long nCount;         // 0x08
    long long nCapacity;               // 0x10 negative: storage not owned
};

// Destroys an array of 0x118-byte entries: frees each entry's buffer, then the array's storage, and clears the data.
// 0x0000000140C0A400
void sub_0000000140C0A400(Array_140C0A400* pArray)
{
    for (Entry_140C0A400* pEntry = pArray->pData, *pEnd = pArray->pData + pArray->nCount; pEntry != pEnd; ++pEntry)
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
