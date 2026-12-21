struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_0000000140CF2C50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Item_0000000140CF2C50
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct Deque_0000000140CF2C50
{
    Item_0000000140CF2C50*** pppMap;        // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
};

struct Iterator_0000000140CF2C50
{
    const Deque_0000000140CF2C50* pDeque;
    unsigned long long nOffset;

    Item_0000000140CF2C50*& operator*() const
    {
        unsigned long long nBlock = (nOffset >> 3) & (pDeque->nMapSize - 1);
        unsigned long long nSlot = nOffset & 7;
        return pDeque->pppMap[nBlock][nSlot];
    }
    Iterator_0000000140CF2C50& operator++()
    {
        ++nOffset;
        return *this;
    }
    bool operator!=(const Iterator_0000000140CF2C50& tOther) const
    {
        return nOffset != tOther.nOffset;
    }
};

// Deletes every item of a deque of owned pointers (8 per block), then frees the blocks and the block map.
// 0x0000000140CF2C50
void sub_0000000140CF2C50(Deque_0000000140CF2C50* pDeque)
{
    Iterator_0000000140CF2C50 tEnd = { pDeque, pDeque->nOffset + pDeque->nSize };
    for (Iterator_0000000140CF2C50 it = { pDeque, pDeque->nOffset }; it != tEnd; ++it)
    {
        Item_0000000140CF2C50* pItem = *it;
        if (pItem)
            pItem->DeletingDestructor(1);
    }
    for (unsigned long long i = 0; i < pDeque->nMapSize; ++i)
    {
        Item_0000000140CF2C50** ppBlock = pDeque->pppMap[i];
        reinterpret_cast<Allocator_0000000140CF2C50*>(sub_0000000140BB4BD0())->Free(ppBlock);
    }
    Item_0000000140CF2C50*** pppMap = pDeque->pppMap;
    reinterpret_cast<Allocator_0000000140CF2C50*>(sub_0000000140BB4BD0())->Free(pppMap);
}
