// 0x000000014065AD90  frees every element's owned buffer in a deque of 40-byte entries (8 per block),
// then every block, then the block map, through the process allocator.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_14065AD90
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10  negative when the buffer is not owned
    long long nUnknown18;   // 0x18
    long long nUnknown20;   // 0x20
};

struct Deque_14065AD90
{
    Entry_14065AD90** ppMap;    // 0x00
    unsigned long long nMapSize; // 0x08
    unsigned long long nOffset;  // 0x10
    unsigned long long nSize;    // 0x18

    void Free();
};

// 0x000000014065AD90
void Deque_14065AD90::Free()
{
    for (unsigned long long i = nOffset; i != nOffset + nSize; ++i)
    {
        Entry_14065AD90& tEntry = ppMap[(i >> 3) & (nMapSize - 1)][i & 7];
        if (tEntry.nCapacity >= 0)
            sub_0000000140BB4BD0()->Free(tEntry.pData);
    }
    for (unsigned long long i = 0; i < nMapSize; ++i)
        sub_0000000140BB4BD0()->Free(ppMap[i]);
    sub_0000000140BB4BD0()->Free(ppMap);
}
