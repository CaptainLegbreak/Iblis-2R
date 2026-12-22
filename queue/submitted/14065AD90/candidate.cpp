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

struct Deque_14065AD90;
struct Iterator_14065AD90
{
    const Deque_14065AD90* pDeque;
    unsigned long long nOffset;

    Entry_14065AD90& operator*() const;
    Iterator_14065AD90 operator++() { ++nOffset; return *this; }
    bool operator!=(Iterator_14065AD90 tOther) const { return nOffset != tOther.nOffset; }
};

struct Deque_14065AD90
{
    Entry_14065AD90** ppMap;    // 0x00
    unsigned long long nMapSize; // 0x08
    unsigned long long nOffset;  // 0x10
    unsigned long long nSize;    // 0x18

    void Free();
};

inline Entry_14065AD90& Iterator_14065AD90::operator*() const
{
    return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7];
}

// 0x000000014065AD90
void Deque_14065AD90::Free()
{
    Iterator_14065AD90 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
    if (it != itEnd)
    {
        Iterator_14065AD90 itCurrent = it;
        do
        {
            Entry_14065AD90& tEntry = *itCurrent;
            if (tEntry.nCapacity >= 0)
            {
                void* pMemory = tEntry.pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            itCurrent = ++it;
        } while (it != itEnd);
    }
    for (unsigned long long i = 0; i < nMapSize; ++i)
    {
        void* pBlock = ppMap[i];
        sub_0000000140BB4BD0()->Free(pBlock);
    }
    void* pMap = ppMap;
    sub_0000000140BB4BD0()->Free(pMap);
}
