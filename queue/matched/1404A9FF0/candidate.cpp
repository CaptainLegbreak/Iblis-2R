// Frees a block deque of 24-byte buffers (8 per block): each buffer's storage when it owns it (the capacity's top
// bit marks storage it doesn't own), then every block, then the block map.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_00000001404A9FF0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10

    __forceinline void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = 0;
        }
    }
};

struct Deque_00000001404A9FF0;

struct DequeIterator_00000001404A9FF0
{
    const Deque_00000001404A9FF0* pDeque;
    unsigned long long nOffset;

    __forceinline Buffer_00000001404A9FF0& operator*() const;
    __forceinline DequeIterator_00000001404A9FF0 operator++() { ++nOffset; return *this; }
    __forceinline DequeIterator_00000001404A9FF0 operator++(int) { DequeIterator_00000001404A9FF0 tOld = *this; ++nOffset; return tOld; }
    __forceinline bool operator!=(DequeIterator_00000001404A9FF0 tOther) const { return nOffset != tOther.nOffset; }
};

struct Deque_00000001404A9FF0
{
    Buffer_00000001404A9FF0** ppMap;    // 0x00
    unsigned long long nMapSize;        // 0x08
    unsigned long long nOffset;         // 0x10
    unsigned long long nSize;           // 0x18

    __forceinline DequeIterator_00000001404A9FF0 begin() const { DequeIterator_00000001404A9FF0 it = { this, nOffset }; return it; }
    __forceinline DequeIterator_00000001404A9FF0 end() const { DequeIterator_00000001404A9FF0 it = { this, nOffset + nSize }; return it; }
};

__forceinline Buffer_00000001404A9FF0& DequeIterator_00000001404A9FF0::operator*() const
{
    return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7];
}

// 0x00000001404A9FF0
void sub_00000001404A9FF0(Deque_00000001404A9FF0* pDeque)
{
    DequeIterator_00000001404A9FF0 it = pDeque->begin();
    DequeIterator_00000001404A9FF0 itEnd = pDeque->end();
    if (it != itEnd)
    {
        DequeIterator_00000001404A9FF0 itCurrent = it;
        do
        {
            (*itCurrent).Release();
            itCurrent = ++it;
        } while (it != itEnd);
    }
    for (unsigned long long nBlock = 0; nBlock < pDeque->nMapSize; ++nBlock)
    {
        void* pBlock = pDeque->ppMap[nBlock];
        sub_0000000140B3AC60()->Free(pBlock);
    }
    void* pMap = pDeque->ppMap;
    sub_0000000140B3AC60()->Free(pMap);
}
