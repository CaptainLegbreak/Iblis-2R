struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_140C2ACC0;

struct Array_140C2ACC0
{
    Entry_140C2ACC0* pEntries;
    unsigned long long nCount;
    long long nCapacity;
};

// A tree node: a key and its child array.
struct Entry_140C2ACC0
{
    void* pKey;
    Array_140C2ACC0 tChildren;
};

// Destroys a node array: each node's children first (recursively), then frees the storage when owned.
// 0x0000000140C2ACC0
void sub_0000000140C2ACC0(Array_140C2ACC0* pThis)
{
    for (Entry_140C2ACC0* pEntry = pThis->pEntries, *pEnd = pThis->pEntries + pThis->nCount; pEntry != pEnd; ++pEntry)
        sub_0000000140C2ACC0(&pEntry->tChildren);
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pEntries;
        sub_0000000140BB4BD0()->Free(pData);
        pThis->pEntries = 0;
    }
}
