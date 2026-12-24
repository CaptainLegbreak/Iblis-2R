struct Registry_14066C7B0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Entry_140694450;

struct Array_140694450
{
    Entry_140694450* pEntries;
    unsigned long long nCount;
    long long nCapacity;
};

// A tree node: a key and its child array.
struct Entry_140694450
{
    void* pKey;
    Array_140694450 tChildren;
};

// Destroys a node array: each node's children first (recursively), then frees the storage when owned.
// 0x0000000140694450
void sub_0000000140694450(Array_140694450* pThis)
{
    for (Entry_140694450* pEntry = pThis->pEntries, *pEnd = pThis->pEntries + pThis->nCount; pEntry != pEnd; ++pEntry)
        sub_0000000140694450(&pEntry->tChildren);
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pEntries;
        sub_000000014066C7B0()->Free(pData);
        pThis->pEntries = 0;
    }
}
