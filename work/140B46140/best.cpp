struct Allocator_140B46140
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};

struct Entry_140B46140
{
    unsigned int nKey;                      // 0x00
    void* pData;                            // 0x08
    unsigned int nCount;                    // 0x10
    bool bFlag;                             // 0x14
};

struct InsertResult_140B46140
{
    Entry_140B46140* pEntry;                // 0x00
    bool bInserted;                         // 0x08

    InsertResult_140B46140() {}
    InsertResult_140B46140(Entry_140B46140* pWhere, bool bNew)
        : pEntry(pWhere), bInserted(bNew)
    {
    }
};

static inline unsigned int Hash_140B46140(unsigned int k)
{
    k ^= k >> 16;
    k *= 0x85EBCA6Bull;
    k ^= k >> 13;
    k *= 0xC2B2AE35ull;
    k ^= k >> 16;
    return k;
}

struct HashMap_140B46140
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B46140* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_140B46140* pAllocator;        // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24
    unsigned int nCapacity;                 // 0x28

    InsertResult_140B46140* Insert(InsertResult_140B46140* pResult, const unsigned int& rKey);
    void Grow(unsigned int nNewCapacity);
};
void sub_0000000140B46750(HashMap_140B46140* pThis, unsigned int nBuckets);   // 0x0000000140B46750

// Moves the entries and their links into bigger arrays.
inline void HashMap_140B46140::Grow(unsigned int nNewCapacity)
{
    if (pBuckets == nullptr)
        sub_0000000140B46750(this, nBuckets);
    if (nNewCapacity < 8)
        nNewCapacity = 8;
    Entry_140B46140* pNewEntries = (Entry_140B46140*)pAllocator->Alloc(nNewCapacity * sizeof(Entry_140B46140), 16);
    unsigned int* pNewNext = (unsigned int*)pAllocator->Alloc(nNewCapacity * sizeof(unsigned int), 16);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        pNewEntries[i] = pEntries[i];
        pNewNext[i] = pNext[i];
    }
    pAllocator->Free(pEntries);
    pAllocator->Free(pNext);
    pEntries = pNewEntries;
    pNext = pNewNext;
    nCapacity = nNewCapacity;
}

// Adds the key; the result says where and whether the key is new. The bucket count doubles when the
// entries outnumber it.
// 0x0000000140B46140
InsertResult_140B46140* HashMap_140B46140::Insert(InsertResult_140B46140* __restrict pResult, const unsigned int& rKey)
{
    unsigned int nSlot = Hash_140B46140(rKey) & (nBuckets - 1);
    if (pBuckets)
    {
        for (unsigned int n = pBuckets[nSlot]; n != 0xFFFFFFFF; n = pNext[n])
        {
            if (pEntries[n].nKey == rKey)
            {
                Entry_140B46140* pFound = pEntries + n;
                pResult->pEntry = pFound;
                pResult->bInserted = false;
                return pResult;
            }
        }
    }
    unsigned int nIndex = nCount;
    unsigned int nOld = nCapacity;
    if (nIndex == nOld)
        Grow(nOld * 2);
    pNext[nIndex] = pBuckets[nSlot];
    pBuckets[nSlot] = nIndex;
    ++nCount;
    Entry_140B46140* pEntry = &pEntries[nIndex];
    pEntry->nKey = rKey;
    pEntry->pData = nullptr;
    pEntry->nCount = 0;
    pEntry->bFlag = false;
    if (nCount > nBuckets)
        sub_0000000140B46750(this, nBuckets * 2);
    pResult->pEntry = pEntry;
    pResult->bInserted = true;
    return pResult;
}
