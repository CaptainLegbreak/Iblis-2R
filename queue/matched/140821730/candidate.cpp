struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140821730
{
    virtual void Destroy(int nFlags);
    long nRefCount;                         // 0x08
};
struct Entry_140821730
{
    Object_140821730* pObject;              // 0x00
};

struct Deque_140821730;
struct Iterator_140821730
{
    const Deque_140821730* pDeque;
    unsigned long long nOffset;

    Entry_140821730& operator*() const;
    Iterator_140821730 operator++() { ++nOffset; return *this; }
    bool operator!=(Iterator_140821730 tOther) const { return nOffset != tOther.nOffset; }
};

struct Deque_140821730
{
    Entry_140821730** ppMap;    // 0x00
    unsigned long long nMapSize; // 0x08
    unsigned long long nOffset;  // 0x10
    unsigned long long nSize;    // 0x18

    void Free();
};

inline Entry_140821730& Iterator_140821730::operator*() const
{
    return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7];
}

// Drops a deque's references to its objects (8 per block), then frees the blocks and the block map.
// 0x0000000140821730
void Deque_140821730::Free()
{
    Iterator_140821730 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
    if (it != itEnd)
    {
        Iterator_140821730 itCurrent = it;
        do
        {
            Entry_140821730& tEntry = *itCurrent;
            Object_140821730* const pObject = tEntry.pObject;
            if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
                pObject->Destroy(1);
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
