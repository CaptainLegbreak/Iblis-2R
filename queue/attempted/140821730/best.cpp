extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// An intrusively counted object; the last release deletes it through its deleting destructor.
struct Counted_140821730
{
    virtual void DeletingDestructor(unsigned int nFlags);
    long volatile nRefs;                    // 0x08

    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            DeletingDestructor(1);
    }
};

// A deque of counted pointers, eight to a block.
struct Deque_140821730
{
    Counted_140821730*** pppMap;            // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
};

// Releases every element, then frees each block and the map.
// 0x0000000140821730
void sub_0000000140821730(Deque_140821730* pThis)
{
    unsigned long long nEnd = pThis->nOffset + pThis->nSize;
    for (unsigned long long i = pThis->nOffset; i != nEnd; ++i)
    {
        Counted_140821730* pItem = pThis->pppMap[(i >> 3) & (pThis->nMapSize - 1)][i & 7];
        if (pItem)
            pItem->Release();
    }
    for (unsigned long long j = 0; j < pThis->nMapSize; ++j)
    {
        Counted_140821730** ppBlock = pThis->pppMap[j];
        sub_0000000140BB4BD0()->Free(ppBlock);
    }
    Counted_140821730*** pppMap = pThis->pppMap;
    sub_0000000140BB4BD0()->Free(pppMap);
}
