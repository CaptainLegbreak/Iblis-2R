// Frees a block deque of 32-byte entries, a buffer and one more word, (8 per block): each buffer's storage when it owns it (the capacity's top
// bit marks storage it doesn't own), then every block, then the block map.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_000000014116F7B0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    unsigned long long nUnknown18;  // 0x18

    __forceinline void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = 0;
        }
    }
};

struct Deque_000000014116F7B0;

struct DequeIterator_000000014116F7B0
{
    const Deque_000000014116F7B0* pDeque;
    unsigned long long nOffset;

    __forceinline Buffer_000000014116F7B0& operator*() const;
    __forceinline DequeIterator_000000014116F7B0 operator++() { ++nOffset; return *this; }
    __forceinline DequeIterator_000000014116F7B0 operator++(int) { DequeIterator_000000014116F7B0 tOld = *this; ++nOffset; return tOld; }
    __forceinline bool operator!=(DequeIterator_000000014116F7B0 tOther) const { return nOffset != tOther.nOffset; }
};

struct Deque_000000014116F7B0
{
    Buffer_000000014116F7B0** ppMap;    // 0x00
    unsigned long long nMapSize;        // 0x08
    unsigned long long nOffset;         // 0x10
    unsigned long long nSize;           // 0x18

    __forceinline DequeIterator_000000014116F7B0 begin() const { DequeIterator_000000014116F7B0 it = { this, nOffset }; return it; }
    __forceinline DequeIterator_000000014116F7B0 end() const { DequeIterator_000000014116F7B0 it = { this, nOffset + nSize }; return it; }
};

__forceinline Buffer_000000014116F7B0& DequeIterator_000000014116F7B0::operator*() const
{
    return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7];
}

// 0x000000014116F7B0
void sub_000000014116F7B0(Deque_000000014116F7B0* pDeque)
{
    DequeIterator_000000014116F7B0 it = pDeque->begin();
    DequeIterator_000000014116F7B0 itEnd = pDeque->end();
    if (it != itEnd)
    {
        DequeIterator_000000014116F7B0 itCurrent = it;
        do
        {
            (*itCurrent).Release();
            itCurrent = ++it;
        } while (it != itEnd);
    }
    for (unsigned long long nBlock = 0; nBlock < pDeque->nMapSize; ++nBlock)
    {
        void* pBlock = pDeque->ppMap[nBlock];
        sub_0000000140BB4BD0()->Free(pBlock);
    }
    void* pMap = pDeque->ppMap;
    sub_0000000140BB4BD0()->Free(pMap);
}
