struct IAllocator_14053D7B0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Entry_1407040A0;

struct Array_1407040A0
{
    Entry_1407040A0* pEntries;
    unsigned long long nCount;
    long long nCapacity;
};

// A tree node: a key and its child array.
struct Entry_1407040A0
{
    void* pKey;
    Array_1407040A0 tChildren;
};

// Destroys a node array: each node's children first (recursively), then frees the storage when owned.
// 0x00000001407040A0
void sub_00000001407040A0(Array_1407040A0* pThis)
{
    for (Entry_1407040A0* pEntry = pThis->pEntries, *pEnd = pThis->pEntries + pThis->nCount; pEntry != pEnd; ++pEntry)
        sub_00000001407040A0(&pEntry->tChildren);
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pEntries;
        sub_00000001406DC3E0()->Free(pData);
        pThis->pEntries = 0;
    }
}
