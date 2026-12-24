struct IAllocator_140ABB490
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140ABB490
{
    unsigned int nKey;                      // 0x00
};

// A hash map chained through index lists (0x140ABB490): entries and their next links grow together.
struct HashMap_140ABB490
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140ABB490* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    IAllocator_140ABB490* pAllocator;       // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nCapacity;                 // 0x28

    void Rehash(unsigned int nBuckets);   // 0x0000000140ABB490
    Entry_140ABB490* NewEntry(unsigned int nBucket);
};

// Appends an entry at the head of bucket nBucket and returns it, doubling the key and link arrays (at least 8)
// when they are full; the buckets are made on first use.
// 0x0000000140ABB360
Entry_140ABB490* HashMap_140ABB490::NewEntry(unsigned int nBucket)
{
    unsigned int nIndex = nCount;
    unsigned int* pLinks;
    if (nIndex == nCapacity)
    {
        unsigned int nNewCapacity = nCapacity * 2;
        if (!pBuckets)
            Rehash(nBucketCount);
        if (nNewCapacity < 8)
            nNewCapacity = 8;
        Entry_140ABB490* pNewEntries = (Entry_140ABB490*)pAllocator->Alloc((unsigned long long)nNewCapacity * 4, 16);
        unsigned int* pNewNext = (unsigned int*)pAllocator->Alloc((unsigned long long)nNewCapacity * 4, 16);
        for (unsigned int i = 0; i < nCount; ++i)
        {
            pNewEntries[i] = pEntries[i];
            pNewNext[i] = pNext[i];
        }
        pAllocator->Free(pEntries);
        pAllocator->Free(pNext);
        pEntries = pNewEntries;
        nCapacity = nNewCapacity;
        pNext = pNewNext;
        pLinks = pNewNext;
    }
    else
    {
        pLinks = pNext;
    }
    pLinks[nIndex] = pBuckets[nBucket];
    pBuckets[nBucket] = nIndex;
    ++nCount;
    return &pEntries[nIndex];
}
