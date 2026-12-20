struct IAllocator_140B493E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B493E0
{
    unsigned int nKey;                      // 0x00
    char pad04[0xC];
};

// A hash map chained through index lists (0x140B493E0): entries and their next links grow together.
struct HashMap_140B493E0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B493E0* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    IAllocator_140B493E0* pAllocator;       // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nCapacity;                 // 0x28

    void Rehash(unsigned int nBuckets);   // 0x0000000140B493E0
    Entry_140B493E0* NewEntry(unsigned int nBucket);
};

// Appends an entry at the head of bucket nBucket and returns it, doubling the entry and link arrays (at least 8)
// when they are full; the buckets are made on first use.
// 0x0000000140B49080
Entry_140B493E0* HashMap_140B493E0::NewEntry(unsigned int nBucket)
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
        Entry_140B493E0* pNewEntries = (Entry_140B493E0*)pAllocator->Alloc((unsigned long long)nNewCapacity * 16, 16);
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
