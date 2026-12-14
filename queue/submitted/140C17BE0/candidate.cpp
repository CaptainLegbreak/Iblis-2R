// Clears a vector of 48-byte entries: frees each entry's owned buffer, then sets the count to zero.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_0000000140C17BE0
{
    void* pKey;                     // 0x00
    void* pData;                    // 0x08
    unsigned long long nCount;      // 0x10
    long long nCapacity;            // 0x18, negative: storage not owned
    char _unk0x20[0x10];
};

struct Vector_0000000140C17BE0
{
    Entry_0000000140C17BE0* pData;  // 0x00
    unsigned long long nCount;      // 0x08
};

// 0x0000000140C17BE0
void sub_0000000140C17BE0(Vector_0000000140C17BE0* pVector)
{
    Entry_0000000140C17BE0* pEnd = pVector->pData + pVector->nCount;
    for (Entry_0000000140C17BE0* pEntry = pVector->pData; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nCapacity >= 0)
        {
            void* pMemory = pEntry->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    pVector->nCount = 0;
}
