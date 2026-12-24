struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140C722F0
{
    virtual void Destroy(int nFlags);
};
struct Entry_140C722F0
{
    Object_140C722F0* pObject;              // 0x00
};

struct Deque_140C722F0;
struct Iterator_140C722F0
{
    const Deque_140C722F0* pDeque;
    unsigned long long nOffset;

    Entry_140C722F0& operator*() const;
    Iterator_140C722F0 operator++() { ++nOffset; return *this; }
    bool operator!=(Iterator_140C722F0 tOther) const { return nOffset != tOther.nOffset; }
};

struct Deque_140C722F0
{
    Entry_140C722F0** ppMap;    // 0x00
    unsigned long long nMapSize; // 0x08
    unsigned long long nOffset;  // 0x10
    unsigned long long nSize;    // 0x18

    void Free();
};

inline Entry_140C722F0& Iterator_140C722F0::operator*() const
{
    return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7];
}

// Deletes every object of a deque of pointers (8 per block), then frees the blocks and the block map.
// 0x0000000140C722F0
void Deque_140C722F0::Free()
{
    Iterator_140C722F0 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
    if (it != itEnd)
    {
        Iterator_140C722F0 itCurrent = it;
        do
        {
            Entry_140C722F0& tEntry = *itCurrent;
            if (tEntry.pObject)
                tEntry.pObject->Destroy(1);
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
