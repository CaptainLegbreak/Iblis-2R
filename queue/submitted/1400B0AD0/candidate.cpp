// The allocator the buffers come from.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer that owns its memory unless its capacity is negative.
struct Buffer_1400B0AD0
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    void FreeData()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// An entry: a buffer and two more words.
struct Entry_1400B0AD0
{
    Buffer_1400B0AD0 tBuffer;           // 0x00
    char aUnknown18[0x18];
};

// An array of entries in a buffer of the same kind.
struct Array_1400B0AD0
{
    Entry_1400B0AD0* pEntries;          // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};

// Frees every entry's buffer, then the array's own buffer when it owns one, and drops the pointer to it.
// 0x00000001400B0AD0
void sub_00000001400B0AD0(Array_1400B0AD0* pArray)
{
    for (Entry_1400B0AD0* pEntry = pArray->pEntries, *pEnd = pEntry + pArray->nCount; pEntry != pEnd; ++pEntry)
        pEntry->tBuffer.FreeData();
    if (pArray->nCapacity >= 0)
    {
        void* p = pArray->pEntries;
        sub_0000000140BB4BD0()->Free(p);
        pArray->pEntries = 0;
    }
}
