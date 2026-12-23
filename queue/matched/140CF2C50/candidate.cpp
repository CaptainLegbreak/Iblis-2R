struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_140CF2C50
{
    virtual void Destroy(int nFlags);
};
struct Entry_140CF2C50
{
    Object_140CF2C50* pObject;              // 0x00
};

struct Deque_140CF2C50;
struct Iterator_140CF2C50
{
    const Deque_140CF2C50* pDeque;
    unsigned long long nOffset;

    Entry_140CF2C50& operator*() const;
    Iterator_140CF2C50 operator++() { ++nOffset; return *this; }
    bool operator!=(Iterator_140CF2C50 tOther) const { return nOffset != tOther.nOffset; }
};

struct Deque_140CF2C50
{
    Entry_140CF2C50** ppMap;    // 0x00
    unsigned long long nMapSize; // 0x08
    unsigned long long nOffset;  // 0x10
    unsigned long long nSize;    // 0x18

    void Free();
};

inline Entry_140CF2C50& Iterator_140CF2C50::operator*() const
{
    return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7];
}

// Deletes every object of a deque of pointers (8 per block), then frees the blocks and the block map.
// 0x0000000140CF2C50
void Deque_140CF2C50::Free()
{
    Iterator_140CF2C50 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
    if (it != itEnd)
    {
        Iterator_140CF2C50 itCurrent = it;
        do
        {
            Entry_140CF2C50& tEntry = *itCurrent;
            if (tEntry.pObject)
                tEntry.pObject->Destroy(1);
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
