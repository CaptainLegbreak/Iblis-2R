struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_1407B0610
{
    virtual void Destroy(int nFlags);
    long nRefCount;                         // 0x08
};
struct Entry_1407B0610
{
    Object_1407B0610* pObject;              // 0x00
};

struct Deque_1407B0610;
struct Iterator_1407B0610
{
    const Deque_1407B0610* pDeque;
    unsigned long long nOffset;

    Entry_1407B0610& operator*() const;
    Iterator_1407B0610 operator++() { ++nOffset; return *this; }
    bool operator!=(Iterator_1407B0610 tOther) const { return nOffset != tOther.nOffset; }
};

struct Deque_1407B0610
{
    Entry_1407B0610** ppMap;    // 0x00
    unsigned long long nMapSize; // 0x08
    unsigned long long nOffset;  // 0x10
    unsigned long long nSize;    // 0x18

    void Free();
};

inline Entry_1407B0610& Iterator_1407B0610::operator*() const
{
    return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7];
}

// Drops a deque's references to its objects (8 per block), then frees the blocks and the block map.
// 0x00000001407B0610
void Deque_1407B0610::Free()
{
    Iterator_1407B0610 it = { this, nOffset }, itEnd = { this, nOffset + nSize };
    if (it != itEnd)
    {
        Iterator_1407B0610 itCurrent = it;
        do
        {
            Entry_1407B0610& tEntry = *itCurrent;
            Object_1407B0610* const pObject = tEntry.pObject;
            if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
                pObject->Destroy(1);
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
