// 0x00000001405EB440  frees every element's owned buffer in a deque of 40-byte entries (8 per block),
// then every block, then the block map, through the process allocator.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_1405EB440
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10  negative when the buffer is not owned
    long long nUnknown18;   // 0x18
    long long nUnknown20;   // 0x20
};

struct Deque_1405EB440;
struct Iterator_1405EB440
{
    const Deque_1405EB440* pDeque;
    unsigned long long nOffset;

    Entry_1405EB440& operator*() const;
    Iterator_1405EB440 operator++() { ++nOffset; return *this; }
    bool operator!=(Iterator_1405EB440 tOther) const { return nOffset != tOther.nOffset; }
};

struct Deque_1405EB440
{
    Entry_1405EB440** ppMap;    // 0x00
    unsigned long long nMapSize; // 0x08
    unsigned long long nOffset;  // 0x10
    unsigned long long nSize;    // 0x18

    void Free();
};

inline Entry_1405EB440& Iterator_1405EB440::operator*() const
{
    return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7];
}

// 0x00000001405EB440
void Deque_1405EB440::Free()
{
    Iterator_1405EB440 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
    if (it != itEnd)
    {
        Iterator_1405EB440 itCurrent = it;
        do
        {
            Entry_1405EB440& tEntry = *itCurrent;
            if (tEntry.nCapacity >= 0)
            {
                void* pMemory = tEntry.pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            itCurrent = ++it;
        } while (it != itEnd);
    }
    for (unsigned long long i = 0; i < nMapSize; ++i)
    {
        void* pBlock = ppMap[i];
        sub_0000000140B3AC60()->Free(pBlock);
    }
    void* pMap = ppMap;
    sub_0000000140B3AC60()->Free(pMap);
}
