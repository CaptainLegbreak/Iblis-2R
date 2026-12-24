// Clears a vector of 64-byte entries: frees each entry's owned buffer, then sets the count to zero.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_00000001404AF0B0
{
    void* pKey;                     // 0x00
    void* pData;                    // 0x08
    unsigned long long nCount;      // 0x10
    long long nCapacity;            // 0x18, negative: storage not owned
    char _unk0x20[0x20];
};

struct Vector_00000001404AF0B0
{
    Entry_00000001404AF0B0* pData;  // 0x00
    unsigned long long nCount;      // 0x08
};

// 0x00000001404AF0B0
void sub_00000001404AF0B0(Vector_00000001404AF0B0* pVector)
{
    Entry_00000001404AF0B0* pEnd = pVector->pData + pVector->nCount;
    for (Entry_00000001404AF0B0* pEntry = pVector->pData; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nCapacity >= 0)
        {
            void* pMemory = pEntry->pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    pVector->nCount = 0;
}
